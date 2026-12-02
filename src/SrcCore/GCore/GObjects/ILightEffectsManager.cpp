#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ILightEffectsManager.h"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;

struct ILightEffectsManager;
struct TLightEffectInstance;

// FUNCTION: SHH 0x107c2410 ??0?$TArray@PAUILightEffectsManager@@@@QAE@XZ
// FUNCTION: SHH 0x107c2490 ??1?$TArray@PAUILightEffectsManager@@@@UAE@XZ
// FUNCTION: SHH 0x107c2580 ?OnHeapSwitch@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c25c0 ?OnHeapReset@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c2820 ??_G?$TArray@PAUILightEffectsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c3310 ?At@?$TArray@PAUILightEffectsManager@@@@QAEAAPAUILightEffectsManager@@H@Z

template TArray<ILightEffectsManager*>::TArray();
template TArray<ILightEffectsManager*>::~TArray();
template void TArray<ILightEffectsManager*>::OnHeapSwitch();
template void TArray<ILightEffectsManager*>::OnHeapReset();
template ILightEffectsManager*& TArray<ILightEffectsManager*>::At(int);
// FUNCTION: SHH 0x107c1b30 ??1?$IInstancePtr@UILightEffectsManager@@@@QAE@XZ
template IInstancePtr<ILightEffectsManager>::~IInstancePtr();
// FUNCTION: SHH 0x107c1dd0 ??0?$TArray@UTLightEffectInstance@@@@QAE@XZ
template TArray<TLightEffectInstance>::TArray();
// FUNCTION: SHH 0x107c1e50 ??1?$TArray@UTLightEffectInstance@@@@UAE@XZ
template TArray<TLightEffectInstance>::~TArray();
// FUNCTION: SHH 0x107c1f80 ?OnHeapSwitch@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x107c1fc0 ?OnHeapReset@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapReset();
// FUNCTION: SHH 0x107c29c0 ?At@?$TArray@UTLightEffectInstance@@@@QAEAAUTLightEffectInstance@@H@Z
template TLightEffectInstance& TArray<TLightEffectInstance>::At(int);
// FUNCTION: SHH 0x107c2ac0 ?Add@?$TArray@UTLightEffectInstance@@@@QAEHABUTLightEffectInstance@@@Z
template int TArray<TLightEffectInstance>::Add(TLightEffectInstance const&);
// FUNCTION: SHH 0x107c2d20 ?Erase@?$TArray@UTLightEffectInstance@@@@QAEXPAUTLightEffectInstance@@0@Z
template void TArray<TLightEffectInstance>::Erase(TLightEffectInstance*, TLightEffectInstance*);
// FUNCTION: SHH 0x107c71e0 ?Remove@?$TArray@UTLightEffectInstance@@@@QAE_NH@Z
template bool TArray<TLightEffectInstance>::Remove(int);
// FUNCTION: SHH 0x107c7250 ?Expand@?$TArray@UTLightEffectInstance@@@@AAEXH@Z
template void TArray<TLightEffectInstance>::Expand(int);
// FUNCTION: SHH 0x107c7f20 ?Allocate@?$TArray@UTLightEffectInstance@@@@CAPAUTLightEffectInstance@@H@Z
template TLightEffectInstance* TArray<TLightEffectInstance>::Allocate(int);
// FUNCTION: SHH 0x107c27a0 ??_E?$TArray@UTLightEffectInstance@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107c4540 ??1?$TProperty_GroupList@UTLightEffectInstance@@@@UAE@XZ
template TProperty_GroupList<TLightEffectInstance>::~TProperty_GroupList();
// FUNCTION: SHH 0x107c5100 ?GetTypeInfo@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInstance>::GetTypeInfo()const ;
// FUNCTION: SHH 0x107c5130 ?IsTypeOf@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLightEffectInstance>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x107c51b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTLightEffectInstance@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInstance>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x107c51e0 ?GetTypeName@?$TProperty_GroupList@UTLightEffectInstance@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLightEffectInstance>::GetTypeName();
// FUNCTION: SHH 0x107c5200 ?NewProperty@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLightEffectInstance>::NewProperty()const ;
// FUNCTION: SHH 0x107c52e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLightEffectInstance>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x107c5310 ?GetValue@?$TProperty_GroupList@UTLightEffectInstance@@@@UBEPAUTLightEffectInstance@@QAXF@Z
template TLightEffectInstance* TProperty_GroupList<TLightEffectInstance>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x107c53b0 ?SetValue@?$TProperty_GroupList@UTLightEffectInstance@@@@UAEXPAXABQAUTLightEffectInstance@@F@Z
template void TProperty_GroupList<TLightEffectInstance>::SetValue(void*, TLightEffectInstance* const&, short);
// FUNCTION: SHH 0x107c54f0 ?SerializeList@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLightEffectInstance>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x107c5680 ?SerializeItem@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLightEffectInstance>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c56e0 ?ConstrainItem@?$TProperty_GroupList@UTLightEffectInstance@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLightEffectInstance>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x107c5720 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::NewProperty()const ;
// FUNCTION: SHH 0x107c57d0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x107c58d0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x107c5910 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x107c5950 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x107c59b0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x107c5a30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::Constrain(void*, short);
// FUNCTION: SHH 0x107c5ae0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLightEffectInstance@@@@QAX@Z
template TArray<TLightEffectInstance>& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetList(void* const)const ;
// FUNCTION: SHH 0x107c5b40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLightEffectInstance@@QAXF@Z
template TLightEffectInstance& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x107c5c00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInstance@@@@UTLightEffectInstance@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLightEffectInstance>, TLightEffectInstance, TProperty_GroupInterface, TLightEffectInstance*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x107c7710 ??$rtti_cast@U?$TProperty_GroupList@UTLightEffectInstance@@@@@@YAPAU?$TProperty_GroupList@UTLightEffectInstance@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLightEffectInstance>* rtti_cast<TProperty_GroupList<TLightEffectInstance> >(TRTTI*);
// FUNCTION: SHH 0x107c68f0 ??_E?$TProperty_GroupList@UTLightEffectInstance@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107c7db0 ?SetAllocLength@?$TArray@UTLightEffectInstance@@@@QAEXH@Z
template void TArray<TLightEffectInstance>::SetAllocLength(int);
