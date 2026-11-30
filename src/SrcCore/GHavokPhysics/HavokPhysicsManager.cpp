#include "StdDynArray.hpp"

namespace physics { struct TObjectInterface; }

// FUNCTION: SHH 0x10f962f0 ??0?$TArray@PAUTObjectInterface@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f96370 ??1?$TArray@PAUTObjectInterface@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f96460 ?OnHeapSwitch@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f964a0 ?OnHeapReset@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ

template TArray<physics::TObjectInterface*>::TArray();
template TArray<physics::TObjectInterface*>::~TArray();
template void TArray<physics::TObjectInterface*>::OnHeapSwitch();
template void TArray<physics::TObjectInterface*>::OnHeapReset();
// FUNCTION: SHH 0x10f96970 ??_G?$TArray@PAUTObjectInterface@physics@@@@UAEPAXI@Z
