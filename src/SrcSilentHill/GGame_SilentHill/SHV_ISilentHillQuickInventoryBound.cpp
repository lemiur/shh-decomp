#include "SHV_ISilentHillQuickInventoryBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TQuickInventoryBoundData;

// FUNCTION: SHH 0x10d58560 ??0?$TArray@UTQuickInventoryBoundData@@@@QAE@XZ
template TArray<TQuickInventoryBoundData>::TArray();
// FUNCTION: SHH 0x10d585e0 ??1?$TArray@UTQuickInventoryBoundData@@@@UAE@XZ
template TArray<TQuickInventoryBoundData>::~TArray();
// FUNCTION: SHH 0x10d586e0 ?OnHeapSwitch@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d58720 ?OnHeapReset@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d58830 ?At@?$TArray@UTQuickInventoryBoundData@@@@QAEAAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData& TArray<TQuickInventoryBoundData>::At(int);
// FUNCTION: SHH 0x10d58920 ??$Destroy@PAUTQuickInventoryBoundData@@@opt@@YAXPAUTQuickInventoryBoundData@@0@Z
template void opt::Destroy<TQuickInventoryBoundData*>(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59b60 ?Remove@?$TArray@UTQuickInventoryBoundData@@@@QAE_NH@Z
template bool TArray<TQuickInventoryBoundData>::Remove(int);
// FUNCTION: SHH 0x10d59c40 ?Erase@?$TArray@UTQuickInventoryBoundData@@@@QAEXPAUTQuickInventoryBoundData@@0@Z
template void TArray<TQuickInventoryBoundData>::Erase(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59d30 ?Expand@?$TArray@UTQuickInventoryBoundData@@@@AAEXH@Z
template void TArray<TQuickInventoryBoundData>::Expand(int);
// FUNCTION: SHH 0x10d59dd0 ?MoveToNewBuffer@?$TArray@UTQuickInventoryBoundData@@@@AAEXXZ
template void TArray<TQuickInventoryBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d59e50 ?SetAllocLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXH@Z
template void TArray<TQuickInventoryBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d59fc0 ?Allocate@?$TArray@UTQuickInventoryBoundData@@@@CAPAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData* TArray<TQuickInventoryBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d587f0 ??_E?$TArray@UTQuickInventoryBoundData@@@@UAEPAXI@Z
