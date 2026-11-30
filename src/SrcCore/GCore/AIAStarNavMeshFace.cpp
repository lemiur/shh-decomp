#include "StdDynArray.hpp"

// FUNCTION: SHH 0x105de520 ??0?$TArray@G@@QAE@XZ
// FUNCTION: SHH 0x105de710 ?OnHeapSwitch@?$TArray@G@@UAEXXZ
// FUNCTION: SHH 0x105dedb0 ?At@?$TArray@G@@QAEAAGH@Z

template TArray<unsigned short>::TArray();
template void TArray<unsigned short>::OnHeapSwitch();
template unsigned short& TArray<unsigned short>::At(int);
