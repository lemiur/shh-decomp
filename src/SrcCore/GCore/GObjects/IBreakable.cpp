#include "IBreakable.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TBreakableInclusionItem;

// FUNCTION: SHH 0x10355aa0 ??0?$TArray@UTBreakableInclusionItem@@@@QAE@XZ
template TArray<TBreakableInclusionItem>::TArray();
// FUNCTION: SHH 0x10355b20 ??1?$TArray@UTBreakableInclusionItem@@@@UAE@XZ
template TArray<TBreakableInclusionItem>::~TArray();
// FUNCTION: SHH 0x10355c20 ?OnHeapSwitch@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapSwitch();
// FUNCTION: SHH 0x10355c60 ?OnHeapReset@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapReset();
// FUNCTION: SHH 0x10355de0 ?At@?$TArray@UTBreakableInclusionItem@@@@QAEAAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem& TArray<TBreakableInclusionItem>::At(int);
// FUNCTION: SHH 0x10355ed0 ??$Destroy@PAUTBreakableInclusionItem@@@opt@@YAXPAUTBreakableInclusionItem@@0@Z
template void opt::Destroy<TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x10357220 ?Remove@?$TArray@UTBreakableInclusionItem@@@@QAE_NH@Z
template bool TArray<TBreakableInclusionItem>::Remove(int);
// FUNCTION: SHH 0x10357300 ?Erase@?$TArray@UTBreakableInclusionItem@@@@QAEXPAUTBreakableInclusionItem@@0@Z
template void TArray<TBreakableInclusionItem>::Erase(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103573f0 ?Expand@?$TArray@UTBreakableInclusionItem@@@@AAEXH@Z
template void TArray<TBreakableInclusionItem>::Expand(int);
// FUNCTION: SHH 0x10357490 ?MoveToNewBuffer@?$TArray@UTBreakableInclusionItem@@@@AAEXXZ
template void TArray<TBreakableInclusionItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x10357510 ?SetAllocLength@?$TArray@UTBreakableInclusionItem@@@@QAEXH@Z
template void TArray<TBreakableInclusionItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10357680 ?Allocate@?$TArray@UTBreakableInclusionItem@@@@CAPAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem* TArray<TBreakableInclusionItem>::Allocate(int);
// FUNCTION: SHH 0x10355da0 ??_G?$TArray@UTBreakableInclusionItem@@@@UAEPAXI@Z
