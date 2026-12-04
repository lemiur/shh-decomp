#include "StdDynArray.hpp"
#include "GameUI.h"












































































TMessage::TMessage(const char* pMessage) // FUNCTION: SHH 0x1020aa70
{
	StrNCpy(message, pMessage, sizeof(message) - 1);
	treatAsGameplayText = false;
}
TMessage::~TMessage() // FUNCTION: SHH 0x1020aaf0
{
}


// FUNCTION: SHH 0x10210650 ??1?$TArray@PAUTMessage@@@@UAE@XZ
// FUNCTION: SHH 0x10210740 ?Clear@?$TArray@PAUTMessage@@@@QAEXXZ
// FUNCTION: SHH 0x102107c0 ?OnHeapSwitch@?$TArray@PAUTMessage@@@@UAEXXZ
// FUNCTION: SHH 0x10210800 ?OnHeapReset@?$TArray@PAUTMessage@@@@UAEXXZ
// FUNCTION: SHH 0x102108c0 ?Add@?$TArray@PAUTMessage@@@@QAEHABQAUTMessage@@@Z
// FUNCTION: SHH 0x10210a20 ??_E?$TArray@PAUTMessage@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10210a60 ?At@?$TArray@PAUTString@@@@QAEAAPAUTString@@H@Z
// FUNCTION: SHH 0x10210c40 ?At@?$TArray@PAUTMessage@@@@QAEAAPAUTMessage@@H@Z
// FUNCTION: SHH 0x10210d30 ?Expand@?$TArray@PAUTMessage@@@@AAEXH@Z
// FUNCTION: SHH 0x10210dd0 ?MoveToNewBuffer@?$TArray@PAUTMessage@@@@AAEXXZ
// FUNCTION: SHH 0x10210e80 ?SetAllocLength@?$TArray@PAUTMessage@@@@QAEXH@Z
// FUNCTION: SHH 0x10211030 ?Allocate@?$TArray@PAUTMessage@@@@CAPAPAUTMessage@@H@Z
// FUNCTION: SHH 0x10211080 ?Erase@?$TArray@PAUTMessage@@@@QAEXPAPAUTMessage@@0@Z

template TArray<TMessage*>::~TArray();
template void TArray<TMessage*>::Clear();
template void TArray<TMessage*>::OnHeapSwitch();
template void TArray<TMessage*>::OnHeapReset();
template int TArray<TMessage*>::Add(TMessage* const&);
template TString*& TArray<TString*>::At(int);
template TMessage*& TArray<TMessage*>::At(int);
template void TArray<TMessage*>::Expand(int);
template void TArray<TMessage*>::MoveToNewBuffer();
template void TArray<TMessage*>::SetAllocLength(int);
template TMessage** TArray<TMessage*>::Allocate(int);
template void TArray<TMessage*>::Erase(TMessage**, TMessage**);

#include "TargetFinder.h"
// FUNCTION: SHH 0x10210b50 ?At@?$TArray@UTGTargetProspect@@@@QBEABUTGTargetProspect@@H@Z
template TGTargetProspect const& TArray<TGTargetProspect>::At(int)const ;
