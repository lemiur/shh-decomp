// unitrun.c -- see unitrun.h.
#include "unitrun.h"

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
static char *unit_obj_name(const char *unit)
{
    const char *b = path_basename(unit);
    const char *dot = strrchr(b, '.');
    size_t n = dot ? (size_t)(dot - b) : strlen(b);
    char *s = xmalloc(n + 5);
    memcpy(s, b, n);
    memcpy(s + n, ".obj", 5);
    return s;
}

static void add_func(UnitRun *u, RunContext *c, const Annotation *a, const char *objname, bool from_unit)
{
    UnitFunc f = {0};
    f.ann = *a;
    const MapSym *ms = map_func_at(c->map, a->va);
    if (!ms) {
        int64_t i = map_find_va(c->map, a->va);
        ms = i >= 0 ? &c->map->sym[i] : NULL;
    }
    f.owner = ms ? ms->owner : "?";
    f.owner_mismatch = from_unit && ms && _stricmp(ms->owner, objname) != 0;
    if (u->compile_code == 0) compare_function(&u->obj, c->pe, c->map, a->va, &f.res);
    else {
        f.res.va = a->va;
        f.res.status = CMP_ERROR;
        f.res.first_diff = -1;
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
    make_dirs(c->build_dir);
    // Object names may repeat across folders: key the output by the unit path.
    char *flat = xstrdup(unit);
    for (char *q = flat; *q; q++)
        if (*q == '\\' || *q == '/' || *q == ':') *q = '_';
    char *obj_file = xsprintf("%s.obj", flat), *log_file = xsprintf("%s.log", flat);
    u->obj_path = path_join(c->build_dir, obj_file);
    u->log_path = path_join(c->build_dir, log_file);
    free(obj_file);
    free(log_file);
    free(flat);
    u->compile_code = compile_unit(c->p, src, u->obj_path, u->log_path, c->extra_flags, !c->skip_unit_flags);
    if (u->compile_code == 0) {
        char err[512];
        if (!coff_load(&u->obj, u->obj_path, err, sizeof(err))) { fprintf(stderr, "%s\n", err); u->compile_code = 3; }
    }
    AnnVec anns = {0};
    annotations_scan(c->p, src, &anns);
    for (size_t i = 0; i < anns.len; i++)
        if (anns.data[i].kind != ANN_GLOBAL) add_func(u, c, &anns.data[i], objname, true);
    for (size_t i = 0; i < c->header_anns.len; i++) {
        const Annotation *a = &c->header_anns.data[i];
        if (a->kind == ANN_GLOBAL) continue;
        const MapSym *ms = map_func_at(c->map, a->va);
        if (ms && !_stricmp(ms->owner, objname)) add_func(u, c, a, objname, false);
    }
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

int cpu_count(void)
{
    DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    return n ? (int)n : 1;
}
