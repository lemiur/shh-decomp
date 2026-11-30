#include "StdDynArray.hpp"

struct TCollisionSoundEntry;
struct TActiveCollisionSound;

// FUNCTION: SHH 0x1083cff0 ??0?$TArray@PAUTCollisionSoundEntry@@@@QAE@XZ
// FUNCTION: SHH 0x1083d070 ??1?$TArray@PAUTCollisionSoundEntry@@@@UAE@XZ
// FUNCTION: SHH 0x1083d160 ?OnHeapSwitch@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d1a0 ?OnHeapReset@?$TArray@PAUTCollisionSoundEntry@@@@UAEXXZ
// FUNCTION: SHH 0x1083d260 ?Add@?$TArray@PAUTCollisionSoundEntry@@@@QAEHABQAUTCollisionSoundEntry@@@Z
// FUNCTION: SHH 0x1083d3c0 ??0?$TArray@PAUTActiveCollisionSound@@@@QAE@XZ
// FUNCTION: SHH 0x1083d440 ??1?$TArray@PAUTActiveCollisionSound@@@@UAE@XZ
// FUNCTION: SHH 0x1083d530 ?OnHeapSwitch@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d570 ?OnHeapReset@?$TArray@PAUTActiveCollisionSound@@@@UAEXXZ
// FUNCTION: SHH 0x1083d630 ?Add@?$TArray@PAUTActiveCollisionSound@@@@QAEHABQAUTActiveCollisionSound@@@Z
// FUNCTION: SHH 0x1083d790 ?Remove@?$TArray@PAUTActiveCollisionSound@@@@QAE_NH@Z
// FUNCTION: SHH 0x1083ed00 ??_G?$TArray@PAUTCollisionSoundEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083ed40 ??_G?$TArray@PAUTActiveCollisionSound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1083f6b0 ?Clear@?$TArray@PAUTCollisionSoundEntry@@@@QAEXXZ
// FUNCTION: SHH 0x1083f730 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QAEAAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f820 ?At@?$TArray@PAUTCollisionSoundEntry@@@@QBEABQAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x1083f910 ?Expand@?$TArray@PAUTCollisionSoundEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x1083f9b0 ?MoveToNewBuffer@?$TArray@PAUTCollisionSoundEntry@@@@AAEXXZ
// FUNCTION: SHH 0x1083fa60 ?At@?$TArray@PAUTActiveCollisionSound@@@@QAEAAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fb50 ?At@?$TArray@PAUTActiveCollisionSound@@@@QBEABQAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x1083fc40 ?Erase@?$TArray@PAUTActiveCollisionSound@@@@QAEXPAPAUTActiveCollisionSound@@0@Z
// FUNCTION: SHH 0x1083fd20 ?Expand@?$TArray@PAUTActiveCollisionSound@@@@AAEXH@Z
// FUNCTION: SHH 0x1083fdc0 ?MoveToNewBuffer@?$TArray@PAUTActiveCollisionSound@@@@AAEXXZ
// FUNCTION: SHH 0x10841e30 ?SetAllocLength@?$TArray@PAUTCollisionSoundEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x10841fe0 ?Allocate@?$TArray@PAUTCollisionSoundEntry@@@@CAPAPAUTCollisionSoundEntry@@H@Z
// FUNCTION: SHH 0x10842030 ?SetAllocLength@?$TArray@PAUTActiveCollisionSound@@@@QAEXH@Z
// FUNCTION: SHH 0x108421e0 ?Allocate@?$TArray@PAUTActiveCollisionSound@@@@CAPAPAUTActiveCollisionSound@@H@Z
// FUNCTION: SHH 0x10843950 ?Erase@?$TArray@PAUTCollisionSoundEntry@@@@QAEXPAPAUTCollisionSoundEntry@@0@Z

template TArray<TCollisionSoundEntry*>::TArray();
template TArray<TCollisionSoundEntry*>::~TArray();
template void TArray<TCollisionSoundEntry*>::OnHeapSwitch();
template void TArray<TCollisionSoundEntry*>::OnHeapReset();
template int TArray<TCollisionSoundEntry*>::Add(TCollisionSoundEntry* const&);
template TArray<TActiveCollisionSound*>::TArray();
template TArray<TActiveCollisionSound*>::~TArray();
template void TArray<TActiveCollisionSound*>::OnHeapSwitch();
template void TArray<TActiveCollisionSound*>::OnHeapReset();
template int TArray<TActiveCollisionSound*>::Add(TActiveCollisionSound* const&);
template bool TArray<TActiveCollisionSound*>::Remove(int);
template void TArray<TCollisionSoundEntry*>::Clear();
template TCollisionSoundEntry*& TArray<TCollisionSoundEntry*>::At(int);
template TCollisionSoundEntry* const& TArray<TCollisionSoundEntry*>::At(int)const ;
template void TArray<TCollisionSoundEntry*>::Expand(int);
template void TArray<TCollisionSoundEntry*>::MoveToNewBuffer();
template TActiveCollisionSound*& TArray<TActiveCollisionSound*>::At(int);
template TActiveCollisionSound* const& TArray<TActiveCollisionSound*>::At(int)const ;
template void TArray<TActiveCollisionSound*>::Erase(TActiveCollisionSound**, TActiveCollisionSound**);
template void TArray<TActiveCollisionSound*>::Expand(int);
template void TArray<TActiveCollisionSound*>::MoveToNewBuffer();
template void TArray<TCollisionSoundEntry*>::SetAllocLength(int);
template TCollisionSoundEntry** TArray<TCollisionSoundEntry*>::Allocate(int);
template void TArray<TActiveCollisionSound*>::SetAllocLength(int);
template TActiveCollisionSound** TArray<TActiveCollisionSound*>::Allocate(int);
template void TArray<TCollisionSoundEntry*>::Erase(TCollisionSoundEntry**, TCollisionSoundEntry**);
