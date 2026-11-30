#include "StdDynArray.hpp"
#include "IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "SHV_DialogueTreeSystem.h"

struct TDialogueTreeTrigger;
struct TDialogueTreeResponse;
struct TDialogueTreeTopic;
struct TDialogueTreeConversation;
struct TDialogueTreeVariableListener;
struct ICharacterSilentHill;
struct IDialogueTreePoint;

// FUNCTION: SHH 0x10d488b0 ??0?$TArray@PAUTDialogueTreeTrigger@@@@QAE@XZ
// FUNCTION: SHH 0x10d48930 ??1?$TArray@PAUTDialogueTreeTrigger@@@@UAE@XZ
// FUNCTION: SHH 0x10d48a20 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x10d48a60 ?OnHeapReset@?$TArray@PAUTDialogueTreeTrigger@@@@UAEXXZ
// FUNCTION: SHH 0x10d48b20 ??0?$TArray@PAUTDialogueTreeResponse@@@@QAE@XZ
// FUNCTION: SHH 0x10d48ba0 ??1?$TArray@PAUTDialogueTreeResponse@@@@UAE@XZ
// FUNCTION: SHH 0x10d48c90 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ
// FUNCTION: SHH 0x10d48cd0 ?OnHeapReset@?$TArray@PAUTDialogueTreeResponse@@@@UAEXXZ
// FUNCTION: SHH 0x10d48d90 ??0?$TArray@PAUTDialogueTreeTopic@@@@QAE@XZ
// FUNCTION: SHH 0x10d48e10 ??1?$TArray@PAUTDialogueTreeTopic@@@@UAE@XZ
// FUNCTION: SHH 0x10d48f00 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ
// FUNCTION: SHH 0x10d48f40 ?OnHeapReset@?$TArray@PAUTDialogueTreeTopic@@@@UAEXXZ
// FUNCTION: SHH 0x10d49000 ??0?$TArray@PAUTDialogueTreeConversation@@@@QAE@XZ
// FUNCTION: SHH 0x10d49080 ??1?$TArray@PAUTDialogueTreeConversation@@@@UAE@XZ
// FUNCTION: SHH 0x10d49170 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ
// FUNCTION: SHH 0x10d491b0 ?OnHeapReset@?$TArray@PAUTDialogueTreeConversation@@@@UAEXXZ
// FUNCTION: SHH 0x10d49270 ??0?$TArray@PAUTDialogueTreeVariableListener@@@@QAE@XZ
// FUNCTION: SHH 0x10d492f0 ??1?$TArray@PAUTDialogueTreeVariableListener@@@@UAE@XZ
// FUNCTION: SHH 0x10d493e0 ?OnHeapSwitch@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ
// FUNCTION: SHH 0x10d49420 ?OnHeapReset@?$TArray@PAUTDialogueTreeVariableListener@@@@UAEXXZ
// FUNCTION: SHH 0x10d494e0 ??1?$IInstancePtr@UIEntity@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b330 ??0?$TArray@PAUICharacterSilentHill@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b3b0 ??1?$TArray@PAUICharacterSilentHill@@@@UAE@XZ
// FUNCTION: SHH 0x10d4b4a0 ?OnHeapSwitch@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b4e0 ?OnHeapReset@?$TArray@PAUICharacterSilentHill@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b5a0 ?Add@?$TArray@PAUICharacterSilentHill@@@@QAEHABQAUICharacterSilentHill@@@Z
// FUNCTION: SHH 0x10d4b700 ?Remove@?$TArray@PAUICharacterSilentHill@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d4b770 ??0?$TArray@PAUIDialogueTreePoint@@@@QAE@XZ
// FUNCTION: SHH 0x10d4b7f0 ??1?$TArray@PAUIDialogueTreePoint@@@@UAE@XZ
// FUNCTION: SHH 0x10d4b8e0 ?OnHeapSwitch@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b920 ?OnHeapReset@?$TArray@PAUIDialogueTreePoint@@@@UAEXXZ
// FUNCTION: SHH 0x10d4b9e0 ?Add@?$TArray@PAUIDialogueTreePoint@@@@QAEHABQAUIDialogueTreePoint@@@Z
// FUNCTION: SHH 0x10d4bb40 ?Remove@?$TArray@PAUIDialogueTreePoint@@@@QAE_NH@Z
// FUNCTION: SHH 0x10d4bc20 ??_G?$TArray@PAUTDialogueTreeTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bc60 ??_E?$TArray@PAUTDialogueTreeResponse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bca0 ??_G?$TArray@PAUTDialogueTreeTopic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bce0 ??_E?$TArray@PAUTDialogueTreeConversation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bd20 ??_G?$TArray@PAUTDialogueTreeVariableListener@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bda0 ??_G?$TArray@PAUICharacterSilentHill@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4bde0 ??_G?$TArray@PAUIDialogueTreePoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d4be20 ?Clear@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXXZ
// FUNCTION: SHH 0x10d4bea0 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QAEAAPAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d4bf90 ?At@?$TArray@PAUTDialogueTreeTrigger@@@@QBEABQAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d4c080 ?Clear@?$TArray@PAUTDialogueTreeResponse@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c100 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QAEAAPAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d4c1f0 ?At@?$TArray@PAUTDialogueTreeResponse@@@@QBEABQAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d4c2e0 ?Clear@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c360 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QAEAAPAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d4c450 ?At@?$TArray@PAUTDialogueTreeTopic@@@@QBEABQAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d4c540 ?Clear@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c5c0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QAEAAPAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d4c6b0 ?At@?$TArray@PAUTDialogueTreeConversation@@@@QBEABQAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d4c7a0 ?Clear@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ
// FUNCTION: SHH 0x10d4c820 ?At@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAPAUTDialogueTreeVariableListener@@H@Z
// FUNCTION: SHH 0x10d4cf40 ?Add@?$TArray@PAUTDialogueTreeResponse@@@@QAEHABQAUTDialogueTreeResponse@@@Z
// FUNCTION: SHH 0x10d4d7b0 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEHABQAUTDialogueTreeTopic@@@Z
// FUNCTION: SHH 0x10d4f1c0 ?At@?$TArray@PAUICharacterSilentHill@@@@QAEAAPAUICharacterSilentHill@@H@Z
// FUNCTION: SHH 0x10d4f2b0 ?Erase@?$TArray@PAUICharacterSilentHill@@@@QAEXPAPAUICharacterSilentHill@@0@Z
// FUNCTION: SHH 0x10d4f390 ?Expand@?$TArray@PAUICharacterSilentHill@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4f430 ?MoveToNewBuffer@?$TArray@PAUICharacterSilentHill@@@@AAEXXZ
// FUNCTION: SHH 0x10d4f4e0 ?At@?$TArray@PAUIDialogueTreePoint@@@@QAEAAPAUIDialogueTreePoint@@H@Z
// FUNCTION: SHH 0x10d4f5d0 ?Erase@?$TArray@PAUIDialogueTreePoint@@@@QAEXPAPAUIDialogueTreePoint@@0@Z
// FUNCTION: SHH 0x10d4f6b0 ?Expand@?$TArray@PAUIDialogueTreePoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4f750 ?MoveToNewBuffer@?$TArray@PAUIDialogueTreePoint@@@@AAEXXZ
// FUNCTION: SHH 0x10d4fa90 ?Reset@?$TArray@PAUTDialogueTreeTopic@@@@QAEXXZ
// FUNCTION: SHH 0x10d4fbd0 ?Erase@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPAPAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH 0x10d4fcb0 ?Add@?$TArray@PAUTDialogueTreeTrigger@@@@QAEHABQAUTDialogueTreeTrigger@@@Z
// FUNCTION: SHH 0x10d4fe10 ?Expand@?$TArray@PAUTDialogueTreeResponse@@@@AAEXH@Z
// FUNCTION: SHH 0x10d4feb0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeResponse@@@@AAEXXZ
// FUNCTION: SHH 0x10d4ff60 ?Expand@?$TArray@PAUTDialogueTreeTopic@@@@AAEXH@Z
// FUNCTION: SHH 0x10d50000 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTopic@@@@AAEXXZ
// FUNCTION: SHH 0x10d500b0 ??$Add@PBQAUTDialogueTreeTopic@@@?$TArray@PAUTDialogueTreeTopic@@@@QAEXPBQAUTDialogueTreeTopic@@0@Z
// FUNCTION: SHH 0x10d501d0 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEHABQAUTDialogueTreeConversation@@@Z
// FUNCTION: SHH 0x10d50410 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEHABQAUTDialogueTreeVariableListener@@@Z
// FUNCTION: SHH 0x10d50c20 ?SetAllocLength@?$TArray@PAUICharacterSilentHill@@@@QAEXH@Z
// FUNCTION: SHH 0x10d50dd0 ?Allocate@?$TArray@PAUICharacterSilentHill@@@@CAPAPAUICharacterSilentHill@@H@Z
// FUNCTION: SHH 0x10d50e20 ?SetAllocLength@?$TArray@PAUIDialogueTreePoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10d50fd0 ?Allocate@?$TArray@PAUIDialogueTreePoint@@@@CAPAPAUIDialogueTreePoint@@H@Z
// FUNCTION: SHH 0x10d51020 ?Expand@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXH@Z
// FUNCTION: SHH 0x10d510c0 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeTrigger@@@@AAEXXZ
// FUNCTION: SHH 0x10d51170 ?SetAllocLength@?$TArray@PAUTDialogueTreeResponse@@@@QAEXH@Z
// FUNCTION: SHH 0x10d51320 ?Erase@?$TArray@PAUTDialogueTreeResponse@@@@QAEXPAPAUTDialogueTreeResponse@@0@Z
// FUNCTION: SHH 0x10d51400 ?Allocate@?$TArray@PAUTDialogueTreeResponse@@@@CAPAPAUTDialogueTreeResponse@@H@Z
// FUNCTION: SHH 0x10d51450 ?SetAllocLength@?$TArray@PAUTDialogueTreeTopic@@@@QAEXH@Z
// FUNCTION: SHH 0x10d51600 ?Allocate@?$TArray@PAUTDialogueTreeTopic@@@@CAPAPAUTDialogueTreeTopic@@H@Z
// FUNCTION: SHH 0x10d51650 ?Reset@?$TArray@PAUTDialogueTreeConversation@@@@QAEXXZ
// FUNCTION: SHH 0x10d51790 ?Erase@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPAPAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH 0x10d51870 ?Expand@?$TArray@PAUTDialogueTreeConversation@@@@AAEXH@Z
// FUNCTION: SHH 0x10d51910 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeConversation@@@@AAEXXZ
// FUNCTION: SHH 0x10d519c0 ?Reset@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXXZ
// FUNCTION: SHH 0x10d51b00 ?Erase@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPAPAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH 0x10d51be0 ?Expand@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXH@Z
// FUNCTION: SHH 0x10d51c80 ?MoveToNewBuffer@?$TArray@PAUTDialogueTreeVariableListener@@@@AAEXXZ
// FUNCTION: SHH 0x10d520e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXH@Z
// FUNCTION: SHH 0x10d52290 ?Allocate@?$TArray@PAUTDialogueTreeTrigger@@@@CAPAPAUTDialogueTreeTrigger@@H@Z
// FUNCTION: SHH 0x10d522e0 ?SetAllocLength@?$TArray@PAUTDialogueTreeConversation@@@@QAEXH@Z
// FUNCTION: SHH 0x10d52490 ?Allocate@?$TArray@PAUTDialogueTreeConversation@@@@CAPAPAUTDialogueTreeConversation@@H@Z
// FUNCTION: SHH 0x10d524e0 ??$Add@PBQAUTDialogueTreeConversation@@@?$TArray@PAUTDialogueTreeConversation@@@@QAEXPBQAUTDialogueTreeConversation@@0@Z
// FUNCTION: SHH 0x10d52520 ?SetAllocLength@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXH@Z
// FUNCTION: SHH 0x10d526d0 ?Allocate@?$TArray@PAUTDialogueTreeVariableListener@@@@CAPAPAUTDialogueTreeVariableListener@@H@Z
// FUNCTION: SHH 0x10d52720 ??$Add@PBQAUTDialogueTreeVariableListener@@@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXPBQAUTDialogueTreeVariableListener@@0@Z
// FUNCTION: SHH 0x10d52aa0 ?Erase@?$TArray@PAUTDialogueTreeTrigger@@@@QAEXPAPAUTDialogueTreeTrigger@@0@Z

template TArray<TDialogueTreeTrigger*>::TArray();
template TArray<TDialogueTreeTrigger*>::~TArray();
template void TArray<TDialogueTreeTrigger*>::OnHeapSwitch();
template void TArray<TDialogueTreeTrigger*>::OnHeapReset();
template TArray<TDialogueTreeResponse*>::TArray();
template TArray<TDialogueTreeResponse*>::~TArray();
template void TArray<TDialogueTreeResponse*>::OnHeapSwitch();
template void TArray<TDialogueTreeResponse*>::OnHeapReset();
template TArray<TDialogueTreeTopic*>::TArray();
template TArray<TDialogueTreeTopic*>::~TArray();
template void TArray<TDialogueTreeTopic*>::OnHeapSwitch();
template void TArray<TDialogueTreeTopic*>::OnHeapReset();
template TArray<TDialogueTreeConversation*>::TArray();
template TArray<TDialogueTreeConversation*>::~TArray();
template void TArray<TDialogueTreeConversation*>::OnHeapSwitch();
template void TArray<TDialogueTreeConversation*>::OnHeapReset();
template TArray<TDialogueTreeVariableListener*>::TArray();
template TArray<TDialogueTreeVariableListener*>::~TArray();
template void TArray<TDialogueTreeVariableListener*>::OnHeapSwitch();
template void TArray<TDialogueTreeVariableListener*>::OnHeapReset();
template IInstancePtr<IEntity>::~IInstancePtr();
template TArray<ICharacterSilentHill*>::TArray();
template TArray<ICharacterSilentHill*>::~TArray();
template void TArray<ICharacterSilentHill*>::OnHeapSwitch();
template void TArray<ICharacterSilentHill*>::OnHeapReset();
template int TArray<ICharacterSilentHill*>::Add(ICharacterSilentHill* const&);
template bool TArray<ICharacterSilentHill*>::Remove(int);
template TArray<IDialogueTreePoint*>::TArray();
template TArray<IDialogueTreePoint*>::~TArray();
template void TArray<IDialogueTreePoint*>::OnHeapSwitch();
template void TArray<IDialogueTreePoint*>::OnHeapReset();
template int TArray<IDialogueTreePoint*>::Add(IDialogueTreePoint* const&);
template bool TArray<IDialogueTreePoint*>::Remove(int);
template void TArray<TDialogueTreeTrigger*>::Clear();
template TDialogueTreeTrigger*& TArray<TDialogueTreeTrigger*>::At(int);
template TDialogueTreeTrigger* const& TArray<TDialogueTreeTrigger*>::At(int)const ;
template void TArray<TDialogueTreeResponse*>::Clear();
template TDialogueTreeResponse*& TArray<TDialogueTreeResponse*>::At(int);
template TDialogueTreeResponse* const& TArray<TDialogueTreeResponse*>::At(int)const ;
template void TArray<TDialogueTreeTopic*>::Clear();
template TDialogueTreeTopic*& TArray<TDialogueTreeTopic*>::At(int);
template TDialogueTreeTopic* const& TArray<TDialogueTreeTopic*>::At(int)const ;
template void TArray<TDialogueTreeConversation*>::Clear();
template TDialogueTreeConversation*& TArray<TDialogueTreeConversation*>::At(int);
template TDialogueTreeConversation* const& TArray<TDialogueTreeConversation*>::At(int)const ;
template void TArray<TDialogueTreeVariableListener*>::Clear();
template TDialogueTreeVariableListener*& TArray<TDialogueTreeVariableListener*>::At(int);
template int TArray<TDialogueTreeResponse*>::Add(TDialogueTreeResponse* const&);
template int TArray<TDialogueTreeTopic*>::Add(TDialogueTreeTopic* const&);
template ICharacterSilentHill*& TArray<ICharacterSilentHill*>::At(int);
template void TArray<ICharacterSilentHill*>::Erase(ICharacterSilentHill**, ICharacterSilentHill**);
template void TArray<ICharacterSilentHill*>::Expand(int);
template void TArray<ICharacterSilentHill*>::MoveToNewBuffer();
template IDialogueTreePoint*& TArray<IDialogueTreePoint*>::At(int);
template void TArray<IDialogueTreePoint*>::Erase(IDialogueTreePoint**, IDialogueTreePoint**);
template void TArray<IDialogueTreePoint*>::Expand(int);
template void TArray<IDialogueTreePoint*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Reset();
template void TArray<TDialogueTreeTopic*>::Erase(TDialogueTreeTopic**, TDialogueTreeTopic**);
template int TArray<TDialogueTreeTrigger*>::Add(TDialogueTreeTrigger* const&);
template void TArray<TDialogueTreeResponse*>::Expand(int);
template void TArray<TDialogueTreeResponse*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Expand(int);
template void TArray<TDialogueTreeTopic*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTopic*>::Add<TDialogueTreeTopic* const*>(TDialogueTreeTopic* const*, TDialogueTreeTopic* const*);
template int TArray<TDialogueTreeConversation*>::Add(TDialogueTreeConversation* const&);
template int TArray<TDialogueTreeVariableListener*>::Add(TDialogueTreeVariableListener* const&);
template void TArray<ICharacterSilentHill*>::SetAllocLength(int);
template ICharacterSilentHill** TArray<ICharacterSilentHill*>::Allocate(int);
template void TArray<IDialogueTreePoint*>::SetAllocLength(int);
template IDialogueTreePoint** TArray<IDialogueTreePoint*>::Allocate(int);
template void TArray<TDialogueTreeTrigger*>::Expand(int);
template void TArray<TDialogueTreeTrigger*>::MoveToNewBuffer();
template void TArray<TDialogueTreeResponse*>::SetAllocLength(int);
template void TArray<TDialogueTreeResponse*>::Erase(TDialogueTreeResponse**, TDialogueTreeResponse**);
template TDialogueTreeResponse** TArray<TDialogueTreeResponse*>::Allocate(int);
template void TArray<TDialogueTreeTopic*>::SetAllocLength(int);
template TDialogueTreeTopic** TArray<TDialogueTreeTopic*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::Reset();
template void TArray<TDialogueTreeConversation*>::Erase(TDialogueTreeConversation**, TDialogueTreeConversation**);
template void TArray<TDialogueTreeConversation*>::Expand(int);
template void TArray<TDialogueTreeConversation*>::MoveToNewBuffer();
template void TArray<TDialogueTreeVariableListener*>::Reset();
template void TArray<TDialogueTreeVariableListener*>::Erase(TDialogueTreeVariableListener**, TDialogueTreeVariableListener**);
template void TArray<TDialogueTreeVariableListener*>::Expand(int);
template void TArray<TDialogueTreeVariableListener*>::MoveToNewBuffer();
template void TArray<TDialogueTreeTrigger*>::SetAllocLength(int);
template TDialogueTreeTrigger** TArray<TDialogueTreeTrigger*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::SetAllocLength(int);
template TDialogueTreeConversation** TArray<TDialogueTreeConversation*>::Allocate(int);
template void TArray<TDialogueTreeConversation*>::Add<TDialogueTreeConversation* const*>(TDialogueTreeConversation* const*, TDialogueTreeConversation* const*);
template void TArray<TDialogueTreeVariableListener*>::SetAllocLength(int);
template TDialogueTreeVariableListener** TArray<TDialogueTreeVariableListener*>::Allocate(int);
template void TArray<TDialogueTreeVariableListener*>::Add<TDialogueTreeVariableListener* const*>(TDialogueTreeVariableListener* const*, TDialogueTreeVariableListener* const*);
template void TArray<TDialogueTreeTrigger*>::Erase(TDialogueTreeTrigger**, TDialogueTreeTrigger**);
// FUNCTION: SHH 0x10d49ed0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeConversation@@@@@@YAXAAU?$TArray@PAUTDialogueTreeConversation@@@@@Z
template void ClearAndDelete<TArray<TDialogueTreeConversation*> >(TArray<TDialogueTreeConversation*>&);
// FUNCTION: SHH 0x10d49fb0 ??$ClearAndDelete@U?$TArray@PAUTDialogueTreeVariableListener@@@@@@YAXAAU?$TArray@PAUTDialogueTreeVariableListener@@@@@Z
template void ClearAndDelete<TArray<TDialogueTreeVariableListener*> >(TArray<TDialogueTreeVariableListener*>&);
// FUNCTION: SHH 0x10d4fb40 ?Add@?$TArray@PAUTDialogueTreeTopic@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeTopic*>::Add(TArray<TDialogueTreeTopic*> const&);
// FUNCTION: SHH 0x10d51700 ?Add@?$TArray@PAUTDialogueTreeConversation@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeConversation*>::Add(TArray<TDialogueTreeConversation*> const&);
// FUNCTION: SHH 0x10d51a70 ?Add@?$TArray@PAUTDialogueTreeVariableListener@@@@QAEXABU1@@Z
template void TArray<TDialogueTreeVariableListener*>::Add(TArray<TDialogueTreeVariableListener*> const&);
// FUNCTION: SHH 0x10d4f9b0 ??4?$TArray@PAUTDialogueTreeTopic@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeTopic*>& TArray<TDialogueTreeTopic*>::operator=(TArray<TDialogueTreeTopic*> const&);
// FUNCTION: SHH 0x10d500f0 ??4?$TArray@PAUTDialogueTreeConversation@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeConversation*>& TArray<TDialogueTreeConversation*>::operator=(TArray<TDialogueTreeConversation*> const&);
// FUNCTION: SHH 0x10d50330 ??4?$TArray@PAUTDialogueTreeVariableListener@@@@QAEAAU0@ABU0@@Z
template TArray<TDialogueTreeVariableListener*>& TArray<TDialogueTreeVariableListener*>::operator=(TArray<TDialogueTreeVariableListener*> const&);
