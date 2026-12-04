#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "ICharacter.h"
struct ICharacter;
#include "IAIHint.h"
// FUNCTION: SHH 0x106b4860 ?FindItem@?$TArray@I@@QBE_NABIAAH@Z

template bool TArray<unsigned int>::FindItem(unsigned int const&, int&)const ;

#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "InstanceManager.h"

struct ICharacter;
struct TAIHintDependency;
struct TArchive;
struct TProperty;
struct TRTTI;

// FUNCTION: SHH 0x106b48d0 ?Contains@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBE_NABU?$IInstancePtr@UICharacter@@@@@Z
template bool TArray<IInstancePtr<ICharacter> >::Contains(IInstancePtr<ICharacter> const&)const ;
// FUNCTION: SHH 0x106b4960 ??0?$TArray@UTAIHintDependency@@@@QAE@XZ
template TArray<TAIHintDependency>::TArray();
// FUNCTION: SHH 0x106b49e0 ??1?$TArray@UTAIHintDependency@@@@UAE@XZ
template TArray<TAIHintDependency>::~TArray();
// FUNCTION: SHH 0x106b4b10 ?OnHeapSwitch@?$TArray@UTAIHintDependency@@@@UAEXXZ
template void TArray<TAIHintDependency>::OnHeapSwitch();
// FUNCTION: SHH 0x106b4b50 ?OnHeapReset@?$TArray@UTAIHintDependency@@@@UAEXXZ
template void TArray<TAIHintDependency>::OnHeapReset();
// FUNCTION: SHH 0x106b4c50 ??0?$TArray@UTLiveObjectData@IAIHint@@@@QAE@XZ
template TArray<IAIHint::TLiveObjectData>::TArray();
// FUNCTION: SHH 0x106b4cd0 ??1?$TArray@UTLiveObjectData@IAIHint@@@@UAE@XZ
template TArray<IAIHint::TLiveObjectData>::~TArray();
// FUNCTION: SHH 0x106b4e00 ?OnHeapSwitch@?$TArray@UTLiveObjectData@IAIHint@@@@UAEXXZ
template void TArray<IAIHint::TLiveObjectData>::OnHeapSwitch();
// FUNCTION: SHH 0x106b4e40 ?OnHeapReset@?$TArray@UTLiveObjectData@IAIHint@@@@UAEXXZ
template void TArray<IAIHint::TLiveObjectData>::OnHeapReset();
// FUNCTION: SHH 0x106b5020 ?At@?$TArray@UTAIHintDependency@@@@QAEAAUTAIHintDependency@@H@Z
template TAIHintDependency& TArray<TAIHintDependency>::At(int);
// FUNCTION: SHH 0x106b5770 ??1?$TProperty_GroupList@UTAIHintDependency@@@@UAE@XZ
template TProperty_GroupList<TAIHintDependency>::~TProperty_GroupList();
// FUNCTION: SHH 0x106b5790 ??1?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAE@XZ
template TProperty_GroupList<IAIHint::TLiveObjectData>::~TProperty_GroupList();
// FUNCTION: SHH 0x106b57c0 ?GetTypeInfo@?$TProperty_GroupList@UTAIHintDependency@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIHintDependency>::GetTypeInfo()const ;
// FUNCTION: SHH 0x106b57f0 ?IsTypeOf@?$TProperty_GroupList@UTAIHintDependency@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAIHintDependency>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106b5870 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIHintDependency@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIHintDependency>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106b58a0 ?GetTypeName@?$TProperty_GroupList@UTAIHintDependency@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAIHintDependency>::GetTypeName();
// FUNCTION: SHH 0x106b58c0 ?NewProperty@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAIHintDependency>::NewProperty()const ;
// FUNCTION: SHH 0x106b59a0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAIHintDependency>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x106b59d0 ?GetValue@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAUTAIHintDependency@@QAXF@Z
template TAIHintDependency* TProperty_GroupList<TAIHintDependency>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106b5a70 ?SetValue@?$TProperty_GroupList@UTAIHintDependency@@@@UAEXPAXABQAUTAIHintDependency@@F@Z
template void TProperty_GroupList<TAIHintDependency>::SetValue(void*, TAIHintDependency* const&, short);
// FUNCTION: SHH 0x106b5b90 ?SerializeList@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAIHintDependency>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106b5cc0 ?SerializeItem@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAIHintDependency>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b5d20 ?ConstrainItem@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAIHintDependency>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106b5d60 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::NewProperty()const ;
// FUNCTION: SHH 0x106b5e10 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106b5ed0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106b5f10 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x106b5f50 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106b5fb0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b6030 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::Constrain(void*, short);
// FUNCTION: SHH 0x106b60e0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIHintDependency@@@@QAX@Z
template TArray<TAIHintDependency>& TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetList(void* const)const ;
// FUNCTION: SHH 0x106b6140 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIHintDependency@@QAXF@Z
template TAIHintDependency& TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x106b6200 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106b6280 ?GetTypeInfo@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IAIHint::TLiveObjectData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x106b62b0 ?IsTypeOf@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<IAIHint::TLiveObjectData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106b6330 ?GetParentTypeInfo@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IAIHint::TLiveObjectData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106b6360 ?GetTypeName@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEPBDXZ
template char const* TProperty_GroupList<IAIHint::TLiveObjectData>::GetTypeName();
// FUNCTION: SHH 0x106b6380 ?NewProperty@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<IAIHint::TLiveObjectData>::NewProperty()const ;
// FUNCTION: SHH 0x106b6460 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<IAIHint::TLiveObjectData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x106b6490 ?GetValue@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAUTLiveObjectData@IAIHint@@QAXF@Z
template IAIHint::TLiveObjectData* TProperty_GroupList<IAIHint::TLiveObjectData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106b6530 ?SetValue@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEXPAXABQAUTLiveObjectData@IAIHint@@F@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SetValue(void*, IAIHint::TLiveObjectData* const&, short);
// FUNCTION: SHH 0x106b6630 ?SerializeList@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106b6760 ?SerializeItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b67c0 ?ConstrainItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXPAXF@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106b6800 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::NewProperty()const ;
// FUNCTION: SHH 0x106b68b0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106b6970 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106b69b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x106b69f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106b6a50 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b6ad0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::Constrain(void*, short);
// FUNCTION: SHH 0x106b6b80 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTLiveObjectData@IAIHint@@@@QAX@Z
template TArray<IAIHint::TLiveObjectData>& TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x106b6be0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTLiveObjectData@IAIHint@@QAXF@Z
template IAIHint::TLiveObjectData& TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x106b6ca0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106b6e20 ?SetLength@?$TArray@UTAIHintDependency@@@@QAEXHABUTAIHintDependency@@@Z
template void TArray<TAIHintDependency>::SetLength(int, TAIHintDependency const&);
// FUNCTION: SHH 0x106b6fc0 ?Add@?$TArray@UTAIHintDependency@@@@QAEHABUTAIHintDependency@@@Z
template int TArray<TAIHintDependency>::Add(TAIHintDependency const&);
// FUNCTION: SHH 0x106b7270 ?Remove@?$TArray@UTAIHintDependency@@@@QAE_NH@Z
template bool TArray<TAIHintDependency>::Remove(int);
// FUNCTION: SHH 0x106b72e0 ?SetLength@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXHABUTLiveObjectData@IAIHint@@@Z
template void TArray<IAIHint::TLiveObjectData>::SetLength(int, IAIHint::TLiveObjectData const&);
// FUNCTION: SHH 0x106b7400 ?Add@?$TArray@UTLiveObjectData@IAIHint@@@@QAEHABUTLiveObjectData@IAIHint@@@Z
template int TArray<IAIHint::TLiveObjectData>::Add(IAIHint::TLiveObjectData const&);
// FUNCTION: SHH 0x106b75d0 ?Remove@?$TArray@UTLiveObjectData@IAIHint@@@@QAE_NH@Z
template bool TArray<IAIHint::TLiveObjectData>::Remove(int);
// FUNCTION: SHH 0x106b7940 ??$rtti_cast@U?$TProperty_GroupList@UTAIHintDependency@@@@@@YAPAU?$TProperty_GroupList@UTAIHintDependency@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAIHintDependency>* rtti_cast<TProperty_GroupList<TAIHintDependency> >(TRTTI*);
// FUNCTION: SHH 0x106b79b0 ??$rtti_cast@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@@@YAPAU?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@PAUTRTTI@@@Z
template TProperty_GroupList<IAIHint::TLiveObjectData>* rtti_cast<TProperty_GroupList<IAIHint::TLiveObjectData> >(TRTTI*);
// FUNCTION: SHH 0x106b7a20 ?Erase@?$TArray@UTAIHintDependency@@@@QAEXPAUTAIHintDependency@@0@Z
template void TArray<TAIHintDependency>::Erase(TAIHintDependency*, TAIHintDependency*);
// FUNCTION: SHH 0x106b7b80 ?Expand@?$TArray@UTAIHintDependency@@@@AAEXH@Z
template void TArray<TAIHintDependency>::Expand(int);
// FUNCTION: SHH 0x106b7c20 ?MoveToNewBuffer@?$TArray@UTAIHintDependency@@@@AAEXXZ
template void TArray<TAIHintDependency>::MoveToNewBuffer();
// FUNCTION: SHH 0x106b7ce0 ?At@?$TArray@UTLiveObjectData@IAIHint@@@@QAEAAUTLiveObjectData@IAIHint@@H@Z
template IAIHint::TLiveObjectData& TArray<IAIHint::TLiveObjectData>::At(int);
// FUNCTION: SHH 0x106b7dd0 ?Erase@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXPAUTLiveObjectData@IAIHint@@0@Z
template void TArray<IAIHint::TLiveObjectData>::Erase(IAIHint::TLiveObjectData*, IAIHint::TLiveObjectData*);
// FUNCTION: SHH 0x106b7f00 ?Expand@?$TArray@UTLiveObjectData@IAIHint@@@@AAEXH@Z
template void TArray<IAIHint::TLiveObjectData>::Expand(int);
// FUNCTION: SHH 0x106b7fa0 ?MoveToNewBuffer@?$TArray@UTLiveObjectData@IAIHint@@@@AAEXXZ
template void TArray<IAIHint::TLiveObjectData>::MoveToNewBuffer();
// FUNCTION: SHH 0x106b8020 ?SetAllocLength@?$TArray@UTAIHintDependency@@@@QAEXH@Z
template void TArray<TAIHintDependency>::SetAllocLength(int);
// FUNCTION: SHH 0x106b81c0 ?Allocate@?$TArray@UTAIHintDependency@@@@CAPAUTAIHintDependency@@H@Z
template TAIHintDependency* TArray<TAIHintDependency>::Allocate(int);
// FUNCTION: SHH 0x106b8210 ?SetAllocLength@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXH@Z
template void TArray<IAIHint::TLiveObjectData>::SetAllocLength(int);
// FUNCTION: SHH 0x106b8370 ?Allocate@?$TArray@UTLiveObjectData@IAIHint@@@@CAPAUTLiveObjectData@IAIHint@@H@Z
template IAIHint::TLiveObjectData* TArray<IAIHint::TLiveObjectData>::Allocate(int);
// FUNCTION: SHH 0x106b8660 ?CreateInstance@?$TScriptDefTemplate@UIAIHint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IAIHint>::CreateInstance();
// FUNCTION: SHH 0x106b87e0 ?GetTypeInfo@?$TScriptDefTemplate@UIAIHint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IAIHint>::GetTypeInfo();
// FUNCTION: SHH 0x106b8810 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAIHint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IAIHint>::CreateDefaultInstance();
// FUNCTION: SHH 0x106b4f40 ??_G?$TArray@UTAIHintDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b4f80 ??_G?$TArray@UTLiveObjectData@IAIHint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b6d20 ??_E?$TProperty_GroupList@UTAIHintDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b6d60 ??_E?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEPAXI@Z
