#include "DialogueInput.h"
#include "GOTypes.h"
#include "StdSequenceOptimizers.hpp"
#include "StdDynArray.hpp"
#include "IAnimatedMesh.h"
#include "StdRTTI.h"

struct IObject;
struct IDialogCondition;
struct ICharacter;
struct TDialogueLine;
struct TRTTI;
struct IPickup;

// FUNCTION: SHH 0x10133990 ??0?$TArray@PAUIObject@@@@QAE@XZ
// FUNCTION: SHH 0x10133a10 ??1?$TArray@PAUIObject@@@@UAE@XZ
// FUNCTION: SHH 0x10133b00 ?Reset@?$TArray@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x10133bb0 ?OnHeapSwitch@?$TArray@PAUIObject@@@@UAEXXZ
// FUNCTION: SHH 0x10133bf0 ?OnHeapReset@?$TArray@PAUIObject@@@@UAEXXZ
// FUNCTION: SHH 0x10138170 ??1?$TArray@PAUIDialogCondition@@@@UAE@XZ
// FUNCTION: SHH 0x10138260 ?Clear@?$TArray@PAUIDialogCondition@@@@QAEXXZ
// FUNCTION: SHH 0x101382e0 ?OnHeapSwitch@?$TArray@PAUIDialogCondition@@@@UAEXXZ
// FUNCTION: SHH 0x10138320 ?OnHeapReset@?$TArray@PAUIDialogCondition@@@@UAEXXZ
// FUNCTION: SHH 0x101383e0 ?Remove@?$TArray@PAUIDialogCondition@@@@QAE_NH@Z
// FUNCTION: SHH 0x10138610 ?Clear@?$TArray@PBD@@QAEXXZ
// FUNCTION: SHH 0x10138690 ??0?$TArray@PAUICharacter@@@@QAE@XZ
// FUNCTION: SHH 0x10138710 ??1?$TArray@PAUICharacter@@@@UAE@XZ
// FUNCTION: SHH 0x10138800 ?OnHeapSwitch@?$TArray@PAUICharacter@@@@UAEXXZ
// FUNCTION: SHH 0x10138840 ?OnHeapReset@?$TArray@PAUICharacter@@@@UAEXXZ
// FUNCTION: SHH 0x10138900 ?Add@?$TArray@PAUICharacter@@@@QAEHABQAUICharacter@@@Z
// FUNCTION: SHH 0x10138e70 ??1?$TArray@PAUTDialogueLine@@@@UAE@XZ
// FUNCTION: SHH 0x10138f60 ?OnHeapSwitch@?$TArray@PAUTDialogueLine@@@@UAEXXZ
// FUNCTION: SHH 0x10138fa0 ?OnHeapReset@?$TArray@PAUTDialogueLine@@@@UAEXXZ
// FUNCTION: SHH 0x10139060 ?Add@?$TArray@PAUTDialogueLine@@@@QAEHABQAUTDialogueLine@@@Z
// FUNCTION: SHH 0x101391c0 ??$rtti_cast@UIAnimatedMesh@@@@YAPAUIAnimatedMesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1013a5e0 ??_G?$TArray@PAUIObject@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013aaa0 ??_E?$TArray@PAUIDialogCondition@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013ab50 ??_E?$TArray@PAUICharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013abd0 ??_E?$TArray@PAUTDialogueLine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1013ae20 ?At@?$TArray@I@@QBEABIH@Z
// FUNCTION: SHH 0x1013af10 ??$Add@PBQAUIObject@@@?$TArray@PAUIObject@@@@QAEXPBQAUIObject@@0@Z
// FUNCTION: SHH 0x1013db20 ?At@?$TArray@PAUIDialogCondition@@@@QAEAAPAUIDialogCondition@@H@Z
// FUNCTION: SHH 0x1013dc10 ?Erase@?$TArray@PAUIDialogCondition@@@@QAEXPAPAUIDialogCondition@@0@Z
// FUNCTION: SHH 0x1013de10 ?At@?$TArray@PAUIPickup@@@@QBEABQAUIPickup@@H@Z
// FUNCTION: SHH 0x1013df00 ??0?$TArray@PAUICharacter@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1013dfd0 ?At@?$TArray@PAUICharacter@@@@QAEAAPAUICharacter@@H@Z
// FUNCTION: SHH 0x1013e0c0 ?Expand@?$TArray@PAUICharacter@@@@AAEXH@Z
// FUNCTION: SHH 0x1013e160 ?MoveToNewBuffer@?$TArray@PAUICharacter@@@@AAEXXZ
// FUNCTION: SHH 0x1013e490 ?At@?$TArray@PAUTDialogueLine@@@@QAEAAPAUTDialogueLine@@H@Z
// FUNCTION: SHH 0x1013e580 ?Expand@?$TArray@PAUTDialogueLine@@@@AAEXH@Z
// FUNCTION: SHH 0x1013e620 ?MoveToNewBuffer@?$TArray@PAUTDialogueLine@@@@AAEXXZ
// FUNCTION: SHH 0x10141550 ?SetAllocLength@?$TArray@PAUICharacter@@@@QAEXH@Z
// FUNCTION: SHH 0x10141700 ?Allocate@?$TArray@PAUICharacter@@@@CAPAPAUICharacter@@H@Z
// FUNCTION: SHH 0x101419f0 ?SetAllocLength@?$TArray@PAUTDialogueLine@@@@QAEXH@Z
// FUNCTION: SHH 0x10141ba0 ?Allocate@?$TArray@PAUTDialogueLine@@@@CAPAPAUTDialogueLine@@H@Z
// FUNCTION: SHH 0x10143310 ?Erase@?$TArray@PAUICharacter@@@@QAEXPAPAUICharacter@@0@Z
// FUNCTION: SHH 0x101433f0 ??$Add@PBQAUICharacter@@@?$TArray@PAUICharacter@@@@QAEXPBQAUICharacter@@0@Z
// FUNCTION: SHH 0x10143530 ?Erase@?$TArray@PAUTDialogueLine@@@@QAEXPAPAUTDialogueLine@@0@Z
// FUNCTION: SHH 0x10144eb0 ?Reset@?$TArray@PAUICharacter@@@@QAEXXZ

template TArray<IObject*>::TArray();
template TArray<IObject*>::~TArray();
template void TArray<IObject*>::Reset();
template void TArray<IObject*>::OnHeapSwitch();
template void TArray<IObject*>::OnHeapReset();
template TArray<IDialogCondition*>::~TArray();
template void TArray<IDialogCondition*>::Clear();
template void TArray<IDialogCondition*>::OnHeapSwitch();
template void TArray<IDialogCondition*>::OnHeapReset();
template bool TArray<IDialogCondition*>::Remove(int);
template void TArray<char const*>::Clear();
template TArray<ICharacter*>::TArray();
template TArray<ICharacter*>::~TArray();
template void TArray<ICharacter*>::OnHeapSwitch();
template void TArray<ICharacter*>::OnHeapReset();
template int TArray<ICharacter*>::Add(ICharacter* const&);
template TArray<TDialogueLine*>::~TArray();
template void TArray<TDialogueLine*>::OnHeapSwitch();
template void TArray<TDialogueLine*>::OnHeapReset();
template int TArray<TDialogueLine*>::Add(TDialogueLine* const&);
template IAnimatedMesh* rtti_cast<IAnimatedMesh>(TRTTI*);
template unsigned int const& TArray<unsigned int>::At(int)const ;
template void TArray<IObject*>::Add<IObject* const*>(IObject* const*, IObject* const*);
template IDialogCondition*& TArray<IDialogCondition*>::At(int);
template void TArray<IDialogCondition*>::Erase(IDialogCondition**, IDialogCondition**);
template IPickup* const& TArray<IPickup*>::At(int)const ;
template TArray<ICharacter*>::TArray(TArray<ICharacter*> const&);
template ICharacter*& TArray<ICharacter*>::At(int);
template void TArray<ICharacter*>::Expand(int);
template void TArray<ICharacter*>::MoveToNewBuffer();
template TDialogueLine*& TArray<TDialogueLine*>::At(int);
template void TArray<TDialogueLine*>::Expand(int);
template void TArray<TDialogueLine*>::MoveToNewBuffer();
template void TArray<ICharacter*>::SetAllocLength(int);
template ICharacter** TArray<ICharacter*>::Allocate(int);
template void TArray<TDialogueLine*>::SetAllocLength(int);
template TDialogueLine** TArray<TDialogueLine*>::Allocate(int);
template void TArray<ICharacter*>::Erase(ICharacter**, ICharacter**);
template void TArray<ICharacter*>::Add<ICharacter* const*>(ICharacter* const*, ICharacter* const*);
template void TArray<TDialogueLine*>::Erase(TDialogueLine**, TDialogueLine**);
template void TArray<ICharacter*>::Reset();
// FUNCTION: SHH 0x10133cb0 ?Add@?$TArray@PAUIObject@@@@QAEXABU1@@Z
template void TArray<IObject*>::Add(TArray<IObject*> const&);
// FUNCTION: SHH 0x101414c0 ?Add@?$TArray@PAUICharacter@@@@QAEXABU1@@Z
template void TArray<ICharacter*>::Add(TArray<ICharacter*> const&);
// FUNCTION: SHH 0x101443e0 ??4?$TArray@PAUICharacter@@@@QAEAAU0@ABU0@@Z
template TArray<ICharacter*>& TArray<ICharacter*>::operator=(TArray<ICharacter*> const&);

// FUNCTION: SHH 0x101357f0 ??1?$TArray@UTTalker@@@@UAE@XZ
template TArray<TTalker>::~TArray();
// FUNCTION: SHH 0x10135900 ?Reset@?$TArray@UTTalker@@@@QAEXXZ
template void TArray<TTalker>::Reset();
// FUNCTION: SHH 0x101359d0 ?OnHeapSwitch@?$TArray@UTTalker@@@@UAEXXZ
template void TArray<TTalker>::OnHeapSwitch();
// FUNCTION: SHH 0x10135a10 ?OnHeapReset@?$TArray@UTTalker@@@@UAEXXZ
template void TArray<TTalker>::OnHeapReset();
// FUNCTION: SHH 0x10138450 ?Add@?$TArray@UTColorString@@@@QAEHABUTColorString@@@Z
template int TArray<TColorString>::Add(TColorString const&);
// FUNCTION: SHH 0x1013dcf0 ?Expand@?$TArray@UTColorString@@@@AAEXH@Z
template void TArray<TColorString>::Expand(int);
// FUNCTION: SHH 0x1013dd90 ?MoveToNewBuffer@?$TArray@UTColorString@@@@AAEXXZ
template void TArray<TColorString>::MoveToNewBuffer();
// FUNCTION: SHH 0x10141240 ?SetAllocLength@?$TArray@UTColorString@@@@QAEXH@Z
template void TArray<TColorString>::SetAllocLength(int);
// FUNCTION: SHH 0x101413b0 ?Allocate@?$TArray@UTColorString@@@@CAPAUTColorString@@H@Z
template TColorString* TArray<TColorString>::Allocate(int);
// FUNCTION: SHH 0x10143190 ?Erase@?$TArray@UTColorString@@@@QAEXPAUTColorString@@0@Z
template void TArray<TColorString>::Erase(TColorString*, TColorString*);
// FUNCTION: SHH 0x101432a0 ??$Destroy@PAUTColorString@@@opt@@YAXPAUTColorString@@0@Z
template void opt::Destroy<TColorString*>(TColorString*, TColorString*);
// FUNCTION: SHH 0x1013a7a0 ??_E?$TArray@UTTalker@@@@UAEPAXI@Z

// Compiler-generated functions
// FUNCTION: SHH 0x10133230 ??1TColorString@@QAE@XZ
// FUNCTION: SHH 0x1013aae0 ??0TColorString@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10141400 ??$UninitializedCopy@PAUTColorString@@PAU1@@opt@@YAXPAUTColorString@@00@Z
// FUNCTION: SHH 0x10144310 ??$MoveOpt@PAUTColorString@@PAU1@@detail@opt@@YAXPAUTColorString@@00U?$IsPODTag@$0A@@01@@Z
