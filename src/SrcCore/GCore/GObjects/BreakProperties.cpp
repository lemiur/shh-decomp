#include "ChunkMeshTemplate.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"

namespace ChunkSystem { struct TChunkMeshTemplate; }
struct TArchive;
struct TProperty;
struct TRTTI;

// FUNCTION: SHH 0x104fecc0 ??0?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAE@XZ
template TArray<ChunkSystem::TChunkMeshTemplate>::TArray();
// FUNCTION: SHH 0x104fed40 ??1?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ
template TArray<ChunkSystem::TChunkMeshTemplate>::~TArray();
// FUNCTION: SHH 0x104fee40 ?OnHeapSwitch@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::OnHeapSwitch();
// FUNCTION: SHH 0x104fee80 ?OnHeapReset@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::OnHeapReset();
// FUNCTION: SHH 0x104ff240 ?At@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEAAUTChunkMeshTemplate@ChunkSystem@@H@Z
template ChunkSystem::TChunkMeshTemplate& TArray<ChunkSystem::TChunkMeshTemplate>::At(int);
// FUNCTION: SHH 0x104ff340 ?Expand@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXH@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::Expand(int);
// FUNCTION: SHH 0x104ff460 ??$Destroy@PAUTChunkMeshTemplate@ChunkSystem@@@opt@@YAXPAUTChunkMeshTemplate@ChunkSystem@@0@Z
template void opt::Destroy<ChunkSystem::TChunkMeshTemplate*>(ChunkSystem::TChunkMeshTemplate*, ChunkSystem::TChunkMeshTemplate*);
// FUNCTION: SHH 0x104ff7e0 ??1?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAE@XZ
template TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x104ff800 ?GetTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x104ff830 ?IsTypeOf@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x104ff8b0 ?GetParentTypeInfo@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x104ff8e0 ?GetTypeName@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPBDXZ
template char const* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetTypeName();
// FUNCTION: SHH 0x104ff900 ?NewProperty@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x104ff9e0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x104ffa10 ?GetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UBEPAUTChunkMeshTemplate@ChunkSystem@@QAXF@Z
template ChunkSystem::TChunkMeshTemplate* TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x104ffbe0 ?SerializeList@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104ffd40 ?SerializeItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104ffda0 ?ConstrainItem@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@MAEXPAXF@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104ffde0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::NewProperty()const ;
// FUNCTION: SHH 0x104ffe90 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104fff80 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104fffc0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10500000 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10500060 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x105000e0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x105002b0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UTChunkMeshTemplate@ChunkSystem@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>, ChunkSystem::TChunkMeshTemplate, TProperty_GroupInterface, ChunkSystem::TChunkMeshTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10500500 ?Remove@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAE_NH@Z
template bool TArray<ChunkSystem::TChunkMeshTemplate>::Remove(int);
// FUNCTION: SHH 0x10500570 ?SetAllocLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXH@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::SetAllocLength(int);
// FUNCTION: SHH 0x105006f0 ?Allocate@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@CAPAUTChunkMeshTemplate@ChunkSystem@@H@Z
template ChunkSystem::TChunkMeshTemplate* TArray<ChunkSystem::TChunkMeshTemplate>::Allocate(int);
// FUNCTION: SHH 0x10500a10 ??$rtti_cast@U?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@@@YAPAU?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>* rtti_cast<TProperty_GroupList<ChunkSystem::TChunkMeshTemplate> >(TRTTI*);

// FUNCTION: SHH 0x104ff1c0 ??_E?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ffab0 ?SetValue@?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEXPAXABQAUTChunkMeshTemplate@ChunkSystem@@F@Z
template void TProperty_GroupList<ChunkSystem::TChunkMeshTemplate>::SetValue(void*, ChunkSystem::TChunkMeshTemplate* const&, short);

// FUNCTION: SHH 0x104ff3e0 ?MoveToNewBuffer@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@AAEXXZ
template void TArray<ChunkSystem::TChunkMeshTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x105003b0 ?SetLength@?$TArray@UTChunkMeshTemplate@ChunkSystem@@@@QAEXHABUTChunkMeshTemplate@ChunkSystem@@@Z
template void TArray<ChunkSystem::TChunkMeshTemplate>::SetLength(int, ChunkSystem::TChunkMeshTemplate const&);

// FUNCTION: SHH 0x10500330 ??_G?$TProperty_GroupList@UTChunkMeshTemplate@ChunkSystem@@@@UAEPAXI@Z
