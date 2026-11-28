/* pdb: reads the Xbox 360 evidence PDB (Slayer_r.pdb) - modules, types, functions, lines, globals.
 * Usage: pdb <pdbfile> <command> [args]; see docs/pdb-tool.md. Output is UTF-8 on stdout. */
#include "pdb.h"

#include <windows.h>
#include <dbghelp.h>
#include <fcntl.h>
#include <io.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "dbghelp.lib")

static sb g_out;

static void out_flush(void)
{
    if (g_out.n) fwrite(g_out.p, 1, g_out.n, stdout);
    sb_clear(&g_out);
}

static void out_maybe_flush(void)
{
    if (g_out.n > (1u << 20)) out_flush();
}

static char *utf8_of(const wchar_t *w)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, NULL, 0, NULL, NULL);
    char *s = (char *)malloc(n > 0 ? (size_t)n : 1);
    if (!s) exit(2);
    s[0] = 0;
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w, -1, s, n, NULL, NULL);
    return s;
}

static const char *base_name(const char *path)
{
    const char *b = path;
    for (const char *s = path; *s; s++)
        if (*s == '\\' || *s == '/') b = s + 1;
    return b;
}

static int has_source_ext(const char *path)
{
    const char *dot = strrchr(base_name(path), '.');
    if (!dot) return 0;
    return _stricmp(dot, ".cpp") == 0 || _stricmp(dot, ".c") == 0 || _stricmp(dot, ".cxx") == 0;
}

/* ---- a pattern: regex, falling back to a plain substring ---- */

typedef struct pattern {
    pdb_rx *rx;
    const char *text;
    int icase;
} pattern;

static void pattern_init(pattern *pt, const char *text, int icase)
{
    pt->text = text;
    pt->icase = icase;
    pt->rx = pdb_rx_compile(text, icase);
    if (!pt->rx) fprintf(stderr, "pdb: '%s' is not a regex I can compile; matching it as a substring\n", text);
}

static int pattern_match(const pattern *pt, const char *s)
{
    if (pt->rx) return pdb_rx_search(pt->rx, s);
    if (!pt->icase) return strstr(s, pt->text) != NULL;
    size_t n = strlen(pt->text);
    for (; *s; s++)
        if (_strnicmp(s, pt->text, n) == 0) return 1;
    return n == 0;
}

/* ---- a string set (for de-duplication) ---- */

typedef struct nameset {
    const char **keys;
    uint32_t *vals;
    uint32_t cap, n;
} nameset;

static uint32_t str_hash(const char *s)
{
    uint32_t h = 2166136261u;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u;
    return h;
}

/* Returns a pointer to the value slot for key, inserting it (value 0) when new. */
static uint32_t *nameset_slot(nameset *ss, const char *key, int *is_new)
{
    if ((ss->n + 1) * 2 > ss->cap) {
        uint32_t ncap = ss->cap ? ss->cap * 2 : 1024;
        const char **nk = (const char **)calloc(ncap, sizeof *nk);
        uint32_t *nv = (uint32_t *)calloc(ncap, sizeof *nv);
        if (!nk || !nv) exit(2);
        for (uint32_t i = 0; i < ss->cap; i++)
            if (ss->keys[i]) {
                uint32_t j = str_hash(ss->keys[i]) & (ncap - 1);
                while (nk[j]) j = (j + 1) & (ncap - 1);
                nk[j] = ss->keys[i];
                nv[j] = ss->vals[i];
            }
        free((void *)ss->keys);
        free(ss->vals);
        ss->keys = nk;
        ss->vals = nv;
        ss->cap = ncap;
    }
    uint32_t j = str_hash(key) & (ss->cap - 1);
    while (ss->keys[j]) {
        if (strcmp(ss->keys[j], key) == 0) {
            if (is_new) *is_new = 0;
            return &ss->vals[j];
        }
        j = (j + 1) & (ss->cap - 1);
    }
    ss->keys[j] = key;
    ss->n++;
    if (is_new) *is_new = 1;
    return &ss->vals[j];
}

static void nameset_free(nameset *ss)
{
    free((void *)ss->keys);
    free(ss->vals);
    memset(ss, 0, sizeof *ss);
}

/* ---- modules ---- */

typedef struct file_count {
    uint32_t chk_off;
    uint32_t lines;
} file_count;

static const char *primary_source(pdb_file *p, const pdb_c13 *c, file_count **fc, uint32_t *fccap)
{
    uint32_t nf = 0;
    /* the files, in checksum order */
    for (uint32_t off = 0; c->chk && off + 6 <= c->chk_size;) {
        uint8_t cb = c->chk[off + 4];
        if (nf == *fccap) {
            *fccap = *fccap ? *fccap * 2 : 64;
            file_count *n = (file_count *)realloc(*fc, *fccap * sizeof **fc);
            if (!n) exit(2);
            *fc = n;
        }
        (*fc)[nf].chk_off = off;
        (*fc)[nf].lines = 0;
        nf++;
        off = (off + 6 + cb + 3) & ~3u;
    }
    uint32_t pos = 0, type, len;
    const uint8_t *d;
    while (pdb_c13_next(c, &pos, &type, &d, &len)) {
        if (type != DEBUG_S_LINES || len < 12) continue;
        uint16_t flags = pdb_u16(d + 6);
        uint32_t q = 12;
        while (q + 12 <= len) {
            uint32_t fid = pdb_u32(d + q), nl = pdb_u32(d + q + 4), cb = pdb_u32(d + q + 8);
            for (uint32_t i = 0; i < nf; i++)
                if ((*fc)[i].chk_off == fid) {
                    (*fc)[i].lines += nl;
                    break;
                }
            if (cb < 12) cb = 12 + nl * (flags & 1 ? 12u : 8u);
            q += cb;
        }
    }
    const char *best = NULL;
    uint32_t best_n = 0;
    for (uint32_t i = 0; i < nf; i++) {
        if ((*fc)[i].lines <= best_n) continue;
        const char *name = pdb_c13_file(p, c, (*fc)[i].chk_off);
        if (!name || !has_source_ext(name)) continue;
        best = name;
        best_n = (*fc)[i].lines;
    }
    return best;
}

static int cmd_modules(pdb_file *p)
{
    file_count *fc = NULL;
    uint32_t fccap = 0;
    sb_puts(&g_out, "index\tmodule_path\tobj_basename\tprimary_source\n");
    for (uint32_t i = 0; i < p->num_mods; i++) {
        const pdb_module *m = &p->mods[i];
        pdb_c13 c;
        const char *src = NULL;
        if (pdb_c13_load(p, m, &c)) src = primary_source(p, &c, &fc, &fccap);
        sb_printf(&g_out, "%u\t%s\t%s\t%s\n", i, m->name, base_name(m->name), src ? src : "");
        pdb_c13_free(&c);
        out_maybe_flush();
    }
    free(fc);
    return 0;
}

/* ---- type ---- */

static int is_udt_kind(uint16_t k)
{
    return k == LF_CLASS || k == LF_STRUCTURE || k == LF_INTERFACE || k == LF_UNION || k == LF_ENUM ||
           k == LF_CLASS_ST || k == LF_STRUCTURE_ST || k == LF_UNION_ST || k == LF_ENUM_ST;
}

static int cmd_type(pdb_file *p, const char *name)
{
    uint32_t defs = 0, fwds = 0;
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        if (!is_udt_kind(t.kind)) continue;
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) continue;
        if (strcmp(u.name, name) == 0) {
            if (u.prop & PROP_FWDREF)
                fwds++;
            else {
                if (defs++) sb_putc(&g_out, '\n');
                pdb_print_udt(p, ti, &g_out);
                out_maybe_flush();
            }
        }
        pdb_udt_free(&u);
    }
    if (!defs) {
        fprintf(stderr, "pdb: no definition of '%s'%s\n", name,
                fwds ? " (only forward references)" : "; try the find command");
        return 1;
    }
    return 0;
}

/* ---- header ---- */

static int cmd_header(pdb_file *p, int argc, char **argv)
{
    pdb_header_ctx *h = pdb_header_begin(p);
    if (!h) return 2;
    int missing = 0;
    for (int a = 0; a < argc; a++) {
        uint32_t defs = 0;
        for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
            pdb_type t;
            pdb_type_get(p, ti, &t);
            if (!is_udt_kind(t.kind) || (pdb_u16(t.data + 2) & PROP_FWDREF)) continue;
            pdb_udt u;
            if (!pdb_udt_read(p, ti, &u)) continue;
            if (strcmp(u.name, argv[a]) == 0) {
                if (defs++ || a) sb_putc(&g_out, '\n');
                pdb_header_print(h, ti, &g_out);
                out_maybe_flush();
            }
            pdb_udt_free(&u);
        }
        if (!defs) {
            fprintf(stderr, "pdb: no definition of '%s'\n", argv[a]);
            missing++;
        }
    }
    pdb_header_end(h);
    return missing ? 1 : 0;
}

/* ---- global symbol records (S_PROCREF etc.) ---- */

static const uint8_t *symrec(pdb_file *p, uint32_t *size) { return pdb_stream_get(p, p->symrec_stream, size); }

static const pdb_module *module_of(pdb_file *p, uint16_t imod1)
{
    if (imod1 == 0 || imod1 > p->num_mods) return NULL;
    return &p->mods[imod1 - 1];
}

/* ---- find ---- */

static int cmd_find(pdb_file *p, const pattern *pt)
{
    nameset seen = {0};
    uint32_t hits = 0;
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        if (!is_udt_kind(t.kind)) continue;
        pdb_udt u;
        if (!pdb_udt_read(p, ti, &u)) continue;
        if (!u.tmp_name.p && pattern_match(pt, u.name)) {
            int fresh;
            uint32_t *v = nameset_slot(&seen, u.name, &fresh);
            if (!(u.prop & PROP_FWDREF)) {
                if (!(*v & 1)) {
                    const char *kw = u.kind == LF_ENUM ? "enum" : u.kind == LF_UNION ? "union" :
                                     u.kind == LF_STRUCTURE ? "struct" : u.kind == LF_INTERFACE ? "interface" : "class";
                    uint64_t sz = u.kind == LF_ENUM ? pdb_type_size(p, ti) : u.size;
                    sb_printf(&g_out, "%s\t%s\tsize 0x%llX\n", kw, u.name, (unsigned long long)sz);
                    hits++;
                }
                *v |= 1;
            }
        }
        pdb_udt_free(&u);
        out_maybe_flush();
    }
    nameset_free(&seen);

    uint32_t pos = 0;
    pdb_procref r;
    sb tmp = {0};
    while (pdb_procref_next(p, &pos, &r, &tmp)) {
        if (!pattern_match(pt, r.name)) continue;
        const pdb_module *m = module_of(p, r.imod);
        sb_printf(&g_out, "%s\t%s\t%s\n", r.local ? "lproc" : "proc", r.name, m ? m->name : "?");
        hits++;
        out_maybe_flush();
    }
    sb_free(&tmp);
    if (!hits) fprintf(stderr, "pdb: nothing matches\n");
    return hits ? 0 : 1;
}

/* ---- func / lines ---- */

static void suggest(pdb_file *p, const char *name)
{
    uint32_t pos = 0, shown = 0;
    pdb_procref r;
    sb tmp = {0};
    const char *tail = strrchr(name, ':');
    tail = tail ? tail + 1 : name;
    while (pdb_procref_next(p, &pos, &r, &tmp) && shown < 20) {
        if (!strstr(r.name, tail)) continue;
        if (!shown++) fprintf(stderr, "pdb: similar procedures:\n");
        fprintf(stderr, "  %s\n", r.name);
    }
    sb_free(&tmp);
}

static void put_addr(pdb_file *p, uint16_t seg, uint32_t off)
{
    sb_printf(&g_out, "%04X:%08X", seg, off);
    uint32_t rva = pdb_rva(p, seg, off);
    if (rva) sb_printf(&g_out, " (rva 0x%08X)", rva);
}

/* The line rows, with a "# file" row whenever the file changes. */
static void print_lines(const pdb_proc *pr, const char *indent)
{
    if (!pr->nlines) {
        sb_printf(&g_out, "%s# no C13 line information\n", indent);
        return;
    }
    uint32_t file = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < pr->nlines; i++) {
        const pdb_line *l = &pr->lines[i];
        if (l->file != file) {
            file = l->file;
            sb_printf(&g_out, "%s# file %s\n", indent, file < pr->nfiles ? pr->files[file] : "?");
        }
        sb_printf(&g_out, "%s0x%04X\t%u\n", indent, l->off, l->line);
    }
}

static void print_proc(pdb_file *p, const pdb_proc *pr, int lines_only)
{
    const pdb_module *m = &p->mods[pr->module];
    if (lines_only) {
        sb_printf(&g_out, "# %s\t", pr->qname);
        put_addr(p, pr->seg, pr->off);
        sb_printf(&g_out, "\tlen 0x%X\tmodule %u %s\n", pr->len, pr->module, m->name);
        print_lines(pr, "");
    } else {
        const char *kn = pdb_sym_kind_name(pr->sym_kind);
        sb_printf(&g_out, "%s\t%s\n", kn ? kn : "proc", pr->qname);
        sb_printf(&g_out, "  module\t%u\t%s\n", pr->module, m->name);
        sb_puts(&g_out, "  address\t");
        put_addr(p, pr->seg, pr->off);
        sb_printf(&g_out, "\tlen 0x%X\tdebug range +0x%X..+0x%X\n", pr->len, pr->dbg_start, pr->dbg_end);
        sb_puts(&g_out, "  type\t");
        pdb_fmt_signature(p, pr->type, pr->qname, &g_out);
        pdb_type t;
        if (pdb_type_get(p, pr->type, &t))
            sb_printf(&g_out, "\t// %s 0x%X", pdb_leaf_name(t.kind) ? pdb_leaf_name(t.kind) : "?", pr->type);
        sb_putc(&g_out, '\n');
        sb_printf(&g_out, "  definition\t%s\n", pr->definition);
        sb_printf(&g_out, "  declaration\t%s\n", pr->declaration);
        if (pr->flags) sb_printf(&g_out, "  flags\t0x%02X\n", pr->flags);
        sb_printf(&g_out, "  source\t%s\n", pr->source ? pr->source : "");
        if (pr->nlines) sb_printf(&g_out, "  line range\t%u..%u\n", pr->line_min, pr->line_max);
        sb_puts(&g_out, "  symbols\n");
        sb_puts(&g_out, pr->listing);
        sb_puts(&g_out, "  lines\n");
        print_lines(pr, "    ");
    }
}

static int cmd_func(pdb_file *p, const char *name, int lines_only)
{
    pdb_proc *v;
    uint32_t n;
    pdb_procs_named(p, name, &v, &n);
    if (!n) {
        fprintf(stderr, "pdb: no procedure named '%s'\n", name);
        suggest(p, name);
        return 1;
    }
    for (uint32_t i = 0; i < n; i++) {
        if (i) sb_putc(&g_out, '\n');
        print_proc(p, &v[i], lines_only);
        out_maybe_flush();
    }
    for (uint32_t i = 0; i < n; i++) pdb_proc_free(&v[i]);
    free(v);
    return 0;
}

static int cmd_at(pdb_file *p, const char *arg)
{
    char *end;
    unsigned long rva = strtoul(arg, &end, 16);
    if (*end) {
        fprintf(stderr, "pdb: '%s' is not a hex RVA\n", arg);
        return 2;
    }
    pdb_proc pr;
    if (!pdb_proc_at(p, (uint32_t)rva, &pr)) {
        fprintf(stderr, "pdb: no procedure contains rva 0x%lX\n", rva);
        return 1;
    }
    print_proc(p, &pr, 0);
    pdb_proc_free(&pr);
    return 0;
}

static int cmd_procs(pdb_file *p, const char *arg)
{
    char *end;
    unsigned long mi = strtoul(arg, &end, 0);
    if (*end || mi >= p->num_mods) {
        fprintf(stderr, "pdb: '%s' is not a module index (0..%u)\n", arg, p->num_mods - 1);
        return 2;
    }
    pdb_proc *v;
    uint32_t n;
    pdb_module_procs(p, (uint32_t)mi, &v, &n);
    sb_puts(&g_out, "rva\tline_min\tline_max\tqname\tdefinition\n");
    for (uint32_t i = 0; i < n; i++) {
        sb_printf(&g_out, "0x%08X\t%u\t%u\t%s\t%s\n", v[i].rva, v[i].line_min, v[i].line_max, v[i].qname, v[i].definition);
        pdb_proc_free(&v[i]);
        out_maybe_flush();
    }
    free(v);
    return n ? 0 : 1;
}

/* ---- globals ---- */

static int cmd_globals(pdb_file *p, const pattern *pt)
{
    uint32_t n;
    const uint8_t *d = symrec(p, &n);
    if (!d) {
        fprintf(stderr, "pdb: no symbol record stream\n");
        return 1;
    }
    uint32_t pos = 0, hits = 0;
    uint16_t k;
    const uint8_t *rec;
    uint32_t rl;
    sb tmp = {0};
    char und[4096];
    while (pdb_sym_next(d, n, &pos, &k, &rec, &rl)) {
        pos += rl + 4;
        pdb_cur c = {rec, rec + rl, 0};
        int st = pdb_sym_is_st(k);
        switch (k) {
        case S_GDATA32: case S_LDATA32: case S_GDATA32_ST: case S_LDATA32_ST: case S_GTHREAD32: case S_LTHREAD32: {
            uint32_t ty = cur_u32(&c), off = cur_u32(&c);
            uint16_t seg = cur_u16(&c);
            const char *nm = cur_name(&c, st, &tmp);
            if (!pattern_match(pt, nm)) break;
            const char *kn = k == S_GDATA32 || k == S_GDATA32_ST ? "gdata" : k == S_GTHREAD32 ? "gthread" :
                             k == S_LTHREAD32 ? "lthread" : "ldata";
            sb_printf(&g_out, "%s\t", kn);
            put_addr(p, seg, off);
            sb_printf(&g_out, "\t%s\t", nm);
            pdb_fmt_decl(p, ty, nm, &g_out);
            sb_putc(&g_out, '\n');
            hits++;
            break;
        }
        case S_PUB32: case S_PUB32_ST: {
            uint32_t fl = cur_u32(&c), off = cur_u32(&c);
            uint16_t seg = cur_u16(&c);
            const char *nm = cur_name(&c, st, &tmp);
            und[0] = 0;
            if (nm[0] == '?' && !UnDecorateSymbolName(nm, und, (DWORD)sizeof und, UNDNAME_COMPLETE)) und[0] = 0;
            if (!pattern_match(pt, nm) && !(und[0] && pattern_match(pt, und))) break;
            sb_puts(&g_out, "pub\t");
            put_addr(p, seg, off);
            sb_printf(&g_out, "\t%s\t%s%s\n", nm, und[0] ? und : "", fl & 2 ? (und[0] ? " // function" : "// function") : "");
            hits++;
            break;
        }
        case S_CONSTANT: case S_CONSTANT_ST: {
            uint32_t ty = cur_u32(&c);
            int sg;
            uint64_t v = cur_numeric(&c, &sg);
            const char *nm = cur_name(&c, st, &tmp);
            if (!pattern_match(pt, nm)) break;
            sb_printf(&g_out, "const\t\t%s\t", nm);
            pdb_fmt_decl(p, ty, nm, &g_out);
            if (sg)
                sb_printf(&g_out, " = %lld\n", (long long)(int64_t)v);
            else
                sb_printf(&g_out, " = %llu\n", (unsigned long long)v);
            hits++;
            break;
        }
        default: break;
        }
        out_maybe_flush();
    }
    sb_free(&tmp);
    if (!hits) fprintf(stderr, "pdb: nothing matches\n");
    return hits ? 0 : 1;
}

/* ---- stats: record-kind histograms (to find unhandled kinds) ---- */

static int cmd_stats(pdb_file *p)
{
    static uint32_t leaf[0x10000], field[0x10000], sym[0x10000];
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        leaf[t.kind]++;
    }
    /* print every definition and count the places the printer could not spell */
    static const char *const marks[] = {"<unknown leaf", "<bad type", "truncated", "[/* 0x", "<too deep>", "<prim 0x",
                                        "<arglist", "missing", "<vtshape"};
    uint32_t mark_n[sizeof marks / sizeof *marks] = {0}, printed = 0;
    sb scratch = {0};
    for (uint32_t ti = p->ti_begin; ti < p->ti_end; ti++) {
        pdb_type t;
        pdb_type_get(p, ti, &t);
        if (!is_udt_kind(t.kind) || (pdb_u16(t.data + 2) & PROP_FWDREF)) continue;
        sb_clear(&scratch);
        pdb_print_udt(p, ti, &scratch);
        printed++;
        for (size_t m = 0; m < sizeof marks / sizeof *marks; m++)
            for (const char *s = strstr(sb_str(&scratch), marks[m]); s; s = strstr(s + 1, marks[m])) {
                if (mark_n[m]++ < 3) fprintf(stderr, "stats: 0x%X has %s\n", ti, marks[m]);
            }
        /* field kinds, from the printed field lists' records */
        pdb_udt u;
        if (pdb_udt_read(p, ti, &u)) {
            pdb_type fl;
            if (pdb_type_get(p, u.field, &fl) && fl.kind == LF_FIELDLIST) field[LF_FIELDLIST]++;
            pdb_udt_free(&u);
        }
    }
    sb_free(&scratch);
    for (uint32_t i = 0; i < p->num_mods; i++) {
        const pdb_module *m = &p->mods[i];
        if (m->sym_stream == 0xFFFF) continue;
        uint32_t n;
        const uint8_t *d = pdb_stream_get(p, m->sym_stream, &n);
        if (!d) continue;
        if (n > m->sym_bytes) n = m->sym_bytes;
        uint32_t q = 4;
        uint16_t k;
        const uint8_t *rec;
        uint32_t rl;
        while (pdb_sym_next(d, n, &q, &k, &rec, &rl)) {
            sym[k]++;
            q += 4 + rl;
        }
        pdb_stream_release(p, m->sym_stream);
    }
    uint32_t nmods_c13 = 0;
    for (uint32_t i = 0; i < p->num_mods; i++) nmods_c13 += p->mods[i].c13_bytes != 0;
    sb_printf(&g_out, "msf\tblock size %u, %u blocks, %u streams\n", p->block_size, p->num_blocks, p->num_streams);
    sb_printf(&g_out, "pdb\tversion %u, age %u, machine 0x%X\n", p->pdb_version, p->pdb_age, p->machine);
    sb_printf(&g_out, "tpi\t%u types (0x%X..0x%X)\n", p->ti_end - p->ti_begin, p->ti_begin, p->ti_end);
    sb_printf(&g_out, "dbi\t%u modules, %u with C13 lines, %u sections\n", p->num_mods, nmods_c13, p->num_sects);
    for (uint32_t k = 0; k < 0x10000; k++)
        if (leaf[k]) {
            const char *n = pdb_leaf_name((uint16_t)k);
            sb_printf(&g_out, "leaf\t0x%04X\t%s\t%u\n", k, n ? n : "?", leaf[k]);
        }
    sb_printf(&g_out, "printed\t%u definitions, %u with field lists\n", printed, field[LF_FIELDLIST]);
    for (size_t m = 0; m < sizeof marks / sizeof *marks; m++)
        sb_printf(&g_out, "unspelled\t%s\t%u\n", marks[m], mark_n[m]);
    for (uint32_t k = 0; k < 0x10000; k++)
        if (sym[k]) {
            const char *n = pdb_sym_kind_name((uint16_t)k);
            sb_printf(&g_out, "sym\t0x%04X\t%s\t%u\n", k, n ? n : "?", sym[k]);
        }
    return 0;
}

/* ---- main ---- */

static void usage(void)
{
    fputs("usage: pdb <pdbfile> <command> [args]\n"
          "  modules                     TSV: index, module_path, obj_basename, primary_source\n"
          "  type <Name>                 C++ declaration of a class/struct/union/enum\n"
          "  header <Name>...            compilable C++98 declarations with deps and home file\n"
          "  find [-i] <regex>           matching UDT/enum names and procedures with their module\n"
          "  func <Qualified::Name>      procedure: module, address, signature, locals, scopes, lines\n"
          "  lines <Qualified::Name>     the line table only (offset<TAB>line)\n"
          "  procs <module-index>        TSV: rva, line_min, line_max, qname, definition\n"
          "  at <hex-rva>                the func output for the procedure containing an RVA\n"
          "  globals [-i] <regex>        matching S_GDATA32/S_LDATA32/S_PUB32/S_CONSTANT with types\n"
          "  stats                       record-kind histograms\n",
          stderr);
}

int wmain(int argc, wchar_t **wargv)
{
    if (argc < 3) {
        usage();
        return 2;
    }
    _setmode(_fileno(stdout), _O_BINARY);
    SetConsoleOutputCP(CP_UTF8);
    char **argv = (char **)calloc((size_t)argc + 1, sizeof *argv);
    if (!argv) return 2;
    for (int i = 0; i < argc; i++) argv[i] = utf8_of(wargv[i]);

    pdb_file p;
    char err[256];
    if (pdb_open(&p, wargv[1], err, sizeof err)) {
        fprintf(stderr, "pdb: %s: %s\n", argv[1], err);
        return 2;
    }
    const char *cmd = argv[2];
    int argi = 3, icase = 0;
    if (argi < argc && strcmp(argv[argi], "-i") == 0) {
        icase = 1;
        argi++;
    }
    const char *arg = argi < argc ? argv[argi] : NULL;
    int rc;
    if (strcmp(cmd, "modules") == 0)
        rc = cmd_modules(&p);
    else if (strcmp(cmd, "stats") == 0)
        rc = cmd_stats(&p);
    else if (!arg) {
        usage();
        rc = 2;
    } else if (strcmp(cmd, "type") == 0)
        rc = cmd_type(&p, arg);
    else if (strcmp(cmd, "header") == 0)
        rc = cmd_header(&p, argc - argi, argv + argi);
    else if (strcmp(cmd, "func") == 0)
        rc = cmd_func(&p, arg, 0);
    else if (strcmp(cmd, "lines") == 0)
        rc = cmd_func(&p, arg, 1);
    else if (strcmp(cmd, "procs") == 0)
        rc = cmd_procs(&p, arg);
    else if (strcmp(cmd, "at") == 0)
        rc = cmd_at(&p, arg);
    else if (strcmp(cmd, "find") == 0 || strcmp(cmd, "globals") == 0) {
        pattern pt;
        pattern_init(&pt, arg, icase);
        rc = cmd[0] == 'f' ? cmd_find(&p, &pt) : cmd_globals(&p, &pt);
        pdb_rx_free(pt.rx);
    } else {
        usage();
        rc = 2;
    }
    out_flush();
    fflush(stdout);
    sb_free(&g_out);
    pdb_close(&p);
    for (int i = 0; i < argc; i++) free(argv[i]);
    free((void *)argv);
    return rc;
}
