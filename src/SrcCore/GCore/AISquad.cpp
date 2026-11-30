#include "StdDynArray.hpp"

struct TAIActivity;

// FUNCTION: SHH 0x106e2f90 ??0?$TArray@PAUTAIActivity@@@@QAE@XZ
// FUNCTION: SHH 0x106e3010 ??1?$TArray@PAUTAIActivity@@@@UAE@XZ
// FUNCTION: SHH 0x106e3100 ?Clear@?$TArray@PAUTAIActivity@@@@QAEXXZ
// FUNCTION: SHH 0x106e3180 ?OnHeapSwitch@?$TArray@PAUTAIActivity@@@@UAEXXZ
// FUNCTION: SHH 0x106e31c0 ?OnHeapReset@?$TArray@PAUTAIActivity@@@@UAEXXZ
// FUNCTION: SHH 0x106e3280 ?Add@?$TArray@PAUTAIActivity@@@@QAEHABQAUTAIActivity@@@Z
// FUNCTION: SHH 0x106e33e0 ?Sort@?$TArray@PAUTAIActivity@@@@QAEXP6AHPBQAUTAIActivity@@0@Z@Z
// FUNCTION: SHH 0x106e3410 ??_G?$TArray@PAUTAIActivity@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106e3450 ?At@?$TArray@PAUTAIActivity@@@@QAEAAPAUTAIActivity@@H@Z
// FUNCTION: SHH 0x106e3540 ?Sort@?$TArray@PAUTAIActivity@@@@QAEXHHP6AHPBQAUTAIActivity@@0@Z@Z
// FUNCTION: SHH 0x106e3650 ?Expand@?$TArray@PAUTAIActivity@@@@AAEXH@Z
// FUNCTION: SHH 0x106e36f0 ?MoveToNewBuffer@?$TArray@PAUTAIActivity@@@@AAEXXZ
// FUNCTION: SHH 0x106e37a0 ?SetAllocLength@?$TArray@PAUTAIActivity@@@@QAEXH@Z
// FUNCTION: SHH 0x106e3950 ?Allocate@?$TArray@PAUTAIActivity@@@@CAPAPAUTAIActivity@@H@Z
// FUNCTION: SHH 0x106e39a0 ?Erase@?$TArray@PAUTAIActivity@@@@QAEXPAPAUTAIActivity@@0@Z

template TArray<TAIActivity*>::TArray();
template TArray<TAIActivity*>::~TArray();
template void TArray<TAIActivity*>::Clear();
template void TArray<TAIActivity*>::OnHeapSwitch();
template void TArray<TAIActivity*>::OnHeapReset();
template int TArray<TAIActivity*>::Add(TAIActivity* const&);
template void TArray<TAIActivity*>::Sort(int (__cdecl*)(TAIActivity* const*, TAIActivity* const*));
template TAIActivity*& TArray<TAIActivity*>::At(int);
template void TArray<TAIActivity*>::Sort(int, int, int (__cdecl*)(TAIActivity* const*, TAIActivity* const*));
template void TArray<TAIActivity*>::Expand(int);
template void TArray<TAIActivity*>::MoveToNewBuffer();
template void TArray<TAIActivity*>::SetAllocLength(int);
template TAIActivity** TArray<TAIActivity*>::Allocate(int);
template void TArray<TAIActivity*>::Erase(TAIActivity**, TAIActivity**);
