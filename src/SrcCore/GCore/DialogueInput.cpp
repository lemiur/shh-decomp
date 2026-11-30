#include "StdDynArray.hpp"

struct IObject;

// FUNCTION: SHH 0x10147dc0 ?Clear@?$TArray@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x10147e40 ?Remove@?$TArray@PAUIObject@@@@QAE_NH@Z

template void TArray<IObject*>::Clear();
template bool TArray<IObject*>::Remove(int);
