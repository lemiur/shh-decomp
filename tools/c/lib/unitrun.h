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
    char *obj_path, *log_path;  // in build_dir; with a work_dir they are the published copies
    char *log_text;             // the compiler's output when the compile failed, else NULL
    int compile_code;
    VEC(UnitFunc) funcs;
    CoffObj obj;
} UnitRun;

typedef struct {
    const Project *p;
    const PeImage *pe;
    const MapFile *map;
    AnnVec header_anns;     // FUNCTION/STUB markers in headers
    uint32_t *stamp_vas;    // config/stamp-masks.tsv, sorted: functions whose __DATE__ and __TIME__ referents are
    size_t nstamp_vas;      // compared by shape (compare.h, "Build stamps")
    const char *build_dir;  // where objects and logs go, named after the unit
    const char *work_dir;   // NULL, or this run's own folder (util.h, run_dir): the unit is compiled there, and the
                            // object and log are then moved onto their names in build_dir. Runs that share a
                            // build_dir then never write the same file.
    const char *extra_flags;
    bool skip_unit_flags;   // drop each unit's "// flags:" line (a flag sweep that replaces it)
    bool reuse;             // take the object an earlier run left in build_dir when the unit, every file it included
                            // and the flags are unchanged. A new
                            // header that an earlier include directory now provides goes unnoticed, so nothing that
                            // banks a result (gate, report) sets it. Needs work_dir.
} RunContext;

// The PC map's object name for a source path (for example, GO.obj).
char *unit_obj_name(const char *unit);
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
// job must write its own object: two jobs must not share both a build_dir (or work_dir) and a unit.
void unit_run_jobs(UnitJob *jobs, size_t n, int threads);
// The number of logical processors: the default thread count.
int cpu_count(void);

// For a tool that reports its units in order: compiles up to UNIT_WINDOW units from `first` on, on every processor,
// with only that window's objects in memory. A gate run holds the lock on the original build paths until it exits, so
// a parallel compile also shortens the wait of every other gate.
enum { UNIT_WINDOW = 96 };
void unit_run_window(RunContext *c, const StrVec *units, size_t first, UnitRun *out);
