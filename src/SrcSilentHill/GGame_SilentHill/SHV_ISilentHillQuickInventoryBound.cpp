#include "SHV_ISilentHillQuickInventoryBound.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;

struct TQuickInventoryBoundData;

// FUNCTION: SHH 0x10d58560 ??0?$TArray@UTQuickInventoryBoundData@@@@QAE@XZ
template TArray<TQuickInventoryBoundData>::TArray();
// FUNCTION: SHH 0x10d585e0 ??1?$TArray@UTQuickInventoryBoundData@@@@UAE@XZ
template TArray<TQuickInventoryBoundData>::~TArray();
// FUNCTION: SHH 0x10d586e0 ?OnHeapSwitch@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapSwitch();
// FUNCTION: SHH 0x10d58720 ?OnHeapReset@?$TArray@UTQuickInventoryBoundData@@@@UAEXXZ
template void TArray<TQuickInventoryBoundData>::OnHeapReset();
// FUNCTION: SHH 0x10d58830 ?At@?$TArray@UTQuickInventoryBoundData@@@@QAEAAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData& TArray<TQuickInventoryBoundData>::At(int);
// FUNCTION: SHH 0x10d58920 ??$Destroy@PAUTQuickInventoryBoundData@@@opt@@YAXPAUTQuickInventoryBoundData@@0@Z
template void opt::Destroy<TQuickInventoryBoundData*>(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59b60 ?Remove@?$TArray@UTQuickInventoryBoundData@@@@QAE_NH@Z
template bool TArray<TQuickInventoryBoundData>::Remove(int);
// FUNCTION: SHH 0x10d59c40 ?Erase@?$TArray@UTQuickInventoryBoundData@@@@QAEXPAUTQuickInventoryBoundData@@0@Z
template void TArray<TQuickInventoryBoundData>::Erase(TQuickInventoryBoundData*, TQuickInventoryBoundData*);
// FUNCTION: SHH 0x10d59d30 ?Expand@?$TArray@UTQuickInventoryBoundData@@@@AAEXH@Z
template void TArray<TQuickInventoryBoundData>::Expand(int);
// FUNCTION: SHH 0x10d59dd0 ?MoveToNewBuffer@?$TArray@UTQuickInventoryBoundData@@@@AAEXXZ
template void TArray<TQuickInventoryBoundData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d59e50 ?SetAllocLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXH@Z
template void TArray<TQuickInventoryBoundData>::SetAllocLength(int);
// FUNCTION: SHH 0x10d59fc0 ?Allocate@?$TArray@UTQuickInventoryBoundData@@@@CAPAUTQuickInventoryBoundData@@H@Z
template TQuickInventoryBoundData* TArray<TQuickInventoryBoundData>::Allocate(int);
// FUNCTION: SHH 0x10d587f0 ??_E?$TArray@UTQuickInventoryBoundData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d58c90 ??1?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAE@XZ
template TProperty_GroupList<TQuickInventoryBoundData>::~TProperty_GroupList();
// FUNCTION: SHH 0x10d58cb0 ?GetTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10d58ce0 ?IsTypeOf@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TQuickInventoryBoundData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10d58d60 ?GetParentTypeInfo@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TQuickInventoryBoundData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10d58d90 ?GetTypeName@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPBDXZ
template char const* TProperty_GroupList<TQuickInventoryBoundData>::GetTypeName();
// FUNCTION: SHH 0x10d58db0 ?NewProperty@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TQuickInventoryBoundData>::NewProperty()const ;
// FUNCTION: SHH 0x10d58e90 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TQuickInventoryBoundData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10d58ec0 ?GetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UBEPAUTQuickInventoryBoundData@@QAXF@Z
template TQuickInventoryBoundData* TProperty_GroupList<TQuickInventoryBoundData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10d58f60 ?SetValue@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEXPAXABQAUTQuickInventoryBoundData@@F@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SetValue(void*, TQuickInventoryBoundData* const&, short);
// FUNCTION: SHH 0x10d59060 ?SerializeList@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10d59190 ?SerializeItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d591f0 ?ConstrainItem@?$TProperty_GroupList@UTQuickInventoryBoundData@@@@MAEXPAXF@Z
template void TProperty_GroupList<TQuickInventoryBoundData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10d59230 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::NewProperty()const ;
// FUNCTION: SHH 0x10d592e0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10d593a0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10d593e0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10d59420 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10d59480 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10d59500 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::Constrain(void*, short);
// FUNCTION: SHH 0x10d595b0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTQuickInventoryBoundData@@@@QAX@Z
template TArray<TQuickInventoryBoundData>& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10d59610 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTQuickInventoryBoundData@@QAXF@Z
template TQuickInventoryBoundData& TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10d596d0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UTQuickInventoryBoundData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TQuickInventoryBoundData>, TQuickInventoryBoundData, TProperty_GroupInterface, TQuickInventoryBoundData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10d59bd0 ??$rtti_cast@U?$TProperty_GroupList@UTQuickInventoryBoundData@@@@@@YAPAU?$TProperty_GroupList@UTQuickInventoryBoundData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TQuickInventoryBoundData>* rtti_cast<TProperty_GroupList<TQuickInventoryBoundData> >(TRTTI*);
// FUNCTION: SHH 0x10d59750 ??_E?$TProperty_GroupList@UTQuickInventoryBoundData@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d597d0 ?SetLength@?$TArray@UTQuickInventoryBoundData@@@@QAEXHABUTQuickInventoryBoundData@@@Z
template void TArray<TQuickInventoryBoundData>::SetLength(int, TQuickInventoryBoundData const&);
// FUNCTION: SHH 0x10d59940 ?Add@?$TArray@UTQuickInventoryBoundData@@@@QAEHABUTQuickInventoryBoundData@@@Z
template int TArray<TQuickInventoryBoundData>::Add(TQuickInventoryBoundData const&);
