// unitrun.c -- see unitrun.h.
#include "unitrun.h"
#include "codegap.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>

// config/stamp-masks.tsv (versioned): "<VA><TAB><decorated name>" rows, '#' comments. Each name must be the map's at
// its VA, so a mistyped VA stops the tool instead of masking another function. A checkout without the file masks
// nothing.
static void load_stamp_masks(RunContext *c)
{
    char *path = project_path(c->p, "config\\stamp-masks.tsv");
    char *text = (char *)read_file(path, NULL);
    VEC(uint32_t) vas = {0};
    char *next = NULL;
    for (char *line = text ? strtok_s(text, "\n", &next) : NULL; line; line = strtok_s(NULL, "\n", &next)) {
        char *s = trim(line), *tab = strchr(s, '\t');
        if (!*s || *s == '#') continue;
        uint32_t va = 0;
        if (tab) *tab++ = 0;
        if (!tab || !parse_hex_u32(trim(s), &va)) die("%s: expected <VA><TAB><decorated name>, read '%s'", path, s);
        const char *name = trim(tab);
        bool named = false;
        for (int64_t i = map_find_va(c->map, va); i >= 0 && (size_t)i < c->map->nsym && c->map->sym[i].va == va; i++)
            named = named || !strcmp(c->map->sym[i].name, name);
        if (!named) die("%s: the map has no %s at 0x%08x", path, name, va);
        VEC_PUSH(vas, va);
    }
    free(text);
    free(path);
    sort_u32(vas.data, vas.len);
    c->stamp_vas = vas.data;
    c->nstamp_vas = vas.len;
}

void runctx_init(RunContext *c, const Project *p, const PeImage *pe, const MapFile *map, const char *build_dir)
{
    memset(c, 0, sizeof(*c));
    c->p = p;
    c->pe = pe;
    c->map = map;
    c->build_dir = build_dir;
    StrVec hdrs = {0};
    project_headers(p, &hdrs);
    for (size_t i = 0; i < hdrs.len; i++) {
        char *abs = project_path(p, hdrs.data[i]);
        annotations_scan(p, abs, &c->header_anns);
        free(abs);
        free(hdrs.data[i]);
    }
    VEC_FREE(hdrs);
    load_stamp_masks(c);
}

// "src\SrcCore\GCore\GO.cpp" -> "GO.obj"
char *unit_obj_name(const char *unit)
{
    const char *b = path_basename(unit);
    const char *dot = strrchr(b, '.');
    size_t n = dot ? (size_t)(dot - b) : strlen(b);
    char *s = xmalloc(n + 5);
    memcpy(s, b, n);
    memcpy(s + n, ".obj", 5);
    return s;
}

// The map symbol that says which object a marker's function belongs to: the function at its VA, or for a static
// (which the map does not list) the symbol before it.
static const MapSym *owner_sym(const MapFile *map, const Annotation *a)
{
    const MapSym *ms = map_func_at(map, a->va);
    if (ms) return ms;
    int64_t i = a->static_name ? map_floor(map, a->va) : map_find_va(map, a->va);
    return i >= 0 ? &map->sym[i] : NULL;
}

typedef struct {
    const Annotation *a;
    bool from_unit;
    int64_t static_sym;     // a static marker's function in the object, or -1
    char static_why[600];   // why it was not found
} Pending;

static void add_func(UnitRun *u, RunContext *c, const Pending *pd, const StaticClaims *statics, const char *objname)
{
    const Annotation *a = pd->a;
    UnitFunc f = {0};
    f.ann = *a;
    const MapSym *ms = owner_sym(c->map, a);
    f.owner = ms ? ms->owner : "?";
    f.owner_mismatch = pd->from_unit && ms && _stricmp(ms->owner, objname) != 0;
    bool mask_stamps = bsearch_u32(c->stamp_vas, c->nstamp_vas, a->va);
    if (u->compile_code == 0 && a->static_name && pd->static_sym < 0) {
        f.res.va = a->va;
        f.res.status = CMP_MISSING;
        f.res.first_diff = -1;
        f.res.name = a->static_name;
        snprintf(f.res.note, sizeof(f.res.note), "%s", pd->static_why);
    } else if (u->compile_code == 0 && a->static_name)
        compare_static_function(&u->obj, c->pe, c->map, objname, statics, a->va, mask_stamps, pd->static_sym, &f.res);
    else if (u->compile_code == 0)
        compare_function(&u->obj, c->pe, c->map, objname, statics, a->va, mask_stamps, &f.res);
    else {
        f.res.va = a->va;
        f.res.status = CMP_ERROR;
        f.res.first_diff = -1;
        f.res.name = a->static_name; // NULL for a function the map names
        snprintf(f.res.note, sizeof(f.res.note), "compile failed");
    }
    VEC_PUSH(u->funcs, f);
}

// ---- reusing objects -----------------------------------------------------------------------------------------------
// Beside an object, "<unit>.dep" records what it was built from: the flags, then size and write time of the object, the
// source and every file cl included (/showIncludes).

static const char k_include_note[] = "Note: including file:";

static bool file_stamp(const char *path, char *out, size_t n, uint64_t *written)
{
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &d)) return false;
    uint64_t size = ((uint64_t)d.nFileSizeHigh << 32) | d.nFileSizeLow;
    uint64_t when = ((uint64_t)d.ftLastWriteTime.dwHighDateTime << 32) | d.ftLastWriteTime.dwLowDateTime;
    snprintf(out, n, "%llu %llu", (unsigned long long)size, (unsigned long long)when);
    if (written) *written = when;
    return true;
}

static char *dep_key(const RunContext *c)
{
    const Project *p = c->p;
    return xsprintf("%s|%s|%d|%s|%s|%s|%s", p->cflags, c->extra_flags ? c->extra_flags : "", c->skip_unit_flags,
                    p->vc8_dir, p->include_dirs, p->include_extra, p->orig_root);
}

static bool dep_fresh(const RunContext *c, const char *dep_path, const char *obj_path)
{
    char *text = (char *)read_file(dep_path, NULL), *key = dep_key(c);
    if (!text) { free(key); return false; }
    char *next = NULL, *line = strtok_s(text, "\n", &next);
    bool fresh = line && !strcmp(line, key);
    size_t n = 0;
    for (; fresh && (line = strtok_s(NULL, "\n", &next)) != NULL; n++) {
        char *path = strchr(line, '|'), now[48];
        if (!path) { fresh = false; break; }
        *path++ = 0;
        fresh = file_stamp(n ? path : obj_path, now, sizeof(now), NULL) && !strcmp(now, line);
    }
    free(text);
    free(key);
    return fresh && n > 2;
}

// Takes the include notes out of the log, and writes the .dep file unless a file changed while cl ran.
static void dep_write(const RunContext *c, const char *src, const char *obj_path, const char *log_path,
                      const char *tmp_path, const char *dep_path, uint64_t started, bool compiled)
{
    char *log = (char *)read_file(log_path, NULL);
    if (!log) return;
    size_t len = strlen(log), kept = 0;
    char *key = dep_key(c), stamp[48];
    uint64_t when = 0;
    bool ok = compiled && file_stamp(obj_path, stamp, sizeof(stamp), NULL);
    char *dep = ok ? xsprintf("%s\n%s|object\n", key, stamp) : xstrdup("");
    StrMap seen = {0};
    StrVec files = {0};
    VEC_PUSH(files, xstrdup(src));
    for (char *s = log; s < log + len;) {
        char *e = strchr(s, '\n');
        size_t n = e ? (size_t)(e - s) + 1 : strlen(s);
        if (!strncmp(s, k_include_note, sizeof(k_include_note) - 1)) {
            char *line = xmalloc(n + 1);
            memcpy(line, s, n);
            line[n] = 0;
            char *path = trim(line + sizeof(k_include_note) - 1);
            if (!strmap_get(&seen, path, NULL)) { strmap_put(&seen, path, 1); VEC_PUSH(files, xstrdup(path)); }
            free(line);
        } else {
            memmove(log + kept, s, n);
            kept += n;
        }
        s += n;
    }
    write_file(log_path, log, kept);
    ok = ok && files.len > 1;
    size_t cap = strlen(dep) + 1;
    for (size_t i = 0; i < files.len; i++) cap += strlen(files.data[i]) + 64;
    dep = xrealloc(dep, cap);
    size_t at = strlen(dep);
    for (size_t i = 0; i < files.len; i++) {
        ok = ok && file_stamp(files.data[i], stamp, sizeof(stamp), &when) && when < started;
        if (ok) at += (size_t)snprintf(dep + at, cap - at, "%s|%s\n", stamp, files.data[i]);
        free(files.data[i]);
    }
    if (!ok || !write_file(tmp_path, dep, at) || !publish_file(tmp_path, dep_path)) DeleteFileA(dep_path);
    VEC_FREE(files);
    strmap_free(&seen);
    free(dep);
    free(key);
    free(log);
}

void unit_run(RunContext *c, const char *unit, UnitRun *u)
{
    memset(u, 0, sizeof(*u));
    u->unit = xstrdup(unit);
    char *objname = unit_obj_name(unit);
    char *src = project_path(c->p, unit);
    // The compile writes into this run's own folder when there is one, so that two runs of a tool never share a
    // file; the results are then moved onto their names in build_dir.
    const char *dir = c->work_dir ? c->work_dir : c->build_dir;
    make_dirs(dir);
    make_dirs(c->build_dir);
    // Object names may repeat across folders: key the output by the unit path.
    char *flat = xstrdup(unit);
    for (char *q = flat; *q; q++)
        if (*q == '\\' || *q == '/' || *q == ':') *q = '_';
    char *obj_file = xsprintf("%s.obj", flat), *log_file = xsprintf("%s.log", flat);
    u->obj_path = path_join(dir, obj_file);
    u->log_path = path_join(dir, log_file);
    bool reused = false;
    if (c->reuse && c->work_dir) {
        char *dep_file = xsprintf("%s.dep", flat), *dep_pub = path_join(c->build_dir, dep_file);
        char *dep_tmp = path_join(dir, dep_file), *obj_pub = path_join(c->build_dir, obj_file), err[512];
        reused = dep_fresh(c, dep_pub, obj_pub) && coff_load(&u->obj, obj_pub, err, sizeof(err));
        if (reused) {
            free(u->obj_path);
            free(u->log_path);
            u->obj_path = xstrdup(obj_pub);
            u->log_path = path_join(c->build_dir, log_file);
        } else {
            FILETIME t;
            GetSystemTimeAsFileTime(&t);
            char *flags = xsprintf("%s /showIncludes", c->extra_flags ? c->extra_flags : "");
            u->compile_code = compile_unit(c->p, src, u->obj_path, u->log_path, flags, !c->skip_unit_flags);
            dep_write(c, src, u->obj_path, u->log_path, dep_tmp, dep_pub,
                      ((uint64_t)t.dwHighDateTime << 32) | t.dwLowDateTime, u->compile_code == 0);
            free(flags);
        }
        free(dep_file);
        free(dep_pub);
        free(dep_tmp);
        free(obj_pub);
    } else u->compile_code = compile_unit(c->p, src, u->obj_path, u->log_path, c->extra_flags, !c->skip_unit_flags);
    if (u->compile_code == 0 && !reused) {
        char err[512];
        if (!coff_load(&u->obj, u->obj_path, err, sizeof(err))) { fprintf(stderr, "%s\n", err); u->compile_code = 3; }
    }
    if (u->compile_code) u->log_text = (char *)read_file(u->log_path, NULL);
    if (c->work_dir && !reused) {
        // The object is in memory by now. A name that could not be replaced keeps the path in the run's folder.
        char *obj_pub = path_join(c->build_dir, obj_file), *log_pub = path_join(c->build_dir, log_file);
        if (u->compile_code == 0 && publish_file(u->obj_path, obj_pub)) { free(u->obj_path); u->obj_path = obj_pub; }
        else {
            if (u->compile_code) DeleteFileA(obj_pub); // no object of an earlier run beside a failed compile's log
            free(obj_pub);
        }
        if (publish_file(u->log_path, log_pub)) { free(u->log_path); u->log_path = log_pub; }
        else free(log_pub);
    }
    free(obj_file);
    free(log_file);
    free(flat);
    AnnVec anns = {0};
    annotations_scan(c->p, src, &anns);
    VEC(Pending) todo = {0};
    for (size_t i = 0; i < anns.len; i++)
        if (anns.data[i].kind != ANN_GLOBAL) {
            Pending pd = {&anns.data[i], true, -1, ""};
            VEC_PUSH(todo, pd);
        }
    for (size_t i = 0; i < c->header_anns.len; i++) {
        const Annotation *a = &c->header_anns.data[i];
        if (a->kind == ANN_GLOBAL) continue;
        const MapSym *ms = owner_sym(c->map, a);
        if (ms && !_stricmp(ms->owner, objname)) {
            Pending pd = {a, false, -1, ""};
            VEC_PUSH(todo, pd);
        }
    }
    // The static markers first: where they place a static function is how every reference to it is resolved. A
    // marker whose VA is refused places nothing.
    StaticClaims statics = {0};
    for (size_t i = 0; i < todo.len && u->compile_code == 0; i++) {
        Pending *pd = &todo.data[i];
        if (!pd->a->static_name) continue;
        pd->static_sym = coff_find_static(&u->obj, pd->a->static_name, pd->static_why, sizeof(pd->static_why));
        char why[400];
        if (pd->static_sym >= 0 && codegap_check(c->pe, c->map, pd->a->va, why, sizeof(why))) {
            StaticClaim sc = {(uint32_t)pd->static_sym, pd->a->va};
            VEC_PUSH(statics, sc);
        }
    }
    for (size_t i = 0; i < todo.len; i++) add_func(u, c, &todo.data[i], &statics, objname);
    VEC_FREE(statics);
    VEC_FREE(todo);
    VEC_FREE(anns); // the strings stay referenced by funcs
    free(src);
    free(objname);
}

void unit_run_free(UnitRun *u)
{
    for (size_t i = 0; i < u->funcs.len; i++) func_result_free(&u->funcs.data[i].res);
    VEC_FREE(u->funcs);
    if (u->obj.data) coff_free(&u->obj);
    free(u->unit);
    free(u->obj_path);
    free(u->log_path);
    free(u->log_text);
}

typedef struct {
    UnitJob *jobs;
    size_t n;
    volatile LONG64 next;
} JobPool;

static DWORD WINAPI job_worker(LPVOID arg)
{
    JobPool *jp = arg;
    for (;;) {
        LONG64 i = InterlockedIncrement64(&jp->next) - 1;
        if ((size_t)i >= jp->n) break;
        unit_run(jp->jobs[i].c, jp->jobs[i].unit, jp->jobs[i].out);
    }
    return 0;
}

void unit_run_jobs(UnitJob *jobs, size_t n, int threads)
{
    JobPool jp = {jobs, n, 0};
    if (threads < 1) threads = 1;
    if ((size_t)threads > n) threads = (int)n;
    if (threads <= 1) { job_worker(&jp); return; }
    HANDLE *h = xcalloc((size_t)threads, sizeof(HANDLE));
    for (int i = 0; i < threads; i++) {
        h[i] = CreateThread(NULL, 0, job_worker, &jp, 0, NULL);
        if (!h[i]) die("cannot start a worker thread");
    }
    for (int i = 0; i < threads; i++) { WaitForSingleObject(h[i], INFINITE); CloseHandle(h[i]); }
    free(h);
}

void unit_run_window(RunContext *c, const StrVec *units, size_t first, UnitRun *out)
{
    UnitJob jobs[UNIT_WINDOW];
    size_t n = 0;
    int threads = cpu_count();
    for (; n < UNIT_WINDOW && first + n < units->len; n++) {
        UnitJob j = {c, units->data[first + n], &out[n]};
        jobs[n] = j;
        // A unit named twice writes one object twice: not at the same time.
        for (size_t k = 0; k < n; k++)
            if (!_stricmp(jobs[k].unit, j.unit)) threads = 1;
    }
    unit_run_jobs(jobs, n, threads);
}

int cpu_count(void)
{
    DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    return n ? (int)n : 1;
}
