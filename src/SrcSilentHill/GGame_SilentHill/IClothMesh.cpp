#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10edc940 ?Reset@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x10edca80 ??$Add@PB_N@?$TArray@_N@@QAEXPB_N0@Z

template void TArray<bool>::Reset();
template void TArray<bool>::Add<bool const*>(bool const*, bool const*);
