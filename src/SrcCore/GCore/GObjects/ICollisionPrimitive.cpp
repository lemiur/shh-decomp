#include "GWatchState.h"
#include "StdDynArray.hpp"

struct TWatchText;

// FUNCTION: SHH 0x10284030 ?Expand@?$TArray@UTWatchText@@@@AAEXH@Z
// FUNCTION: SHH 0x102842c0 ?Allocate@?$TArray@UTWatchText@@@@CAPAUTWatchText@@H@Z
// FUNCTION: SHH 0x102843f0 ?Erase@?$TArray@UTWatchText@@@@QAEXPAUTWatchText@@0@Z

template void TArray<TWatchText>::Expand(int);
template TWatchText* TArray<TWatchText>::Allocate(int);
template void TArray<TWatchText>::Erase(TWatchText*, TWatchText*);

// FUNCTION: SHH 0x10283e00 ?Add@?$TArray@UTWatchText@@@@QAEHABUTWatchText@@@Z
template int TArray<TWatchText>::Add(TWatchText const&);
// FUNCTION: SHH 0x102840d0 ?MoveToNewBuffer@?$TArray@UTWatchText@@@@AAEXXZ
template void TArray<TWatchText>::MoveToNewBuffer();
// FUNCTION: SHH 0x10284150 ?SetAllocLength@?$TArray@UTWatchText@@@@QAEXH@Z
template void TArray<TWatchText>::SetAllocLength(int);
