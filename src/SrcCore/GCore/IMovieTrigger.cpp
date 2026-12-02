#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IMovieTrigger.h"
#include "TProperty.h"
#include "StdRTTI.h"
struct TArchive;
struct TProperty;
struct TRTTI;
struct TMovieMesh;

// FUNCTION: SHH 0x10378050 ??0?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAE@XZ
// FUNCTION: SHH 0x103780d0 ??1?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAE@XZ
// FUNCTION: SHH 0x103781d0 ?Clear@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXXZ
// FUNCTION: SHH 0x10378260 ?OnHeapSwitch@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x103782a0 ?OnHeapReset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x10378680 ?At@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEAAUTLineEntry@TMovieSubtitleManager@@H@Z
// FUNCTION: SHH 0x10378770 ??$Destroy@PAUTLineEntry@TMovieSubtitleManager@@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@0@Z

template TArray<TMovieSubtitleManager::TLineEntry>::TArray();
template TArray<TMovieSubtitleManager::TLineEntry>::~TArray();
template void TArray<TMovieSubtitleManager::TLineEntry>::Clear();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapSwitch();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapReset();
template TMovieSubtitleManager::TLineEntry& TArray<TMovieSubtitleManager::TLineEntry>::At(int);
template void opt::Destroy<TMovieSubtitleManager::TLineEntry*>(TMovieSubtitleManager::TLineEntry*, TMovieSubtitleManager::TLineEntry*);
// FUNCTION: SHH 0x10378370 ??0?$TArray@UTMovieMesh@@@@QAE@XZ
template TArray<TMovieMesh>::TArray();
// FUNCTION: SHH 0x103783f0 ??1?$TArray@UTMovieMesh@@@@UAE@XZ
template TArray<TMovieMesh>::~TArray();
// FUNCTION: SHH 0x103784f0 ?OnHeapSwitch@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10378530 ?OnHeapReset@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapReset();
// FUNCTION: SHH 0x103787e0 ?At@?$TArray@UTMovieMesh@@@@QAEAAUTMovieMesh@@H@Z
template TMovieMesh& TArray<TMovieMesh>::At(int);
// FUNCTION: SHH 0x103788d0 ??$Destroy@PAUTMovieMesh@@@opt@@YAXPAUTMovieMesh@@0@Z
template void opt::Destroy<TMovieMesh*>(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379910 ?SetLength@?$TArray@UTMovieMesh@@@@QAEXHABUTMovieMesh@@@Z
template void TArray<TMovieMesh>::SetLength(int, TMovieMesh const&);
// FUNCTION: SHH 0x10379a50 ?Add@?$TArray@UTMovieMesh@@@@QAEHABUTMovieMesh@@@Z
template int TArray<TMovieMesh>::Add(TMovieMesh const&);
// FUNCTION: SHH 0x10379ca0 ?Remove@?$TArray@UTMovieMesh@@@@QAE_NH@Z
template bool TArray<TMovieMesh>::Remove(int);
// FUNCTION: SHH 0x10379e50 ?Erase@?$TArray@UTMovieMesh@@@@QAEXPAUTMovieMesh@@0@Z
template void TArray<TMovieMesh>::Erase(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379f40 ?Expand@?$TArray@UTMovieMesh@@@@AAEXH@Z
template void TArray<TMovieMesh>::Expand(int);
// FUNCTION: SHH 0x10379fe0 ?MoveToNewBuffer@?$TArray@UTMovieMesh@@@@AAEXXZ
template void TArray<TMovieMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x1037a060 ?SetAllocLength@?$TArray@UTMovieMesh@@@@QAEXH@Z
template void TArray<TMovieMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x1037a1d0 ?Allocate@?$TArray@UTMovieMesh@@@@CAPAUTMovieMesh@@H@Z
template TMovieMesh* TArray<TMovieMesh>::Allocate(int);
// FUNCTION: SHH 0x10378640 ??_E?$TArray@UTMovieMesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10378c50 ??1?$TProperty_GroupList@UTMovieMesh@@@@UAE@XZ
template TProperty_GroupList<TMovieMesh>::~TProperty_GroupList();
// FUNCTION: SHH 0x10378d00 ?GetTypeInfo@?$TProperty_GroupList@UTMovieMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMovieMesh>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10378d30 ?IsTypeOf@?$TProperty_GroupList@UTMovieMesh@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMovieMesh>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10378db0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMovieMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMovieMesh>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10378de0 ?GetTypeName@?$TProperty_GroupList@UTMovieMesh@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMovieMesh>::GetTypeName();
// FUNCTION: SHH 0x10378e00 ?NewProperty@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMovieMesh>::NewProperty()const ;
// FUNCTION: SHH 0x10378ee0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMovieMesh>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10378f10 ?GetValue@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAUTMovieMesh@@QAXF@Z
template TMovieMesh* TProperty_GroupList<TMovieMesh>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10378fb0 ?SetValue@?$TProperty_GroupList@UTMovieMesh@@@@UAEXPAXABQAUTMovieMesh@@F@Z
template void TProperty_GroupList<TMovieMesh>::SetValue(void*, TMovieMesh* const&, short);
// FUNCTION: SHH 0x103790c0 ?SerializeList@?$TProperty_GroupList@UTMovieMesh@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMovieMesh>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10379220 ?SerializeItem@?$TProperty_GroupList@UTMovieMesh@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMovieMesh>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10379280 ?ConstrainItem@?$TProperty_GroupList@UTMovieMesh@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMovieMesh>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103792c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::NewProperty()const ;
// FUNCTION: SHH 0x10379370 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10379450 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10379490 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103794d0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10379530 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103795b0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::Constrain(void*, short);
// FUNCTION: SHH 0x10379660 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMovieMesh@@@@QAX@Z
template TArray<TMovieMesh>& TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103796c0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMovieMesh@@QAXF@Z
template TMovieMesh& TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10379780 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10379d10 ??$rtti_cast@U?$TProperty_GroupList@UTMovieMesh@@@@@@YAPAU?$TProperty_GroupList@UTMovieMesh@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMovieMesh>* rtti_cast<TProperty_GroupList<TMovieMesh> >(TRTTI*);
// FUNCTION: SHH 0x10379800 ??_E?$TProperty_GroupList@UTMovieMesh@@@@UAEPAXI@Z
