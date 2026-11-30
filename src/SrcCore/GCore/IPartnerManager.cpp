#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IPartnerManager.h"
#include "StdSequenceOptimizers.hpp"

struct IPartnerManager;
struct IAIHint;
struct TPartnerCheckpointInfo;

// FUNCTION: SHH 0x106cdf40 ?Add@?$TArray@PAUIPartnerManager@@@@QAEHABQAUIPartnerManager@@@Z
// FUNCTION: SHH 0x106ce0a0 ?Remove@?$TArray@PAUIPartnerManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x106ce110 ?FindItem@?$TArray@PAUIPartnerManager@@@@QBE_NABQAUIPartnerManager@@AAH@Z
// FUNCTION: SHH 0x106ce3d0 ?Erase@?$TArray@PAUIPartnerManager@@@@QAEXPAPAUIPartnerManager@@0@Z
// FUNCTION: SHH 0x106ce4b0 ?Expand@?$TArray@PAUIPartnerManager@@@@AAEXH@Z
// FUNCTION: SHH 0x106ce550 ?MoveToNewBuffer@?$TArray@PAUIPartnerManager@@@@AAEXXZ
// FUNCTION: SHH 0x106cf860 ?SetAllocLength@?$TArray@PAUIPartnerManager@@@@QAEXH@Z
// FUNCTION: SHH 0x106cfa10 ?Allocate@?$TArray@PAUIPartnerManager@@@@CAPAPAUIPartnerManager@@H@Z
// FUNCTION: SHH 0x106d03a0 ??0?$TArray@PAUIPartnerManager@@@@QAE@XZ
// FUNCTION: SHH 0x106d0420 ?OnHeapSwitch@?$TArray@PAUIPartnerManager@@@@UAEXXZ
// FUNCTION: SHH 0x106d0460 ?OnHeapReset@?$TArray@PAUIPartnerManager@@@@UAEXXZ
// FUNCTION: SHH 0x106d0520 ??_E?$TArray@PAUIPartnerManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106d0560 ??1?$TArray@PAUIPartnerManager@@@@UAE@XZ

template int TArray<IPartnerManager*>::Add(IPartnerManager* const&);
template bool TArray<IPartnerManager*>::Remove(int);
template bool TArray<IPartnerManager*>::FindItem(IPartnerManager* const&, int&)const ;
template void TArray<IPartnerManager*>::Erase(IPartnerManager**, IPartnerManager**);
template void TArray<IPartnerManager*>::Expand(int);
template void TArray<IPartnerManager*>::MoveToNewBuffer();
template void TArray<IPartnerManager*>::SetAllocLength(int);
template IPartnerManager** TArray<IPartnerManager*>::Allocate(int);
template TArray<IPartnerManager*>::TArray();
template void TArray<IPartnerManager*>::OnHeapSwitch();
template void TArray<IPartnerManager*>::OnHeapReset();
template TArray<IPartnerManager*>::~TArray();
// FUNCTION: SHH 0x106ce600 ?At@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QBEABU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint> const& TArray<IInstancePtr<IAIHint> >::At(int)const ;
// FUNCTION: SHH 0x106cdcb0 ??0?$TArray@UTPartnerCheckpointInfo@@@@QAE@XZ
template TArray<TPartnerCheckpointInfo>::TArray();
// FUNCTION: SHH 0x106cdd30 ??1?$TArray@UTPartnerCheckpointInfo@@@@UAE@XZ
template TArray<TPartnerCheckpointInfo>::~TArray();
// FUNCTION: SHH 0x106cde30 ?OnHeapSwitch@?$TArray@UTPartnerCheckpointInfo@@@@UAEXXZ
template void TArray<TPartnerCheckpointInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x106cde70 ?OnHeapReset@?$TArray@UTPartnerCheckpointInfo@@@@UAEXXZ
template void TArray<TPartnerCheckpointInfo>::OnHeapReset();
// FUNCTION: SHH 0x106ce280 ?At@?$TArray@UTPartnerCheckpointInfo@@@@QAEAAUTPartnerCheckpointInfo@@H@Z
template TPartnerCheckpointInfo& TArray<TPartnerCheckpointInfo>::At(int);
// FUNCTION: SHH 0x106ce370 ??$Destroy@PAUTPartnerCheckpointInfo@@@opt@@YAXPAUTPartnerCheckpointInfo@@0@Z
template void opt::Destroy<TPartnerCheckpointInfo*>(TPartnerCheckpointInfo*, TPartnerCheckpointInfo*);
// FUNCTION: SHH 0x106cf7f0 ?Remove@?$TArray@UTPartnerCheckpointInfo@@@@QAE_NH@Z
template bool TArray<TPartnerCheckpointInfo>::Remove(int);
// FUNCTION: SHH 0x106cfad0 ?Erase@?$TArray@UTPartnerCheckpointInfo@@@@QAEXPAUTPartnerCheckpointInfo@@0@Z
template void TArray<TPartnerCheckpointInfo>::Erase(TPartnerCheckpointInfo*, TPartnerCheckpointInfo*);
// FUNCTION: SHH 0x106cfbb0 ?Expand@?$TArray@UTPartnerCheckpointInfo@@@@AAEXH@Z
template void TArray<TPartnerCheckpointInfo>::Expand(int);
// FUNCTION: SHH 0x106cff00 ?Allocate@?$TArray@UTPartnerCheckpointInfo@@@@CAPAUTPartnerCheckpointInfo@@H@Z
template TPartnerCheckpointInfo* TArray<TPartnerCheckpointInfo>::Allocate(int);
// FUNCTION: SHH 0x106ce240 ??_E?$TArray@UTPartnerCheckpointInfo@@@@UAEPAXI@Z
