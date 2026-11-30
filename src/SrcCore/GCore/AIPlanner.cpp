#include "StdDynArray.hpp"

struct TAIPlanStep;

// FUNCTION: SHH 0x10609970 ??0?$TArray@PAUTAIPlanStep@@@@QAE@XZ
// FUNCTION: SHH 0x106099f0 ??1?$TArray@PAUTAIPlanStep@@@@UAE@XZ
// FUNCTION: SHH 0x10609ae0 ?Clear@?$TArray@PAUTAIPlanStep@@@@QAEXXZ
// FUNCTION: SHH 0x10609b60 ?OnHeapSwitch@?$TArray@PAUTAIPlanStep@@@@UAEXXZ
// FUNCTION: SHH 0x10609ba0 ?OnHeapReset@?$TArray@PAUTAIPlanStep@@@@UAEXXZ
// FUNCTION: SHH 0x10609c60 ?Add@?$TArray@PAUTAIPlanStep@@@@QAEHABQAUTAIPlanStep@@@Z
// FUNCTION: SHH 0x10609f00 ??_E?$TArray@PAUTAIPlanStep@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1060a360 ?Expand@?$TArray@PAUTAIPlanStep@@@@AAEXH@Z
// FUNCTION: SHH 0x1060a400 ?MoveToNewBuffer@?$TArray@PAUTAIPlanStep@@@@AAEXXZ
// FUNCTION: SHH 0x1060a600 ?SetAllocLength@?$TArray@PAUTAIPlanStep@@@@QAEXH@Z
// FUNCTION: SHH 0x1060a7b0 ?Allocate@?$TArray@PAUTAIPlanStep@@@@CAPAPAUTAIPlanStep@@H@Z
// FUNCTION: SHH 0x1060a800 ?Erase@?$TArray@PAUTAIPlanStep@@@@QAEXPAPAUTAIPlanStep@@0@Z

template TArray<TAIPlanStep*>::TArray();
template TArray<TAIPlanStep*>::~TArray();
template void TArray<TAIPlanStep*>::Clear();
template void TArray<TAIPlanStep*>::OnHeapSwitch();
template void TArray<TAIPlanStep*>::OnHeapReset();
template int TArray<TAIPlanStep*>::Add(TAIPlanStep* const&);
template void TArray<TAIPlanStep*>::Expand(int);
template void TArray<TAIPlanStep*>::MoveToNewBuffer();
template void TArray<TAIPlanStep*>::SetAllocLength(int);
template TAIPlanStep** TArray<TAIPlanStep*>::Allocate(int);
template void TArray<TAIPlanStep*>::Erase(TAIPlanStep**, TAIPlanStep**);
