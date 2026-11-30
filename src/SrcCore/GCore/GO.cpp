#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "GO.h"

struct TString;
struct IObject;
struct SaveState;
struct TScriptDef;

// FUNCTION: SHH 0x1021c9f0 ?Add@?$TArray@PAUTString@@@@QAEHABQAUTString@@@Z
// FUNCTION: SHH 0x1021cb50 ??0?$TArray@PAUIObject@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1021cc20 ?Pop@?$TArray@M@@QAEMXZ
// FUNCTION: SHH 0x1021cd10 ?Add@?$TArray@USaveState@@@@QAEHABUSaveState@@@Z
// FUNCTION: SHH 0x1021ce60 ??0?$TArray@PAUTScriptDef@@@@QAE@XZ
// FUNCTION: SHH 0x1021cee0 ?Pop@?$TArray@PAUTScriptDef@@@@QAEPAUTScriptDef@@XZ
// FUNCTION: SHH 0x1021cf40 ?Remove@?$TArray@PAUTString@@@@QAE_NH@Z
// FUNCTION: SHH 0x1021cfb0 ?Idx@?$TArray@PAUTString@@@@QBEHABQAUTString@@@Z
// FUNCTION: SHH 0x1021d010 ?Expand@?$TArray@PAUTString@@@@AAEXH@Z
// FUNCTION: SHH 0x1021d0b0 ?MoveToNewBuffer@?$TArray@PAUTString@@@@AAEXXZ
// FUNCTION: SHH 0x1021d160 ?At@?$TArray@PAUIObject@@@@QBEABQAUIObject@@H@Z
// FUNCTION: SHH 0x1021d250 ?Remove@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x1021d350 ?At@?$TArray@USaveState@@@@QAEAAUSaveState@@H@Z
// FUNCTION: SHH 0x1021d440 ?Erase@?$TArray@USaveState@@@@QAEXPAUSaveState@@0@Z
// FUNCTION: SHH 0x1021d540 ?Expand@?$TArray@USaveState@@@@AAEXH@Z
// FUNCTION: SHH 0x1021d5e0 ?MoveToNewBuffer@?$TArray@USaveState@@@@AAEXXZ
// FUNCTION: SHH 0x1021d7a0 ?Erase@?$TArray@PAUTString@@@@QAEXPAPAUTString@@0@Z
// FUNCTION: SHH 0x1021d880 ?SetAllocLength@?$TArray@PAUTString@@@@QAEXH@Z
// FUNCTION: SHH 0x1021da30 ?Allocate@?$TArray@PAUTString@@@@CAPAPAUTString@@H@Z
// FUNCTION: SHH 0x1021da80 ?SetAllocLength@?$TArray@USaveState@@@@QAEXH@Z
// FUNCTION: SHH 0x1021dca0 ?Allocate@?$TArray@USaveState@@@@CAPAUSaveState@@H@Z
// FUNCTION: SHH 0x1021dcf0 ??0?$TArray@USaveState@@@@QAE@XZ
// FUNCTION: SHH 0x1021dd70 ?OnHeapSwitch@?$TArray@USaveState@@@@UAEXXZ
// FUNCTION: SHH 0x1021ddb0 ?OnHeapReset@?$TArray@USaveState@@@@UAEXXZ
// FUNCTION: SHH 0x1021de90 ??_G?$TArray@USaveState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1021ded0 ??1?$TArray@USaveState@@@@UAE@XZ

template int TArray<TString*>::Add(TString* const&);
template TArray<IObject*>::TArray(TArray<IObject*> const&);
template float TArray<float>::Pop();
template int TArray<SaveState>::Add(SaveState const&);
template TArray<TScriptDef*>::TArray();
template TScriptDef* TArray<TScriptDef*>::Pop();
template bool TArray<TString*>::Remove(int);
template int TArray<TString*>::Idx(TString* const&)const ;
template void TArray<TString*>::Expand(int);
template void TArray<TString*>::MoveToNewBuffer();
template IObject* const& TArray<IObject*>::At(int)const ;
template bool TArray<IInstancePtr<IObject> >::Remove(int);
template SaveState& TArray<SaveState>::At(int);
template void TArray<SaveState>::Erase(SaveState*, SaveState*);
template void TArray<SaveState>::Expand(int);
template void TArray<SaveState>::MoveToNewBuffer();
template void TArray<TString*>::Erase(TString**, TString**);
template void TArray<TString*>::SetAllocLength(int);
template TString** TArray<TString*>::Allocate(int);
template void TArray<SaveState>::SetAllocLength(int);
template SaveState* TArray<SaveState>::Allocate(int);
template TArray<SaveState>::TArray();
template void TArray<SaveState>::OnHeapSwitch();
template void TArray<SaveState>::OnHeapReset();
template TArray<SaveState>::~TArray();
