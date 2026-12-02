#include "SHV_IWaterRippleTrigger.h"
#include "TProperty.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

struct TWaterRippleParticleData;

// FUNCTION: SHH 0x10e40e20 ??0?$TArray@UTWaterRippleParticleData@@@@QAE@XZ
template TArray<TWaterRippleParticleData>::TArray();
// FUNCTION: SHH 0x10e40ea0 ??1?$TArray@UTWaterRippleParticleData@@@@UAE@XZ
template TArray<TWaterRippleParticleData>::~TArray();
// FUNCTION: SHH 0x10e40fa0 ?OnHeapSwitch@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapSwitch();
// FUNCTION: SHH 0x10e40fe0 ?OnHeapReset@?$TArray@UTWaterRippleParticleData@@@@UAEXXZ
template void TArray<TWaterRippleParticleData>::OnHeapReset();
// FUNCTION: SHH 0x10e417d0 ?At@?$TArray@UTWaterRippleParticleData@@@@QAEAAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData& TArray<TWaterRippleParticleData>::At(int);
// FUNCTION: SHH 0x10e418c0 ?At@?$TArray@UTWaterRippleParticleData@@@@QBEABUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData const& TArray<TWaterRippleParticleData>::At(int)const ;
// FUNCTION: SHH 0x10e419b0 ??$Destroy@PAUTWaterRippleParticleData@@@opt@@YAXPAUTWaterRippleParticleData@@0@Z
template void opt::Destroy<TWaterRippleParticleData*>(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e421b0 ??1?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAE@XZ
// FUNCTION: SHH 0x10e421d0 ?GetTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e42200 ?IsTypeOf@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e42280 ?GetParentTypeInfo@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e422b0 ?GetTypeName@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPBDXZ
// FUNCTION: SHH 0x10e422d0 ?NewProperty@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e423b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAXQAXF@Z
// FUNCTION: SHH 0x10e423e0 ?GetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UBEPAUTWaterRippleParticleData@@QAXF@Z
// FUNCTION: SHH 0x10e42480 ?SetValue@?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEXPAXABQAUTWaterRippleParticleData@@F@Z
// FUNCTION: SHH 0x10e42590 ?SerializeList@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x10e426c0 ?SerializeItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e42720 ?ConstrainItem@?$TProperty_GroupList@UTWaterRippleParticleData@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x10e42c80 ??_E?$TProperty_GroupList@UTWaterRippleParticleData@@@@UAEPAXI@Z
template struct TProperty_GroupList<TWaterRippleParticleData>;
// FUNCTION: SHH 0x10e42760 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e42810 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
// FUNCTION: SHH 0x10e428d0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
// FUNCTION: SHH 0x10e42910 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
// FUNCTION: SHH 0x10e42950 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
// FUNCTION: SHH 0x10e429b0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e42a30 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x10e42ae0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTWaterRippleParticleData@@@@QAX@Z
// FUNCTION: SHH 0x10e42b40 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTWaterRippleParticleData@@QAXF@Z
// FUNCTION: SHH 0x10e42c00 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x10e42cc0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@UTWaterRippleParticleData@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
template struct TPropertyTemplateBase<TProperty_GroupList<TWaterRippleParticleData>, TWaterRippleParticleData, TProperty_GroupInterface, TWaterRippleParticleData*>;
// FUNCTION: SHH 0x10e433a0 ??$rtti_cast@U?$TProperty_GroupList@UTWaterRippleParticleData@@@@@@YAPAU?$TProperty_GroupList@UTWaterRippleParticleData@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TWaterRippleParticleData>* rtti_cast<TProperty_GroupList<TWaterRippleParticleData> >(TRTTI*);
// FUNCTION: SHH 0x10e42d00 ?SetLength@?$TArray@UTWaterRippleParticleData@@@@QAEXHABUTWaterRippleParticleData@@@Z
template void TArray<TWaterRippleParticleData>::SetLength(int, TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e42e90 ?Add@?$TArray@UTWaterRippleParticleData@@@@QAEHABUTWaterRippleParticleData@@@Z
template int TArray<TWaterRippleParticleData>::Add(TWaterRippleParticleData const&);
// FUNCTION: SHH 0x10e43110 ?Remove@?$TArray@UTWaterRippleParticleData@@@@QAE_NH@Z
template bool TArray<TWaterRippleParticleData>::Remove(int);
// FUNCTION: SHH 0x10e43410 ?Erase@?$TArray@UTWaterRippleParticleData@@@@QAEXPAUTWaterRippleParticleData@@0@Z
template void TArray<TWaterRippleParticleData>::Erase(TWaterRippleParticleData*, TWaterRippleParticleData*);
// FUNCTION: SHH 0x10e43520 ?Expand@?$TArray@UTWaterRippleParticleData@@@@AAEXH@Z
template void TArray<TWaterRippleParticleData>::Expand(int);
// FUNCTION: SHH 0x10e435c0 ?MoveToNewBuffer@?$TArray@UTWaterRippleParticleData@@@@AAEXXZ
template void TArray<TWaterRippleParticleData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e436c0 ?SetAllocLength@?$TArray@UTWaterRippleParticleData@@@@QAEXH@Z
template void TArray<TWaterRippleParticleData>::SetAllocLength(int);
// FUNCTION: SHH 0x10e43830 ?Allocate@?$TArray@UTWaterRippleParticleData@@@@CAPAUTWaterRippleParticleData@@H@Z
template TWaterRippleParticleData* TArray<TWaterRippleParticleData>::Allocate(int);
// FUNCTION: SHH 0x10e41750 ??_E?$TArray@UTWaterRippleParticleData@@@@UAEPAXI@Z
