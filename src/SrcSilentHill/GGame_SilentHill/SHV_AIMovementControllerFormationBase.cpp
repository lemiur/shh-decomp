#include "StdDynArray.hpp"

struct TAI;

// FUNCTION: SHH 0x10e0bc80 ?Sort@?$TArray@PAUTAI@@@@QAEXP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0bf60 ?Sort@?$TArray@G@@QAEXP6AHPBG0@Z@Z
// FUNCTION: SHH 0x10e0bfd0 ?Sort@?$TArray@PAUTAI@@@@QAEXHHP6AHPBQAUTAI@@0@Z@Z
// FUNCTION: SHH 0x10e0c2c0 ?Sort@?$TArray@G@@QAEXHHP6AHPBG0@Z@Z

template void TArray<TAI*>::Sort(int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int (__cdecl*)(unsigned short const*, unsigned short const*));
template void TArray<TAI*>::Sort(int, int, int (__cdecl*)(TAI* const*, TAI* const*));
template void TArray<unsigned short>::Sort(int, int, int (__cdecl*)(unsigned short const*, unsigned short const*));
