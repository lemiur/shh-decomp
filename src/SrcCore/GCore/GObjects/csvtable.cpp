#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10701230 ?Sort@?$TArray@F@@QAEXP6AHPBF0@Z@Z
// FUNCTION: SHH 0x10701260 ?Sort@?$TArray@F@@QAEXHHP6AHPBF0@Z@Z

template void TArray<short>::Sort(int (__cdecl*)(short const*, short const*));
template void TArray<short>::Sort(int, int, int (__cdecl*)(short const*, short const*));
