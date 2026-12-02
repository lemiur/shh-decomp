#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "StdRTTI.h"
struct TRTTI;

struct TAIStateBase;

// FUNCTION: SHH 0x10604bc0 ?Clear@?$TArray@PAUTAIStateBase@@@@QAEXXZ
// FUNCTION: SHH 0x10604c40 ?Add@?$TArray@PAUTAIStateBase@@@@QAEHABQAUTAIStateBase@@@Z
// FUNCTION: SHH 0x10604f00 ?At@?$TArray@PAUTAIStateBase@@@@QAEAAPAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x10604ff0 ?At@?$TArray@PAUTAIStateBase@@@@QBEABQAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x106050e0 ?Expand@?$TArray@PAUTAIStateBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10605180 ?MoveToNewBuffer@?$TArray@PAUTAIStateBase@@@@AAEXXZ
// FUNCTION: SHH 0x10605230 ?SetAllocLength@?$TArray@PAUTAIStateBase@@@@QAEXH@Z
// FUNCTION: SHH 0x106053e0 ?Allocate@?$TArray@PAUTAIStateBase@@@@CAPAPAUTAIStateBase@@H@Z
// FUNCTION: SHH 0x10605430 ?Erase@?$TArray@PAUTAIStateBase@@@@QAEXPAPAUTAIStateBase@@0@Z

template void TArray<TAIStateBase*>::Clear();
template int TArray<TAIStateBase*>::Add(TAIStateBase* const&);
template TAIStateBase*& TArray<TAIStateBase*>::At(int);
template TAIStateBase* const& TArray<TAIStateBase*>::At(int)const ;
template void TArray<TAIStateBase*>::Expand(int);
template void TArray<TAIStateBase*>::MoveToNewBuffer();
template void TArray<TAIStateBase*>::SetAllocLength(int);
template TAIStateBase** TArray<TAIStateBase*>::Allocate(int);
template void TArray<TAIStateBase*>::Erase(TAIStateBase**, TAIStateBase**);

// FUNCTION: SHH 0x10604da0 ??$rtti_cast@UIAIHint@@@@YAPAUIAIHint@@PAUTRTTI@@@Z
template IAIHint* rtti_cast<IAIHint>(TRTTI*);
