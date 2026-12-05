#pragma once
#include "coff.h"
#include "image.h"

// Exact names retain their usual lookup. A changed anonymous-namespace tag requires a unique pair in owner.
// ambiguous, if supplied, distinguishes a collision from a symbol absent from the map.
const MapSym *map_find_coff_symbol(const MapFile *map, const CoffObj *obj, const char *owner, uint32_t sym,
                                   bool *ambiguous);
// The defined COFF symbol paired with ms by anonymous-namespace tag alone, or -1. Try exact names first.
int64_t coff_find_anonymous_symbol(const CoffObj *obj, const MapFile *map, const char *owner, const MapSym *ms);
// The symbol of an X360 map for a PC decorated name: the conventions decorate differently (thiscall and stdcall are cdecl).
const MapSym *map_pair_x360(const MapFile *x360, const char *pc);
