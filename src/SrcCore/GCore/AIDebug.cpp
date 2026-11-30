#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"

struct TAIObjectBase;
struct TAIDebugMsg;
struct TAI;
struct IAIHint;

// FUNCTION: SHH 0x1066f080 ??0?$TArray@PAUTAIObjectBase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1066f3b0 ??0?$TArray@PAUTAIDebugMsg@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1066f710 ?Add@?$TArray@PAX@@QAEHABQAX@Z
// FUNCTION: SHH 0x1066f870 ?Remove@?$TArray@PAX@@QAE_NH@Z
// FUNCTION: SHH 0x1066f970 ?Remove@?$TArray@PAUTAIObjectBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x1066f9e0 ?Clear@?$TArray@PAUTAI@@@@QAEXXZ
// FUNCTION: SHH 0x1066fa60 ?Clear@?$TArray@PAUTAIDebugMsg@@@@QAEXXZ
// FUNCTION: SHH 0x1066fb70 ?Remove@?$TArray@PAUTAIDebugMsg@@@@QAE_NH@Z
// FUNCTION: SHH 0x1066fbe0 ?At@?$TArray@PAX@@QAEAAPAXH@Z
// FUNCTION: SHH 0x1066fcd0 ?Erase@?$TArray@PAX@@QAEXPAPAX0@Z
// FUNCTION: SHH 0x1066fdb0 ?Expand@?$TArray@PAX@@AAEXH@Z
// FUNCTION: SHH 0x1066fe50 ?MoveToNewBuffer@?$TArray@PAX@@AAEXXZ
// FUNCTION: SHH 0x1066ff00 ?At@?$TArray@PAUTAIObjectBase@@@@QBEABQAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x1066fff0 ??$Add@PBQAUTAIObjectBase@@@?$TArray@PAUTAIObjectBase@@@@QAEXPBQAUTAIObjectBase@@0@Z
// FUNCTION: SHH 0x10670030 ?At@?$TArray@PAUTAIDebugMsg@@@@QBEABQAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x10670120 ??$Add@PBQAUTAIDebugMsg@@@?$TArray@PAUTAIDebugMsg@@@@QAEXPBQAUTAIDebugMsg@@0@Z
// FUNCTION: SHH 0x10670160 ?SetAllocLength@?$TArray@PAX@@QAEXH@Z
// FUNCTION: SHH 0x10670310 ?Allocate@?$TArray@PAX@@CAPAPAXH@Z
// FUNCTION: SHH 0x10670360 ??0?$TArray@PAX@@QAE@XZ
// FUNCTION: SHH 0x106703e0 ??1?$TArray@PAX@@UAE@XZ
// FUNCTION: SHH 0x106704d0 ?OnHeapSwitch@?$TArray@PAX@@UAEXXZ
// FUNCTION: SHH 0x10670510 ?OnHeapReset@?$TArray@PAX@@UAEXXZ
// FUNCTION: SHH 0x106705d0 ??_E?$TArray@PAX@@UAEPAXI@Z

template TArray<TAIObjectBase*>::TArray(TArray<TAIObjectBase*> const&);
template TArray<TAIDebugMsg*>::TArray(TArray<TAIDebugMsg*> const&);
template int TArray<void*>::Add(void* const&);
template bool TArray<void*>::Remove(int);
template bool TArray<TAIObjectBase*>::Remove(int);
template void TArray<TAI*>::Clear();
template void TArray<TAIDebugMsg*>::Clear();
template bool TArray<TAIDebugMsg*>::Remove(int);
template void*& TArray<void*>::At(int);
template void TArray<void*>::Erase(void**, void**);
template void TArray<void*>::Expand(int);
template void TArray<void*>::MoveToNewBuffer();
template TAIObjectBase* const& TArray<TAIObjectBase*>::At(int)const ;
template void TArray<TAIObjectBase*>::Add<TAIObjectBase* const*>(TAIObjectBase* const*, TAIObjectBase* const*);
template TAIDebugMsg* const& TArray<TAIDebugMsg*>::At(int)const ;
template void TArray<TAIDebugMsg*>::Add<TAIDebugMsg* const*>(TAIDebugMsg* const*, TAIDebugMsg* const*);
template void TArray<void*>::SetAllocLength(int);
template void** TArray<void*>::Allocate(int);
template TArray<void*>::TArray();
template TArray<void*>::~TArray();
template void TArray<void*>::OnHeapSwitch();
template void TArray<void*>::OnHeapReset();
// FUNCTION: SHH 0x1066f650 ?Clear@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IAIHint> >::Clear();
// FUNCTION: SHH 0x1066f8e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEXABU1@@Z
template void TArray<TAIObjectBase*>::Add(TArray<TAIObjectBase*> const&);
// FUNCTION: SHH 0x1066fae0 ?Add@?$TArray@PAUTAIDebugMsg@@@@QAEXABU1@@Z
template void TArray<TAIDebugMsg*>::Add(TArray<TAIDebugMsg*> const&);
