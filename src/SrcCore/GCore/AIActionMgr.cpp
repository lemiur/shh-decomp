#include "StdDynArray.hpp"

struct TAIActionBase;

// FUNCTION: SHH 0x105e5f60 ?Clear@?$TArray@PAUTAIActionBase@@@@QAEXXZ
// FUNCTION: SHH 0x105e6040 ?At@?$TArray@PAUTAIActionBase@@@@QAEAAPAUTAIActionBase@@H@Z

template void TArray<TAIActionBase*>::Clear();
template TAIActionBase*& TArray<TAIActionBase*>::At(int);
