#include "StdDynArray.hpp"

struct TSubtable_Move;
struct TSubtable_Rule;
struct TSubtable;

// FUNCTION: SHH 0x10710b90 ??0?$TArray@PAUTSubtable_Move@@@@QAE@XZ
// FUNCTION: SHH 0x10710c10 ??1?$TArray@PAUTSubtable_Move@@@@UAE@XZ
// FUNCTION: SHH 0x10710d00 ?OnHeapSwitch@?$TArray@PAUTSubtable_Move@@@@UAEXXZ
// FUNCTION: SHH 0x10710d40 ?OnHeapReset@?$TArray@PAUTSubtable_Move@@@@UAEXXZ
// FUNCTION: SHH 0x10710e00 ?Add@?$TArray@PAUTSubtable_Move@@@@QAEHABQAUTSubtable_Move@@@Z
// FUNCTION: SHH 0x10710f60 ??0?$TArray@PAUTSubtable_Rule@@@@QAE@XZ
// FUNCTION: SHH 0x10710fe0 ??1?$TArray@PAUTSubtable_Rule@@@@UAE@XZ
// FUNCTION: SHH 0x107110d0 ?OnHeapSwitch@?$TArray@PAUTSubtable_Rule@@@@UAEXXZ
// FUNCTION: SHH 0x10711110 ?OnHeapReset@?$TArray@PAUTSubtable_Rule@@@@UAEXXZ
// FUNCTION: SHH 0x107111d0 ?Add@?$TArray@PAUTSubtable_Rule@@@@QAEHABQAUTSubtable_Rule@@@Z
// FUNCTION: SHH 0x107114f0 ??0?$TArray@PAUTSubtable@@@@QAE@XZ
// FUNCTION: SHH 0x10711570 ??1?$TArray@PAUTSubtable@@@@UAE@XZ
// FUNCTION: SHH 0x10711660 ?OnHeapSwitch@?$TArray@PAUTSubtable@@@@UAEXXZ
// FUNCTION: SHH 0x107116a0 ?OnHeapReset@?$TArray@PAUTSubtable@@@@UAEXXZ
// FUNCTION: SHH 0x10711760 ?Add@?$TArray@PAUTSubtable@@@@QAEHABQAUTSubtable@@@Z
// FUNCTION: SHH 0x10711e30 ??_G?$TArray@PAUTSubtable_Move@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10711e70 ??_G?$TArray@PAUTSubtable_Rule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10711eb0 ??_E?$TArray@PAUTSubtable@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107129d0 ?Clear@?$TArray@PAUTSubtable_Move@@@@QAEXXZ
// FUNCTION: SHH 0x10712a50 ?At@?$TArray@PAUTSubtable_Move@@@@QAEAAPAUTSubtable_Move@@H@Z
// FUNCTION: SHH 0x10712b40 ?Expand@?$TArray@PAUTSubtable_Move@@@@AAEXH@Z
// FUNCTION: SHH 0x10712be0 ?MoveToNewBuffer@?$TArray@PAUTSubtable_Move@@@@AAEXXZ
// FUNCTION: SHH 0x10712c90 ?Clear@?$TArray@PAUTSubtable_Rule@@@@QAEXXZ
// FUNCTION: SHH 0x10712d10 ?At@?$TArray@PAUTSubtable_Rule@@@@QAEAAPAUTSubtable_Rule@@H@Z
// FUNCTION: SHH 0x10712e00 ?Expand@?$TArray@PAUTSubtable_Rule@@@@AAEXH@Z
// FUNCTION: SHH 0x10712ea0 ?MoveToNewBuffer@?$TArray@PAUTSubtable_Rule@@@@AAEXXZ
// FUNCTION: SHH 0x10712f50 ?Clear@?$TArray@PAUTSubtable@@@@QAEXXZ
// FUNCTION: SHH 0x10712fd0 ?At@?$TArray@PAUTSubtable@@@@QAEAAPAUTSubtable@@H@Z
// FUNCTION: SHH 0x107130c0 ?Expand@?$TArray@PAUTSubtable@@@@AAEXH@Z
// FUNCTION: SHH 0x10713160 ?MoveToNewBuffer@?$TArray@PAUTSubtable@@@@AAEXXZ
// FUNCTION: SHH 0x107137c0 ?SetAllocLength@?$TArray@PAUTSubtable_Move@@@@QAEXH@Z
// FUNCTION: SHH 0x10713970 ?Allocate@?$TArray@PAUTSubtable_Move@@@@CAPAPAUTSubtable_Move@@H@Z
// FUNCTION: SHH 0x107139c0 ?SetAllocLength@?$TArray@PAUTSubtable_Rule@@@@QAEXH@Z
// FUNCTION: SHH 0x10713b70 ?Allocate@?$TArray@PAUTSubtable_Rule@@@@CAPAPAUTSubtable_Rule@@H@Z
// FUNCTION: SHH 0x10713bc0 ?SetAllocLength@?$TArray@PAUTSubtable@@@@QAEXH@Z
// FUNCTION: SHH 0x10713d70 ?Allocate@?$TArray@PAUTSubtable@@@@CAPAPAUTSubtable@@H@Z
// FUNCTION: SHH 0x10713e90 ?Erase@?$TArray@PAUTSubtable_Move@@@@QAEXPAPAUTSubtable_Move@@0@Z
// FUNCTION: SHH 0x10713f70 ?Erase@?$TArray@PAUTSubtable_Rule@@@@QAEXPAPAUTSubtable_Rule@@0@Z
// FUNCTION: SHH 0x10714050 ?Erase@?$TArray@PAUTSubtable@@@@QAEXPAPAUTSubtable@@0@Z

template TArray<TSubtable_Move*>::TArray();
template TArray<TSubtable_Move*>::~TArray();
template void TArray<TSubtable_Move*>::OnHeapSwitch();
template void TArray<TSubtable_Move*>::OnHeapReset();
template int TArray<TSubtable_Move*>::Add(TSubtable_Move* const&);
template TArray<TSubtable_Rule*>::TArray();
template TArray<TSubtable_Rule*>::~TArray();
template void TArray<TSubtable_Rule*>::OnHeapSwitch();
template void TArray<TSubtable_Rule*>::OnHeapReset();
template int TArray<TSubtable_Rule*>::Add(TSubtable_Rule* const&);
template TArray<TSubtable*>::TArray();
template TArray<TSubtable*>::~TArray();
template void TArray<TSubtable*>::OnHeapSwitch();
template void TArray<TSubtable*>::OnHeapReset();
template int TArray<TSubtable*>::Add(TSubtable* const&);
template void TArray<TSubtable_Move*>::Clear();
template TSubtable_Move*& TArray<TSubtable_Move*>::At(int);
template void TArray<TSubtable_Move*>::Expand(int);
template void TArray<TSubtable_Move*>::MoveToNewBuffer();
template void TArray<TSubtable_Rule*>::Clear();
template TSubtable_Rule*& TArray<TSubtable_Rule*>::At(int);
template void TArray<TSubtable_Rule*>::Expand(int);
template void TArray<TSubtable_Rule*>::MoveToNewBuffer();
template void TArray<TSubtable*>::Clear();
template TSubtable*& TArray<TSubtable*>::At(int);
template void TArray<TSubtable*>::Expand(int);
template void TArray<TSubtable*>::MoveToNewBuffer();
template void TArray<TSubtable_Move*>::SetAllocLength(int);
template TSubtable_Move** TArray<TSubtable_Move*>::Allocate(int);
template void TArray<TSubtable_Rule*>::SetAllocLength(int);
template TSubtable_Rule** TArray<TSubtable_Rule*>::Allocate(int);
template void TArray<TSubtable*>::SetAllocLength(int);
template TSubtable** TArray<TSubtable*>::Allocate(int);
template void TArray<TSubtable_Move*>::Erase(TSubtable_Move**, TSubtable_Move**);
template void TArray<TSubtable_Rule*>::Erase(TSubtable_Rule**, TSubtable_Rule**);
template void TArray<TSubtable*>::Erase(TSubtable**, TSubtable**);
