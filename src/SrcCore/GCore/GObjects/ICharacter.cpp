#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ITeleport.h"
#include "TInstRenderData.h"
#include "StdRTTI.h"
#include "../../GScriptCore/Scripting.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdContainerManager.h"
#include "StdHashString.h"
#include "ICharacter.h"
#include "InstanceManager.h"

struct TInstRenderData;
struct TAttackTable;
struct TReactionGenericTable;
struct TDodgeTable;
struct TTargetConditionBase;
struct TCharEventManager;
struct TReactionTable;
struct TRTTI;
struct TCharacterLoadInfo;
struct TCharacterBoneInfo;

// FUNCTION: SHH 0x1053d210 ?Remove@?$TArray@PAUTInstRenderData@@@@QAE_NH@Z
// FUNCTION: SHH 0x1053d3f0 ??1?$TArray@PAUTAttackTable@@@@UAE@XZ
// FUNCTION: SHH 0x1053d5c0 ?Clear@?$TArray@PAUTAttackTable@@@@QAEXXZ
// FUNCTION: SHH 0x1053d640 ?OnHeapSwitch@?$TArray@PAUTAttackTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053d680 ?OnHeapReset@?$TArray@PAUTAttackTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053d740 ?Add@?$TArray@PAUTAttackTable@@@@QAEHABQAUTAttackTable@@@Z
// FUNCTION: SHH 0x1053d8a0 ??0?$TArray@PAUTReactionGenericTable@@@@QAE@XZ
// FUNCTION: SHH 0x1053d920 ??1?$TArray@PAUTReactionGenericTable@@@@UAE@XZ
// FUNCTION: SHH 0x1053da10 ?OnHeapSwitch@?$TArray@PAUTReactionGenericTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053da50 ?OnHeapReset@?$TArray@PAUTReactionGenericTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053db10 ?Add@?$TArray@PAUTReactionGenericTable@@@@QAEHABQAUTReactionGenericTable@@@Z
// FUNCTION: SHH 0x1053dc70 ??1?$TArray@PAUTDodgeTable@@@@UAE@XZ
// FUNCTION: SHH 0x1053de40 ?Clear@?$TArray@PAUTDodgeTable@@@@QAEXXZ
// FUNCTION: SHH 0x1053dec0 ?OnHeapSwitch@?$TArray@PAUTDodgeTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053df00 ?OnHeapReset@?$TArray@PAUTDodgeTable@@@@UAEXXZ
// FUNCTION: SHH 0x1053dfc0 ?Add@?$TArray@PAUTDodgeTable@@@@QAEHABQAUTDodgeTable@@@Z
// FUNCTION: SHH 0x1053e120 ??1?$TArray@PAUTTargetConditionBase@@@@UAE@XZ
// FUNCTION: SHH 0x1053e210 ?OnHeapSwitch@?$TArray@PAUTTargetConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1053e250 ?OnHeapReset@?$TArray@PAUTTargetConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1053ef50 ??0?$TArray@PAUTCharEventManager@@@@QAE@XZ
// FUNCTION: SHH 0x1053efd0 ??1?$TArray@PAUTCharEventManager@@@@UAE@XZ
// FUNCTION: SHH 0x1053f0c0 ?Reset@?$TArray@PAUTCharEventManager@@@@QAEXXZ
// FUNCTION: SHH 0x1053f170 ?OnHeapSwitch@?$TArray@PAUTCharEventManager@@@@UAEXXZ
// FUNCTION: SHH 0x1053f1b0 ?OnHeapReset@?$TArray@PAUTCharEventManager@@@@UAEXXZ
// FUNCTION: SHH 0x1053f270 ?Add@?$TArray@PAUTCharEventManager@@@@QAEHABQAUTCharEventManager@@@Z
// FUNCTION: SHH 0x1053f3d0 ??0?$TArray@U?$TArray@H@@@@QAE@XZ
// FUNCTION: SHH 0x1053f450 ??1?$TArray@U?$TArray@H@@@@UAE@XZ
// FUNCTION: SHH 0x1053f580 ?Reset@?$TArray@U?$TArray@H@@@@QAEXXZ
// FUNCTION: SHH 0x1053f670 ?OnHeapSwitch@?$TArray@U?$TArray@H@@@@UAEXXZ
// FUNCTION: SHH 0x1053f6b0 ?OnHeapReset@?$TArray@U?$TArray@H@@@@UAEXXZ
// FUNCTION: SHH 0x105403c0 ??0?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAE@XZ
// FUNCTION: SHH 0x10540440 ??1?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAE@XZ
// FUNCTION: SHH 0x10540570 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEXXZ
// FUNCTION: SHH 0x105405b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEXXZ
// FUNCTION: SHH 0x10540720 ??1?$TArray@PAUTReactionTable@@@@UAE@XZ
// FUNCTION: SHH 0x105408f0 ?Clear@?$TArray@PAUTReactionTable@@@@QAEXXZ
// FUNCTION: SHH 0x10540970 ?OnHeapSwitch@?$TArray@PAUTReactionTable@@@@UAEXXZ
// FUNCTION: SHH 0x105409b0 ?OnHeapReset@?$TArray@PAUTReactionTable@@@@UAEXXZ
// FUNCTION: SHH 0x10540a70 ?Add@?$TArray@PAUTReactionTable@@@@QAEHABQAUTReactionTable@@@Z
// FUNCTION: SHH 0x10542e00 ??$rtti_cast@UTInstRenderDataDefault@@@@YAPAUTInstRenderDataDefault@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10544ad0 ??0?$TArray@PBUTCharacterLoadInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10544b50 ??1?$TArray@PBUTCharacterLoadInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10544c40 ?OnHeapSwitch@?$TArray@PBUTCharacterLoadInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10544c80 ?OnHeapReset@?$TArray@PBUTCharacterLoadInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10544d40 ?Add@?$TArray@PBUTCharacterLoadInfo@@@@QAEHABQBUTCharacterLoadInfo@@@Z
// FUNCTION: SHH 0x10544ea0 ??0?$TArray@PBUTCharacterBoneInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10544f20 ??1?$TArray@PBUTCharacterBoneInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10545010 ?OnHeapSwitch@?$TArray@PBUTCharacterBoneInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10545050 ?OnHeapReset@?$TArray@PBUTCharacterBoneInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10545110 ?Add@?$TArray@PBUTCharacterBoneInfo@@@@QAEHABQBUTCharacterBoneInfo@@@Z
// FUNCTION: SHH 0x10545270 ??_E?$TArray@PAUTAttackTable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105452b0 ??_E?$TArray@PAUTReactionGenericTable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105452f0 ??_G?$TArray@PAUTDodgeTable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545330 ??_G?$TArray@PAUTTargetConditionBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545470 ??_G?$TArray@PAUTCharEventManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105454b0 ??_G?$TArray@U?$TArray@H@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105455b0 ??_E?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105455f0 ??_G?$TArray@PAUTReactionTable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545630 ??_E?$TArray@PBUTCharacterLoadInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545670 ??_E?$TArray@PBUTCharacterBoneInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545a10 ?At@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QBEABUTBoneGroup@TScriptCharacterInfo@scripting@@H@Z
// FUNCTION: SHH 0x10545c90 ?At@?$TArray@UTScrWatch@@@@QBEABUTScrWatch@@H@Z
// FUNCTION: SHH 0x10545d80 ?Reset@?$TArray@PAUTAttackTable@@@@QAEXXZ
// FUNCTION: SHH 0x10545e30 ?At@?$TArray@PAUTAttackTable@@@@QAEAAPAUTAttackTable@@H@Z
// FUNCTION: SHH 0x10545fb0 ?Erase@?$TArray@PAUTAttackTable@@@@QAEXPAPAUTAttackTable@@0@Z
// FUNCTION: SHH 0x10546090 ?Expand@?$TArray@PAUTAttackTable@@@@AAEXH@Z
// FUNCTION: SHH 0x10546130 ?MoveToNewBuffer@?$TArray@PAUTAttackTable@@@@AAEXXZ
// FUNCTION: SHH 0x105461e0 ?At@?$TArray@PAUTReactionGenericTable@@@@QAEAAPAUTReactionGenericTable@@H@Z
// FUNCTION: SHH 0x105462d0 ?Expand@?$TArray@PAUTReactionGenericTable@@@@AAEXH@Z
// FUNCTION: SHH 0x10546370 ?MoveToNewBuffer@?$TArray@PAUTReactionGenericTable@@@@AAEXXZ
// FUNCTION: SHH 0x10546420 ?Reset@?$TArray@PAUTDodgeTable@@@@QAEXXZ
// FUNCTION: SHH 0x105464d0 ?At@?$TArray@PAUTDodgeTable@@@@QAEAAPAUTDodgeTable@@H@Z
// FUNCTION: SHH 0x10546650 ?Erase@?$TArray@PAUTDodgeTable@@@@QAEXPAPAUTDodgeTable@@0@Z
// FUNCTION: SHH 0x10546730 ?Expand@?$TArray@PAUTDodgeTable@@@@AAEXH@Z
// FUNCTION: SHH 0x105467d0 ?MoveToNewBuffer@?$TArray@PAUTDodgeTable@@@@AAEXXZ
// FUNCTION: SHH 0x10547790 ?Clear@?$TArray@PAUTCharEventManager@@@@QAEXXZ
// FUNCTION: SHH 0x10547810 ?At@?$TArray@PAUTCharEventManager@@@@QAEAAPAUTCharEventManager@@H@Z
// FUNCTION: SHH 0x10547900 ?Expand@?$TArray@PAUTCharEventManager@@@@AAEXH@Z
// FUNCTION: SHH 0x105479a0 ?MoveToNewBuffer@?$TArray@PAUTCharEventManager@@@@AAEXXZ
// FUNCTION: SHH 0x10548130 ?At@?$TArray@U?$IInstancePtr@UITeleportTarget@@@@@@QAEAAU?$IInstancePtr@UITeleportTarget@@@@H@Z
// FUNCTION: SHH 0x10548820 ?Reset@?$TArray@PAUTReactionTable@@@@QAEXXZ
// FUNCTION: SHH 0x105488d0 ?At@?$TArray@PAUTReactionTable@@@@QAEAAPAUTReactionTable@@H@Z
// FUNCTION: SHH 0x10548a50 ?Erase@?$TArray@PAUTReactionTable@@@@QAEXPAPAUTReactionTable@@0@Z
// FUNCTION: SHH 0x10548b30 ?Expand@?$TArray@PAUTReactionTable@@@@AAEXH@Z
// FUNCTION: SHH 0x10548bd0 ?MoveToNewBuffer@?$TArray@PAUTReactionTable@@@@AAEXXZ
// FUNCTION: SHH 0x1054db00 ?At@?$TArray@PBUTCharacterLoadInfo@@@@QAEAAPBUTCharacterLoadInfo@@H@Z
// FUNCTION: SHH 0x1054dbf0 ?Expand@?$TArray@PBUTCharacterLoadInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x1054dc90 ?MoveToNewBuffer@?$TArray@PBUTCharacterLoadInfo@@@@AAEXXZ
// FUNCTION: SHH 0x1054dd40 ?At@?$TArray@PBUTCharacterBoneInfo@@@@QAEAAPBUTCharacterBoneInfo@@H@Z
// FUNCTION: SHH 0x1054de30 ?Expand@?$TArray@PBUTCharacterBoneInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x1054ded0 ?MoveToNewBuffer@?$TArray@PBUTCharacterBoneInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10550950 ?SetAllocLength@?$TArray@PAUTAttackTable@@@@QAEXH@Z
// FUNCTION: SHH 0x10550b00 ?Allocate@?$TArray@PAUTAttackTable@@@@CAPAPAUTAttackTable@@H@Z
// FUNCTION: SHH 0x10550b50 ??$Add@PBQAUTAttackTable@@@?$TArray@PAUTAttackTable@@@@QAEXPBQAUTAttackTable@@0@Z
// FUNCTION: SHH 0x10550b90 ?SetAllocLength@?$TArray@PAUTReactionGenericTable@@@@QAEXH@Z
// FUNCTION: SHH 0x10550d40 ?Allocate@?$TArray@PAUTReactionGenericTable@@@@CAPAPAUTReactionGenericTable@@H@Z
// FUNCTION: SHH 0x10550d90 ?SetAllocLength@?$TArray@PAUTDodgeTable@@@@QAEXH@Z
// FUNCTION: SHH 0x10550f40 ?Allocate@?$TArray@PAUTDodgeTable@@@@CAPAPAUTDodgeTable@@H@Z
// FUNCTION: SHH 0x10550f90 ??$Add@PBQAUTDodgeTable@@@?$TArray@PAUTDodgeTable@@@@QAEXPBQAUTDodgeTable@@0@Z
// FUNCTION: SHH 0x10552720 ?SetAllocLength@?$TArray@PAUTCharEventManager@@@@QAEXH@Z
// FUNCTION: SHH 0x105528d0 ?Allocate@?$TArray@PAUTCharEventManager@@@@CAPAPAUTCharEventManager@@H@Z
// FUNCTION: SHH 0x10552e50 ?SetAllocLength@?$TArray@PAUTReactionTable@@@@QAEXH@Z
// FUNCTION: SHH 0x10553000 ?Allocate@?$TArray@PAUTReactionTable@@@@CAPAPAUTReactionTable@@H@Z
// FUNCTION: SHH 0x10553050 ??$Add@PBQAUTReactionTable@@@?$TArray@PAUTReactionTable@@@@QAEXPBQAUTReactionTable@@0@Z
// FUNCTION: SHH 0x10553e20 ?SetAllocLength@?$TArray@PBUTCharacterLoadInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10553fd0 ?Allocate@?$TArray@PBUTCharacterLoadInfo@@@@CAPAPBUTCharacterLoadInfo@@H@Z
// FUNCTION: SHH 0x10554020 ?SetAllocLength@?$TArray@PBUTCharacterBoneInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x105541d0 ?Allocate@?$TArray@PBUTCharacterBoneInfo@@@@CAPAPBUTCharacterBoneInfo@@H@Z
// FUNCTION: SHH 0x10554810 ?Erase@?$TArray@PAUTReactionGenericTable@@@@QAEXPAPAUTReactionGenericTable@@0@Z
// FUNCTION: SHH 0x10558480 ?Erase@?$TArray@PAUTCharEventManager@@@@QAEXPAPAUTCharEventManager@@0@Z
// FUNCTION: SHH 0x10558cf0 ?Erase@?$TArray@PBUTCharacterLoadInfo@@@@QAEXPAPBUTCharacterLoadInfo@@0@Z
// FUNCTION: SHH 0x10558dd0 ?Erase@?$TArray@PBUTCharacterBoneInfo@@@@QAEXPAPBUTCharacterBoneInfo@@0@Z
// FUNCTION: SHH 0x1055c8b0 ?Free@?$THashAllocator@PBUTCharacterLoadInfo@@@@QAEPAU?$THashNode@PBUTCharacterLoadInfo@@@@PAU2@@Z
// FUNCTION: SHH 0x1055cc60 ?Free@?$THashAllocator@PBUTCharacterBoneInfo@@@@QAEPAU?$THashNode@PBUTCharacterBoneInfo@@@@PAU2@@Z
// FUNCTION: SHH 0x1055d5a0 ?GetTypeInfo@?$TScriptDefTemplate@UICharacter@@@@UAE?AUTTypeInfoPrim@@XZ

template bool TArray<TInstRenderData*>::Remove(int);
template TArray<TAttackTable*>::~TArray();
template void TArray<TAttackTable*>::Clear();
template void TArray<TAttackTable*>::OnHeapSwitch();
template void TArray<TAttackTable*>::OnHeapReset();
template int TArray<TAttackTable*>::Add(TAttackTable* const&);
template TArray<TReactionGenericTable*>::TArray();
template TArray<TReactionGenericTable*>::~TArray();
template void TArray<TReactionGenericTable*>::OnHeapSwitch();
template void TArray<TReactionGenericTable*>::OnHeapReset();
template int TArray<TReactionGenericTable*>::Add(TReactionGenericTable* const&);
template TArray<TDodgeTable*>::~TArray();
template void TArray<TDodgeTable*>::Clear();
template void TArray<TDodgeTable*>::OnHeapSwitch();
template void TArray<TDodgeTable*>::OnHeapReset();
template int TArray<TDodgeTable*>::Add(TDodgeTable* const&);
template TArray<TTargetConditionBase*>::~TArray();
template void TArray<TTargetConditionBase*>::OnHeapSwitch();
template void TArray<TTargetConditionBase*>::OnHeapReset();
template TArray<TCharEventManager*>::TArray();
template TArray<TCharEventManager*>::~TArray();
template void TArray<TCharEventManager*>::Reset();
template void TArray<TCharEventManager*>::OnHeapSwitch();
template void TArray<TCharEventManager*>::OnHeapReset();
template int TArray<TCharEventManager*>::Add(TCharEventManager* const&);
template TArray<TArray<int> >::TArray();
template TArray<TArray<int> >::~TArray();
template void TArray<TArray<int> >::Reset();
template void TArray<TArray<int> >::OnHeapSwitch();
template void TArray<TArray<int> >::OnHeapReset();
template TArray<IInstancePtr<ITeleportTarget> >::TArray();
template TArray<IInstancePtr<ITeleportTarget> >::~TArray();
template void TArray<IInstancePtr<ITeleportTarget> >::OnHeapSwitch();
template void TArray<IInstancePtr<ITeleportTarget> >::OnHeapReset();
template TArray<TReactionTable*>::~TArray();
template void TArray<TReactionTable*>::Clear();
template void TArray<TReactionTable*>::OnHeapSwitch();
template void TArray<TReactionTable*>::OnHeapReset();
template int TArray<TReactionTable*>::Add(TReactionTable* const&);
template TInstRenderDataDefault* rtti_cast<TInstRenderDataDefault>(TRTTI*);
template TArray<TCharacterLoadInfo const*>::TArray();
template TArray<TCharacterLoadInfo const*>::~TArray();
template void TArray<TCharacterLoadInfo const*>::OnHeapSwitch();
template void TArray<TCharacterLoadInfo const*>::OnHeapReset();
template int TArray<TCharacterLoadInfo const*>::Add(TCharacterLoadInfo const* const&);
template TArray<TCharacterBoneInfo const*>::TArray();
template TArray<TCharacterBoneInfo const*>::~TArray();
template void TArray<TCharacterBoneInfo const*>::OnHeapSwitch();
template void TArray<TCharacterBoneInfo const*>::OnHeapReset();
template int TArray<TCharacterBoneInfo const*>::Add(TCharacterBoneInfo const* const&);
template scripting::TScriptCharacterInfo::TBoneGroup const& TArray<scripting::TScriptCharacterInfo::TBoneGroup>::At(int)const ;
template TScrWatch const& TArray<TScrWatch>::At(int)const ;
template void TArray<TAttackTable*>::Reset();
template TAttackTable*& TArray<TAttackTable*>::At(int);
template void TArray<TAttackTable*>::Erase(TAttackTable**, TAttackTable**);
template void TArray<TAttackTable*>::Expand(int);
template void TArray<TAttackTable*>::MoveToNewBuffer();
template TReactionGenericTable*& TArray<TReactionGenericTable*>::At(int);
template void TArray<TReactionGenericTable*>::Expand(int);
template void TArray<TReactionGenericTable*>::MoveToNewBuffer();
template void TArray<TDodgeTable*>::Reset();
template TDodgeTable*& TArray<TDodgeTable*>::At(int);
template void TArray<TDodgeTable*>::Erase(TDodgeTable**, TDodgeTable**);
template void TArray<TDodgeTable*>::Expand(int);
template void TArray<TDodgeTable*>::MoveToNewBuffer();
template void TArray<TCharEventManager*>::Clear();
template TCharEventManager*& TArray<TCharEventManager*>::At(int);
template void TArray<TCharEventManager*>::Expand(int);
template void TArray<TCharEventManager*>::MoveToNewBuffer();
template IInstancePtr<ITeleportTarget>& TArray<IInstancePtr<ITeleportTarget> >::At(int);
template void TArray<TReactionTable*>::Reset();
template TReactionTable*& TArray<TReactionTable*>::At(int);
template void TArray<TReactionTable*>::Erase(TReactionTable**, TReactionTable**);
template void TArray<TReactionTable*>::Expand(int);
template void TArray<TReactionTable*>::MoveToNewBuffer();
template TCharacterLoadInfo const*& TArray<TCharacterLoadInfo const*>::At(int);
template void TArray<TCharacterLoadInfo const*>::Expand(int);
template void TArray<TCharacterLoadInfo const*>::MoveToNewBuffer();
template TCharacterBoneInfo const*& TArray<TCharacterBoneInfo const*>::At(int);
template void TArray<TCharacterBoneInfo const*>::Expand(int);
template void TArray<TCharacterBoneInfo const*>::MoveToNewBuffer();
template void TArray<TAttackTable*>::SetAllocLength(int);
template TAttackTable** TArray<TAttackTable*>::Allocate(int);
template void TArray<TAttackTable*>::Add<TAttackTable* const*>(TAttackTable* const*, TAttackTable* const*);
template void TArray<TReactionGenericTable*>::SetAllocLength(int);
template TReactionGenericTable** TArray<TReactionGenericTable*>::Allocate(int);
template void TArray<TDodgeTable*>::SetAllocLength(int);
template TDodgeTable** TArray<TDodgeTable*>::Allocate(int);
template void TArray<TDodgeTable*>::Add<TDodgeTable* const*>(TDodgeTable* const*, TDodgeTable* const*);
template void TArray<TCharEventManager*>::SetAllocLength(int);
template TCharEventManager** TArray<TCharEventManager*>::Allocate(int);
template void TArray<TReactionTable*>::SetAllocLength(int);
template TReactionTable** TArray<TReactionTable*>::Allocate(int);
template void TArray<TReactionTable*>::Add<TReactionTable* const*>(TReactionTable* const*, TReactionTable* const*);
template void TArray<TCharacterLoadInfo const*>::SetAllocLength(int);
template TCharacterLoadInfo const** TArray<TCharacterLoadInfo const*>::Allocate(int);
template void TArray<TCharacterBoneInfo const*>::SetAllocLength(int);
template TCharacterBoneInfo const** TArray<TCharacterBoneInfo const*>::Allocate(int);
template void TArray<TReactionGenericTable*>::Erase(TReactionGenericTable**, TReactionGenericTable**);
template void TArray<TCharEventManager*>::Erase(TCharEventManager**, TCharEventManager**);
template void TArray<TCharacterLoadInfo const*>::Erase(TCharacterLoadInfo const**, TCharacterLoadInfo const**);
template void TArray<TCharacterBoneInfo const*>::Erase(TCharacterBoneInfo const**, TCharacterBoneInfo const**);
template THashNode<TCharacterLoadInfo const*>* THashAllocator<TCharacterLoadInfo const*>::Free(THashNode<TCharacterLoadInfo const*>*);
template THashNode<TCharacterBoneInfo const*>* THashAllocator<TCharacterBoneInfo const*>::Free(THashNode<TCharacterBoneInfo const*>*);
template TTypeInfoPrim TScriptDefTemplate<ICharacter>::GetTypeInfo();
// FUNCTION: SHH 0x1053cdf0 ?HashKey@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QBEIPBD@Z
template unsigned int THashString<TCharacterLoadInfo const*, 37>::HashKey(char const*)const ;
// FUNCTION: SHH 0x1053cec0 ?HashKey@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QBEIPBD@Z
template unsigned int THashString<TCharacterBoneInfo const*, 37>::HashKey(char const*)const ;
// FUNCTION: SHH 0x1055c640 ??1?$THashString@PBUTCharacterLoadInfo@@$0CF@@@UAE@XZ
template THashString<TCharacterLoadInfo const*, 37>::~THashString();
// FUNCTION: SHH 0x1055c700 ?Clear@?$THashString@PBUTCharacterLoadInfo@@$0CF@@@QAEXXZ
template void THashString<TCharacterLoadInfo const*, 37>::Clear();
// FUNCTION: SHH 0x1055c850 ??1?$THashAllocator@PBUTCharacterLoadInfo@@@@QAE@XZ
template THashAllocator<TCharacterLoadInfo const*>::~THashAllocator();
// FUNCTION: SHH 0x1055c9f0 ??1?$THashString@PBUTCharacterBoneInfo@@$0CF@@@UAE@XZ
template THashString<TCharacterBoneInfo const*, 37>::~THashString();
// FUNCTION: SHH 0x1055cab0 ?Clear@?$THashString@PBUTCharacterBoneInfo@@$0CF@@@QAEXXZ
template void THashString<TCharacterBoneInfo const*, 37>::Clear();
// FUNCTION: SHH 0x1055cc00 ??1?$THashAllocator@PBUTCharacterBoneInfo@@@@QAE@XZ
template THashAllocator<TCharacterBoneInfo const*>::~THashAllocator();
// FUNCTION: SHH 0x1055c600 ??_E?$THashString@PBUTCharacterLoadInfo@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x1055c9b0 ??_E?$THashString@PBUTCharacterBoneInfo@@$0CF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10545f20 ?Add@?$TArray@PAUTAttackTable@@@@QAEXABU1@@Z
template void TArray<TAttackTable*>::Add(TArray<TAttackTable*> const&);
// FUNCTION: SHH 0x105465c0 ?Add@?$TArray@PAUTDodgeTable@@@@QAEXABU1@@Z
template void TArray<TDodgeTable*>::Add(TArray<TDodgeTable*> const&);
// FUNCTION: SHH 0x105489c0 ?Add@?$TArray@PAUTReactionTable@@@@QAEXABU1@@Z
template void TArray<TReactionTable*>::Add(TArray<TReactionTable*> const&);
// FUNCTION: SHH 0x1053d4e0 ??4?$TArray@PAUTAttackTable@@@@QAEAAU0@ABU0@@Z
template TArray<TAttackTable*>& TArray<TAttackTable*>::operator=(TArray<TAttackTable*> const&);
// FUNCTION: SHH 0x1053dd60 ??4?$TArray@PAUTDodgeTable@@@@QAEAAU0@ABU0@@Z
template TArray<TDodgeTable*>& TArray<TDodgeTable*>::operator=(TArray<TDodgeTable*> const&);
// FUNCTION: SHH 0x10540810 ??4?$TArray@PAUTReactionTable@@@@QAEAAU0@ABU0@@Z
template TArray<TReactionTable*>& TArray<TReactionTable*>::operator=(TArray<TReactionTable*> const&);
