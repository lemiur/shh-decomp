#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "StdHashString.h"
#include "StdContainerManager.h"
#include "StdDynArray.hpp"
#include "GMAttachment.h"

struct TGMAttachment;

// FUNCTION: SHH 0x10c0ab90 ?Clear@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QAEXXZ
// FUNCTION: SHH 0x10c0ace0 ?HashKey@?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10c0ae70 ?Free@?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEPAU?$THashNode@U?$TResource@UTMeshCapsuleInfo@@@@@@PAU2@@Z
// FUNCTION: SHH 0x10c0aef0 ??0?$TArray@PAUTGMAttachment@@@@QAE@XZ
// FUNCTION: SHH 0x10c0af70 ??1?$TArray@PAUTGMAttachment@@@@UAE@XZ
// FUNCTION: SHH 0x10c0b060 ?Clear@?$TArray@PAUTGMAttachment@@@@QAEXXZ
// FUNCTION: SHH 0x10c0b0e0 ?OnHeapSwitch@?$TArray@PAUTGMAttachment@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b120 ?OnHeapReset@?$TArray@PAUTGMAttachment@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b1e0 ?Remove@?$TArray@PAUTGMAttachment@@@@QAE_NH@Z
// FUNCTION: SHH 0x10c0b500 ??0?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAE@XZ
// FUNCTION: SHH 0x10c0b580 ??1?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAE@XZ
// FUNCTION: SHH 0x10c0b690 ?OnHeapSwitch@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b6d0 ?OnHeapReset@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEXXZ
// FUNCTION: SHH 0x10c0b7b0 ?Add@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEHABU?$TResource@UTMeshCapsuleInfo@@@@@Z
// FUNCTION: SHH 0x10c0b900 ??0?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10c0bbf0 ??$ClearAndDelete@U?$TArray@PAUTGMAttachment@@@@@@YAXAAU?$TArray@PAUTGMAttachment@@@@@Z
// FUNCTION: SHH 0x10c0bd10 ??_E?$TArray@PAUTGMAttachment@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0bd90 ??_E?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0be10 ?At@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEAAUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10c0bff0 ?At@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEAAU?$TResource@UTMeshCapsuleInfo@@@@H@Z
// FUNCTION: SHH 0x10c0c0e0 ?Expand@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10c0c180 ?MoveToNewBuffer@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@AAEXXZ
// FUNCTION: SHH 0x10c0c250 ?SetAllocLength@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10c0c470 ?Allocate@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@CAPAU?$TResource@UTMeshCapsuleInfo@@@@H@Z
// FUNCTION: SHH 0x10c0c4c0 ?Erase@?$TArray@U?$TResource@UTMeshCapsuleInfo@@@@@@QAEXPAU?$TResource@UTMeshCapsuleInfo@@@@0@Z
// FUNCTION: SHH 0x10c0c640 ??_E?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c0c680 ??1?$THashString@U?$TResource@UTMeshCapsuleInfo@@@@$0CF@@@UAE@XZ
// FUNCTION: SHH 0x10c0c740 ??1?$THashAllocator@U?$TResource@UTMeshCapsuleInfo@@@@@@QAE@XZ

template void THashString<TResource<TMeshCapsuleInfo>, 37>::Clear();
template unsigned int THashString<TResource<TMeshCapsuleInfo>, 37>::HashKey(char const*)const ;
template THashNode<TResource<TMeshCapsuleInfo> >* THashAllocator<TResource<TMeshCapsuleInfo> >::Free(THashNode<TResource<TMeshCapsuleInfo> >*);
template TArray<TGMAttachment*>::TArray();
template TArray<TGMAttachment*>::~TArray();
template void TArray<TGMAttachment*>::Clear();
template void TArray<TGMAttachment*>::OnHeapSwitch();
template void TArray<TGMAttachment*>::OnHeapReset();
template bool TArray<TGMAttachment*>::Remove(int);
template TArray<TResource<TMeshCapsuleInfo> >::TArray();
template TArray<TResource<TMeshCapsuleInfo> >::~TArray();
template void TArray<TResource<TMeshCapsuleInfo> >::OnHeapSwitch();
template void TArray<TResource<TMeshCapsuleInfo> >::OnHeapReset();
template int TArray<TResource<TMeshCapsuleInfo> >::Add(TResource<TMeshCapsuleInfo> const&);
template TArray<TMeshCapsuleInfo::TCapsule const*>::TArray();
template void ClearAndDelete<TArray<TGMAttachment*> >(TArray<TGMAttachment*>&);
template TMeshCapsuleInfo::TCapsule& TArray<TMeshCapsuleInfo::TCapsule>::At(int);
template TResource<TMeshCapsuleInfo>& TArray<TResource<TMeshCapsuleInfo> >::At(int);
template void TArray<TResource<TMeshCapsuleInfo> >::Expand(int);
template void TArray<TResource<TMeshCapsuleInfo> >::MoveToNewBuffer();
template void TArray<TResource<TMeshCapsuleInfo> >::SetAllocLength(int);
template TResource<TMeshCapsuleInfo>* TArray<TResource<TMeshCapsuleInfo> >::Allocate(int);
template void TArray<TResource<TMeshCapsuleInfo> >::Erase(TResource<TMeshCapsuleInfo>*, TResource<TMeshCapsuleInfo>*);
template THashString<TResource<TMeshCapsuleInfo>, 37>::~THashString();
template THashAllocator<TResource<TMeshCapsuleInfo> >::~THashAllocator();
