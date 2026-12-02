#include "../../SrcCore/GCore/GObjects/BreakProperties.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e25c00 ??0?$TArray@UTGMMeshSpec@@@@QAE@XZ
// FUNCTION: SHH 0x10e25c80 ??1?$TArray@UTGMMeshSpec@@@@UAE@XZ
// FUNCTION: SHH 0x10e25d80 ?OnHeapSwitch@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e25dc0 ?OnHeapReset@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e26120 ??_G?$TArray@UTGMMeshSpec@@@@UAEPAXI@Z

template TArray<TGMMeshSpec>::TArray();
template TArray<TGMMeshSpec>::~TArray();
template void TArray<TGMMeshSpec>::OnHeapSwitch();
template void TArray<TGMMeshSpec>::OnHeapReset();

namespace ChunkSystem { struct TBreakController; }
struct TArchive;
struct TProperty;
struct TRTTI;
// FUNCTION: SHH 0x10e25e90 ??0?$TArray@UTBreakController@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TBreakController>::TArray();
// FUNCTION: SHH 0x10e25f10 ??1?$TArray@UTBreakController@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TBreakController>::~TArray();
// FUNCTION: SHH 0x10e26010 ?OnHeapSwitch@?$TArray@UTBreakController@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TBreakController>::OnHeapSwitch();
// FUNCTION: SHH 0x10e26050 ?OnHeapReset@?$TArray@UTBreakController@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TBreakController>::OnHeapReset();
// FUNCTION: SHH 0x10e261a0 ?At@?$TArray@UTBreakController@ChunkSystem@@@@QAEAAUTBreakController@ChunkSystem@@H@Z
template ChunkSystem::TBreakController& TArray<ChunkSystem::TBreakController>::At(int);
// FUNCTION: SHH 0x10e26290 ??$Destroy@PAUTBreakController@ChunkSystem@@@opt@@YAXPAUTBreakController@ChunkSystem@@0@Z
template void opt::Destroy<ChunkSystem::TBreakController*>(ChunkSystem::TBreakController*, ChunkSystem::TBreakController*);
// FUNCTION: SHH 0x10e26610 ??1?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAE@XZ
template TProperty_GroupList<ChunkSystem::TBreakController>::~TProperty_GroupList();
// FUNCTION: SHH 0x10e26630 ?GetTypeInfo@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TBreakController>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10e26660 ?IsTypeOf@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ChunkSystem::TBreakController>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10e266e0 ?GetParentTypeInfo@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TBreakController>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10e26710 ?GetTypeName@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<ChunkSystem::TBreakController>::GetTypeName();
// FUNCTION: SHH 0x10e26730 ?NewProperty@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ChunkSystem::TBreakController>::NewProperty()const ;
// FUNCTION: SHH 0x10e26810 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ChunkSystem::TBreakController>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10e26840 ?GetValue@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UBEPAUTBreakController@ChunkSystem@@QAXF@Z
template ChunkSystem::TBreakController* TProperty_GroupList<ChunkSystem::TBreakController>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10e268e0 ?SetValue@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEXPAXABQAUTBreakController@ChunkSystem@@F@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SetValue(void*, ChunkSystem::TBreakController* const&, short);
// FUNCTION: SHH 0x10e269e0 ?SerializeList@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10e26b10 ?SerializeItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e26b70 ?ConstrainItem@?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<ChunkSystem::TBreakController>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10e26bb0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::NewProperty()const ;
// FUNCTION: SHH 0x10e26c60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10e26d20 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10e26d60 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10e26da0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10e26e00 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10e26e80 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::Constrain(void*, short);
// FUNCTION: SHH 0x10e26f30 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTBreakController@ChunkSystem@@@@QAX@Z
template TArray<ChunkSystem::TBreakController>& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10e26f90 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTBreakController@ChunkSystem@@QAXF@Z
template ChunkSystem::TBreakController& TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10e27050 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UTBreakController@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TBreakController>, ChunkSystem::TBreakController, TProperty_GroupInterface, ChunkSystem::TBreakController*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10e27150 ?SetLength@?$TArray@UTBreakController@ChunkSystem@@@@QAEXHABUTBreakController@ChunkSystem@@@Z
template void TArray<ChunkSystem::TBreakController>::SetLength(int, ChunkSystem::TBreakController const&);
// FUNCTION: SHH 0x10e27280 ?Add@?$TArray@UTBreakController@ChunkSystem@@@@QAEHABUTBreakController@ChunkSystem@@@Z
template int TArray<ChunkSystem::TBreakController>::Add(ChunkSystem::TBreakController const&);
// FUNCTION: SHH 0x10e27460 ?Remove@?$TArray@UTBreakController@ChunkSystem@@@@QAE_NH@Z
template bool TArray<ChunkSystem::TBreakController>::Remove(int);
// FUNCTION: SHH 0x10e274d0 ??$rtti_cast@U?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@@@YAPAU?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ChunkSystem::TBreakController>* rtti_cast<TProperty_GroupList<ChunkSystem::TBreakController> >(TRTTI*);
// FUNCTION: SHH 0x10e27540 ?Erase@?$TArray@UTBreakController@ChunkSystem@@@@QAEXPAUTBreakController@ChunkSystem@@0@Z
template void TArray<ChunkSystem::TBreakController>::Erase(ChunkSystem::TBreakController*, ChunkSystem::TBreakController*);
// FUNCTION: SHH 0x10e27640 ?Expand@?$TArray@UTBreakController@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TBreakController>::Expand(int);
// FUNCTION: SHH 0x10e276e0 ?MoveToNewBuffer@?$TArray@UTBreakController@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TBreakController>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e277d0 ?SetAllocLength@?$TArray@UTBreakController@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TBreakController>::SetAllocLength(int);
// FUNCTION: SHH 0x10e279b0 ?Allocate@?$TArray@UTBreakController@ChunkSystem@@@@CAPAUTBreakController@ChunkSystem@@H@Z
template ChunkSystem::TBreakController* TArray<ChunkSystem::TBreakController>::Allocate(int);
// FUNCTION: SHH 0x10e26160 ??_E?$TArray@UTBreakController@ChunkSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e270d0 ??_G?$TProperty_GroupList@UTBreakController@ChunkSystem@@@@UAEPAXI@Z
