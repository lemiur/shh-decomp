/* Procedures: S_GPROC32/S_LPROC32 with their scopes, variables, line tables and C++ signatures. */
#include "pdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int pdb_sym_is_st(uint16_t k)
{
    return (k >= 0x1001 && k <= 0x100e) || (k >= 0x0200 && k <= 0x020f) || (k >= 0x0400 && k <= 0x0403);
}

int pdb_sym_is_proc(uint16_t k)
{
    return k == S_GPROC32 || k == S_LPROC32 || k == S_GPROC32_ST || k == S_LPROC32_ST || k == S_GPROC32_ID ||
           k == S_LPROC32_ID;
}

static char *xstrdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *d = (char *)malloc(n);
    if (!d) {
        fputs("pdb: out of memory\n", stderr);
        exit(2);
    }
    memcpy(d, s, n);
    return d;
}

/* Takes ownership of the builder's buffer. */
static char *sb_take(sb *b)
{
    char *s = b->p ? b->p : xstrdup("");
    b->p = NULL;
    b->n = b->cap = 0;
    return s;
}

static void *xgrow(void *v, uint32_t n, uint32_t *cap, size_t elem)
{
    if (n < *cap) return v;
    *cap = *cap ? *cap * 2 : 16;
    void *nv = realloc(v, (size_t)*cap * elem);
    if (!nv) {
        fputs("pdb: out of memory\n", stderr);
        exit(2);
    }
    return nv;
}

int pdb_procref_next(pdb_file *p, uint32_t *pos, pdb_procref *r, sb *tmp)
{
    uint32_t n;
    const uint8_t *d = pdb_stream_get(p, p->symrec_stream, &n);
    if (!d) return 0;
    uint16_t k;
    const uint8_t *rec;
    uint32_t rl;
    while (pdb_sym_next(d, n, pos, &k, &rec, &rl)) {
        *pos += rl + 4;
        if (k != S_PROCREF && k != S_LPROCREF && k != 0x0400 && k != 0x0403) continue;
        pdb_cur c = {rec, rec + rl, 0};
        cur_u32(&c);
        r->ibsym = cur_u32(&c);
        r->imod = cur_u16(&c);
        r->local = k == S_LPROCREF || k == 0x0403;
        r->name = cur_name(&c, k == 0x0400 || k == 0x0403, tmp);
        return 1;
    }
    return 0;
}

const char *pdb_unqualified(const char *qname)
{
    const char *last = qname;
    int depth = 0;
    for (const char *s = qname; *s; s++) {
        if ((s == qname || s[-1] == ':') && strncmp(s, "operator", 8) == 0) break; /* operator<, operator-> */
        if (*s == '<') depth++;
        else if (*s == '>') depth--;
        else if (depth == 0 && s[0] == ':' && s[1] == ':') last = s + 2;
    }
    return last;
}

/* ---- the module's C13 bytes, cached for the last module asked ---- */

static const pdb_c13 *module_c13(pdb_file *p, uint32_t module)
{
    pdb_c13 *c = (pdb_c13 *)p->c13_cache;
    if (c && p->c13_cache_mod == module) return c->data ? c : NULL;
    if (!c) {
        c = (pdb_c13 *)calloc(1, sizeof *c);
        if (!c) return NULL;
        p->c13_cache = c;
    } else {
        pdb_c13_free(c);
    }
    p->c13_cache_mod = module;
    if (module >= p->num_mods || !pdb_c13_load(p, &p->mods[module], c)) return NULL;
    return c;
}

/* ---- building one procedure ---- */

typedef struct raw_proc {
    const uint8_t *syms;
    uint32_t nsyms, first_child;
} raw_proc;

static int read_raw(pdb_file *p, uint32_t module, uint32_t at, pdb_proc *pr, raw_proc *raw)
{
    if (module >= p->num_mods) return 0;
    const pdb_module *m = &p->mods[module];
    if (m->sym_stream == 0xFFFF) return 0;
    uint32_t n;
    const uint8_t *d = pdb_stream_get(p, m->sym_stream, &n);
    if (!d) return 0;
    if (n > m->sym_bytes) n = m->sym_bytes;
    uint16_t k;
    const uint8_t *rec;
    uint32_t rl, q = at;
    if (!pdb_sym_next(d, n, &q, &k, &rec, &rl) || !pdb_sym_is_proc(k)) return 0;
    pdb_cur c = {rec, rec + rl, 0};
    cur_u32(&c);
    cur_u32(&c);
    cur_u32(&c);
    pr->len = cur_u32(&c);
    pr->dbg_start = cur_u32(&c);
    pr->dbg_end = cur_u32(&c);
    pr->type = cur_u32(&c);
    pr->off = cur_u32(&c);
    pr->seg = cur_u16(&c);
    pr->flags = cur_u8(&c);
    sb tmp = {0};
    pr->qname = xstrdup(cur_name(&c, k == S_GPROC32_ST || k == S_LPROC32_ST, &tmp));
    sb_free(&tmp);
    pr->sym_kind = k;
    pr->module = module;
    pr->sym_offset = at;
    pr->rva = pdb_rva(p, pr->seg, pr->off);
    raw->syms = d;
    raw->nsyms = n;
    raw->first_child = at + 4 + rl;
    return 1;
}

/* Expected parameter types: `this` (when the function has one) and the argument list. */
static uint32_t expected_params(pdb_file *p, uint32_t fti, uint32_t *v, uint32_t cap, int *has_this)
{
    pdb_type t;
    uint32_t n = 0, al = 0;
    *has_this = 0;
    if (!pdb_type_get(p, fti, &t)) return 0;
    if (t.kind == LF_MFUNCTION && t.len >= 24) {
        uint32_t th = pdb_u32(t.data + 8);
        if (th && n < cap) {
            v[n++] = th;
            *has_this = 1;
        }
        al = pdb_u32(t.data + 16);
    } else if (t.kind == LF_PROCEDURE && t.len >= 12) {
        al = pdb_u32(t.data + 8);
    } else
        return 0;
    pdb_type a;
    if (pdb_type_get(p, al, &a) && a.kind == LF_ARGLIST) {
        uint32_t cnt = pdb_u32(a.data);
        for (uint32_t i = 0; i < cnt && n < cap && 4 + 4 * (i + 1) <= a.len; i++) v[n++] = pdb_u32(a.data + 4 + 4 * i);
    }
    return n;
}

static void put_addr(pdb_file *p, sb *out, uint16_t seg, uint32_t off)
{
    sb_printf(out, "%04X:%08X", seg, off);
    uint32_t rva = pdb_rva(p, seg, off);
    if (rva) sb_printf(out, " (rva 0x%08X)", rva);
}

/* Walks the scope: fills vars and the listing. */
static void walk_scope(pdb_file *p, pdb_proc *pr, const raw_proc *raw)
{
    uint32_t want[64];
    int has_this;
    uint32_t nwant = expected_params(p, pr->type, want, 64, &has_this), pi = 0, vcap = 0;
    int params_done = 0;
    uint32_t q = raw->first_child;
    int depth = 0;
    uint16_t k;
    const uint8_t *rec;
    uint32_t rl;
    sb tmp = {0}, loc = {0}, out = {0}, decl = {0};
    char indent[160];
    while (pdb_sym_next(raw->syms, raw->nsyms, &q, &k, &rec, &rl)) {
        uint32_t at = q;
        q += 4 + rl;
        int ind = 4 + 2 * (depth < 60 ? depth : 60);
        memset(indent, ' ', (size_t)ind);
        indent[ind] = 0;
        pdb_cur c = {rec, rec + rl, 0};
        int st = pdb_sym_is_st(k);
        if (k == S_END || k == S_INLINESITE_END || k == S_PROC_ID_END) {
            if (depth == 0) break;
            depth--;
            indent[ind - 2] = 0;
            sb_printf(&out, "%send\n", indent);
            continue;
        }
        int is_var = 0;
        uint32_t vtype = 0;
        sb_clear(&loc);
        const char *vname = NULL;
        switch (k) {
        case S_REGREL32: case S_REGREL32_ST: {
            int32_t off = (int32_t)cur_u32(&c);
            vtype = cur_u32(&c);
            uint16_t reg = cur_u16(&c);
            vname = cur_name(&c, st, &tmp);
            is_var = 1;
            char rn[16];
            pdb_reg_name(reg, rn, sizeof rn);
            if (off < 0)
                sb_printf(&loc, "regrel\t%s-0x%X", rn, (unsigned)-off);
            else
                sb_printf(&loc, "regrel\t%s+0x%X", rn, (unsigned)off);
            break;
        }
        case S_BPREL32: case S_BPREL32_ST: {
            int32_t off = (int32_t)cur_u32(&c);
            vtype = cur_u32(&c);
            vname = cur_name(&c, st, &tmp);
            is_var = 1;
            if (off < 0)
                sb_printf(&loc, "bprel\tbp-0x%X", (unsigned)-off);
            else
                sb_printf(&loc, "bprel\tbp+0x%X", (unsigned)off);
            break;
        }
        case S_REGISTER: case S_REGISTER_ST: {
            vtype = cur_u32(&c);
            uint16_t reg = cur_u16(&c);
            vname = cur_name(&c, st, &tmp);
            is_var = 1;
            char rn[16];
            sb_printf(&loc, "register\t%s", pdb_reg_name(reg, rn, sizeof rn));
            break;
        }
        case S_LOCAL: {
            vtype = cur_u32(&c);
            uint16_t fl = cur_u16(&c);
            vname = cur_name(&c, 0, &tmp);
            is_var = 1;
            sb_printf(&loc, "local\tflags 0x%X", fl);
            break;
        }
        case S_BLOCK32: case S_BLOCK32_ST: {
            cur_u32(&c);
            cur_u32(&c);
            uint32_t len = cur_u32(&c), off = cur_u32(&c);
            cur_u16(&c);
            const char *bn = cur_name(&c, st, &tmp);
            sb_printf(&out, "%sblock\t+0x%X len 0x%X", indent, off - pr->off, len);
            if (bn[0]) sb_printf(&out, " %s", bn);
            sb_putc(&out, '\n');
            depth++;
            params_done = 1;
            continue;
        }
        case S_LDATA32: case S_GDATA32: case S_LDATA32_ST: case S_GDATA32_ST: case S_LTHREAD32: case S_GTHREAD32: {
            uint32_t ty = cur_u32(&c), off = cur_u32(&c);
            uint16_t seg = cur_u16(&c);
            const char *nm = cur_name(&c, st, &tmp);
            sb_printf(&out, "%sstatic\t", indent);
            put_addr(p, &out, seg, off);
            sb_puts(&out, "\t");
            pdb_fmt_decl(p, ty, nm, &out);
            sb_putc(&out, '\n');
            continue;
        }
        case S_FRAMEPROC: {
            uint32_t frame = cur_u32(&c), pad = cur_u32(&c), padoff = cur_u32(&c), save = cur_u32(&c);
            cur_u32(&c);
            cur_u16(&c);
            uint32_t fl = cur_u32(&c);
            sb_printf(&out, "%sframe\tsize 0x%X, saved regs 0x%X, pad 0x%X at 0x%X, flags 0x%X\n", indent, frame, save,
                      pad, padoff, fl);
            continue;
        }
        case S_LABEL32: {
            uint32_t off = cur_u32(&c);
            cur_u16(&c);
            cur_u8(&c);
            const char *nm = cur_name(&c, 0, &tmp);
            sb_printf(&out, "%slabel\t+0x%X %s\n", indent, off - pr->off, nm);
            continue;
        }
        case S_UDT: case S_UDT_ST: {
            uint32_t ty = cur_u32(&c);
            const char *nm = cur_name(&c, st, &tmp);
            sb_printf(&out, "%stypedef\t", indent);
            pdb_fmt_decl(p, ty, nm, &out);
            sb_putc(&out, '\n');
            continue;
        }
        case S_CONSTANT: case S_CONSTANT_ST: {
            uint32_t ty = cur_u32(&c);
            int sg;
            uint64_t v = cur_numeric(&c, &sg);
            const char *nm = cur_name(&c, st, &tmp);
            sb_printf(&out, "%sconst\t", indent);
            pdb_fmt_decl(p, ty, nm, &out);
            if (sg)
                sb_printf(&out, " = %lld\n", (long long)(int64_t)v);
            else
                sb_printf(&out, " = %llu\n", (unsigned long long)v);
            continue;
        }
        case S_THUNK32: case S_INLINESITE: case S_SEPCODE:
            sb_printf(&out, "%s%s\n", indent, pdb_sym_kind_name(k));
            depth++;
            continue;
        default: {
            const char *kn = pdb_sym_kind_name(k);
            if (kn)
                sb_printf(&out, "%s<%s>\n", indent, kn);
            else
                sb_printf(&out, "%s<sym 0x%04X at 0x%X>\n", indent, k, at);
            if (pdb_sym_is_proc(k)) depth++;
            continue;
        }
        }
        if (!is_var) continue;
        int pidx = -1;
        if (!params_done && depth == 0 && pi < nwant) {
            /* `this` may be missing; then the arguments still line up from index 1 */
            if (vtype == want[pi])
                pidx = (int)pi++;
            else if (pi == 0 && has_this && nwant > 1 && vtype == want[1]) {
                pidx = 1;
                pi = 2;
            }
        }
        if (pidx < 0 && depth == 0) params_done = 1;
        if (pidx < 0 && k == S_LOCAL && (pdb_u16(rec + 4) & 1)) pidx = (int)nwant; /* flagged, position unknown */
        sb_clear(&decl);
        pdb_fmt_decl(p, vtype, vname, &decl);
        sb_printf(&out, "%s%s\t%s\t%s\n", indent, pidx >= 0 ? "param" : "local", sb_str(&loc), sb_str(&decl));
        pr->vars = (pdb_var *)xgrow(pr->vars, pr->nvars, &vcap, sizeof *pr->vars);
        pdb_var *v = &pr->vars[pr->nvars++];
        memset(v, 0, sizeof *v);
        v->decl = xstrdup(sb_str(&decl));
        v->name = xstrdup(vname);
        v->is_param = pidx >= 0;
        v->param_index = pidx < (int)nwant ? pidx : -1;
        v->depth = depth;
        v->type = vtype;
        v->kind = k;
        v->loc = xstrdup(sb_str(&loc));
    }
    pr->listing = sb_take(&out);
    sb_free(&tmp);
    sb_free(&loc);
    sb_free(&decl);
}

static void read_lines(pdb_file *p, pdb_proc *pr)
{
    const pdb_c13 *c = module_c13(p, pr->module);
    if (!c) return;
    uint32_t pos = 0, type, len;
    const uint8_t *d, *best = NULL;
    uint32_t best_len = 0;
    while (pdb_c13_next(c, &pos, &type, &d, &len)) {
        if (type != DEBUG_S_LINES || len < 12) continue;
        uint32_t off = pdb_u32(d), cb = pdb_u32(d + 8);
        if (pdb_u16(d + 4) != pr->seg) continue;
        if (off == pr->off) {
            best = d;
            best_len = len;
            break;
        }
        if (!best && pr->off >= off && pr->off < off + cb) {
            best = d;
            best_len = len;
        }
    }
    if (!best) return;
    uint32_t base = pdb_u32(best);
    uint16_t flags = pdb_u16(best + 6);
    uint32_t q = 12, lcap = 0, fcap = 0;
    uint32_t *fids = NULL;
    while (q + 12 <= best_len) {
        uint32_t fid = pdb_u32(best + q), nl = pdb_u32(best + q + 4), cb = pdb_u32(best + q + 8);
        uint32_t fi = 0;
        while (fi < pr->nfiles && fids[fi] != fid) fi++;
        if (fi == pr->nfiles) {
            uint32_t fc2 = fcap;
            pr->files = (char **)xgrow(pr->files, pr->nfiles, &fcap, sizeof *pr->files);
            fids = (uint32_t *)xgrow(fids, pr->nfiles, &fc2, sizeof *fids);
            const char *f = pdb_c13_file(p, c, fid);
            pr->files[pr->nfiles] = xstrdup(f ? f : "?");
            fids[pr->nfiles++] = fid;
        }
        const uint8_t *e = best + q + 12;
        for (uint32_t i = 0; i < nl && (uint32_t)(e + 8 - best) <= best_len; i++, e += 8) {
            uint32_t line = pdb_u32(e + 4) & 0xFFFFFF;
            if (line == 0xFEEFEE || line == 0xF00F00) continue;
            pr->lines = (pdb_line *)xgrow(pr->lines, pr->nlines, &lcap, sizeof *pr->lines);
            pdb_line *l = &pr->lines[pr->nlines++];
            l->off = base + pdb_u32(e) - pr->off;
            l->line = line;
            l->file = fi;
            if (!pr->line_min || line < pr->line_min) pr->line_min = line;
            if (line > pr->line_max) pr->line_max = line;
        }
        if (cb < 12) cb = 12 + nl * (flags & 1 ? 12u : 8u);
        q += cb;
    }
    free(fids);
    if (pr->nfiles) pr->source = xstrdup(pr->files[0]);
}

/* The class part of a qualified name: "A::B::f" -> "A::B" (empty for a free function). */
static void class_part(const char *qname, sb *out)
{
    const char *u = pdb_unqualified(qname);
    sb_clear(out);
    if (u > qname + 2) sb_putn(out, qname, (size_t)(u - qname - 2));
}

/* Constructors, destructors and conversion operators take no return type. */
static int no_return_type(const char *qname)
{
    const char *u = pdb_unqualified(qname);
    if (u[0] == '~') return 1;
    if (strncmp(u, "operator ", 9) == 0) {
        const char *w = u + 9;
        return strncmp(w, "new", 3) != 0 && strncmp(w, "delete", 6) != 0;
    }
    if (u == qname) return 0;
    sb cls = {0};
    class_part(qname, &cls);
    const char *cu = pdb_unqualified(sb_str(&cls));
    size_t n = strlen(u);
    int r = strncmp(cu, u, n) == 0 && (cu[n] == 0 || cu[n] == '<');
    /* a template constructor is recorded with or without the arguments */
    if (!r) {
        const char *lt = strchr(cu, '<');
        size_t cn = lt ? (size_t)(lt - cu) : strlen(cu);
        r = strncmp(cu, u, cn) == 0 && (u[cn] == 0 || u[cn] == '<');
    }
    sb_free(&cls);
    return r;
}

static void build_sigs(pdb_file *p, pdb_proc *pr)
{
    pdb_type t;
    uint32_t rv = 0, cls = 0, th = 0, al = 0;
    int member = 0;
    if (pdb_type_get(p, pr->type, &t) && t.kind == LF_MFUNCTION && t.len >= 24) {
        rv = pdb_u32(t.data);
        cls = pdb_u32(t.data + 4);
        th = pdb_u32(t.data + 8);
        al = pdb_u32(t.data + 16);
        member = 1;
    } else if (pdb_type_get(p, pr->type, &t) && t.kind == LF_PROCEDURE && t.len >= 12) {
        rv = pdb_u32(t.data);
        al = pdb_u32(t.data + 8);
    } else {
        pr->definition = xstrdup(pr->qname);
        pr->declaration = xstrdup(pdb_unqualified(pr->qname));
        return;
    }
    /* parameters, named from the param vars */
    sb params = {0};
    pdb_type a;
    if (pdb_type_get(p, al, &a) && a.kind == LF_ARGLIST) {
        uint32_t cnt = pdb_u32(a.data);
        for (uint32_t i = 0; i < cnt && 4 + 4 * (i + 1) <= a.len; i++) {
            uint32_t at = pdb_u32(a.data + 4 + 4 * i);
            if (i) sb_puts(&params, ", ");
            if (at == 0) {
                sb_puts(&params, "...");
                continue;
            }
            const char *nm = "";
            int want = (int)i + (th ? 1 : 0);
            for (uint32_t v = 0; v < pr->nvars; v++)
                if (pr->vars[v].param_index == want) {
                    nm = pr->vars[v].name;
                    break;
                }
            pdb_fmt_decl(p, at, nm, &params);
        }
    }
    const char *cq = "";
    if (th) {
        pdb_type pt, mt;
        if (pdb_type_get(p, th, &pt) && pt.kind == LF_POINTER && pdb_type_get(p, pdb_u32(pt.data), &mt) &&
            mt.kind == LF_MODIFIER) {
            uint16_t q = pdb_u16(mt.data + 4);
            cq = (q & 3) == 3 ? " const volatile" : (q & 1) ? " const" : (q & 2) ? " volatile" : "";
        }
    }
    int noret = no_return_type(pr->qname);
    sb inner = {0}, out = {0};
    sb_printf(&inner, "%s(%s)%s", pr->qname, sb_str(&params), cq);
    if (noret)
        sb_puts(&out, sb_str(&inner));
    else
        pdb_fmt_decl(p, rv, sb_str(&inner), &out);
    pr->definition = sb_take(&out);

    if (member) {
        pr->class_type = pdb_resolve_fwd(p, cls);
        uint16_t attr = 0;
        if (pdb_method_attr(p, pr->class_type, pdb_unqualified(pr->qname), pr->type, &attr, NULL)) pr->method_attr = attr;
    }
    unsigned mprop = (pr->method_attr >> 2) & 7;
    sb_clear(&inner);
    if (member && !th) sb_puts(&out, "static ");
    else if (!member && (pr->sym_kind == S_LPROC32 || pr->sym_kind == S_LPROC32_ST)) sb_puts(&out, "static ");
    if (mprop == 1 || mprop == 4 || mprop == 5 || mprop == 6) sb_puts(&out, "virtual ");
    sb_printf(&inner, "%s(%s)%s", pdb_unqualified(pr->qname), sb_str(&params), cq);
    if (noret)
        sb_puts(&out, sb_str(&inner));
    else
        pdb_fmt_decl(p, rv, sb_str(&inner), &out);
    if (mprop == 5 || mprop == 6) sb_puts(&out, " = 0");
    pr->declaration = sb_take(&out);
    sb_free(&inner);
    sb_free(&params);
}

int pdb_proc_read(pdb_file *p, uint32_t module, uint32_t sym_offset, pdb_proc *out)
{
    memset(out, 0, sizeof *out);
    raw_proc raw;
    if (!read_raw(p, module, sym_offset, out, &raw)) {
        pdb_proc_free(out);
        return 0;
    }
    walk_scope(p, out, &raw);
    read_lines(p, out);
    build_sigs(p, out);
    return 1;
}

void pdb_proc_free(pdb_proc *pr)
{
    for (uint32_t i = 0; i < pr->nvars; i++) {
        free(pr->vars[i].decl);
        free((void *)pr->vars[i].name);
        free(pr->vars[i].loc);
    }
    for (uint32_t i = 0; i < pr->nfiles; i++) free(pr->files[i]);
    free(pr->vars);
    free(pr->lines);
    free((void *)pr->files);
    free(pr->qname);
    free(pr->source);
    free(pr->definition);
    free(pr->declaration);
    free(pr->listing);
    memset(pr, 0, sizeof *pr);
}

/* ---- the RVA index ---- */

static int ix_cmp(const void *a, const void *b)
{
    const pdb_proc_ix *x = (const pdb_proc_ix *)a, *y = (const pdb_proc_ix *)b;
    if (x->rva != y->rva) return x->rva < y->rva ? -1 : 1;
    if (x->module != y->module) return x->module < y->module ? -1 : 1;
    return x->sym_offset < y->sym_offset ? -1 : x->sym_offset > y->sym_offset;
}

static void build_index(pdb_file *p)
{
    uint32_t cap = 0;
    for (uint32_t i = 0; i < p->num_mods; i++) {
        const pdb_module *m = &p->mods[i];
        if (m->sym_stream == 0xFFFF) continue;
        int cached = p->stream_cache[m->sym_stream] != NULL;
        uint32_t n;
        const uint8_t *d = pdb_stream_get(p, m->sym_stream, &n);
        if (!d) continue;
        if (n > m->sym_bytes) n = m->sym_bytes;
        uint32_t q = 4, rl;
        uint16_t k;
        const uint8_t *rec;
        while (pdb_sym_next(d, n, &q, &k, &rec, &rl)) {
            if (pdb_sym_is_proc(k) && rl >= 34) {
                p->proc_ix = (pdb_proc_ix *)xgrow(p->proc_ix, p->nproc_ix, &cap, sizeof *p->proc_ix);
                pdb_proc_ix *e = &p->proc_ix[p->nproc_ix++];
                e->len = pdb_u32(rec + 12);
                e->rva = pdb_rva(p, pdb_u16(rec + 32), pdb_u32(rec + 28));
                e->module = i;
                e->sym_offset = q;
            }
            q += 4 + rl;
        }
        if (!cached) pdb_stream_release(p, m->sym_stream);
    }
    if (p->nproc_ix) qsort(p->proc_ix, p->nproc_ix, sizeof *p->proc_ix, ix_cmp);
    if (!p->proc_ix) p->proc_ix = (pdb_proc_ix *)calloc(1, sizeof *p->proc_ix);
}

int pdb_proc_at(pdb_file *p, uint32_t rva, pdb_proc *out)
{
    memset(out, 0, sizeof *out);
    if (!p->proc_ix) build_index(p);
    /* the last entry starting at or below rva */
    uint32_t lo = 0, hi = p->nproc_ix;
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2;
        if (p->proc_ix[mid].rva <= rva) lo = mid + 1;
        else hi = mid;
    }
    if (lo == 0) return 0;
    uint32_t i = lo - 1;
    while (i > 0 && p->proc_ix[i - 1].rva == p->proc_ix[i].rva) i--; /* first of a folded group */
    const pdb_proc_ix *e = &p->proc_ix[i];
    if (!e->rva || rva >= e->rva + (e->len ? e->len : 1)) return 0;
    return pdb_proc_read(p, e->module, e->sym_offset, out);
}

/* ---- per module, and by name ---- */

static int by_line(const void *a, const void *b)
{
    const pdb_proc *x = (const pdb_proc *)a, *y = (const pdb_proc *)b;
    if (x->line_min != y->line_min) return x->line_min < y->line_min ? -1 : 1;
    return x->rva < y->rva ? -1 : x->rva > y->rva;
}

int pdb_module_procs(pdb_file *p, uint32_t module, pdb_proc **out, uint32_t *count)
{
    *out = NULL;
    *count = 0;
    if (module >= p->num_mods) return 0;
    const pdb_module *m = &p->mods[module];
    if (m->sym_stream == 0xFFFF) return 1;
    uint32_t n, cap = 0;
    const uint8_t *d = pdb_stream_get(p, m->sym_stream, &n);
    if (!d) return 1;
    if (n > m->sym_bytes) n = m->sym_bytes;
    uint32_t q = 4, rl;
    uint16_t k;
    const uint8_t *rec;
    while (pdb_sym_next(d, n, &q, &k, &rec, &rl)) {
        if (pdb_sym_is_proc(k)) {
            *out = (pdb_proc *)xgrow(*out, *count, &cap, sizeof **out);
            if (pdb_proc_read(p, module, q, &(*out)[*count])) (*count)++;
        }
        q += 4 + rl;
    }
    if (*count) qsort(*out, *count, sizeof **out, by_line);
    return 1;
}

static int push_named(pdb_file *p, uint32_t module, uint32_t at, const char *qname, pdb_proc **out, uint32_t *count,
                      uint32_t *cap)
{
    for (uint32_t i = 0; i < *count; i++)
        if ((*out)[i].module == module && (*out)[i].sym_offset == at) return 1;
    pdb_proc pr;
    if (!pdb_proc_read(p, module, at, &pr)) return 0;
    if (strcmp(pr.qname, qname) != 0) {
        pdb_proc_free(&pr);
        return 0;
    }
    *out = (pdb_proc *)xgrow(*out, *count, cap, sizeof **out);
    (*out)[(*count)++] = pr;
    return 1;
}

int pdb_procs_named(pdb_file *p, const char *qname, pdb_proc **out, uint32_t *count)
{
    *out = NULL;
    *count = 0;
    uint32_t cap = 0, pos = 0;
    pdb_procref r;
    sb tmp = {0};
    while (pdb_procref_next(p, &pos, &r, &tmp))
        if (r.imod && strcmp(r.name, qname) == 0) push_named(p, r.imod - 1u, r.ibsym, qname, out, count, &cap);
    sb_free(&tmp);
    if (*count) return 1;
    /* no reference: scan every module (slow) */
    size_t qn = strlen(qname);
    for (uint32_t i = 0; i < p->num_mods; i++) {
        const pdb_module *m = &p->mods[i];
        if (m->sym_stream == 0xFFFF) continue;
        int cached = p->stream_cache[m->sym_stream] != NULL, found = 0;
        uint32_t n;
        const uint8_t *d = pdb_stream_get(p, m->sym_stream, &n);
        if (!d) continue;
        if (n > m->sym_bytes) n = m->sym_bytes;
        uint32_t q = 4, rl;
        uint16_t k;
        const uint8_t *rec;
        while (pdb_sym_next(d, n, &q, &k, &rec, &rl)) {
            if ((k == S_GPROC32 || k == S_LPROC32 || k == S_GPROC32_ID || k == S_LPROC32_ID) && rl >= 36 &&
                rl - 35 > qn && memcmp(rec + 35, qname, qn + 1) == 0)
                found |= push_named(p, i, q, qname, out, count, &cap);
            else if ((k == S_GPROC32_ST || k == S_LPROC32_ST) && rl >= 36)
                found |= push_named(p, i, q, qname, out, count, &cap);
            q += 4 + rl;
        }
        if (!found && !cached) pdb_stream_release(p, m->sym_stream);
    }
    return *count != 0;
}
