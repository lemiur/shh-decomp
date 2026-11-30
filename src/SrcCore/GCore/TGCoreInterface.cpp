#include "StdDynArray.hpp"

struct TAIStateBase;

// FUNCTION: SHH 0x1088c4e0 ?Clear@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXXZ
// FUNCTION: SHH 0x1088c5a0 ?Add@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEHABU?$TArray@PAUTAIStateBase@@@@@Z
// FUNCTION: SHH 0x1088dcb0 ?At@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEAAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x1088dda0 ?Expand@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1088de40 ?MoveToNewBuffer@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXXZ
// FUNCTION: SHH 0x1088dec0 ??0?$TArray@PAUTAIStateBase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10890b20 ?SetAllocLength@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10890c80 ?Allocate@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@CAPAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x108922b0 ?Erase@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXPAU?$TArray@PAUTAIStateBase@@@@0@Z
// FUNCTION: SHH 0x108924a0 ??$Add@PBQAUTAIStateBase@@@?$TArray@PAUTAIStateBase@@@@QAEXPBQAUTAIStateBase@@0@Z
// FUNCTION: SHH 0x10893ee0 ?Reset@?$TArray@PAUTAIStateBase@@@@QAEXXZ

template void TArray<TArray<TAIStateBase*> >::Clear();
template int TArray<TArray<TAIStateBase*> >::Add(TArray<TAIStateBase*> const&);
template TArray<TAIStateBase*>& TArray<TArray<TAIStateBase*> >::At(int);
template void TArray<TArray<TAIStateBase*> >::Expand(int);
template void TArray<TArray<TAIStateBase*> >::MoveToNewBuffer();
template TArray<TAIStateBase*>::TArray(TArray<TAIStateBase*> const&);
template void TArray<TArray<TAIStateBase*> >::SetAllocLength(int);
template TArray<TAIStateBase*>* TArray<TArray<TAIStateBase*> >::Allocate(int);
template void TArray<TArray<TAIStateBase*> >::Erase(TArray<TAIStateBase*>*, TArray<TAIStateBase*>*);
template void TArray<TAIStateBase*>::Add<TAIStateBase* const*>(TAIStateBase* const*, TAIStateBase* const*);
template void TArray<TAIStateBase*>::Reset();
// FUNCTION: SHH 0x10890d90 ?Add@?$TArray@PAUTAIStateBase@@@@QAEXABU1@@Z
template void TArray<TAIStateBase*>::Add(TArray<TAIStateBase*> const&);
// FUNCTION: SHH 0x10893800 ??4?$TArray@PAUTAIStateBase@@@@QAEAAU0@ABU0@@Z
template TArray<TAIStateBase*>& TArray<TAIStateBase*>::operator=(TArray<TAIStateBase*> const&);
