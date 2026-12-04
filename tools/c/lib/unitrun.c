// unitrun.c -- see unitrun.h.
#include "unitrun.h"
#include "codegap.h"

#include <windows.h>
#include <stdlib.h>
#include <string.h>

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
    if (u->compile_code == 0 && a->static_name && pd->static_sym < 0) {
        f.res.va = a->va;
        f.res.status = CMP_MISSING;
        f.res.first_diff = -1;
        f.res.name = a->static_name;
        snprintf(f.res.note, sizeof(f.res.note), "%s", pd->static_why);
    } else if (u->compile_code == 0 && a->static_name)
        compare_static_function(&u->obj, c->pe, c->map, objname, statics, a->va, pd->static_sym, &f.res);
    else if (u->compile_code == 0) compare_function(&u->obj, c->pe, c->map, objname, statics, a->va, &f.res);
    else {
        f.res.va = a->va;
        f.res.status = CMP_ERROR;
        f.res.first_diff = -1;
        f.res.name = a->static_name; // NULL for a function the map names
        snprintf(f.res.note, sizeof(f.res.note), "compile failed");
    }
    VEC_PUSH(u->funcs, f);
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
    u->compile_code = compile_unit(c->p, src, u->obj_path, u->log_path, c->extra_flags, !c->skip_unit_flags);
    if (u->compile_code == 0) {
        char err[512];
        if (!coff_load(&u->obj, u->obj_path, err, sizeof(err))) { fprintf(stderr, "%s\n", err); u->compile_code = 3; }
    }
    if (u->compile_code) u->log_text = (char *)read_file(u->log_path, NULL);
    if (c->work_dir) {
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
