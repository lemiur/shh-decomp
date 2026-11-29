// codegap.h -- where a function the map does not list (a file-static one) may start in the retail image.
//
// The map names every external function; a file-static one sits in the gap after one of them, 16-byte aligned like
// every function of the image. A "static" marker's VA is accepted only when a function boundary falls on it:
//   1. no map symbol is at the VA (that function has a name);
//   2. the VA is code, outside the incremental-linking table, and 16-byte aligned;
//   3. walking from the preceding map symbol, function by function, a function starts exactly at the VA.
// The walk follows each function with a linear sweep: its code runs to the first unconditional transfer (ret, jmp)
// that no branch target or jump table seen so far lies beyond, or to int3 padding that reaches a 16-byte boundary.
// The next function starts after the padding. A VA before the end of the map symbol's own code is inside that named
// function; one before the end of a later function is inside a function the map does not list; one in the padding is
// no function start.
// When the sweep cannot follow the code (an undecodable byte, or code that resumes off a 16-byte boundary) the walk
// proves nothing, and the VA is accepted only when int3 padding directly precedes it.
#pragma once
#include "image.h"

// One function of a walk: its start and the end of its code (padding excluded).
typedef struct {
    uint32_t va, end;
} GapFunc;
typedef VEC(GapFunc) GapFuncs;

// Walks the functions from the map symbol at index i to the next map symbol: out[0] is the map symbol's own
// function, the others are functions the map does not list (file-static ones, and a few compiler helpers). Returns
// false when the walk lost the code before the next map symbol; out then holds the functions found until there.
bool codegap_walk(const PeImage *pe, const MapFile *map, size_t i, GapFuncs *out);
// True when a function the map does not list may start at va. Otherwise why (at most n bytes) says what is there.
bool codegap_check(const PeImage *pe, const MapFile *map, uint32_t va, char *why, size_t n);
// The length of the function that starts at va, by the same sweep, bounded by the next map symbol. *sure is false
// when the sweep could not follow the code; the length then runs to the first int3 padding or the bound.
uint32_t codegap_extent(const PeImage *pe, const MapFile *map, uint32_t va, bool *sure);
