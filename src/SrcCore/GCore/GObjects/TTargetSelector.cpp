#include "StdDynArray.hpp"

struct TTargetConditionBase;

// FUNCTION: SHH 0x106f25f0 ??0?$TArray@PAUTTargetConditionBase@@@@QAE@XZ
// FUNCTION: SHH 0x106f2670 ?Clear@?$TArray@PAUTTargetConditionBase@@@@QAEXXZ
// FUNCTION: SHH 0x106f26f0 ?Add@?$TArray@PAUTTargetConditionBase@@@@QAEHABQAUTTargetConditionBase@@@Z
// FUNCTION: SHH 0x106f2b10 ?Contains@?$TArray@PAUTTargetConditionBase@@@@QBE_NABQAUTTargetConditionBase@@@Z
// FUNCTION: SHH 0x106f2b70 ?Expand@?$TArray@PAUTTargetConditionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x106f2c10 ?MoveToNewBuffer@?$TArray@PAUTTargetConditionBase@@@@AAEXXZ
// FUNCTION: SHH 0x106f2cc0 ?SetAllocLength@?$TArray@PAUTTargetConditionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106f2e70 ?Allocate@?$TArray@PAUTTargetConditionBase@@@@CAPAPAUTTargetConditionBase@@H@Z
// FUNCTION: SHH 0x106f2ec0 ?Erase@?$TArray@PAUTTargetConditionBase@@@@QAEXPAPAUTTargetConditionBase@@0@Z

template TArray<TTargetConditionBase*>::TArray();
template void TArray<TTargetConditionBase*>::Clear();
template int TArray<TTargetConditionBase*>::Add(TTargetConditionBase* const&);
template bool TArray<TTargetConditionBase*>::Contains(TTargetConditionBase* const&)const ;
template void TArray<TTargetConditionBase*>::Expand(int);
template void TArray<TTargetConditionBase*>::MoveToNewBuffer();
template void TArray<TTargetConditionBase*>::SetAllocLength(int);
template TTargetConditionBase** TArray<TTargetConditionBase*>::Allocate(int);
template void TArray<TTargetConditionBase*>::Erase(TTargetConditionBase**, TTargetConditionBase**);
