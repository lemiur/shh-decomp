#include "StdDynArray.hpp"

struct TDeathCamSpecification;

// FUNCTION: SHH 0x10d34410 ??0?$TArray@PAUTDeathCamSpecification@@@@QAE@XZ
// FUNCTION: SHH 0x10d34490 ??1?$TArray@PAUTDeathCamSpecification@@@@UAE@XZ
// FUNCTION: SHH 0x10d34580 ?Clear@?$TArray@PAUTDeathCamSpecification@@@@QAEXXZ
// FUNCTION: SHH 0x10d34600 ?OnHeapSwitch@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34640 ?OnHeapReset@?$TArray@PAUTDeathCamSpecification@@@@UAEXXZ
// FUNCTION: SHH 0x10d34700 ??_E?$TArray@PAUTDeathCamSpecification@@@@UAEPAXI@Z

template TArray<TDeathCamSpecification*>::TArray();
template TArray<TDeathCamSpecification*>::~TArray();
template void TArray<TDeathCamSpecification*>::Clear();
template void TArray<TDeathCamSpecification*>::OnHeapSwitch();
template void TArray<TDeathCamSpecification*>::OnHeapReset();
