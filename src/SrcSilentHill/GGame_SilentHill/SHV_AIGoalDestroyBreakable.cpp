#include "StdDynArray.hpp"

struct IBreakable;

// FUNCTION: SHH 0x10e03cf0 ??0?$TArray@PAUIBreakable@@@@QAE@XZ
// FUNCTION: SHH 0x10e03d70 ??1?$TArray@PAUIBreakable@@@@UAE@XZ
// FUNCTION: SHH 0x10e03e60 ?OnHeapSwitch@?$TArray@PAUIBreakable@@@@UAEXXZ
// FUNCTION: SHH 0x10e03ea0 ?OnHeapReset@?$TArray@PAUIBreakable@@@@UAEXXZ
// FUNCTION: SHH 0x10e03f60 ?Add@?$TArray@PAUIBreakable@@@@QAEHABQAUIBreakable@@@Z
// FUNCTION: SHH 0x10e040c0 ??_E?$TArray@PAUIBreakable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e04100 ?At@?$TArray@PAUIBreakable@@@@QAEAAPAUIBreakable@@H@Z
// FUNCTION: SHH 0x10e041f0 ?Expand@?$TArray@PAUIBreakable@@@@AAEXH@Z
// FUNCTION: SHH 0x10e04290 ?MoveToNewBuffer@?$TArray@PAUIBreakable@@@@AAEXXZ
// FUNCTION: SHH 0x10e04340 ?SetAllocLength@?$TArray@PAUIBreakable@@@@QAEXH@Z
// FUNCTION: SHH 0x10e044f0 ?Allocate@?$TArray@PAUIBreakable@@@@CAPAPAUIBreakable@@H@Z
// FUNCTION: SHH 0x10e04540 ?Erase@?$TArray@PAUIBreakable@@@@QAEXPAPAUIBreakable@@0@Z

template TArray<IBreakable*>::TArray();
template TArray<IBreakable*>::~TArray();
template void TArray<IBreakable*>::OnHeapSwitch();
template void TArray<IBreakable*>::OnHeapReset();
template int TArray<IBreakable*>::Add(IBreakable* const&);
template IBreakable*& TArray<IBreakable*>::At(int);
template void TArray<IBreakable*>::Expand(int);
template void TArray<IBreakable*>::MoveToNewBuffer();
template void TArray<IBreakable*>::SetAllocLength(int);
template IBreakable** TArray<IBreakable*>::Allocate(int);
template void TArray<IBreakable*>::Erase(IBreakable**, IBreakable**);
