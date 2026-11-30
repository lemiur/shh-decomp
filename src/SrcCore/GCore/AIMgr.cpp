#include "StdDynArray.hpp"

struct TAI;

// FUNCTION: SHH 0x10606a50 ??0?$TArray@PAUTAI@@@@QAE@XZ
// FUNCTION: SHH 0x10606ad0 ?Reset@?$TArray@PAUTAI@@@@QAEXXZ
// FUNCTION: SHH 0x10606b80 ?OnHeapSwitch@?$TArray@PAUTAI@@@@UAEXXZ
// FUNCTION: SHH 0x10606bc0 ?OnHeapReset@?$TArray@PAUTAI@@@@UAEXXZ
// FUNCTION: SHH 0x10606c80 ?Add@?$TArray@PAUTAI@@@@QAEHABQAUTAI@@@Z
// FUNCTION: SHH 0x10606de0 ?Contains@?$TArray@PAUTAI@@@@QBE_NABQAUTAI@@@Z
// FUNCTION: SHH 0x10606e40 ??_E?$TArray@PAUTAI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10606e80 ??1?$TArray@PAUTAI@@@@UAE@XZ
// FUNCTION: SHH 0x10606f70 ?At@?$TArray@PAUTAI@@@@QAEAAPAUTAI@@H@Z
// FUNCTION: SHH 0x10607060 ?Remove@?$TArray@PAUTAI@@@@QAE_NH@Z
// FUNCTION: SHH 0x106070d0 ?Idx@?$TArray@PAUTAI@@@@QBEHABQAUTAI@@@Z
// FUNCTION: SHH 0x10607130 ?Expand@?$TArray@PAUTAI@@@@AAEXH@Z
// FUNCTION: SHH 0x106071d0 ?MoveToNewBuffer@?$TArray@PAUTAI@@@@AAEXXZ
// FUNCTION: SHH 0x10607280 ?Erase@?$TArray@PAUTAI@@@@QAEXPAPAUTAI@@0@Z
// FUNCTION: SHH 0x10607360 ?SetAllocLength@?$TArray@PAUTAI@@@@QAEXH@Z
// FUNCTION: SHH 0x10607510 ?Allocate@?$TArray@PAUTAI@@@@CAPAPAUTAI@@H@Z

template TArray<TAI*>::TArray();
template void TArray<TAI*>::Reset();
template void TArray<TAI*>::OnHeapSwitch();
template void TArray<TAI*>::OnHeapReset();
template int TArray<TAI*>::Add(TAI* const&);
template bool TArray<TAI*>::Contains(TAI* const&)const ;
template TArray<TAI*>::~TArray();
template TAI*& TArray<TAI*>::At(int);
template bool TArray<TAI*>::Remove(int);
template int TArray<TAI*>::Idx(TAI* const&)const ;
template void TArray<TAI*>::Expand(int);
template void TArray<TAI*>::MoveToNewBuffer();
template void TArray<TAI*>::Erase(TAI**, TAI**);
template void TArray<TAI*>::SetAllocLength(int);
template TAI** TArray<TAI*>::Allocate(int);
