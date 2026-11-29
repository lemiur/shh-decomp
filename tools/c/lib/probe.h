// probe.h -- compile-time measurements of C++ types: a generated translation unit whose initialised globals hold
// sizeof and offsetof values, compiled with VC8 and the contract's flags, and read back from the object. Nothing is
// run.
//
// The unit (probe-only code, never project source):
//     #include <stddef.h>
//     #define private public
//     #define protected public
//     #include "<each header>"
//     typedef <Type> shh_t_<n>;                                  one per type
//     extern "C" {
//     unsigned int shh_size_<n>_<Type> = sizeof(shh_t_<n>);
//     unsigned int shh_off_<n>_<k>_<member> = offsetof(shh_t_<n>, <member>);
//     shh_t_<n> *shh_ptr_<n> = 0;                                with debug types
//     }
// A constant initialiser lands in .data, where the value is read from the symbol's bytes. (VC8 puts a C++ unit's
// uninitialised globals in .bss, not in common symbols, so an array-size probe could not be read back.) A value that
// is not a compile-time constant gets a dynamic initialiser and lands in .bss: PROBE_NOT_CONSTANT.
//
// A line that does not compile is blanked and the unit compiled again, until it builds. The compiler's first error
// on the line gives the status: C2039 PROBE_MISSING, C2248 PROBE_INACCESSIBLE (a default-private member of a
// `class`: the #defines cannot open that), C2104 PROBE_BITFIELD, C2027/C2065 PROBE_UNDEFINED. An error anywhere else
// is the headers' own, and probe_run fails.
#pragma once
#include "project.h"
#include "coff.h"

typedef enum {
    PROBE_PENDING,
    PROBE_OK,
    PROBE_MISSING,          // not a member of the type
    PROBE_UNDEFINED,        // the type is not declared, or not complete
    PROBE_INACCESSIBLE,     // a private member the #defines could not open
    PROBE_BITFIELD,         // offsetof of a bitfield
    PROBE_NOT_CONSTANT,     // not a compile-time constant (a member of a virtual base)
    PROBE_ERROR,            // anything else; see error
} ProbeStatus;

typedef struct {
    char *spelling;         // "TGame", "TArray<TString *>"
    ProbeStatus status;
    char *error;
    int line;
} ProbeType;

typedef struct {
    int type;               // the type measured
    int base;               // offsetof through this base type ("shh_t_<type>, shh_t_<base>::member"), or -1
    char *member;           // NULL: sizeof(type)
    ProbeStatus status;
    uint32_t value;
    char *error;
    int line;
} ProbeItem;

typedef struct {
    StrVec headers;         // absolute paths, included in this order
    VEC(ProbeType) types;
    VEC(ProbeItem) items;
    bool debug_types;       // compile with /Z7 and reference every type, so the object's .debug$T describes them
    char *src_path, *obj_path, *log_path;
    CoffObj obj;            // loaded by probe_run on success
    int compiles;           // how many times the unit was compiled
} Probe;

void probe_add_header(Probe *pr, const char *abs_path);
// Returns the type's index; a spelling added twice gets one entry.
int probe_add_type(Probe *pr, const char *spelling);
// Each returns the item's index; the same measurement added twice gets one item.
int probe_add_sizeof(Probe *pr, int type);
int probe_add_offset(Probe *pr, int type, int base, const char *member);
// Writes <build_dir>\<name>.cpp, compiles it (blanking the lines that fail) and reads every value. extra_flags are
// added to the contract's; each header's folder is added as an include directory. Returns true when the unit
// finally compiled; false when the headers themselves do not compile (the log is at log_path).
bool probe_run(Probe *pr, const Project *p, const char *build_dir, const char *name, const char *extra_flags);
// Moves the unit, its object and its log from probe_run's build_dir (a folder of the run's own: util.h, run_dir) onto
// the same names in dir, and points src_path, obj_path and log_path there. A file that cannot be replaced keeps its
// path. Call it after probe_run, whatever probe_run returned.
void probe_publish(Probe *pr, const char *dir);
void probe_free(Probe *pr);
const char *probe_status_text(ProbeStatus s);
