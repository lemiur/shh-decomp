#include "StdDynArray.hpp"

struct TAIGoalBase;

// FUNCTION: SHH 0x105ffcc0 ??0?$TArray@PAUTAIGoalBase@@@@QAE@XZ
// FUNCTION: SHH 0x105ffd40 ??1?$TArray@PAUTAIGoalBase@@@@UAE@XZ
// FUNCTION: SHH 0x105ffe30 ?OnHeapSwitch@?$TArray@PAUTAIGoalBase@@@@UAEXXZ
// FUNCTION: SHH 0x105ffe70 ?OnHeapReset@?$TArray@PAUTAIGoalBase@@@@UAEXXZ
// FUNCTION: SHH 0x105fff30 ?Add@?$TArray@PAUTAIGoalBase@@@@QAEHABQAUTAIGoalBase@@@Z
// FUNCTION: SHH 0x10600090 ??_E?$TArray@PAUTAIGoalBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106000d0 ?At@?$TArray@PAUTAIGoalBase@@@@QAEAAPAUTAIGoalBase@@H@Z
// FUNCTION: SHH 0x106001c0 ?Erase@?$TArray@PAUTAIGoalBase@@@@QAEXPAPAUTAIGoalBase@@0@Z
// FUNCTION: SHH 0x106002a0 ?Expand@?$TArray@PAUTAIGoalBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10600340 ?MoveToNewBuffer@?$TArray@PAUTAIGoalBase@@@@AAEXXZ
// FUNCTION: SHH 0x106003f0 ?SetAllocLength@?$TArray@PAUTAIGoalBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106005a0 ?Allocate@?$TArray@PAUTAIGoalBase@@@@CAPAPAUTAIGoalBase@@H@Z

template TArray<TAIGoalBase*>::TArray();
template TArray<TAIGoalBase*>::~TArray();
template void TArray<TAIGoalBase*>::OnHeapSwitch();
template void TArray<TAIGoalBase*>::OnHeapReset();
template int TArray<TAIGoalBase*>::Add(TAIGoalBase* const&);
template TAIGoalBase*& TArray<TAIGoalBase*>::At(int);
template void TArray<TAIGoalBase*>::Erase(TAIGoalBase**, TAIGoalBase**);
template void TArray<TAIGoalBase*>::Expand(int);
template void TArray<TAIGoalBase*>::MoveToNewBuffer();
template void TArray<TAIGoalBase*>::SetAllocLength(int);
template TAIGoalBase** TArray<TAIGoalBase*>::Allocate(int);
