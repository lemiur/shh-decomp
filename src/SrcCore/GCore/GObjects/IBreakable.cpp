#include "IBreakable.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;

struct TBreakableInclusionItem;

// FUNCTION: SHH 0x10355aa0 ??0?$TArray@UTBreakableInclusionItem@@@@QAE@XZ
template TArray<TBreakableInclusionItem>::TArray();
// FUNCTION: SHH 0x10355b20 ??1?$TArray@UTBreakableInclusionItem@@@@UAE@XZ
template TArray<TBreakableInclusionItem>::~TArray();
// FUNCTION: SHH 0x10355c20 ?OnHeapSwitch@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapSwitch();
// FUNCTION: SHH 0x10355c60 ?OnHeapReset@?$TArray@UTBreakableInclusionItem@@@@UAEXXZ
template void TArray<TBreakableInclusionItem>::OnHeapReset();
// FUNCTION: SHH 0x10355de0 ?At@?$TArray@UTBreakableInclusionItem@@@@QAEAAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem& TArray<TBreakableInclusionItem>::At(int);
// FUNCTION: SHH 0x10355ed0 ??$Destroy@PAUTBreakableInclusionItem@@@opt@@YAXPAUTBreakableInclusionItem@@0@Z
template void opt::Destroy<TBreakableInclusionItem*>(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x10357220 ?Remove@?$TArray@UTBreakableInclusionItem@@@@QAE_NH@Z
template bool TArray<TBreakableInclusionItem>::Remove(int);
// FUNCTION: SHH 0x10357300 ?Erase@?$TArray@UTBreakableInclusionItem@@@@QAEXPAUTBreakableInclusionItem@@0@Z
template void TArray<TBreakableInclusionItem>::Erase(TBreakableInclusionItem*, TBreakableInclusionItem*);
// FUNCTION: SHH 0x103573f0 ?Expand@?$TArray@UTBreakableInclusionItem@@@@AAEXH@Z
template void TArray<TBreakableInclusionItem>::Expand(int);
// FUNCTION: SHH 0x10357490 ?MoveToNewBuffer@?$TArray@UTBreakableInclusionItem@@@@AAEXXZ
template void TArray<TBreakableInclusionItem>::MoveToNewBuffer();
// FUNCTION: SHH 0x10357510 ?SetAllocLength@?$TArray@UTBreakableInclusionItem@@@@QAEXH@Z
template void TArray<TBreakableInclusionItem>::SetAllocLength(int);
// FUNCTION: SHH 0x10357680 ?Allocate@?$TArray@UTBreakableInclusionItem@@@@CAPAUTBreakableInclusionItem@@H@Z
template TBreakableInclusionItem* TArray<TBreakableInclusionItem>::Allocate(int);
// FUNCTION: SHH 0x10355da0 ??_G?$TArray@UTBreakableInclusionItem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10356290 ??1?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAE@XZ
template TProperty_GroupList<TBreakableInclusionItem>::~TProperty_GroupList();
// FUNCTION: SHH 0x10356310 ?GetTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10356340 ?IsTypeOf@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TBreakableInclusionItem>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x103563c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TBreakableInclusionItem>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x103563f0 ?GetTypeName@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPBDXZ
template char const* TProperty_GroupList<TBreakableInclusionItem>::GetTypeName();
// FUNCTION: SHH 0x10356410 ?NewProperty@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TBreakableInclusionItem>::NewProperty()const ;
// FUNCTION: SHH 0x103564f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TBreakableInclusionItem>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10356520 ?GetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UBEPAUTBreakableInclusionItem@@QAXF@Z
template TBreakableInclusionItem* TProperty_GroupList<TBreakableInclusionItem>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x103565c0 ?SetValue@?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEXPAXABQAUTBreakableInclusionItem@@F@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SetValue(void*, TBreakableInclusionItem* const&, short);
// FUNCTION: SHH 0x103566e0 ?SerializeList@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10356830 ?SerializeItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TBreakableInclusionItem>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356890 ?ConstrainItem@?$TProperty_GroupList@UTBreakableInclusionItem@@@@MAEXPAXF@Z
template void TProperty_GroupList<TBreakableInclusionItem>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103568d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::NewProperty()const ;
// FUNCTION: SHH 0x10356980 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10356a60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10356aa0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10356ae0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10356b40 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10356bc0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::Constrain(void*, short);
// FUNCTION: SHH 0x10356c70 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTBreakableInclusionItem@@@@QAX@Z
template TArray<TBreakableInclusionItem>& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10356cd0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTBreakableInclusionItem@@QAXF@Z
template TBreakableInclusionItem& TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10356d90 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@UTBreakableInclusionItem@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TBreakableInclusionItem>, TBreakableInclusionItem, TProperty_GroupInterface, TBreakableInclusionItem*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10357290 ??$rtti_cast@U?$TProperty_GroupList@UTBreakableInclusionItem@@@@@@YAPAU?$TProperty_GroupList@UTBreakableInclusionItem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TBreakableInclusionItem>* rtti_cast<TProperty_GroupList<TBreakableInclusionItem> >(TRTTI*);
// FUNCTION: SHH 0x10356e10 ??_E?$TProperty_GroupList@UTBreakableInclusionItem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10356e90 ?SetLength@?$TArray@UTBreakableInclusionItem@@@@QAEXHABUTBreakableInclusionItem@@@Z
template void TArray<TBreakableInclusionItem>::SetLength(int, TBreakableInclusionItem const&);
// FUNCTION: SHH 0x10357000 ?Add@?$TArray@UTBreakableInclusionItem@@@@QAEHABUTBreakableInclusionItem@@@Z
template int TArray<TBreakableInclusionItem>::Add(TBreakableInclusionItem const&);
