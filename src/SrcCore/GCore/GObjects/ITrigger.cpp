#include "ITrigger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;
struct TCinematicTriggerData;

// FUNCTION: SHH 0x104ebee0 ?CreateInstance@?$TScriptDefTemplate@UITrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec060 ?GetTypeInfo@?$TScriptDefTemplate@UITrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec090 ?CreateDefaultInstance@?$TScriptDefTemplate@UITrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec7b0 ?CreateInstance@?$TScriptDefTemplate@UITriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec930 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec960 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerBound@@@@MAEPAUIInstance@@XZ

template IInstance* TScriptDefTemplate<ITrigger>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITrigger>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITrigger>::CreateDefaultInstance();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITriggerBound>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateDefaultInstance();
// FUNCTION: SHH 0x104ea000 ??0?$TArray@UTCinematicTriggerData@@@@QAE@XZ
template TArray<TCinematicTriggerData>::TArray();
// FUNCTION: SHH 0x104ea080 ??1?$TArray@UTCinematicTriggerData@@@@UAE@XZ
template TArray<TCinematicTriggerData>::~TArray();
// FUNCTION: SHH 0x104ea180 ?OnHeapSwitch@?$TArray@UTCinematicTriggerData@@@@UAEXXZ
template void TArray<TCinematicTriggerData>::OnHeapSwitch();
// FUNCTION: SHH 0x104ea1c0 ?OnHeapReset@?$TArray@UTCinematicTriggerData@@@@UAEXXZ
template void TArray<TCinematicTriggerData>::OnHeapReset();
// FUNCTION: SHH 0x104ea2d0 ?At@?$TArray@UTCinematicTriggerData@@@@QAEAAUTCinematicTriggerData@@H@Z
template TCinematicTriggerData& TArray<TCinematicTriggerData>::At(int);
// FUNCTION: SHH 0x104ea3c0 ??$Destroy@PAUTCinematicTriggerData@@@opt@@YAXPAUTCinematicTriggerData@@0@Z
template void opt::Destroy<TCinematicTriggerData*>(TCinematicTriggerData*, TCinematicTriggerData*);
// FUNCTION: SHH 0x104eb430 ?SetLength@?$TArray@UTCinematicTriggerData@@@@QAEXHABUTCinematicTriggerData@@@Z
template void TArray<TCinematicTriggerData>::SetLength(int, TCinematicTriggerData const&);
// FUNCTION: SHH 0x104eb570 ?Add@?$TArray@UTCinematicTriggerData@@@@QAEHABUTCinematicTriggerData@@@Z
template int TArray<TCinematicTriggerData>::Add(TCinematicTriggerData const&);
// FUNCTION: SHH 0x104eb7a0 ?Remove@?$TArray@UTCinematicTriggerData@@@@QAE_NH@Z
template bool TArray<TCinematicTriggerData>::Remove(int);
// FUNCTION: SHH 0x104eb960 ?Erase@?$TArray@UTCinematicTriggerData@@@@QAEXPAUTCinematicTriggerData@@0@Z
template void TArray<TCinematicTriggerData>::Erase(TCinematicTriggerData*, TCinematicTriggerData*);
// FUNCTION: SHH 0x104eba50 ?Expand@?$TArray@UTCinematicTriggerData@@@@AAEXH@Z
template void TArray<TCinematicTriggerData>::Expand(int);
// FUNCTION: SHH 0x104ebaf0 ?MoveToNewBuffer@?$TArray@UTCinematicTriggerData@@@@AAEXXZ
template void TArray<TCinematicTriggerData>::MoveToNewBuffer();
// FUNCTION: SHH 0x104ebb70 ?SetAllocLength@?$TArray@UTCinematicTriggerData@@@@QAEXH@Z
template void TArray<TCinematicTriggerData>::SetAllocLength(int);
// FUNCTION: SHH 0x104ebce0 ?Allocate@?$TArray@UTCinematicTriggerData@@@@CAPAUTCinematicTriggerData@@H@Z
template TCinematicTriggerData* TArray<TCinematicTriggerData>::Allocate(int);
// FUNCTION: SHH 0x104ea290 ??_G?$TArray@UTCinematicTriggerData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ea7b0 ??1?$TProperty_GroupList@UTCinematicTriggerData@@@@UAE@XZ
template TProperty_GroupList<TCinematicTriggerData>::~TProperty_GroupList();
// FUNCTION: SHH 0x104ea840 ?GetTypeInfo@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCinematicTriggerData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x104ea870 ?IsTypeOf@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TCinematicTriggerData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x104ea8f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCinematicTriggerData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x104ea920 ?GetTypeName@?$TProperty_GroupList@UTCinematicTriggerData@@@@UAEPBDXZ
template char const* TProperty_GroupList<TCinematicTriggerData>::GetTypeName();
// FUNCTION: SHH 0x104ea940 ?NewProperty@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TCinematicTriggerData>::NewProperty()const ;
// FUNCTION: SHH 0x104eaa20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TCinematicTriggerData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x104eaa50 ?GetValue@?$TProperty_GroupList@UTCinematicTriggerData@@@@UBEPAUTCinematicTriggerData@@QAXF@Z
template TCinematicTriggerData* TProperty_GroupList<TCinematicTriggerData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x104eaaf0 ?SetValue@?$TProperty_GroupList@UTCinematicTriggerData@@@@UAEXPAXABQAUTCinematicTriggerData@@F@Z
template void TProperty_GroupList<TCinematicTriggerData>::SetValue(void*, TCinematicTriggerData* const&, short);
// FUNCTION: SHH 0x104eabf0 ?SerializeList@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TCinematicTriggerData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104ead40 ?SerializeItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TCinematicTriggerData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104eada0 ?ConstrainItem@?$TProperty_GroupList@UTCinematicTriggerData@@@@MAEXPAXF@Z
template void TProperty_GroupList<TCinematicTriggerData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104eade0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::NewProperty()const ;
// FUNCTION: SHH 0x104eae90 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104eaf60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104eafa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x104eafe0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x104eb040 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104eb0c0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::Constrain(void*, short);
// FUNCTION: SHH 0x104eb170 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCinematicTriggerData@@@@QAX@Z
template TArray<TCinematicTriggerData>& TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x104eb1d0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCinematicTriggerData@@QAXF@Z
template TCinematicTriggerData& TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x104eb290 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCinematicTriggerData@@@@UTCinematicTriggerData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TCinematicTriggerData>, TCinematicTriggerData, TProperty_GroupInterface, TCinematicTriggerData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x104eb810 ??$rtti_cast@U?$TProperty_GroupList@UTCinematicTriggerData@@@@@@YAPAU?$TProperty_GroupList@UTCinematicTriggerData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TCinematicTriggerData>* rtti_cast<TProperty_GroupList<TCinematicTriggerData> >(TRTTI*);
