#include "IAnimatedMesh.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;

struct TMesh_HitReaction;
struct TMesh_Sequence;

// FUNCTION: SHH 0x1034e910 ??0?$TArray@UTMesh_Sequence@@@@QAE@XZ
// FUNCTION: SHH 0x1034e990 ??1?$TArray@UTMesh_Sequence@@@@UAE@XZ
// FUNCTION: SHH 0x1034eab0 ?OnHeapSwitch@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034eaf0 ?OnHeapReset@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034ebe0 ??0?$TArray@UTMesh_HitReaction@@@@QAE@XZ
// FUNCTION: SHH 0x1034ec60 ??1?$TArray@UTMesh_HitReaction@@@@UAE@XZ
// FUNCTION: SHH 0x1034ed80 ?OnHeapSwitch@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034edc0 ?OnHeapReset@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034eeb0 ?Remove@?$TArray@UTMesh_HitReaction@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ef90 ??_E?$TArray@UTMesh_Sequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034efd0 ??_E?$TArray@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034f010 ?At@?$TArray@UTMesh_Sequence@@@@QAEAAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f100 ?At@?$TArray@UTMesh_Sequence@@@@QBEABUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f1f0 ?At@?$TArray@UTMesh_HitReaction@@@@QAEAAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x1034f2e0 ?Erase@?$TArray@UTMesh_HitReaction@@@@QAEXPAUTMesh_HitReaction@@0@Z
// FUNCTION: SHH 0x103517e0 ?Remove@?$TArray@UTMesh_Sequence@@@@QAE_NH@Z
// FUNCTION: SHH 0x10351850 ?SetLength@?$TArray@UTMesh_HitReaction@@@@QAEXHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351990 ?Add@?$TArray@UTMesh_HitReaction@@@@QAEHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351fd0 ?Erase@?$TArray@UTMesh_Sequence@@@@QAEXPAUTMesh_Sequence@@0@Z
// FUNCTION: SHH 0x103520f0 ?Expand@?$TArray@UTMesh_Sequence@@@@AAEXH@Z
// FUNCTION: SHH 0x10352210 ?Expand@?$TArray@UTMesh_HitReaction@@@@AAEXH@Z
// FUNCTION: SHH 0x103522b0 ?MoveToNewBuffer@?$TArray@UTMesh_HitReaction@@@@AAEXXZ
// FUNCTION: SHH 0x10352330 ?SetAllocLength@?$TArray@UTMesh_Sequence@@@@QAEXH@Z
// FUNCTION: SHH 0x10352490 ?Allocate@?$TArray@UTMesh_Sequence@@@@CAPAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x103525a0 ?SetAllocLength@?$TArray@UTMesh_HitReaction@@@@QAEXH@Z
// FUNCTION: SHH 0x10352700 ?Allocate@?$TArray@UTMesh_HitReaction@@@@CAPAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x103529b0 ?CreateInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10352b30 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10352b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@MAEPAUIInstance@@XZ

template TArray<TMesh_Sequence>::TArray();
template TArray<TMesh_Sequence>::~TArray();
template void TArray<TMesh_Sequence>::OnHeapSwitch();
template void TArray<TMesh_Sequence>::OnHeapReset();
template TArray<TMesh_HitReaction>::TArray();
template TArray<TMesh_HitReaction>::~TArray();
template void TArray<TMesh_HitReaction>::OnHeapSwitch();
template void TArray<TMesh_HitReaction>::OnHeapReset();
template bool TArray<TMesh_HitReaction>::Remove(int);
template TMesh_Sequence& TArray<TMesh_Sequence>::At(int);
template TMesh_Sequence const& TArray<TMesh_Sequence>::At(int)const ;
template TMesh_HitReaction& TArray<TMesh_HitReaction>::At(int);
template void TArray<TMesh_HitReaction>::Erase(TMesh_HitReaction*, TMesh_HitReaction*);
template bool TArray<TMesh_Sequence>::Remove(int);
template void TArray<TMesh_HitReaction>::SetLength(int, TMesh_HitReaction const&);
template int TArray<TMesh_HitReaction>::Add(TMesh_HitReaction const&);
template void TArray<TMesh_Sequence>::Erase(TMesh_Sequence*, TMesh_Sequence*);
template void TArray<TMesh_Sequence>::Expand(int);
template void TArray<TMesh_HitReaction>::Expand(int);
template void TArray<TMesh_HitReaction>::MoveToNewBuffer();
template void TArray<TMesh_Sequence>::SetAllocLength(int);
template TMesh_Sequence* TArray<TMesh_Sequence>::Allocate(int);
template void TArray<TMesh_HitReaction>::SetAllocLength(int);
template TMesh_HitReaction* TArray<TMesh_HitReaction>::Allocate(int);
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IAnimatedMesh>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IAnimatedMesh>::CreateDefaultInstance();

// FUNCTION: SHH 0x1034fae0 ??1?$TProperty_GroupList@UTMesh_HitReaction@@@@UAE@XZ
template TProperty_GroupList<TMesh_HitReaction>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fb70 ??1?$TProperty_GroupList@UTMesh_Sequence@@@@UAE@XZ
template TProperty_GroupList<TMesh_Sequence>::~TProperty_GroupList();
// FUNCTION: SHH 0x1034fc00 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1034fc30 ?IsTypeOf@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMesh_HitReaction>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1034fcb0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_HitReaction>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1034fce0 ?GetTypeName@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMesh_HitReaction>::GetTypeName();
// FUNCTION: SHH 0x1034fd00 ?NewProperty@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMesh_HitReaction>::NewProperty()const ;
// FUNCTION: SHH 0x1034fde0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMesh_HitReaction>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1034fe10 ?GetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTMesh_HitReaction@@QAXF@Z
template TMesh_HitReaction* TProperty_GroupList<TMesh_HitReaction>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1034feb0 ?SetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEXPAXABQAUTMesh_HitReaction@@F@Z
template void TProperty_GroupList<TMesh_HitReaction>::SetValue(void*, TMesh_HitReaction* const&, short);
// FUNCTION: SHH 0x1034ffc0 ?SerializeList@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMesh_HitReaction>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350110 ?SerializeItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMesh_HitReaction>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350170 ?ConstrainItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMesh_HitReaction>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103501b0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::NewProperty()const ;
// FUNCTION: SHH 0x10350260 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350340 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350380 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103503c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350420 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103504a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::Constrain(void*, short);
// FUNCTION: SHH 0x10350550 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_HitReaction@@@@QAX@Z
template TArray<TMesh_HitReaction>& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103505b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_HitReaction@@QAXF@Z
template TMesh_HitReaction& TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10350670 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_HitReaction>, TMesh_HitReaction, TProperty_GroupInterface, TMesh_HitReaction*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x103506f0 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10350720 ?IsTypeOf@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMesh_Sequence>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103507a0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMesh_Sequence>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103507d0 ?GetTypeName@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMesh_Sequence>::GetTypeName();
// FUNCTION: SHH 0x103507f0 ?NewProperty@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMesh_Sequence>::NewProperty()const ;
// FUNCTION: SHH 0x103508d0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMesh_Sequence>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10350900 ?GetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTMesh_Sequence@@QAXF@Z
template TMesh_Sequence* TProperty_GroupList<TMesh_Sequence>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103509a0 ?SetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEXPAXABQAUTMesh_Sequence@@F@Z
template void TProperty_GroupList<TMesh_Sequence>::SetValue(void*, TMesh_Sequence* const&, short);
// FUNCTION: SHH 0x10350ab0 ?SerializeList@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMesh_Sequence>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10350c00 ?SerializeItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMesh_Sequence>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350c60 ?ConstrainItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMesh_Sequence>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10350ca0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::NewProperty()const ;
// FUNCTION: SHH 0x10350d50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10350e30 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10350e70 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10350eb0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10350f10 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10350f90 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::Constrain(void*, short);
// FUNCTION: SHH 0x10351040 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_Sequence@@@@QAX@Z
template TArray<TMesh_Sequence>& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103510a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_Sequence@@QAXF@Z
template TMesh_Sequence& TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10351160 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMesh_Sequence>, TMesh_Sequence, TProperty_GroupInterface, TMesh_Sequence*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10351b80 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_HitReaction@@@@@@YAPAU?$TProperty_GroupList@UTMesh_HitReaction@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMesh_HitReaction>* rtti_cast<TProperty_GroupList<TMesh_HitReaction> >(TRTTI*);
// FUNCTION: SHH 0x10351bf0 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_Sequence@@@@@@YAPAU?$TProperty_GroupList@UTMesh_Sequence@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMesh_Sequence>* rtti_cast<TProperty_GroupList<TMesh_Sequence> >(TRTTI*);
// FUNCTION: SHH 0x10351220 ??_E?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10351450 ?SetLength@?$TArray@UTMesh_Sequence@@@@QAEXHABUTMesh_Sequence@@@Z
template void TArray<TMesh_Sequence>::SetLength(int, TMesh_Sequence const&);
// FUNCTION: SHH 0x10351590 ?Add@?$TArray@UTMesh_Sequence@@@@QAEHABUTMesh_Sequence@@@Z
template int TArray<TMesh_Sequence>::Add(TMesh_Sequence const&);
// FUNCTION: SHH 0x10352190 ?MoveToNewBuffer@?$TArray@UTMesh_Sequence@@@@AAEXXZ
template void TArray<TMesh_Sequence>::MoveToNewBuffer();
