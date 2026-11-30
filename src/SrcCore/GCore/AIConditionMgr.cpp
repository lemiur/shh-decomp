#include "StdDynArray.hpp"

struct TAIConditionBase;

// FUNCTION: SHH 0x106243e0 ??0?$TArray@PAUTAIConditionBase@@@@QAE@XZ
// FUNCTION: SHH 0x10624460 ??1?$TArray@PAUTAIConditionBase@@@@UAE@XZ
// FUNCTION: SHH 0x10624550 ?OnHeapSwitch@?$TArray@PAUTAIConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x10624590 ?OnHeapReset@?$TArray@PAUTAIConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x10624860 ??_E?$TArray@PAUTAIConditionBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106257a0 ?Add@?$TArray@PAUTAIConditionBase@@@@QAEHABQAUTAIConditionBase@@@Z
// FUNCTION: SHH 0x10625900 ?Remove@?$TArray@PAUTAIConditionBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x10625970 ?At@?$TArray@PAUTAIConditionBase@@@@QAEAAPAUTAIConditionBase@@H@Z
// FUNCTION: SHH 0x10625a60 ?At@?$TArray@PAUTAIConditionBase@@@@QBEABQAUTAIConditionBase@@H@Z
// FUNCTION: SHH 0x10625b50 ?Erase@?$TArray@PAUTAIConditionBase@@@@QAEXPAPAUTAIConditionBase@@0@Z
// FUNCTION: SHH 0x10625c30 ?Expand@?$TArray@PAUTAIConditionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10625cd0 ?MoveToNewBuffer@?$TArray@PAUTAIConditionBase@@@@AAEXXZ
// FUNCTION: SHH 0x10626a80 ?SetAllocLength@?$TArray@PAUTAIConditionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10626c30 ?Allocate@?$TArray@PAUTAIConditionBase@@@@CAPAPAUTAIConditionBase@@H@Z

template TArray<TAIConditionBase*>::TArray();
template TArray<TAIConditionBase*>::~TArray();
template void TArray<TAIConditionBase*>::OnHeapSwitch();
template void TArray<TAIConditionBase*>::OnHeapReset();
template int TArray<TAIConditionBase*>::Add(TAIConditionBase* const&);
template bool TArray<TAIConditionBase*>::Remove(int);
template TAIConditionBase*& TArray<TAIConditionBase*>::At(int);
template TAIConditionBase* const& TArray<TAIConditionBase*>::At(int)const ;
template void TArray<TAIConditionBase*>::Erase(TAIConditionBase**, TAIConditionBase**);
template void TArray<TAIConditionBase*>::Expand(int);
template void TArray<TAIConditionBase*>::MoveToNewBuffer();
template void TArray<TAIConditionBase*>::SetAllocLength(int);
template TAIConditionBase** TArray<TAIConditionBase*>::Allocate(int);
