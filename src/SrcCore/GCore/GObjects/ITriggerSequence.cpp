#include "StdDynArray.hpp"

// FUNCTION: SHH 0x104fa360 ?Sort@?$TArray@PBD@@QAEXP6AHPBQBD0@Z@Z
// FUNCTION: SHH 0x104fa6d0 ?Sort@?$TArray@PBD@@QAEXHHP6AHPBQBD0@Z@Z

template void TArray<char const*>::Sort(int (__cdecl*)(char const* const*, char const* const*));
template void TArray<char const*>::Sort(int, int, int (__cdecl*)(char const* const*, char const* const*));
