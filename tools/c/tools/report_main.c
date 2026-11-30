// report -- the project's two numbers, from a full build (every unit, as `match --all`) and the rule checker:
//   matched under the rules   FUNCTION-claimed functions that are MATCH, have no [match] finding and no
//                             "// MATCH-PENDING:" marker
//   bytes matched             every FUNCTION-claimed function that is MATCH, with the byte count
// plus the STUB counts, a row per unit, and the lost matches of config/ledger.tsv (lib/ledger.h).
//   report [--write] [-j N]      --write updates the ledger
//   report --kinds [--top N]     what the game's functions and the claimed ones are made of (no build)
//   report --objdiff <file>      the progress as an objdiff report.json, from the map and the ledger (no build)
// The numbers come from the comparator; only `gate` on a committed tree banks them. Exit 1 when a unit fails to
// compile.
#include "unitrun.h"
#include "rulecheck.h"
#include "ledger.h"
#include "pdb.h"

#include <windows.h>
#include <dbghelp.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int claimed, matched, pending, stubs, stubs_matched;
} Tally;

// The markers of one source file with their body hashes.
typedef struct {
    AnnVec anns;
    StrVec hashes;
} FileHashes;

static StrMap g_file_index;
static VEC(FileHashes) g_files;

static const char *body_hash_of(const Project *p, const Annotation *a)
{
    int64_t i;
    if (!strmap_get(&g_file_index, a->file, &i)) {
        FileHashes fh = {0};
        ledger_body_hashes(p, a->file, &fh.anns, &fh.hashes);
        VEC_PUSH(g_files, fh);
        i = (int64_t)g_files.len - 1;
        strmap_put(&g_file_index, a->file, i);
    }
    const FileHashes *fh = &g_files.data[i];
    for (size_t k = 0; k < fh->anns.len; k++)
        if (fh->anns.data[k].line == a->line && fh->anns.data[k].va == a->va) return fh->hashes.data[k];
    die("%s:%d: marker 0x%08x not found again", a->file, a->line, a->va);
    return NULL;
}

// The decorated name: the one found in the object, else the map's symbol at the VA (a unit that failed to compile),
// or the name a static marker gives.
static const char *func_name(const MapFile *map, const UnitFunc *f)
{
    if (f->res.name) return f->res.name;
    if (f->ann.static_name) return f->ann.static_name;
    int64_t mi = map_find_va(map, f->ann.va);
    return mi >= 0 ? map->sym[mi].name : "?";
}

static char *slashed(const char *path)
{
    char *s = xstrdup(path);
    for (char *c = s; *c; c++)
        if (*c == '\\') *c = '/';
    return s;
}

static void print_row(const LedgerRow *r, int a, const char *a_name, int b, const char *b_name, bool show_rev)
{
    printf("  0x%08x  %s %3d.%02d  %s %3d.%02d", r->va, a_name, a / 100, a % 100, b_name, b / 100, b % 100);
    if (show_rev) printf(" @ %.12s%s", r->historical_rev, strstr(r->historical_rev, "+dirty") ? "+dirty" : "");
    printf("  %s (%s)%s\n", r->name, r->unit, !strcmp(r->status, "ABSENT") ? " [no marker now]" : "");
}

// ---- --kinds ----------------------------------------------------------------------------------------------------
// Every game function (first map symbol at a VA, as the coverage counts them) falls into one kind, by its
// undecorated name and, for constructors, destructors and operator=, by the Xbox 360 PDB: a special member whose
// procedures there all lack line records is the compiler's implicit one.
enum {
    K_DELETING, K_IMPLICIT, K_THUNK, K_INIT, K_HELPER, // compiler-generated: no source of their own
    K_SEQUENCE, K_TEMPLATE, K_ORDINARY, K_COUNT
};
#define K_GENERATED_END K_SEQUENCE
static const char *const kind_label[K_COUNT] = {
    "  deleting destructors (??_G, ??_E)",
    "  implicit constructors, destructors, operator=",
    "  thunks (vcall, adjustor)",
    "  dynamic initialisers, atexit destructors",
    "  other helpers (vector iterators, closures)",
    "script sequences (*_namespace scopes)",
    "template instances",
    "ordinary",
};

// Stamped out by the type-info and heap macros: one macro line in a class's source, a function in the binary.
static bool is_macro_boilerplate(const char *decorated)
{
    static const char *const names[] = {"?GetTypeInfo@",       "?IsTypeOf@",         "?GetTypeName@",
                                        "?GetParentTypeInfo@", "?OnHeapReset@",      "?OnHeapSwitch@",
                                        "?GetClassScriptDef@", "?GetScriptDef@",     "?GetScriptSize@",
                                        "?GetScriptName@",     "?GetSingleton@"};
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++)
        if (starts_with(decorated, names[i])) return true;
    return false;
}

// A name in one spelling for both sources: without the struct/class/union/enum keywords and without spaces
// ("TArray<struct PackageSystem::TPackage *>" and the PDB's "TArray<PackageSystem::TPackage *>" agree).
static char *kind_norm(const char *s, size_t n)
{
    static const char *const tags[] = {"struct ", "class ", "union ", "enum "};
    char *o = xmalloc(n + 1), *d = o;
    for (size_t i = 0; i < n;) {
        bool boundary = i == 0 || !(isalnum((unsigned char)s[i - 1]) || s[i - 1] == '_');
        size_t skip = 0;
        for (size_t t = 0; boundary && t < 4 && !skip; t++)
            if (!strncmp(s + i, tags[t], strlen(tags[t]))) skip = strlen(tags[t]);
        if (skip) { i += skip; continue; }
        if (s[i] != ' ') *d++ = s[i];
        i++;
    }
    *d = 0;
    return o;
}

// The part of an undecorated signature after its (first) calling convention, or the whole of it.
static const char *after_callconv(const char *u)
{
    static const char *const cc[] = {"__thiscall ", "__cdecl ", "__stdcall ", "__fastcall "};
    const char *best = NULL;
    size_t best_len = 0;
    for (size_t i = 0; i < 4; i++) {
        const char *q = strstr(u, cc[i]);
        if (q && (!best || q < best)) { best = q; best_len = strlen(cc[i]); }
    }
    return best ? best + best_len : u;
}

// The qualified function name: up to the parameter list, the first "(" outside template arguments. An operator's
// own symbol ("operator<", "operator()") does not count as a bracket.
static char *kind_qname(const char *u)
{
    const char *start = after_callconv(u), *s = start;
    int depth = 0;
    for (; *s; s++) {
        if (!strncmp(s, "operator", 8)) {
            s += 8;
            if (s[0] == '(' && s[1] == ')') { s++; continue; }
            while (*s && strchr("<>=!+-*/%^&|~[],", *s)) s++;
            if (!*s) break;
            s--;
            continue;
        }
        if (*s == '<') depth++;
        else if (*s == '>') depth--;
        else if (*s == '(' && depth == 0) break;
    }
    return kind_norm(start, (size_t)(s - start));
}

// A template body's key: the signature with every outermost template argument list emptied, so the instances of
// one member of one template share it ("TArray<>::At(int)").
static char *template_body(const char *u)
{
    const char *s = after_callconv(u);
    char *o = xmalloc(strlen(s) + 1), *d = o;
    int depth = 0;
    for (; *s; s++) {
        if (*s == '<') { if (!depth++) { *d++ = '<'; *d++ = '>'; } }
        else if (*s == '>') { if (depth) depth--; }
        else if (!depth && *s != ' ') *d++ = *s;
    }
    *d = 0;
    return o;
}

typedef struct {
    size_t n[2];       // [0] game functions, [1] claimed
    uint64_t bytes[2];
} KindTally;

typedef struct {
    char *body;
    size_t instances, claimed;
    uint64_t bytes, open_bytes;
} TemplateBody;

static int cmp_body_open_bytes(const void *a, const void *b)
{
    const TemplateBody *x = a, *y = b;
    if (x->open_bytes != y->open_bytes) return x->open_bytes < y->open_bytes ? 1 : -1;
    return strcmp(x->body, y->body);
}

static void kind_add(KindTally *t, bool claimed, uint64_t bytes)
{
    t->n[0]++;
    t->bytes[0] += bytes;
    if (claimed) { t->n[1]++; t->bytes[1] += bytes; }
}

static void kind_row(const char *label, const KindTally *t)
{
    printf("%-50s %8zu %10llu %8zu %10llu\n", label, t->n[0], (unsigned long long)t->bytes[0], t->n[1],
           (unsigned long long)t->bytes[1]);
}

static double pct(uint64_t a, uint64_t b) { return b ? 100.0 * (double)a / (double)b : 0.0; }

static int report_kinds(const Project *p, const PeImage *pe, const MapFile *map, size_t top)
{
    // The claimed functions: every FUNCTION marker in src (units and headers).
    StrVec files = {0};
    project_headers(p, &files);
    project_units(p, &files);
    AnnVec anns = {0};
    for (size_t i = 0; i < files.len; i++) {
        char *abs = project_path(p, files.data[i]);
        annotations_scan(p, abs, &anns);
        free(abs);
        free(files.data[i]);
    }
    VEC_FREE(files);
    VEC(uint32_t) claimed = {0};
    size_t claimed_statics = 0;
    for (size_t i = 0; i < anns.len; i++) {
        if (anns.data[i].kind != ANN_FUNCTION) continue;
        if (anns.data[i].static_name) claimed_statics++;
        else VEC_PUSH(claimed, anns.data[i].va);
    }
    sort_u32(claimed.data, claimed.len);

    // The X360 PDB's procedures by name: bit 1, one of them has line records; bit 2, one has none.
    char *xpdb_path = path_join(p->x360_dir, "Slayer_r.pdb");
    wchar_t wpdb[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, xpdb_path, -1, wpdb, MAX_PATH);
    pdb_file pdb;
    char err[512];
    if (pdb_open(&pdb, wpdb, err, sizeof(err))) die("%s: %s", xpdb_path, err);
    StrMap x360 = {0};
    for (uint32_t m = 0; m < pdb.num_mods; m++) {
        pdb_proc *v;
        uint32_t n;
        pdb_module_procs(&pdb, m, &v, &n);
        for (uint32_t i = 0; i < n; i++) {
            char *q = kind_norm(v[i].qname, strlen(v[i].qname));
            int64_t bits = 0;
            strmap_get(&x360, q, &bits);
            strmap_put(&x360, q, bits | (v[i].line_min ? 1 : 2));
            free(q);
            pdb_proc_free(&v[i]);
        }
        free(v);
    }
    pdb_close(&pdb);

    KindTally kt[K_COUNT] = {0}, boiler = {0};
    StrMap body_index = {0};
    VEC(TemplateBody) bodies = {0};
    size_t claimed_in_map = 0;
    char und[8192];
    for (size_t i = 0; i < map->nsym; i++) {
        const MapSym *s = &map->sym[i];
        if (!s->is_func || !map_owner_is_game(s->owner) || !pe_is_code(pe, s->va) ||
            (i && map->sym[i - 1].va == s->va))
            continue;
        uint64_t bytes = map_func_extent(map, pe, i);
        bool is_claimed = bsearch_u32(claimed.data, claimed.len, s->va);
        claimed_in_map += is_claimed;
        if (!UnDecorateSymbolName(s->name, und, sizeof(und), UNDNAME_COMPLETE)) snprintf(und, sizeof(und), "%s", s->name);
        bool sequence = strstr(s->name, "_namespace@@") != NULL;
        int k;
        if (strstr(und, "`scalar deleting destructor'") || strstr(und, "`vector deleting destructor'")) k = K_DELETING;
        else if (strstr(und, "[thunk]") || strstr(und, "`vcall'") || strstr(und, "`adjustor")) k = K_THUNK;
        else if (strstr(und, "`dynamic initializer for") || strstr(und, "`dynamic atexit destructor for")) k = K_INIT;
        else if (strstr(und, "iterator'") || strstr(und, "closure'") || strstr(und, "`vbase destructor'") ||
                 strstr(und, "`local static"))
            k = K_HELPER;
        else if (sequence) k = K_SEQUENCE;
        else if (strchr(und, '`')) k = K_ORDINARY; // a local class's member, inside a written function
        else {
            char *q = kind_qname(und);
            const char *member = pdb_unqualified(q);
            k = strchr(q, '<') ? K_TEMPLATE : K_ORDINARY;
            if (member != q && member - q >= 2) {
                // The class's own name, without its scope or template arguments.
                char *cls = xmalloc((size_t)(member - q - 1));
                memcpy(cls, q, (size_t)(member - q - 2));
                cls[member - q - 2] = 0;
                char *base = xstrdup(pdb_unqualified(cls));
                char *lt = strchr(base, '<');
                if (lt) *lt = 0;
                bool special = *base && (!strcmp(member, base) || (member[0] == '~' && !strcmp(member + 1, base)) ||
                                         !strcmp(member, "operator="));
                int64_t bits = 0;
                if (special && strmap_get(&x360, q, &bits) && bits == 2) k = K_IMPLICIT;
                free(base);
                free(cls);
            }
            free(q);
        }
        kind_add(&kt[k], is_claimed, bytes);
        if (k >= K_GENERATED_END && k != K_SEQUENCE && is_macro_boilerplate(s->name)) kind_add(&boiler, is_claimed, bytes);
        if (k == K_TEMPLATE) {
            char *body = template_body(und);
            int64_t bi;
            if (!strmap_get(&body_index, body, &bi)) {
                TemplateBody tb = {xstrdup(body), 0, 0, 0, 0};
                VEC_PUSH(bodies, tb);
                bi = (int64_t)bodies.len - 1;
                strmap_put(&body_index, body, bi);
            }
            TemplateBody *tb = &bodies.data[bi];
            tb->instances++;
            tb->bytes += bytes;
            if (is_claimed) tb->claimed++;
            else tb->open_bytes += bytes;
            free(body);
        }
    }

    KindTally gen = {0}, all = {0};
    for (int k = 0; k < K_COUNT; k++)
        for (int c = 0; c < 2; c++) {
            all.n[c] += kt[k].n[c];
            all.bytes[c] += kt[k].bytes[c];
            if (k < K_GENERATED_END) { gen.n[c] += kt[k].n[c]; gen.bytes[c] += kt[k].bytes[c]; }
        }
    printf("%-50s %8s %10s %8s %10s\n", "kind (bytes are map extents)", "game", "bytes", "claimed", "bytes");
    kind_row("compiler-generated (no source of their own)", &gen);
    for (int k = 0; k < K_COUNT; k++) kind_row(kind_label[k], &kt[k]);
    kind_row("all", &all);
    kind_row("of templates and ordinary: type-info, heap macros", &boiler);

    size_t bodies_claimed = 0, instances_claimed = 0;
    for (size_t i = 0; i < bodies.len; i++) {
        bodies_claimed += bodies.data[i].claimed > 0;
        instances_claimed += bodies.data[i].claimed;
    }
    printf("\ntemplate instances: %zu from %zu distinct bodies; claimed %zu, from %zu bodies\n",
           kt[K_TEMPLATE].n[0], bodies.len, instances_claimed, bodies_claimed);
    printf("claimed markers: %zu at game functions, %zu file statics (not in the map's count), %zu elsewhere\n",
           claimed_in_map, claimed_statics, claimed.len - claimed_in_map);
    printf("claimed share: functions %.2f%% (%.2f%% without compiler-generated), bytes %.3f%% (%.3f%%) by map "
           "extent (the gate counts compiled bytes)\n",
           pct(all.n[1], all.n[0]), pct(all.n[1] - gen.n[1], all.n[0] - gen.n[0]), pct(all.bytes[1], all.bytes[0]),
           pct(all.bytes[1] - gen.bytes[1], all.bytes[0] - gen.bytes[0]));

    if (top) {
        qsort(bodies.data, bodies.len, sizeof(TemplateBody), cmp_body_open_bytes);
        printf("\ntemplate bodies by unclaimed bytes (top %zu): instances, claimed, unclaimed bytes, body\n", top);
        for (size_t i = 0; i < bodies.len && i < top; i++)
            printf("%6zu %6zu %9llu  %s\n", bodies.data[i].instances, bodies.data[i].claimed,
                   (unsigned long long)bodies.data[i].open_bytes, bodies.data[i].body);
    }
    return 0;
}

// ---- --objdiff --------------------------------------------------------------------------------------------------
// The progress as an objdiff report (report.proto, version 2; JSON with the proto's field names, 64-bit counts as
// strings, as objdiff writes them), for the progress sites that read objdiff reports. It builds nothing: the game
// functions and their sizes come from the map, their state from config/ledger.tsv (report --write). A function is
// matched when it is claimed (FUNCTION) and its bytes match (MATCH or PENDING); otherwise its fuzzy match is its
// current score. One unit per game object, named after its unit's path, or unbuilt/<object> when it has none; an
// unbuilt object lists no functions (all would be 0%), only its totals.

typedef struct {
    uint64_t total, matched, fuzzy_weighted; // fuzzy_weighted: sum of size * score (hundredths)
    uint32_t funcs, matched_funcs;
} ObjMeasure;

static void json_str(FILE *f, const char *s)
{
    fputc('"', f);
    for (; *s; s++) {
        if (*s == '"' || *s == '\\') fputc('\\', f);
        if ((unsigned char)*s >= 0x20) fputc(*s, f);
    }
    fputc('"', f);
}

static void json_measures(FILE *f, const ObjMeasure *m, uint32_t units, uint32_t complete_units, uint64_t complete_code)
{
    double fuzzy = m->total ? (double)m->fuzzy_weighted / 100.0 / (double)m->total : 0.0;
    fprintf(f,
            "{\"fuzzy_match_percent\":%.4f,\"total_code\":\"%llu\",\"matched_code\":\"%llu\","
            "\"matched_code_percent\":%.4f,\"total_data\":\"0\",\"matched_data\":\"0\",\"matched_data_percent\":0,"
            "\"total_functions\":%u,\"matched_functions\":%u,\"matched_functions_percent\":%.4f,"
            "\"complete_code\":\"%llu\",\"complete_code_percent\":%.4f,\"complete_data\":\"0\","
            "\"complete_data_percent\":0,\"total_units\":%u,\"complete_units\":%u}",
            fuzzy, (unsigned long long)m->total, (unsigned long long)m->matched, pct(m->matched, m->total),
            m->funcs, m->matched_funcs, pct(m->matched_funcs, m->funcs), (unsigned long long)complete_code,
            pct(complete_code, m->total), units, complete_units);
}

static int report_objdiff(const Project *p, const PeImage *pe, const MapFile *map, const char *out_path)
{
    char *ledger_path = project_path(p, "config\\ledger.tsv");
    Ledger ledger = {0};
    ledger_load(&ledger, ledger_path);
    // The game's objects in map order, and their functions.
    StrMap obj_index = {0};
    StrVec objs = {0};
    for (size_t i = 0; i < map->nsym; i++) {
        const MapSym *s = &map->sym[i];
        if (!s->is_func || !map_owner_is_game(s->owner) || !pe_is_code(pe, s->va) || (i && map->sym[i - 1].va == s->va))
            continue;
        if (!strmap_get(&obj_index, s->owner, NULL)) {
            strmap_put(&obj_index, s->owner, (int64_t)objs.len);
            VEC_PUSH(objs, xstrdup(s->owner));
        }
    }
    FILE *f = fopen(out_path, "wb");
    if (!f) die("cannot write %s", out_path);
    ObjMeasure all = {0};
    uint32_t complete_units = 0;
    uint64_t complete_code = 0;
    fputs("{\"units\":[", f);
    for (size_t o = 0; o < objs.len; o++) {
        const char *obj = objs.data[o];
        ObjMeasure m = {0};
        char *unit = NULL;
        // First pass: the measures and the unit's source path; second pass: the functions.
        for (int pass = 0; pass < 2; pass++) {
            bool first_fn = true;
            for (size_t i = 0; i < map->nsym; i++) {
                const MapSym *s = &map->sym[i];
                if (!s->is_func || _stricmp(s->owner, obj) || !pe_is_code(pe, s->va) ||
                    (i && map->sym[i - 1].va == s->va))
                    continue;
                uint32_t size = map_func_extent(map, pe, i);
                const LedgerRow *r = ledger_find(&ledger, s->va);
                bool matched = r && !strcmp(r->kind, "FUNCTION") && (!strcmp(r->status, "MATCH") || !strcmp(r->status, "PENDING"));
                int score = matched ? 10000 : r ? r->current : 0;
                if (pass == 0) {
                    m.total += size;
                    m.funcs++;
                    m.fuzzy_weighted += (uint64_t)size * (uint64_t)score;
                    if (matched) { m.matched += size; m.matched_funcs++; }
                    if (r && !unit && strcmp(r->unit, "-")) unit = xstrdup(r->unit);
                    continue;
                }
                if (!unit) continue; // an unbuilt object: its totals only
                fputs(first_fn ? "" : ",", f);
                first_fn = false;
                fputs("{\"name\":", f);
                json_str(f, s->name);
                fprintf(f, ",\"size\":\"%u\",\"fuzzy_match_percent\":%.2f,\"metadata\":{\"virtual_address\":\"%u\"}}",
                        size, score / 100.0, s->va);
            }
            if (pass == 0) {
                bool complete = m.funcs && m.matched_funcs == m.funcs;
                complete_units += complete;
                if (complete) complete_code += m.total;
                // The unit's name: its source path without src/ and the extension, or unbuilt/<object>.
                char name[512];
                if (unit) {
                    const char *u = starts_with(unit, "src/") ? unit + 4 : unit;
                    const char *dot = strrchr(u, '.');
                    snprintf(name, sizeof(name), "%.*s", (int)(dot ? dot - u : (ptrdiff_t)strlen(u)), u);
                } else
                    snprintf(name, sizeof(name), "unbuilt/%.*s", (int)(strlen(obj) - 4), obj);
                fputs(o ? "," : "", f);
                fputs("{\"name\":", f);
                json_str(f, name);
                fputs(",\"measures\":", f);
                json_measures(f, &m, 1, complete, complete ? m.total : 0);
                fputs(",\"sections\":[{\"name\":\".text\",\"size\":", f);
                fprintf(f, "\"%llu\",\"fuzzy_match_percent\":%.4f}],\"metadata\":{\"complete\":%s",
                        (unsigned long long)m.total, m.total ? (double)m.fuzzy_weighted / 100.0 / (double)m.total : 0.0,
                        complete ? "true" : "false");
                if (unit) {
                    fputs(",\"source_path\":", f);
                    json_str(f, unit);
                }
                fputs("},\"functions\":[", f);
            }
        }
        fputs("]}", f);
        all.total += m.total;
        all.matched += m.matched;
        all.fuzzy_weighted += m.fuzzy_weighted;
        all.funcs += m.funcs;
        all.matched_funcs += m.matched_funcs;
        free(unit);
    }
    fputs("],\"measures\":", f);
    json_measures(f, &all, (uint32_t)objs.len, complete_units, complete_code);
    fputs(",\"version\":2,\"categories\":[]}\n", f);
    fclose(f);
    printf("wrote %s: %u of %u functions, %llu of %llu bytes matched (%.3f%%); %u of %zu units complete\n", out_path,
           all.matched_funcs, all.funcs, (unsigned long long)all.matched, (unsigned long long)all.total,
           pct(all.matched, all.total), complete_units, objs.len);
    return 0;
}

int main(int argc, char **argv)
{
    set_tool_name("report");
    bool write = false, kinds = false;
    const char *objdiff = NULL;
    int jobs = 0;
    size_t top = 20;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--write")) write = true;
        else if (!strcmp(argv[i], "--kinds")) kinds = true;
        else if (!strcmp(argv[i], "--top") && i + 1 < argc) top = (size_t)atoi(argv[++i]);
        else if (!strcmp(argv[i], "--objdiff") && i + 1 < argc) objdiff = argv[++i];
        else if (!strcmp(argv[i], "-j") && i + 1 < argc) jobs = atoi(argv[++i]);
        else if (starts_with(argv[i], "-j") && argv[i][2]) jobs = atoi(argv[i] + 2);
        else { fprintf(stderr, "usage: report [--write] [-j N] | report --kinds [--top N]\n"); return 2; }
    }
    if (jobs < 1) jobs = cpu_count();
    Project p;
    project_load(&p);
    PeImage pe;
    MapFile map;
    project_load_retail(&p, &pe, &map);
    if (kinds) return report_kinds(&p, &pe, &map, top);
    if (objdiff) return report_objdiff(&p, &pe, &map, objdiff);
    // Every unit is built afresh in this run's own folder, so that two reports do not collide; the objects and logs
    // are then moved to build\report.
    char *bdir = project_path(&p, "build\\report");
    RunContext c;
    runctx_init(&c, &p, &pe, &map, bdir);
    c.work_dir = run_dir(bdir);
    StrVec units = {0};
    project_units(&p, &units);
    UnitRun *runs = xcalloc(units.len, sizeof(UnitRun));
    UnitJob *job = xcalloc(units.len, sizeof(UnitJob));
    for (size_t i = 0; i < units.len; i++) {
        UnitJob j = {&c, units.data[i], &runs[i]};
        job[i] = j;
    }
    unit_run_jobs(job, units.len, jobs);

    // The rule checker: a claimed function with a [match] finding is MATCH-PENDING, as one with the marker is.
    RuleCheck rc = {0};
    rulecheck_project(&rc, &p, false);
    StrMap flagged = {0};
    rulecheck_flagged(&rc, &flagged);
    int match_findings = 0;
    for (size_t i = 0; i < rc.findings.len; i++) match_findings += rc.findings.data[i].match_tier;

    char *ledger_path = project_path(&p, "config\\ledger.tsv");
    Ledger ledger = {0};
    ledger_load(&ledger, ledger_path);
    size_t rows_before = ledger.rows.len;
    char *rev = ledger_rev(&p);

    size_t unit_w = 4;
    for (size_t i = 0; i < units.len; i++)
        if (strlen(units.data[i]) > unit_w) unit_w = strlen(units.data[i]);
    printf("%-*s %8s %8s %8s %8s %8s\n", (int)unit_w, "unit", "claimed", "matched", "pending", "stubs", "stub-ok");
    Tally total = {0};
    uint64_t bytes_matched = 0, bytes_clean = 0;
    int compile_fail = 0, stub_status[4] = {0};
    for (size_t i = 0; i < units.len; i++) {
        UnitRun *u = &runs[i];
        Tally t = {0};
        char *unit_slashed = slashed(u->unit);
        compile_fail += u->compile_code != 0;
        for (size_t k = 0; k < u->funcs.len; k++) {
            const UnitFunc *f = &u->funcs.data[k];
            bool claim = f->ann.kind == ANN_FUNCTION, match = f->res.status == CMP_MATCH;
            char key[32];
            snprintf(key, sizeof(key), "0x%08x", f->ann.va);
            bool pending = claim && (f->ann.pending || strmap_get(&flagged, key, NULL));
            if (claim) {
                t.claimed++;
                t.matched += match;
                t.pending += match && pending;
                if (match) bytes_matched += f->res.len;
                if (match && !pending) bytes_clean += f->res.len;
            } else {
                t.stubs++;
                t.stubs_matched += match;
                stub_status[f->res.status]++;
            }
            LedgerObs o = {f->ann.va, unit_slashed, func_name(&map, f), claim ? "FUNCTION" : "STUB",
                           match && pending ? "PENDING" : cmp_status_name(f->res.status), ledger_score(&f->res),
                           body_hash_of(&p, &f->ann)};
            if (!ledger_record(&ledger, &o, rev)) {
                printf("0x%08x is annotated twice (again at %s:%d); the ledger keeps the better score\n", f->ann.va,
                       f->ann.file, f->ann.line);
            }
        }
        printf("%-*s %8d %8d %8d %8d %8d%s\n", (int)unit_w, u->unit, t.claimed, t.matched, t.pending, t.stubs,
               t.stubs_matched, u->compile_code ? "  COMPILE-ERROR" : "");
        total.claimed += t.claimed;
        total.matched += t.matched;
        total.pending += t.pending;
        total.stubs += t.stubs;
        total.stubs_matched += t.stubs_matched;
        free(unit_slashed);
    }
    printf("%-*s %8d %8d %8d %8d %8d\n", (int)unit_w, "all", total.claimed, total.matched, total.pending, total.stubs,
           total.stubs_matched);
    for (size_t i = 0; i < units.len; i++)
        if (runs[i].compile_code) printf("COMPILE-ERROR %s (log %s)\n", runs[i].unit, runs[i].log_path);
    // Claimed functions that do not match would make the gate red: name them.
    for (size_t i = 0; i < units.len; i++)
        for (size_t k = 0; k < runs[i].funcs.len; k++) {
            const UnitFunc *f = &runs[i].funcs.data[k];
            if (f->ann.kind == ANN_FUNCTION && f->res.status != CMP_MATCH)
                printf("claimed, not matching: %-7s 0x%08x %5.1f%% %s (%s:%d)\n", cmp_status_name(f->res.status),
                       f->ann.va, func_result_score(&f->res), func_name(&map, f), f->ann.file, f->ann.line);
        }

    // Coverage: of the game's own functions (objects linked directly), by map extent, as the gate counts it.
    uint64_t game_bytes = 0;
    size_t game_funcs = 0;
    for (size_t i = 0; i < map.nsym; i++)
        if (map.sym[i].is_func && map_owner_is_game(map.sym[i].owner) && pe_is_code(&pe, map.sym[i].va) &&
            (i == 0 || map.sym[i - 1].va != map.sym[i].va)) {
            game_bytes += map_func_extent(&map, &pe, i);
            game_funcs++;
        }
    printf("\n");
    for (size_t i = 0; i < rc.warnings.len; i++) printf("rules: warning: %s\n", rc.warnings.data[i]);
    printf("rules: %d [match] finding(s)%s; %zu in unmodified upstream text (not counted)\n", match_findings,
           match_findings ? " (rules.exe lists them)" : "", rc.upstream.len);
    printf("matched under the rules: %d functions, %llu bytes (%.3f%% of game code)\n", total.matched - total.pending,
           (unsigned long long)bytes_clean, game_bytes ? 100.0 * (double)bytes_clean / (double)game_bytes : 0.0);
    printf("bytes matched:           %d functions, %llu bytes (%.3f%% of game code)\n", total.matched,
           (unsigned long long)bytes_matched, game_bytes ? 100.0 * (double)bytes_matched / (double)game_bytes : 0.0);
    printf("claimed: %d (%d MATCH-PENDING among the matched, %d not matching); game code %zu functions, %llu bytes\n",
           total.claimed, total.pending, total.claimed - total.matched, game_funcs, (unsigned long long)game_bytes);
    printf("stubs: %d (MATCH %d, DIFF %d, MISSING %d, ERROR %d)\n", total.stubs, stub_status[CMP_MATCH],
           stub_status[CMP_DIFF], stub_status[CMP_MISSING], stub_status[CMP_ERROR]);

    size_t absent = ledger_finish(&ledger), added = 0, lost = 0, regressed = 0;
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        added += r->is_new;
        lost += r->historical > r->best;
        regressed += r->best > r->current;
    }
    printf("\nledger: %zu row(s) (%zu before, %zu new, %zu ABSENT), revision %s\n", ledger.rows.len, rows_before, added,
           absent, rev);
    printf("lost matches (an earlier source scored better: historical > best): %zu\n", lost);
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        if (r->historical > r->best) print_row(r, r->best, "best", r->historical, "historical", true);
    }
    // The same source text scored better before: a header, a flag or a callee changed under it.
    printf("regressed with the same body (best > current): %zu\n", regressed);
    for (size_t i = 0; i < ledger.rows.len; i++) {
        const LedgerRow *r = &ledger.rows.data[i];
        if (r->best > r->current) print_row(r, r->current, "current", r->best, "best", false);
    }
    if (write) {
        if (!ledger_save(&ledger, ledger_path)) die("cannot write %s", ledger_path);
        printf("ledger written: %s\n", ledger_path);
    } else
        printf("ledger not written (pass --write)\n");
    return compile_fail ? 1 : 0;
}
