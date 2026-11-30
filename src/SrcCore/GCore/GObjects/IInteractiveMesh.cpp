#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IPickup.h"
#include "StdList.h"
#include "TInstRenderData.h"
#include "StdRTTI.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "IObject.h"

struct TIDString;
struct TInteractiveRequirements;
struct IPickup;
struct TRTTI;
struct IInteractiveMeshTrigger;
struct IInteractiveMesh;

// FUNCTION: SHH 0x103d9560 ?Contains@?$TArray@UTIDString@@@@QBE_NABUTIDString@@@Z
// FUNCTION: SHH 0x103d9cd0 ??0?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE@XZ
// FUNCTION: SHH 0x103d9d50 ??1?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAE@XZ
// FUNCTION: SHH 0x103d9e80 ?Clear@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXXZ
// FUNCTION: SHH 0x103d9f40 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEXXZ
// FUNCTION: SHH 0x103d9f80 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEXXZ
// FUNCTION: SHH 0x103da080 ?Remove@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x103dd340 ??1?$TSList@H@@QAE@XZ
// FUNCTION: SHH 0x103dd360 ?Clear@?$TSList@H@@QAEXXZ
// FUNCTION: SHH 0x103dd4e0 ?PushBack@?$TSList@H@@QAEXABH@Z
// FUNCTION: SHH 0x103ddec0 ??1?$TArray@PAUTInteractiveRequirements@@@@UAE@XZ
// FUNCTION: SHH 0x103ddfb0 ?Clear@?$TArray@PAUTInteractiveRequirements@@@@QAEXXZ
// FUNCTION: SHH 0x103de030 ?OnHeapSwitch@?$TArray@PAUTInteractiveRequirements@@@@UAEXXZ
// FUNCTION: SHH 0x103de070 ?OnHeapReset@?$TArray@PAUTInteractiveRequirements@@@@UAEXXZ
// FUNCTION: SHH 0x103de130 ?Add@?$TArray@PAUTInteractiveRequirements@@@@QAEHABQAUTInteractiveRequirements@@@Z
// FUNCTION: SHH 0x103de290 ?Remove@?$TArray@PAUTInteractiveRequirements@@@@QAE_NH@Z
// FUNCTION: SHH 0x103df970 ?Contains@?$TArray@PAUIPickup@@@@QBE_NABQAUIPickup@@@Z
// FUNCTION: SHH 0x103e5550 ??$rtti_cast@UTInstRenderDataMesh@@@@YAPAUTInstRenderDataMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x103e5940 ??_G?$TArray@U?$IInstancePtr@UIPickup@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e5e80 ??_G?$TArray@PAUTInteractiveRequirements@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103e6100 ?At@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEAAUTAttachment@TMeshAttachmentInfo@@H@Z
// FUNCTION: SHH 0x103e61f0 ?At@?$TArray@UTOverlapData@@@@QBEABUTOverlapData@@H@Z
// FUNCTION: SHH 0x103e6ee0 ?At@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEAAU?$IInstancePtr@UIPickup@@@@H@Z
// FUNCTION: SHH 0x103e6fd0 ?Erase@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXPAU?$IInstancePtr@UIPickup@@@@0@Z
// FUNCTION: SHH 0x103e9530 ?At@?$TArray@PAUTInteractiveRequirements@@@@QAEAAPAUTInteractiveRequirements@@H@Z
// FUNCTION: SHH 0x103e9620 ?Erase@?$TArray@PAUTInteractiveRequirements@@@@QAEXPAPAUTInteractiveRequirements@@0@Z
// FUNCTION: SHH 0x103e9700 ?Expand@?$TArray@PAUTInteractiveRequirements@@@@AAEXH@Z
// FUNCTION: SHH 0x103e97a0 ?MoveToNewBuffer@?$TArray@PAUTInteractiveRequirements@@@@AAEXXZ
// FUNCTION: SHH 0x103fe430 ?SetAllocLength@?$TArray@PAUTInteractiveRequirements@@@@QAEXH@Z
// FUNCTION: SHH 0x103fe5e0 ?Allocate@?$TArray@PAUTInteractiveRequirements@@@@CAPAPAUTInteractiveRequirements@@H@Z
// FUNCTION: SHH 0x10404470 ??0?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404540 ?Reset@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10404690 ?Add@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEHABUTAttachment@TMeshAttachmentInfo@@@Z
// FUNCTION: SHH 0x104048d0 ?Erase@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXPAUTAttachment@TMeshAttachmentInfo@@0@Z
// FUNCTION: SHH 0x10404a20 ?Reset@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x10404de0 ??0?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10404eb0 ?Reset@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXXZ
// FUNCTION: SHH 0x104051d0 ??1?$IInstancePtr@UIPickup@@@@QAE@XZ
// FUNCTION: SHH 0x1040fb90 ?Expand@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x1040fc30 ?MoveToNewBuffer@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@AAEXXZ
// FUNCTION: SHH 0x1040fcb0 ??$Add@PBUTAttachment@TMeshAttachmentInfo@@@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXPBUTAttachment@TMeshAttachmentInfo@@0@Z
// FUNCTION: SHH 0x1040ffd0 ?Expand@?$TArray@U?$IInstancePtr@UIPickup@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10410150 ??$Add@PBU?$IInstancePtr@UIPickup@@@@@?$TArray@U?$IInstancePtr@UIPickup@@@@@@QAEXPBU?$IInstancePtr@UIPickup@@@@0@Z
// FUNCTION: SHH 0x104153a0 ?Allocate@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@CAPAUTAttachment@TMeshAttachmentInfo@@H@Z
// FUNCTION: SHH 0x104159f0 ?Allocate@?$TArray@U?$IInstancePtr@UIPickup@@@@@@CAPAU?$IInstancePtr@UIPickup@@@@H@Z

template bool TArray<TIDString>::Contains(TIDString const&)const ;
template TArray<IInstancePtr<IPickup> >::TArray();
template TArray<IInstancePtr<IPickup> >::~TArray();
template void TArray<IInstancePtr<IPickup> >::Clear();
template void TArray<IInstancePtr<IPickup> >::OnHeapSwitch();
template void TArray<IInstancePtr<IPickup> >::OnHeapReset();
template bool TArray<IInstancePtr<IPickup> >::Remove(int);
template TSList<int>::~TSList();
template void TSList<int>::Clear();
template void TSList<int>::PushBack(int const&);
template TArray<TInteractiveRequirements*>::~TArray();
template void TArray<TInteractiveRequirements*>::Clear();
template void TArray<TInteractiveRequirements*>::OnHeapSwitch();
template void TArray<TInteractiveRequirements*>::OnHeapReset();
template int TArray<TInteractiveRequirements*>::Add(TInteractiveRequirements* const&);
template bool TArray<TInteractiveRequirements*>::Remove(int);
template bool TArray<IPickup*>::Contains(IPickup* const&)const ;
template TInstRenderDataMesh* rtti_cast<TInstRenderDataMesh>(TRTTI*);
template TMeshAttachmentInfo::TAttachment& TArray<TMeshAttachmentInfo::TAttachment>::At(int);
template TOverlapData const& TArray<TOverlapData>::At(int)const ;
template IInstancePtr<IPickup>& TArray<IInstancePtr<IPickup> >::At(int);
template void TArray<IInstancePtr<IPickup> >::Erase(IInstancePtr<IPickup>*, IInstancePtr<IPickup>*);
template TInteractiveRequirements*& TArray<TInteractiveRequirements*>::At(int);
template void TArray<TInteractiveRequirements*>::Erase(TInteractiveRequirements**, TInteractiveRequirements**);
template void TArray<TInteractiveRequirements*>::Expand(int);
template void TArray<TInteractiveRequirements*>::MoveToNewBuffer();
template void TArray<TInteractiveRequirements*>::SetAllocLength(int);
template TInteractiveRequirements** TArray<TInteractiveRequirements*>::Allocate(int);
template TArray<TMeshAttachmentInfo::TAttachment>::TArray(TArray<TMeshAttachmentInfo::TAttachment> const&);
template void TArray<TMeshAttachmentInfo::TAttachment>::Reset();
template int TArray<TMeshAttachmentInfo::TAttachment>::Add(TMeshAttachmentInfo::TAttachment const&);
template void TArray<TMeshAttachmentInfo::TAttachment>::Erase(TMeshAttachmentInfo::TAttachment*, TMeshAttachmentInfo::TAttachment*);
template void TArray<TTypeInfoPrim>::Reset();
template TArray<IInstancePtr<IPickup> >::TArray(TArray<IInstancePtr<IPickup> > const&);
template void TArray<IInstancePtr<IPickup> >::Reset();
template IInstancePtr<IPickup>::~IInstancePtr();
template void TArray<TMeshAttachmentInfo::TAttachment>::Expand(int);
template void TArray<TMeshAttachmentInfo::TAttachment>::MoveToNewBuffer();
template void TArray<TMeshAttachmentInfo::TAttachment>::Add<TMeshAttachmentInfo::TAttachment const*>(TMeshAttachmentInfo::TAttachment const*, TMeshAttachmentInfo::TAttachment const*);
template void TArray<IInstancePtr<IPickup> >::Expand(int);
template void TArray<IInstancePtr<IPickup> >::Add<IInstancePtr<IPickup> const*>(IInstancePtr<IPickup> const*, IInstancePtr<IPickup> const*);
template TMeshAttachmentInfo::TAttachment* TArray<TMeshAttachmentInfo::TAttachment>::Allocate(int);
template IInstancePtr<IPickup>* TArray<IInstancePtr<IPickup> >::Allocate(int);
// FUNCTION: SHH 0x103df6c0 ??1?$IInstancePtr@UIInteractiveMeshTrigger@@@@QAE@XZ
template IInstancePtr<IInteractiveMeshTrigger>::~IInstancePtr();
// FUNCTION: SHH 0x103df960 ??1?$IInstancePtr@UIInteractiveMesh@@@@QAE@XZ
template IInstancePtr<IInteractiveMesh>::~IInstancePtr();
