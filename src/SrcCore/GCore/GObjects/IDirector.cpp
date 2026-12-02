#include "StdDynArray.hpp"
#include "IDirector.h"
#include "StdHash.h"

struct TDirectorItem;

// FUNCTION: SHH 0x107662c0 ??0?$TArray@PAUTDirectorItem@@@@QAE@XZ
// FUNCTION: SHH 0x10766340 ??1?$TArray@PAUTDirectorItem@@@@UAE@XZ
// FUNCTION: SHH 0x10766510 ?Clear@?$TArray@PAUTDirectorItem@@@@QAEXXZ
// FUNCTION: SHH 0x10766590 ?OnHeapSwitch@?$TArray@PAUTDirectorItem@@@@UAEXXZ
// FUNCTION: SHH 0x107665d0 ?OnHeapReset@?$TArray@PAUTDirectorItem@@@@UAEXXZ
// FUNCTION: SHH 0x10766690 ?Add@?$TArray@PAUTDirectorItem@@@@QAEHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107667f0 ?InsertAtIndex@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107668f0 ?Remove@?$TArray@PAUTDirectorItem@@@@QAE_NH@Z
// FUNCTION: SHH 0x10766960 ?Idx@?$TArray@PAUTDirectorItem@@@@QBEHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x10766e40 ??_G?$TArray@PAUTDirectorItem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10767630 ?Reset@?$TArray@PAUTDirectorItem@@@@QAEXXZ
// FUNCTION: SHH 0x107676e0 ?SetLength@?$TArray@PAUTDirectorItem@@@@QAEXHABQAUTDirectorItem@@@Z
// FUNCTION: SHH 0x107677e0 ?At@?$TArray@PAUTDirectorItem@@@@QAEAAPAUTDirectorItem@@H@Z
// FUNCTION: SHH 0x10767c20 ?Erase@?$TArray@PAUTDirectorItem@@@@QAEXPAPAUTDirectorItem@@0@Z
// FUNCTION: SHH 0x10767d00 ?Expand@?$TArray@PAUTDirectorItem@@@@AAEXH@Z
// FUNCTION: SHH 0x10767da0 ?MoveToNewBuffer@?$TArray@PAUTDirectorItem@@@@AAEXXZ
// FUNCTION: SHH 0x10767f10 ?SetAllocLength@?$TArray@PAUTDirectorItem@@@@QAEXH@Z
// FUNCTION: SHH 0x107680c0 ?Allocate@?$TArray@PAUTDirectorItem@@@@CAPAPAUTDirectorItem@@H@Z
// FUNCTION: SHH 0x10768110 ??$Add@PBQAUTDirectorItem@@@?$TArray@PAUTDirectorItem@@@@QAEXPBQAUTDirectorItem@@0@Z

template TArray<TDirectorItem*>::TArray();
template TArray<TDirectorItem*>::~TArray();
template void TArray<TDirectorItem*>::Clear();
template void TArray<TDirectorItem*>::OnHeapSwitch();
template void TArray<TDirectorItem*>::OnHeapReset();
template int TArray<TDirectorItem*>::Add(TDirectorItem* const&);
template void TArray<TDirectorItem*>::InsertAtIndex(int, TDirectorItem* const&);
template bool TArray<TDirectorItem*>::Remove(int);
template int TArray<TDirectorItem*>::Idx(TDirectorItem* const&)const ;
template void TArray<TDirectorItem*>::Reset();
template void TArray<TDirectorItem*>::SetLength(int, TDirectorItem* const&);
template TDirectorItem*& TArray<TDirectorItem*>::At(int);
template void TArray<TDirectorItem*>::Erase(TDirectorItem**, TDirectorItem**);
template void TArray<TDirectorItem*>::Expand(int);
template void TArray<TDirectorItem*>::MoveToNewBuffer();
template void TArray<TDirectorItem*>::SetAllocLength(int);
template TDirectorItem** TArray<TDirectorItem*>::Allocate(int);
template void TArray<TDirectorItem*>::Add<TDirectorItem* const*>(TDirectorItem* const*, TDirectorItem* const*);
// FUNCTION: SHH 0x10768150 ?Clear@?$THash@PAUTDirectorItem@@@@QAEXXZ
template void THash<TDirectorItem*>::Clear();
// FUNCTION: SHH 0x107681f0 ?FreeNode@?$THash@PAUTDirectorItem@@@@IAEXPAUTHashNode@1@@Z
template void THash<TDirectorItem*>::FreeNode(THash<TDirectorItem*>::THashNode*);
// FUNCTION: SHH 0x107678d0 ?Add@?$TArray@PAUTDirectorItem@@@@QAEXABU1@@Z
template void TArray<TDirectorItem*>::Add(TArray<TDirectorItem*> const&);
// FUNCTION: SHH 0x10766430 ??4?$TArray@PAUTDirectorItem@@@@QAEAAU0@ABU0@@Z
template TArray<TDirectorItem*>& TArray<TDirectorItem*>::operator=(TArray<TDirectorItem*> const&);

// FUNCTION: SHH 0x107669c0 ??$ClearAndDelete@UTItemList@TDirectorItem@@@@YAXAAUTItemList@TDirectorItem@@@Z
template void ClearAndDelete<TDirectorItem::TItemList>(TDirectorItem::TItemList&);
