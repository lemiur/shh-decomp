// compare.h -- one compiled function against its retail copy, with every relocation resolved to a retail address.
//
// Resolution order for a relocation's target:
//   1. by name: the symbol's decorated name in the map (functions, globals, ??_C@ strings, __real@ constants,
//      __imp_ thunks);
//   2. inside the function itself (a jump table or label in the same section and extent);
//   3. by content: a static or section-relative target the map does not list. The retail operand gives the
//      address; the bytes there must equal our section's bytes (up to 16). Code targets and uninitialised data
//      cannot be content-checked and are counted as unverified.
// The expected bytes (ours, relocations applied) are what the gate splices into the image.
#pragma once
#include "coff.h"
#include "image.h"

typedef enum { CMP_MATCH, CMP_DIFF, CMP_MISSING, CMP_ERROR } CmpStatus;

typedef struct {
    uint32_t va;
    const char *name;           // the decorated name that was found in the object (map-owned)
    CmpStatus status;
    uint32_t len;               // our length, alignment padding stripped
    uint32_t retail_len;        // retail gap to the next map symbol, padding stripped (an upper bound)
    uint8_t *expected;          // len bytes (NULL unless found)
    int64_t first_diff;         // -1 when equal
    uint32_t equal_bytes;
    uint32_t by_name, by_self, by_content, unverified;
    char note[512];
} FuncResult;

void compare_function(const CoffObj *o, const PeImage *pe, const MapFile *map, uint32_t va, FuncResult *r);
void func_result_free(FuncResult *r);
const char *cmp_status_name(CmpStatus s);
// Similarity in percent, for navigation only.
double func_result_score(const FuncResult *r);
