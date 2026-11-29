// unitrun.h -- compile one unit and compare every function annotated for it (in the unit or in a header the map
// assigns to the unit's object).
#pragma once
#include "project.h"
#include "compare.h"

typedef struct {
    Annotation ann;         // copy (strings borrowed from the scan)
    FuncResult res;
    const char *owner;      // the map's object for this VA; for a static, the object of the map symbol before it
    bool owner_mismatch;    // annotated in a unit whose object is not the map's owner
} UnitFunc;

typedef struct {
    char *unit;             // repo-relative
    char *obj_path, *log_path;
    int compile_code;
    VEC(UnitFunc) funcs;
    CoffObj obj;
} UnitRun;

typedef struct {
    const Project *p;
    const PeImage *pe;
    const MapFile *map;
    AnnVec header_anns;     // FUNCTION/STUB markers in headers
    const char *build_dir;  // where objects go
    const char *extra_flags;
    bool skip_unit_flags;   // drop each unit's "// flags:" line (a flag sweep that replaces it)
} RunContext;

void runctx_init(RunContext *c, const Project *p, const PeImage *pe, const MapFile *map, const char *build_dir);
// Compiles and compares. Function and stub markers are compared; globals are listed but not compared yet. A
// "static" marker is compared in the unit that holds it; in a header, in the unit whose object owns the map symbol
// before its VA.
void unit_run(RunContext *c, const char *unit, UnitRun *out);
void unit_run_free(UnitRun *u);

// One unit_run call. Jobs may share a context, or use contexts that differ in build_dir and flags.
typedef struct {
    RunContext *c;
    const char *unit;
    UnitRun *out;
} UnitJob;

// Runs every job on up to `threads` worker threads (VC8's cl runs concurrently; units are independent). Each
// job must write its own object: two jobs must not share both a build_dir and a unit.
void unit_run_jobs(UnitJob *jobs, size_t n, int threads);
// The number of logical processors: the default thread count.
int cpu_count(void);
