#include "StdDynArray.hpp"

struct TFXHandle;

// FUNCTION: SHH 0x10469520 ??0?$TArray@PAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x104695a0 ?Reset@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x104699b0 ?At@?$TArray@PAUTFXHandle@@@@QAEAAPAUTFXHandle@@H@Z

template TArray<TFXHandle*>::TArray();
template void TArray<TFXHandle*>::Reset();
template TFXHandle*& TArray<TFXHandle*>::At(int);
