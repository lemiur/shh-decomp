#include "StdDynArray.hpp"

struct TAIWMFact;

// FUNCTION: SHH 0x1061e3d0 ??0?$TArray@PAUTAIWMFact@@@@QAE@XZ
// FUNCTION: SHH 0x1061e450 ??1?$TArray@PAUTAIWMFact@@@@UAE@XZ
// FUNCTION: SHH 0x1061e540 ?Clear@?$TArray@PAUTAIWMFact@@@@QAEXXZ
// FUNCTION: SHH 0x1061e5c0 ?Reset@?$TArray@PAUTAIWMFact@@@@QAEXXZ
// FUNCTION: SHH 0x1061e670 ?OnHeapSwitch@?$TArray@PAUTAIWMFact@@@@UAEXXZ
// FUNCTION: SHH 0x1061e6b0 ?OnHeapReset@?$TArray@PAUTAIWMFact@@@@UAEXXZ
// FUNCTION: SHH 0x1061e770 ?Add@?$TArray@PAUTAIWMFact@@@@QAEHABQAUTAIWMFact@@@Z
// FUNCTION: SHH 0x1061e8d0 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXP6AHPBQAUTAIWMFact@@0@Z@Z
// FUNCTION: SHH 0x1061ec80 ??_E?$TArray@PAUTAIWMFact@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1061ed60 ?At@?$TArray@PAUTAIWMFact@@@@QAEAAPAUTAIWMFact@@H@Z
// FUNCTION: SHH 0x1061ee50 ?Erase@?$TArray@PAUTAIWMFact@@@@QAEXPAPAUTAIWMFact@@0@Z
// FUNCTION: SHH 0x1061ef30 ?Sort@?$TArray@PAUTAIWMFact@@@@QAEXHHP6AHPBQAUTAIWMFact@@0@Z@Z
// FUNCTION: SHH 0x1061f040 ?Expand@?$TArray@PAUTAIWMFact@@@@AAEXH@Z
// FUNCTION: SHH 0x1061f0e0 ?MoveToNewBuffer@?$TArray@PAUTAIWMFact@@@@AAEXXZ
// FUNCTION: SHH 0x1061f3f0 ?SetAllocLength@?$TArray@PAUTAIWMFact@@@@QAEXH@Z
// FUNCTION: SHH 0x1061f5a0 ?Allocate@?$TArray@PAUTAIWMFact@@@@CAPAPAUTAIWMFact@@H@Z

template TArray<TAIWMFact*>::TArray();
template TArray<TAIWMFact*>::~TArray();
template void TArray<TAIWMFact*>::Clear();
template void TArray<TAIWMFact*>::Reset();
template void TArray<TAIWMFact*>::OnHeapSwitch();
template void TArray<TAIWMFact*>::OnHeapReset();
template int TArray<TAIWMFact*>::Add(TAIWMFact* const&);
template void TArray<TAIWMFact*>::Sort(int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template TAIWMFact*& TArray<TAIWMFact*>::At(int);
template void TArray<TAIWMFact*>::Erase(TAIWMFact**, TAIWMFact**);
template void TArray<TAIWMFact*>::Sort(int, int, int (__cdecl*)(TAIWMFact* const*, TAIWMFact* const*));
template void TArray<TAIWMFact*>::Expand(int);
template void TArray<TAIWMFact*>::MoveToNewBuffer();
template void TArray<TAIWMFact*>::SetAllocLength(int);
template TAIWMFact** TArray<TAIWMFact*>::Allocate(int);
