#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"

struct IPartnerManager;
struct IAIHint;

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
