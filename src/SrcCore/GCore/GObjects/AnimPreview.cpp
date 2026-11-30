#include "StdString.h"
#include "StdDynArray.hpp"

struct TString;

// FUNCTION: SHH 0x10261210 ?Sort@?$TArray@UTString@@@@QAEXP6AHPBUTString@@0@Z@Z
// FUNCTION: SHH 0x10261240 ?Sort@?$TArray@UTString@@@@QAEXHHP6AHPBUTString@@0@Z@Z

template void TArray<TString>::Sort(int (__cdecl*)(TString const*, TString const*));
template void TArray<TString>::Sort(int, int, int (__cdecl*)(TString const*, TString const*));
