#include "StdDynArray.hpp"

// FUNCTION: SHH 0x1037d340 ?Remove@?$TArray@E@@QAE_NH@Z
// FUNCTION: SHH 0x1037d9c0 ??0?$TArray@E@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1037dd30 ??$Add@PBE@?$TArray@E@@QAEXPBE0@Z

template bool TArray<unsigned char>::Remove(int);
template TArray<unsigned char>::TArray(TArray<unsigned char> const&);
template void TArray<unsigned char>::Add<unsigned char const*>(unsigned char const*, unsigned char const*);
