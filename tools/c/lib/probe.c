// probe.c -- see probe.h.
#include "probe.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

void probe_add_header(Probe *pr, const char *abs_path) { VEC_PUSH(pr->headers, xstrdup(abs_path)); }

int probe_add_type(Probe *pr, const char *spelling)
{
    for (size_t i = 0; i < pr->types.len; i++)
        if (!strcmp(pr->types.data[i].spelling, spelling)) return (int)i;
    ProbeType t = {0};
    t.spelling = xstrdup(spelling);
    VEC_PUSH(pr->types, t);
    return (int)pr->types.len - 1;
}

int probe_add_sizeof(Probe *pr, int type) { return probe_add_offset(pr, type, -1, NULL); }

int probe_add_offset(Probe *pr, int type, int base, const char *member)
{
    // One global per measurement: a class that is both asked for and a base of another is measured once.
    for (size_t k = 0; k < pr->items.len; k++) {
        const ProbeItem *o = &pr->items.data[k];
        if (o->type == type && o->base == base && (member ? o->member && !strcmp(o->member, member) : !o->member))
            return (int)k;
    }
    ProbeItem it = {0};
    it.type = type;
    it.base = base;
    it.member = member ? xstrdup(member) : NULL;
    VEC_PUSH(pr->items, it);
    return (int)pr->items.len - 1;
}

const char *probe_status_text(ProbeStatus s)
{
    switch (s) {
    case PROBE_OK: return "ok";
    case PROBE_MISSING: return "not in header";
    case PROBE_UNDEFINED: return "type not defined by the headers";
    case PROBE_INACCESSIBLE: return "private by default in a class: not probed";
    case PROBE_BITFIELD: return "a bitfield in the header";
    case PROBE_NOT_CONSTANT: return "offset is not a constant (virtual base)";
    case PROBE_ERROR: return "does not compile";
    default: return "pending";
    }
}

// The global's name: an index keeps it unique, the sanitised spelling keeps it readable.
static char *item_symbol(const Probe *pr, size_t k)
{
    const ProbeItem *it = &pr->items.data[k];
    const char *text = it->member ? it->member : pr->types.data[it->type].spelling;
    char clean[49];
    size_t n = 0;
    for (const char *s = text; *s && n < sizeof(clean) - 1; s++) clean[n++] = isalnum((unsigned char)*s) ? *s : '_';
    clean[n] = 0;
    return it->member ? xsprintf("shh_off_%d_%zu_%s", it->type, k, clean) : xsprintf("shh_size_%d_%s", it->type, clean);
}

static bool item_alive(const Probe *pr, const ProbeItem *it)
{
    return it->status == PROBE_PENDING && pr->types.data[it->type].status == PROBE_PENDING &&
           (it->base < 0 || pr->types.data[it->base].status == PROBE_PENDING);
}

typedef VEC(int) IntVec;

typedef struct {
    FILE *f;
    int line;
} Out;

static void put(Out *o, const char *text)
{
    fprintf(o->f, "%s\n", text);
    o->line++;
}

// Every type and item keeps its line across recompiles: a line that failed is written empty.
static void write_unit(Probe *pr, IntVec *ptr_lines)
{
    Out o = {fopen(pr->src_path, "wb"), 0};
    if (!o.f) die("cannot write %s", pr->src_path);
    put(&o, "// Generated layout probe: sizeof and offsetof as constants. Probe-only code, never project source.");
    put(&o, "#include <stddef.h>");
    put(&o, "#define private public");
    put(&o, "#define protected public");
    for (size_t i = 0; i < pr->headers.len; i++) {
        char *l = xsprintf("#include \"%s\"", pr->headers.data[i]);
        put(&o, l);
        free(l);
    }
    for (size_t i = 0; i < pr->types.len; i++) {
        ProbeType *t = &pr->types.data[i];
        char *l = t->status == PROBE_PENDING ? xsprintf("typedef %s shh_t_%zu;", t->spelling, i) : xstrdup("");
        put(&o, l);
        t->line = o.line;
        free(l);
    }
    put(&o, "extern \"C\" {");
    for (size_t k = 0; k < pr->items.len; k++) {
        ProbeItem *it = &pr->items.data[k];
        char *l;
        if (!item_alive(pr, it)) l = xstrdup("");
        else {
            char *sym = item_symbol(pr, k);
            if (!it->member) l = xsprintf("unsigned int %s = sizeof(shh_t_%d);", sym, it->type);
            else if (it->base < 0) l = xsprintf("unsigned int %s = offsetof(shh_t_%d, %s);", sym, it->type, it->member);
            else l = xsprintf("unsigned int %s = offsetof(shh_t_%d, shh_t_%d::%s);", sym, it->type, it->base, it->member);
            free(sym);
        }
        put(&o, l);
        it->line = o.line;
        free(l);
    }
    ptr_lines->len = 0;
    for (size_t i = 0; pr->debug_types && i < pr->types.len; i++) {
        char *l = pr->types.data[i].status == PROBE_PENDING ? xsprintf("shh_t_%zu *shh_ptr_%zu = 0;", i, i) : xstrdup("");
        put(&o, l);
        VEC_PUSH(*ptr_lines, o.line);
        free(l);
    }
    put(&o, "}");
    fclose(o.f);
}

static ProbeStatus status_of_error(int code)
{
    switch (code) {
    case 2039: return PROBE_MISSING;
    case 2248: return PROBE_INACCESSIBLE;
    case 2104: return PROBE_BITFIELD;
    case 2027: case 2065: case 2079: return PROBE_UNDEFINED;
    default: return PROBE_ERROR;
    }
}

// Reads the compiler's log. Each "file(line) : error Cnnnn: text" on one of the probe's own lines fails that type or
// item (the first error on a line names the cause). Returns the count of newly failed lines, or -1 when an error
// lies elsewhere: in a header, or on the command line.
static int apply_errors(Probe *pr, const IntVec *ptr_lines)
{
    size_t n;
    char *log = (char *)read_file(pr->log_path, &n);
    if (!log) return -1;
    const char *self = path_basename(pr->src_path);
    int failed = 0;
    bool foreign = false;
    for (char *line = strtok(log, "\r\n"); line; line = strtok(NULL, "\r\n")) {
        char *e = strstr(line, "error C");
        if (!e || (!strstr(line, ": error C") && !strstr(line, ": fatal error C"))) {
            if (strstr(line, "Command line error")) foreign = true;
            continue;
        }
        int code = atoi(e + 7);
        const char *msg = strchr(e, ':');
        msg = msg ? msg + 1 : e;
        while (*msg == ' ') msg++;
        // "path(123) : error ..."
        char *close = strstr(line, ") : ");
        char *open = close;
        while (open && open > line && open[-1] != '(') open--;
        int lineno = (open && open > line && close < e) ? atoi(open) : 0;
        bool own = false;
        if (lineno) {
            char saved = open[-1];
            open[-1] = 0;
            own = !_stricmp(path_basename(line), self);
            open[-1] = saved;
        }
        if (!own) { foreign = true; continue; }
        bool mapped = false;
        for (size_t i = 0; i < pr->types.len && !mapped; i++) {
            ProbeType *t = &pr->types.data[i];
            bool hit = t->line == lineno || (i < ptr_lines->len && ptr_lines->data[i] == lineno);
            if (!hit) continue;
            mapped = true;
            if (t->status != PROBE_PENDING) continue;
            t->status = PROBE_UNDEFINED;
            t->error = xstrdup("not declared");
            failed++;
        }
        for (size_t k = 0; k < pr->items.len && !mapped; k++) {
            ProbeItem *it = &pr->items.data[k];
            if (it->line != lineno) continue;
            mapped = true;
            if (it->status != PROBE_PENDING) continue;
            it->status = status_of_error(code);
            it->error = xstrdup(msg);
            failed++;
            // sizeof of an incomplete type: nothing else of the type can be measured.
            if (!it->member && it->status == PROBE_UNDEFINED && pr->types.data[it->type].status == PROBE_PENDING) {
                pr->types.data[it->type].status = PROBE_UNDEFINED;
                pr->types.data[it->type].error = xstrdup("declared, but not defined");
            }
        }
        if (!mapped) foreign = true;
    }
    free(log);
    return foreign ? -1 : failed;
}

bool probe_run(Probe *pr, const Project *p, const char *build_dir, const char *name, const char *extra_flags)
{
    make_dirs(build_dir);
    char *file = xsprintf("%s.cpp", name);
    pr->src_path = path_join(build_dir, file);
    free(file);
    file = xsprintf("%s.obj", name);
    pr->obj_path = path_join(build_dir, file);
    free(file);
    file = xsprintf("%s.log", name);
    pr->log_path = path_join(build_dir, file);
    free(file);

    // The contract's flags, the caller's, each header's own folder, and /Z7 for the debug types.
    char *flags = xsprintf("%s%s", extra_flags ? extra_flags : "", pr->debug_types ? " /Z7" : "");
    for (size_t i = 0; i < pr->headers.len; i++) {
        char *dir = path_dirname(pr->headers.data[i]);
        char *more = xsprintf("%s /I\"%s\"", flags, dir);
        free(flags);
        free(dir);
        flags = more;
    }
    IntVec ptr_lines = {0};
    bool built = false;
    size_t limit = pr->types.len + pr->items.len + 2;
    for (size_t pass = 0; pass < limit && !built; pass++) {
        write_unit(pr, &ptr_lines);
        pr->compiles++;
        if (compile_unit(p, pr->src_path, pr->obj_path, pr->log_path, flags, false) == 0) built = true;
        else if (apply_errors(pr, &ptr_lines) <= 0) break;
    }
    VEC_FREE(ptr_lines);
    free(flags);
    if (!built) return false;

    char err[512];
    if (!coff_load(&pr->obj, pr->obj_path, err, sizeof(err))) die("%s", err);
    for (size_t i = 0; i < pr->types.len; i++)
        if (pr->types.data[i].status == PROBE_PENDING) pr->types.data[i].status = PROBE_OK;
    for (size_t k = 0; k < pr->items.len; k++) {
        ProbeItem *it = &pr->items.data[k];
        if (it->status != PROBE_PENDING) continue;
        if (pr->types.data[it->type].status != PROBE_OK || (it->base >= 0 && pr->types.data[it->base].status != PROBE_OK)) {
            it->status = PROBE_UNDEFINED;
            continue;
        }
        char *sym = item_symbol(pr, k);
        char *dec = xsprintf("_%s", sym);
        it->status = coff_sym_u32(&pr->obj, dec, &it->value) ? PROBE_OK : PROBE_NOT_CONSTANT;
        free(dec);
        free(sym);
    }
    return true;
}

void probe_publish(Probe *pr, const char *dir)
{
    make_dirs(dir);
    char **paths[3] = {&pr->src_path, &pr->obj_path, &pr->log_path};
    for (int k = 0; k < 3; k++) {
        if (!*paths[k] || !file_exists(*paths[k])) continue;
        char *dst = path_join(dir, path_basename(*paths[k]));
        if (publish_file(*paths[k], dst)) { free(*paths[k]); *paths[k] = dst; }
        else free(dst);
    }
}

void probe_free(Probe *pr)
{
    for (size_t i = 0; i < pr->headers.len; i++) free(pr->headers.data[i]);
    for (size_t i = 0; i < pr->types.len; i++) { free(pr->types.data[i].spelling); free(pr->types.data[i].error); }
    for (size_t k = 0; k < pr->items.len; k++) { free(pr->items.data[k].member); free(pr->items.data[k].error); }
    VEC_FREE(pr->headers);
    VEC_FREE(pr->types);
    VEC_FREE(pr->items);
    if (pr->obj.data) coff_free(&pr->obj);
    free(pr->src_path);
    free(pr->obj_path);
    free(pr->log_path);
    memset(pr, 0, sizeof(*pr));
}
