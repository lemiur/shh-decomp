#include "StdFileName.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x1023de50 ??1?$TArray@UTFileName@@@@UAE@XZ
// FUNCTION: SHH 0x1023df80 ?OnHeapSwitch@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023dfc0 ?OnHeapReset@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023e100 ??_G?$TArray@UTFileName@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1023e140 ?At@?$TArray@UTFileName@@@@QAEAAUTFileName@@H@Z

template TArray<TFileName>::~TArray();
template void TArray<TFileName>::OnHeapSwitch();
template void TArray<TFileName>::OnHeapReset();
template TFileName& TArray<TFileName>::At(int);
