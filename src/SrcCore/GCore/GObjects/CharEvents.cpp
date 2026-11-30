#include "StdDynArray.hpp"

struct TCharEvent_TickEvent;

// FUNCTION: SHH 0x10726900 ??0?$TArray@PAUTCharEvent_TickEvent@@@@QAE@XZ
// FUNCTION: SHH 0x10726980 ??1?$TArray@PAUTCharEvent_TickEvent@@@@UAE@XZ
// FUNCTION: SHH 0x10726a70 ?Clear@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXXZ
// FUNCTION: SHH 0x10726af0 ?OnHeapSwitch@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ
// FUNCTION: SHH 0x10726b30 ?OnHeapReset@?$TArray@PAUTCharEvent_TickEvent@@@@UAEXXZ
// FUNCTION: SHH 0x10726bf0 ?Add@?$TArray@PAUTCharEvent_TickEvent@@@@QAEHABQAUTCharEvent_TickEvent@@@Z
// FUNCTION: SHH 0x10726d50 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z
// FUNCTION: SHH 0x107271d0 ??_E?$TArray@PAUTCharEvent_TickEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10727210 ?At@?$TArray@PAUTCharEvent_TickEvent@@@@QAEAAPAUTCharEvent_TickEvent@@H@Z
// FUNCTION: SHH 0x10727300 ?Remove@?$TArray@PAUTCharEvent_TickEvent@@@@QAE_NH@Z
// FUNCTION: SHH 0x10727370 ?Idx@?$TArray@PAUTCharEvent_TickEvent@@@@QBEHABQAUTCharEvent_TickEvent@@@Z
// FUNCTION: SHH 0x107273d0 ?Sort@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXHHP6AHPBQAUTCharEvent_TickEvent@@0@Z@Z
// FUNCTION: SHH 0x107274e0 ?Expand@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXH@Z
// FUNCTION: SHH 0x10727580 ?MoveToNewBuffer@?$TArray@PAUTCharEvent_TickEvent@@@@AAEXXZ
// FUNCTION: SHH 0x10729fb0 ?Erase@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXPAPAUTCharEvent_TickEvent@@0@Z
// FUNCTION: SHH 0x1072a090 ?SetAllocLength@?$TArray@PAUTCharEvent_TickEvent@@@@QAEXH@Z
// FUNCTION: SHH 0x1072a240 ?Allocate@?$TArray@PAUTCharEvent_TickEvent@@@@CAPAPAUTCharEvent_TickEvent@@H@Z

template TArray<TCharEvent_TickEvent*>::TArray();
template TArray<TCharEvent_TickEvent*>::~TArray();
template void TArray<TCharEvent_TickEvent*>::Clear();
template void TArray<TCharEvent_TickEvent*>::OnHeapSwitch();
template void TArray<TCharEvent_TickEvent*>::OnHeapReset();
template int TArray<TCharEvent_TickEvent*>::Add(TCharEvent_TickEvent* const&);
template void TArray<TCharEvent_TickEvent*>::Sort(int (__cdecl*)(TCharEvent_TickEvent* const*, TCharEvent_TickEvent* const*));
template TCharEvent_TickEvent*& TArray<TCharEvent_TickEvent*>::At(int);
template bool TArray<TCharEvent_TickEvent*>::Remove(int);
template int TArray<TCharEvent_TickEvent*>::Idx(TCharEvent_TickEvent* const&)const ;
template void TArray<TCharEvent_TickEvent*>::Sort(int, int, int (__cdecl*)(TCharEvent_TickEvent* const*, TCharEvent_TickEvent* const*));
template void TArray<TCharEvent_TickEvent*>::Expand(int);
template void TArray<TCharEvent_TickEvent*>::MoveToNewBuffer();
template void TArray<TCharEvent_TickEvent*>::Erase(TCharEvent_TickEvent**, TCharEvent_TickEvent**);
template void TArray<TCharEvent_TickEvent*>::SetAllocLength(int);
template TCharEvent_TickEvent** TArray<TCharEvent_TickEvent*>::Allocate(int);
