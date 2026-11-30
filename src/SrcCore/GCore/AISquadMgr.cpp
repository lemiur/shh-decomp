#include "StdDynArray.hpp"

struct TAISquad;

// FUNCTION: SHH 0x106e4ce0 ??0?$TArray@PAUTAISquad@@@@QAE@XZ
// FUNCTION: SHH 0x106e4d60 ??1?$TArray@PAUTAISquad@@@@UAE@XZ
// FUNCTION: SHH 0x106e4e50 ?Clear@?$TArray@PAUTAISquad@@@@QAEXXZ
// FUNCTION: SHH 0x106e4ed0 ?OnHeapSwitch@?$TArray@PAUTAISquad@@@@UAEXXZ
// FUNCTION: SHH 0x106e4f10 ?OnHeapReset@?$TArray@PAUTAISquad@@@@UAEXXZ
// FUNCTION: SHH 0x106e4fd0 ?Add@?$TArray@PAUTAISquad@@@@QAEHABQAUTAISquad@@@Z
// FUNCTION: SHH 0x106e5130 ??_G?$TArray@PAUTAISquad@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106e5170 ?At@?$TArray@PAUTAISquad@@@@QAEAAPAUTAISquad@@H@Z
// FUNCTION: SHH 0x106e5260 ?At@?$TArray@PAUTAISquad@@@@QBEABQAUTAISquad@@H@Z
// FUNCTION: SHH 0x106e5350 ?Expand@?$TArray@PAUTAISquad@@@@AAEXH@Z
// FUNCTION: SHH 0x106e53f0 ?MoveToNewBuffer@?$TArray@PAUTAISquad@@@@AAEXXZ
// FUNCTION: SHH 0x106e54a0 ?SetAllocLength@?$TArray@PAUTAISquad@@@@QAEXH@Z
// FUNCTION: SHH 0x106e5650 ?Allocate@?$TArray@PAUTAISquad@@@@CAPAPAUTAISquad@@H@Z
// FUNCTION: SHH 0x106e56a0 ?Erase@?$TArray@PAUTAISquad@@@@QAEXPAPAUTAISquad@@0@Z

template TArray<TAISquad*>::TArray();
template TArray<TAISquad*>::~TArray();
template void TArray<TAISquad*>::Clear();
template void TArray<TAISquad*>::OnHeapSwitch();
template void TArray<TAISquad*>::OnHeapReset();
template int TArray<TAISquad*>::Add(TAISquad* const&);
template TAISquad*& TArray<TAISquad*>::At(int);
template TAISquad* const& TArray<TAISquad*>::At(int)const ;
template void TArray<TAISquad*>::Expand(int);
template void TArray<TAISquad*>::MoveToNewBuffer();
template void TArray<TAISquad*>::SetAllocLength(int);
template TAISquad** TArray<TAISquad*>::Allocate(int);
template void TArray<TAISquad*>::Erase(TAISquad**, TAISquad**);
