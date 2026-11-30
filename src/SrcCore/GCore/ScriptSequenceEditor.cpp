#include "StdDynArray.hpp"

struct TTimeScrubberSequenceEventBase;
struct TCharEvent_TickEvent;
struct TCharEventNode;

// FUNCTION: SHH 0x1086cf60 ??0?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAE@XZ
// FUNCTION: SHH 0x1086cfe0 ??1?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAE@XZ
// FUNCTION: SHH 0x1086d0d0 ?Clear@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXXZ
// FUNCTION: SHH 0x1086d150 ?Reset@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXXZ
// FUNCTION: SHH 0x1086d200 ?OnHeapSwitch@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEXXZ
// FUNCTION: SHH 0x1086d240 ?OnHeapReset@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEXXZ
// FUNCTION: SHH 0x1086d300 ?Add@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEHABQAUTTimeScrubberSequenceEventBase@@@Z
// FUNCTION: SHH 0x1086d460 ?Remove@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x1086d4d0 ?Sort@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXP6AHPBQAUTTimeScrubberSequenceEventBase@@0@Z@Z
// FUNCTION: SHH 0x1086e9d0 ??_E?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1086ea50 ?Idx@?$TArray@I@@QBEHABI@Z
// FUNCTION: SHH 0x1086eab0 ?At@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEAAPAUTTimeScrubberSequenceEventBase@@H@Z
// FUNCTION: SHH 0x1086eba0 ?At@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QBEABQAUTTimeScrubberSequenceEventBase@@H@Z
// FUNCTION: SHH 0x1086ec90 ?Erase@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXPAPAUTTimeScrubberSequenceEventBase@@0@Z
// FUNCTION: SHH 0x1086ed70 ?Idx@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QBEHABQAUTTimeScrubberSequenceEventBase@@@Z
// FUNCTION: SHH 0x1086edd0 ?Sort@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXHHP6AHPBQAUTTimeScrubberSequenceEventBase@@0@Z@Z
// FUNCTION: SHH 0x1086eee0 ?Expand@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@AAEXH@Z
// FUNCTION: SHH 0x1086ef80 ?MoveToNewBuffer@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@AAEXXZ
// FUNCTION: SHH 0x1086f030 ?At@?$TArray@PAUTCharEvent_TickEvent@@@@QBEABQAUTCharEvent_TickEvent@@H@Z
// FUNCTION: SHH 0x1086f120 ?Remove@?$TArray@PAUTCharEventNode@@@@QAE_NH@Z
// FUNCTION: SHH 0x1086f190 ?Idx@?$TArray@PAUTCharEventNode@@@@QBEHABQAUTCharEventNode@@@Z
// FUNCTION: SHH 0x108701a0 ?SetAllocLength@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10870350 ?Allocate@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@CAPAPAUTTimeScrubberSequenceEventBase@@H@Z

template TArray<TTimeScrubberSequenceEventBase*>::TArray();
template TArray<TTimeScrubberSequenceEventBase*>::~TArray();
template void TArray<TTimeScrubberSequenceEventBase*>::Clear();
template void TArray<TTimeScrubberSequenceEventBase*>::Reset();
template void TArray<TTimeScrubberSequenceEventBase*>::OnHeapSwitch();
template void TArray<TTimeScrubberSequenceEventBase*>::OnHeapReset();
template int TArray<TTimeScrubberSequenceEventBase*>::Add(TTimeScrubberSequenceEventBase* const&);
template bool TArray<TTimeScrubberSequenceEventBase*>::Remove(int);
template void TArray<TTimeScrubberSequenceEventBase*>::Sort(int (__cdecl*)(TTimeScrubberSequenceEventBase* const*, TTimeScrubberSequenceEventBase* const*));
template int TArray<unsigned int>::Idx(unsigned int const&)const ;
template TTimeScrubberSequenceEventBase*& TArray<TTimeScrubberSequenceEventBase*>::At(int);
template TTimeScrubberSequenceEventBase* const& TArray<TTimeScrubberSequenceEventBase*>::At(int)const ;
template void TArray<TTimeScrubberSequenceEventBase*>::Erase(TTimeScrubberSequenceEventBase**, TTimeScrubberSequenceEventBase**);
template int TArray<TTimeScrubberSequenceEventBase*>::Idx(TTimeScrubberSequenceEventBase* const&)const ;
template void TArray<TTimeScrubberSequenceEventBase*>::Sort(int, int, int (__cdecl*)(TTimeScrubberSequenceEventBase* const*, TTimeScrubberSequenceEventBase* const*));
template void TArray<TTimeScrubberSequenceEventBase*>::Expand(int);
template void TArray<TTimeScrubberSequenceEventBase*>::MoveToNewBuffer();
template TCharEvent_TickEvent* const& TArray<TCharEvent_TickEvent*>::At(int)const ;
template bool TArray<TCharEventNode*>::Remove(int);
template int TArray<TCharEventNode*>::Idx(TCharEventNode* const&)const ;
template void TArray<TTimeScrubberSequenceEventBase*>::SetAllocLength(int);
template TTimeScrubberSequenceEventBase** TArray<TTimeScrubberSequenceEventBase*>::Allocate(int);
