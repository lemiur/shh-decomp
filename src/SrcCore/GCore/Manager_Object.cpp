#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "StdHashString.h"
#include "IObject.h"
#include "StdHash.h"
#include "GWatchState.h"
#include "IEntity.h"
#include "StdRTTI.h"
#include "TInstRenderData.h"
#include "StdSequenceOptimizers.hpp"
#include "Manager_Object.h"

struct IObject;
struct TClassType;
struct TRTTI;
struct TSectorStatus;
struct TWatchText;

// FUNCTION: SHH 0x1024a1d0 ?Free@?$THashAllocator@PAUTClassType@@@@QAEPAU?$THashNode@PAUTClassType@@@@PAU2@@Z
// FUNCTION: SHH 0x1024a250 ?Idx@?$TArray@PAUIObject@@@@QBEHABQAUIObject@@@Z
// FUNCTION: SHH 0x1024a2b0 ?Pop@?$TArray@PAUIObject@@@@QAEPAUIObject@@XZ
// FUNCTION: SHH 0x1024aaa0 ??1?$THash@PAUIObject@@@@QAE@XZ
// FUNCTION: SHH 0x1024aaf0 ?SetDivisor@?$THash@PAUIObject@@@@QAEXI@Z
// FUNCTION: SHH 0x1024ae70 ?Remove@?$THash@PAUIObject@@@@QAE_NI@Z
// FUNCTION: SHH 0x1024af30 ?Clear@?$THash@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x1024b450 ??$ClearAndDelete@U?$TArray@PAUIObject@@@@@@YAXAAU?$TArray@PAUIObject@@@@@Z
// FUNCTION: SHH 0x1024b510 ??1?$TArray@PAUTClassType@@@@UAE@XZ
// FUNCTION: SHH 0x1024b600 ?OnHeapSwitch@?$TArray@PAUTClassType@@@@UAEXXZ
// FUNCTION: SHH 0x1024b640 ?OnHeapReset@?$TArray@PAUTClassType@@@@UAEXXZ
// FUNCTION: SHH 0x1024b700 ?Add@?$TArray@PAUTClassType@@@@QAEHABQAUTClassType@@@Z
// FUNCTION: SHH 0x1024b860 ?Sort@?$TArray@PAUTClassType@@@@QAEXP6AHPBQAUTClassType@@0@Z@Z
// FUNCTION: SHH 0x1024b9b0 ??1?$TArray@UTWatchText@@@@UAE@XZ
// FUNCTION: SHH 0x1024bab0 ?Clear@?$TArray@UTWatchText@@@@QAEXXZ
// FUNCTION: SHH 0x1024bb40 ?OnHeapSwitch@?$TArray@UTWatchText@@@@UAEXXZ
// FUNCTION: SHH 0x1024bb80 ?OnHeapReset@?$TArray@UTWatchText@@@@UAEXXZ
// FUNCTION: SHH 0x1024bc50 ??$rtti_cast@UIEntity@@@@YAPAUIEntity@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1024bcc0 ??$rtti_cast@UTInstRenderDataSprite@@@@YAPAUTInstRenderDataSprite@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1024bd70 ??_G?$TArray@PAUTClassType@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024bdb0 ??_G?$TArray@UTWatchText@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1024bdf0 ??0iterator@?$THash@PAUIObject@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x1024be40 ??Eiterator@?$THash@PAUIObject@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x1024beb0 ??Eiterator@?$THash@PAUIObject@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x1024bf80 ?InsertAtIndex@?$TArray@PAUIObject@@@@QAEXHABQAUIObject@@@Z
// FUNCTION: SHH 0x1024c330 ?FreeNode@?$THash@PAUIObject@@@@IAEXPAUTHashNode@1@@Z
// FUNCTION: SHH 0x1024c730 ?Clear@?$TArray@PAUTClassType@@@@QAEXXZ
// FUNCTION: SHH 0x1024c7b0 ?At@?$TArray@PAUTClassType@@@@QAEAAPAUTClassType@@H@Z
// FUNCTION: SHH 0x1024c8a0 ?Sort@?$TArray@PAUTClassType@@@@QAEXHHP6AHPBQAUTClassType@@0@Z@Z
// FUNCTION: SHH 0x1024c9b0 ?Expand@?$TArray@PAUTClassType@@@@AAEXH@Z
// FUNCTION: SHH 0x1024ca50 ?MoveToNewBuffer@?$TArray@PAUTClassType@@@@AAEXXZ
// FUNCTION: SHH 0x1024cb00 ?At@?$TArray@PAUTSectorStatus@@@@QAEAAPAUTSectorStatus@@H@Z
// FUNCTION: SHH 0x1024cbf0 ?At@?$TArray@UTWatchText@@@@QAEAAUTWatchText@@H@Z
// FUNCTION: SHH 0x1024cce0 ??$Destroy@PAUTWatchText@@@opt@@YAXPAUTWatchText@@0@Z
// FUNCTION: SHH 0x1024d510 ?SetAllocLength@?$TArray@PAUTClassType@@@@QAEXH@Z
// FUNCTION: SHH 0x1024d6c0 ?Allocate@?$TArray@PAUTClassType@@@@CAPAPAUTClassType@@H@Z
// FUNCTION: SHH 0x1024d800 ?Erase@?$TArray@PAUTClassType@@@@QAEXPAPAUTClassType@@0@Z

template THashNode<TClassType*>* THashAllocator<TClassType*>::Free(THashNode<TClassType*>*);
template int TArray<IObject*>::Idx(IObject* const&)const ;
template IObject* TArray<IObject*>::Pop();
template THash<IObject*>::~THash();
template void THash<IObject*>::SetDivisor(unsigned int);
template bool THash<IObject*>::Remove(unsigned int);
template void THash<IObject*>::Clear();
template void ClearAndDelete<TArray<IObject*> >(TArray<IObject*>&);
template TArray<TClassType*>::~TArray();
template void TArray<TClassType*>::OnHeapSwitch();
template void TArray<TClassType*>::OnHeapReset();
template int TArray<TClassType*>::Add(TClassType* const&);
template void TArray<TClassType*>::Sort(int (__cdecl*)(TClassType* const*, TClassType* const*));
template TArray<TWatchText>::~TArray();
template void TArray<TWatchText>::Clear();
template void TArray<TWatchText>::OnHeapSwitch();
template void TArray<TWatchText>::OnHeapReset();
template IEntity* rtti_cast<IEntity>(TRTTI*);
template TInstRenderDataSprite* rtti_cast<TInstRenderDataSprite>(TRTTI*);
template THash<IObject*>::iterator::iterator(THash<IObject*> const*);
template THash<IObject*>::iterator THash<IObject*>::iterator::operator++(int);
template THash<IObject*>::iterator& THash<IObject*>::iterator::operator++();
template void TArray<IObject*>::InsertAtIndex(int, IObject* const&);
template void THash<IObject*>::FreeNode(THash<IObject*>::THashNode*);
template void TArray<TClassType*>::Clear();
template TClassType*& TArray<TClassType*>::At(int);
template void TArray<TClassType*>::Sort(int, int, int (__cdecl*)(TClassType* const*, TClassType* const*));
template void TArray<TClassType*>::Expand(int);
template void TArray<TClassType*>::MoveToNewBuffer();
template TSectorStatus*& TArray<TSectorStatus*>::At(int);
template TWatchText& TArray<TWatchText>::At(int);
template void opt::Destroy<TWatchText*>(TWatchText*, TWatchText*);
template void TArray<TClassType*>::SetAllocLength(int);
template TClassType** TArray<TClassType*>::Allocate(int);
template void TArray<TClassType*>::Erase(TClassType**, TClassType**);

// FUNCTION: SHH 0x1024a310 ?Clear@?$TArray@UTType@TSleepStats@@@@QAEXXZ
template void TArray<TSleepStats::TType>::Clear();
// FUNCTION: SHH 0x1024a3a0 ?Add@?$TArray@UTType@TSleepStats@@@@QAEHABUTType@TSleepStats@@@Z
template int TArray<TSleepStats::TType>::Add(TSleepStats::TType const&);
// FUNCTION: SHH 0x1024c080 ?Expand@?$TArray@UTType@TSleepStats@@@@AAEXH@Z
template void TArray<TSleepStats::TType>::Expand(int);
// FUNCTION: SHH 0x1024c120 ?MoveToNewBuffer@?$TArray@UTType@TSleepStats@@@@AAEXXZ
template void TArray<TSleepStats::TType>::MoveToNewBuffer();
// FUNCTION: SHH 0x1024d000 ?SetAllocLength@?$TArray@UTType@TSleepStats@@@@QAEXH@Z
template void TArray<TSleepStats::TType>::SetAllocLength(int);
// FUNCTION: SHH 0x1024d170 ?Allocate@?$TArray@UTType@TSleepStats@@@@CAPAUTType@TSleepStats@@H@Z
template TSleepStats::TType* TArray<TSleepStats::TType>::Allocate(int);
// FUNCTION: SHH 0x1024d710 ?Erase@?$TArray@UTType@TSleepStats@@@@QAEXPAUTType@TSleepStats@@0@Z
template void TArray<TSleepStats::TType>::Erase(TSleepStats::TType*, TSleepStats::TType*);
