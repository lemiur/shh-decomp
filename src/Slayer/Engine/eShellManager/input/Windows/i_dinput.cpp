#include "StdDynArray.hpp"

struct TInputDevice;

// FUNCTION: SHH 0x10f4c720 ?Add@?$TArray@PAUTInputDevice@@@@QAEHABQAUTInputDevice@@@Z
// FUNCTION: SHH 0x10f4c880 ?MoveToNewBuffer@?$TArray@PAUTInputDevice@@@@AAEXXZ

template int TArray<TInputDevice*>::Add(TInputDevice* const&);
template void TArray<TInputDevice*>::MoveToNewBuffer();
