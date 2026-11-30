#include "StdDynArray.hpp"
#include "ISectorInfo.h"
#include "StdRTTI.h"
#include "IStreamGroup.h"
#include "IStreamBucket.h"

struct ISectorInfo;
struct IInstance;
struct IStreamGroup;
struct TRTTI;
struct IInteractiveMeshTrigger;

// FUNCTION: SHH 0x101f5620 ??0?$TArray@PAUISectorInfo@@@@QAE@XZ
// FUNCTION: SHH 0x101f56a0 ??1?$TArray@PAUISectorInfo@@@@UAE@XZ
// FUNCTION: SHH 0x101f5790 ?Clear@?$TArray@PAUISectorInfo@@@@QAEXXZ
// FUNCTION: SHH 0x101f5810 ?OnHeapSwitch@?$TArray@PAUISectorInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101f5850 ?OnHeapReset@?$TArray@PAUISectorInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101f5910 ?SetLength@?$TArray@PAUISectorInfo@@@@QAEXHABQAUISectorInfo@@@Z
// FUNCTION: SHH 0x101f5e50 ?Clear@?$TArray@PAUIInstance@@@@QAEXXZ
// FUNCTION: SHH 0x101f5ed0 ?Remove@?$TArray@PAUIInstance@@@@QAE_NH@Z
// FUNCTION: SHH 0x101f5f40 ??0?$TArray@PAUIStreamGroup@@@@QAE@XZ
// FUNCTION: SHH 0x101f5fc0 ??1?$TArray@PAUIStreamGroup@@@@UAE@XZ
// FUNCTION: SHH 0x101f60b0 ?OnHeapSwitch@?$TArray@PAUIStreamGroup@@@@UAEXXZ
// FUNCTION: SHH 0x101f60f0 ?OnHeapReset@?$TArray@PAUIStreamGroup@@@@UAEXXZ
// FUNCTION: SHH 0x101f6220 ??$rtti_cast@UISectorInfo@@@@YAPAUISectorInfo@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6290 ??$rtti_cast@UIStreamGroup@@@@YAPAUIStreamGroup@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6300 ??$rtti_cast@UIStreamBucket@@@@YAPAUIStreamBucket@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101f6370 ??0?$TArray@PAUIInteractiveMeshTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x101f63f0 ??1?$TArray@PAUIInteractiveMeshTrigger@@@@UAE@XZ
// FUNCTION: SHH 0x101f64e0 ?OnHeapSwitch@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x101f6520 ?OnHeapReset@?$TArray@PAUIInteractiveMeshTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x101f9f90 ??_G?$TArray@PAUISectorInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa010 ??_E?$TArray@PAUIStreamGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa050 ??_E?$TArray@PAUIInteractiveMeshTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101fa440 ?At@?$TArray@PAUISectorInfo@@@@QAEAAPAUISectorInfo@@H@Z
// FUNCTION: SHH 0x101fa530 ?Erase@?$TArray@PAUISectorInfo@@@@QAEXPAPAUISectorInfo@@0@Z
// FUNCTION: SHH 0x101fa610 ?Expand@?$TArray@PAUISectorInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101faa30 ?At@?$TArray@PAUIInstance@@@@QAEAAPAUIInstance@@H@Z
// FUNCTION: SHH 0x101fab20 ?At@?$TArray@PAUIInteractiveMeshTrigger@@@@QAEAAPAUIInteractiveMeshTrigger@@H@Z
// FUNCTION: SHH 0x101fcfd0 ?SetAllocLength@?$TArray@PAUISectorInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101fee30 ?Allocate@?$TArray@PAUISectorInfo@@@@CAPAPAUISectorInfo@@H@Z

template TArray<ISectorInfo*>::TArray();
template TArray<ISectorInfo*>::~TArray();
template void TArray<ISectorInfo*>::Clear();
template void TArray<ISectorInfo*>::OnHeapSwitch();
template void TArray<ISectorInfo*>::OnHeapReset();
template void TArray<ISectorInfo*>::SetLength(int, ISectorInfo* const&);
template void TArray<IInstance*>::Clear();
template bool TArray<IInstance*>::Remove(int);
template TArray<IStreamGroup*>::TArray();
template TArray<IStreamGroup*>::~TArray();
template void TArray<IStreamGroup*>::OnHeapSwitch();
template void TArray<IStreamGroup*>::OnHeapReset();
template ISectorInfo* rtti_cast<ISectorInfo>(TRTTI*);
template IStreamGroup* rtti_cast<IStreamGroup>(TRTTI*);
template IStreamBucket* rtti_cast<IStreamBucket>(TRTTI*);
template TArray<IInteractiveMeshTrigger*>::TArray();
template TArray<IInteractiveMeshTrigger*>::~TArray();
template void TArray<IInteractiveMeshTrigger*>::OnHeapSwitch();
template void TArray<IInteractiveMeshTrigger*>::OnHeapReset();
template ISectorInfo*& TArray<ISectorInfo*>::At(int);
template void TArray<ISectorInfo*>::Erase(ISectorInfo**, ISectorInfo**);
template void TArray<ISectorInfo*>::Expand(int);
template IInstance*& TArray<IInstance*>::At(int);
template IInteractiveMeshTrigger*& TArray<IInteractiveMeshTrigger*>::At(int);
template void TArray<ISectorInfo*>::SetAllocLength(int);
template ISectorInfo** TArray<ISectorInfo*>::Allocate(int);
