// compare.h -- one compiled function against its retail copy, with every relocation resolved to a retail address.
//
// Resolution order for a relocation's target:
//   1. by name: the symbol's decorated name in the map (functions, globals, ??_C@ strings, __real@ constants,
//      __imp_ thunks), including unique anonymous-namespace pairs from this object, or a file-static function
//      that a "static" marker of the unit places (StaticClaims);
//   2. inside the function itself (a jump table or label in the same section and extent);
//   3. by content: a static or section-relative target the map does not list. The retail operand gives the
//      address. The object bytes and relocation sites must agree, and its relocations are resolved recursively.
//      This includes VC8's exception handler thunks and their metadata. Direct references to other unmapped code,
//      uninitialised data and pooled strings accepted by the legacy prefix check count as unverified.
//      A pointer in initialised data to a static in uninitialised data (.data -> .bss, owner ruling 2026-12-11) has
//      no bytes to compare: it matches only when the functions of the object that the map names, whose bytes equal
//      retail's outside relocations and that address the same symbol, put it where the pointer does (at least one,
//      all agreeing), so both sides resolve to the same symbol and offset.
// Build stamps (owner ruling 2026-12-11): retail embeds its own __DATE__ and __TIME__. For a function listed in
// config/stamp-masks.tsv (mask_stamps), a string literal referent whose bytes differ still matches when retail's is a
// pooled string of the same length that the map lists, and both are "Mmm dd yyyy" or both "hh:mm:ss". It counts as
// unverified. Other referents, and functions not listed, are compared in full.
// The expected bytes (ours, relocations applied) are what the gate splices into the image.
//
// File-static functions. The map lists no statics, so a "static" marker names its function
// ("// FUNCTION: SHH 0x10099080 static Permute"): the function is found in the object by that name, and compared at
// the marker's VA like any other. Because nothing but the marker ties the VA to the function, the VA is checked
// first (lib/codegap.h): it must not be a map symbol, and a function boundary must fall on it in the gap after the
// preceding map function. A marker that fails is CMP_ERROR and has no expected bytes, so the gate is red on it.
#pragma once
#include "coff.h"
#include "image.h"

typedef enum { CMP_MATCH, CMP_DIFF, CMP_MISSING, CMP_ERROR } CmpStatus;

typedef struct {
    uint32_t va;
    const char *name;           // the decorated name that was found in the object (the map's, or name_buf)
    char *name_buf;             // owns the name of a static function (the map has none); NULL otherwise
    CmpStatus status;
    uint32_t len;               // our length, alignment padding stripped
    uint32_t retail_len;        // retail gap to the next map symbol, padding stripped (an upper bound); for a static,
                                // the extent of the function that starts at the VA (lib/codegap.h)
    uint8_t *expected;          // len bytes (NULL unless found)
    int64_t first_diff;         // -1 when equal
    uint32_t equal_bytes;
    uint32_t by_name, by_self, by_content, unverified;
    char note[512];
} FuncResult;

// A file-static function that a marker places: the object's symbol and the retail VA the marker gives.
typedef struct {
    uint32_t sym;               // symbol table index
    uint32_t va;
} StaticClaim;
typedef VEC(StaticClaim) StaticClaims;

// statics may be NULL: then a reference to a file-static function is resolved by content, as unverified.
// mask_stamps: the function is listed in config/stamp-masks.tsv (build stamps, above).
void compare_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const char *owner, const StaticClaims *statics,
                      uint32_t va, bool mask_stamps, FuncResult *r);

// Finds the file-static function a marker names: a defined function symbol with static storage in a code section,
// whose decorated name is `name`, or whose undecorated name is `name` or ends with "::name" ("Permute" and
// "STD_UNIQUEID_MD4::Permute" both find ?Permute@STD_UNIQUEID_MD4@@YAXPAKPBE@Z; "_fetch_buffer" finds a C unit's
// __fetch_buffer). Returns the symbol index. Returns -1 with why filled when no static function has the name, when
// only a function with external linkage has it, or when several statics have it (why lists them).
int64_t coff_find_static(const CoffObj *o, const char *name, char *why, size_t n);
// Compares the static function at symbol index sym (coff_find_static) at a marker's VA. The VA is checked first.
void compare_static_function(const CoffObj *o, const PeImage *pe, const MapFile *map, const char *owner, const StaticClaims *statics,
                             uint32_t va, bool mask_stamps, int64_t sym, FuncResult *r);

void func_result_free(FuncResult *r);
const char *cmp_status_name(CmpStatus s);
// Similarity in percent, for navigation only.
double func_result_score(const FuncResult *r);
