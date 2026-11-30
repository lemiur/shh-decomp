#include "StdRTTI.h"
#include "StdDynArray.hpp"

struct TFXModAttribute;

// FUNCTION: SHH 0x10328230 ?Clear@?$TArray@UTTypeInfoPrim@@@@QAEXXZ
// FUNCTION: SHH 0x103282d0 ?At@?$TArray@PAUTFXModAttribute@@@@QAEAAPAUTFXModAttribute@@H@Z

template void TArray<TTypeInfoPrim>::Clear();
template TFXModAttribute*& TArray<TFXModAttribute*>::At(int);
