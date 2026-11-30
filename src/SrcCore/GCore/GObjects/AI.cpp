#include "StdDynArray.hpp"

struct TAIStateBase;
struct TDodgeEntry;

// FUNCTION: SHH 0x105d6590 ??0?$TArray@PAUTAIStateBase@@@@QAE@XZ
// FUNCTION: SHH 0x105d6610 ??1?$TArray@PAUTAIStateBase@@@@UAE@XZ
// FUNCTION: SHH 0x105d6700 ?OnHeapSwitch@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6740 ?OnHeapReset@?$TArray@PAUTAIStateBase@@@@UAEXXZ
// FUNCTION: SHH 0x105d6d20 ??0?$TArray@PAUTDodgeEntry@@@@QAE@XZ
// FUNCTION: SHH 0x105d6da0 ??1?$TArray@PAUTDodgeEntry@@@@UAE@XZ
// FUNCTION: SHH 0x105d6e90 ?Clear@?$TArray@PAUTDodgeEntry@@@@QAEXXZ
// FUNCTION: SHH 0x105d6f10 ?OnHeapSwitch@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d6f50 ?OnHeapReset@?$TArray@PAUTDodgeEntry@@@@UAEXXZ
// FUNCTION: SHH 0x105d7010 ?Add@?$TArray@PAUTDodgeEntry@@@@QAEHABQAUTDodgeEntry@@@Z
// FUNCTION: SHH 0x105d7170 ??_G?$TArray@PAUTAIStateBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d7230 ??_E?$TArray@PAUTDodgeEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105d73c0 ?At@?$TArray@PAUTDodgeEntry@@@@QAEAAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d74b0 ?Expand@?$TArray@PAUTDodgeEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x105d7550 ?MoveToNewBuffer@?$TArray@PAUTDodgeEntry@@@@AAEXXZ
// FUNCTION: SHH 0x105d7600 ?SetAllocLength@?$TArray@PAUTDodgeEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x105d77b0 ?Allocate@?$TArray@PAUTDodgeEntry@@@@CAPAPAUTDodgeEntry@@H@Z
// FUNCTION: SHH 0x105d7800 ?Erase@?$TArray@PAUTDodgeEntry@@@@QAEXPAPAUTDodgeEntry@@0@Z

template TArray<TAIStateBase*>::TArray();
template TArray<TAIStateBase*>::~TArray();
template void TArray<TAIStateBase*>::OnHeapSwitch();
template void TArray<TAIStateBase*>::OnHeapReset();
template TArray<TDodgeEntry*>::TArray();
template TArray<TDodgeEntry*>::~TArray();
template void TArray<TDodgeEntry*>::Clear();
template void TArray<TDodgeEntry*>::OnHeapSwitch();
template void TArray<TDodgeEntry*>::OnHeapReset();
template int TArray<TDodgeEntry*>::Add(TDodgeEntry* const&);
template TDodgeEntry*& TArray<TDodgeEntry*>::At(int);
template void TArray<TDodgeEntry*>::Expand(int);
template void TArray<TDodgeEntry*>::MoveToNewBuffer();
template void TArray<TDodgeEntry*>::SetAllocLength(int);
template TDodgeEntry** TArray<TDodgeEntry*>::Allocate(int);
template void TArray<TDodgeEntry*>::Erase(TDodgeEntry**, TDodgeEntry**);
