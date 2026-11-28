// unitrun.h -- compile one unit and compare every function annotated for it (in the unit or in a header the map
// assigns to the unit's object).
#pragma once
#include "project.h"
#include "compare.h"

typedef struct {
    Annotation ann;         // copy (strings borrowed from the scan)
    FuncResult res;
    const char *owner;      // the map's object for this VA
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
} RunContext;

void runctx_init(RunContext *c, const Project *p, const PeImage *pe, const MapFile *map, const char *build_dir);
// Compiles and compares. Function and stub markers are compared; globals are listed but not compared yet.
void unit_run(RunContext *c, const char *unit, UnitRun *out);
void unit_run_free(UnitRun *u);
