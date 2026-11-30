#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e25c00 ??0?$TArray@UTGMMeshSpec@@@@QAE@XZ
// FUNCTION: SHH 0x10e25c80 ??1?$TArray@UTGMMeshSpec@@@@UAE@XZ
// FUNCTION: SHH 0x10e25d80 ?OnHeapSwitch@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e25dc0 ?OnHeapReset@?$TArray@UTGMMeshSpec@@@@UAEXXZ
// FUNCTION: SHH 0x10e26120 ??_G?$TArray@UTGMMeshSpec@@@@UAEPAXI@Z

template TArray<TGMMeshSpec>::TArray();
template TArray<TGMMeshSpec>::~TArray();
template void TArray<TGMMeshSpec>::OnHeapSwitch();
template void TArray<TGMMeshSpec>::OnHeapReset();
