#include "StdDynArray.hpp"

struct TCharacterProfile;

// FUNCTION: SHH 0x10576120 ??0?$TArray@PAUTCharacterProfile@@@@QAE@XZ
// FUNCTION: SHH 0x105761a0 ??1?$TArray@PAUTCharacterProfile@@@@UAE@XZ
// FUNCTION: SHH 0x10576290 ?Clear@?$TArray@PAUTCharacterProfile@@@@QAEXXZ
// FUNCTION: SHH 0x10576310 ?OnHeapSwitch@?$TArray@PAUTCharacterProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10576350 ?OnHeapReset@?$TArray@PAUTCharacterProfile@@@@UAEXXZ
// FUNCTION: SHH 0x10576410 ?Add@?$TArray@PAUTCharacterProfile@@@@QAEHABQAUTCharacterProfile@@@Z
// FUNCTION: SHH 0x10576570 ?Remove@?$TArray@PAUTCharacterProfile@@@@QAE_NH@Z
// FUNCTION: SHH 0x105765e0 ??_E?$TArray@PAUTCharacterProfile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10576620 ?At@?$TArray@PAUTCharacterProfile@@@@QAEAAPAUTCharacterProfile@@H@Z
// FUNCTION: SHH 0x10576710 ?Erase@?$TArray@PAUTCharacterProfile@@@@QAEXPAPAUTCharacterProfile@@0@Z
// FUNCTION: SHH 0x105767f0 ?Expand@?$TArray@PAUTCharacterProfile@@@@AAEXH@Z
// FUNCTION: SHH 0x10576890 ?MoveToNewBuffer@?$TArray@PAUTCharacterProfile@@@@AAEXXZ
// FUNCTION: SHH 0x10576940 ?SetAllocLength@?$TArray@PAUTCharacterProfile@@@@QAEXH@Z
// FUNCTION: SHH 0x10576af0 ?Allocate@?$TArray@PAUTCharacterProfile@@@@CAPAPAUTCharacterProfile@@H@Z

template TArray<TCharacterProfile*>::TArray();
template TArray<TCharacterProfile*>::~TArray();
template void TArray<TCharacterProfile*>::Clear();
template void TArray<TCharacterProfile*>::OnHeapSwitch();
template void TArray<TCharacterProfile*>::OnHeapReset();
template int TArray<TCharacterProfile*>::Add(TCharacterProfile* const&);
template bool TArray<TCharacterProfile*>::Remove(int);
template TCharacterProfile*& TArray<TCharacterProfile*>::At(int);
template void TArray<TCharacterProfile*>::Erase(TCharacterProfile**, TCharacterProfile**);
template void TArray<TCharacterProfile*>::Expand(int);
template void TArray<TCharacterProfile*>::MoveToNewBuffer();
template void TArray<TCharacterProfile*>::SetAllocLength(int);
template TCharacterProfile** TArray<TCharacterProfile*>::Allocate(int);
