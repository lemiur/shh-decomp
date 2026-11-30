#include "StdDynArray.hpp"

struct TMatrix4;

// FUNCTION: SHH 0x107b9230 ??0?$TArray@PAUTMatrix4@@@@QAE@XZ
// FUNCTION: SHH 0x107b92b0 ??1?$TArray@PAUTMatrix4@@@@UAE@XZ
// FUNCTION: SHH 0x107b93a0 ?OnHeapSwitch@?$TArray@PAUTMatrix4@@@@UAEXXZ
// FUNCTION: SHH 0x107b93e0 ?OnHeapReset@?$TArray@PAUTMatrix4@@@@UAEXXZ
// FUNCTION: SHH 0x107b94a0 ?SetLength@?$TArray@PAUTMatrix4@@@@QAEXHABQAUTMatrix4@@@Z
// FUNCTION: SHH 0x107b95a0 ??_G?$TArray@PAUTMatrix4@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107b95e0 ?Erase@?$TArray@PAUTMatrix4@@@@QAEXPAPAUTMatrix4@@0@Z
// FUNCTION: SHH 0x107b96c0 ?Expand@?$TArray@PAUTMatrix4@@@@AAEXH@Z
// FUNCTION: SHH 0x107b9760 ?SetAllocLength@?$TArray@PAUTMatrix4@@@@QAEXH@Z
// FUNCTION: SHH 0x107b9910 ?Allocate@?$TArray@PAUTMatrix4@@@@CAPAPAUTMatrix4@@H@Z

template TArray<TMatrix4*>::TArray();
template TArray<TMatrix4*>::~TArray();
template void TArray<TMatrix4*>::OnHeapSwitch();
template void TArray<TMatrix4*>::OnHeapReset();
template void TArray<TMatrix4*>::SetLength(int, TMatrix4* const&);
template void TArray<TMatrix4*>::Erase(TMatrix4**, TMatrix4**);
template void TArray<TMatrix4*>::Expand(int);
template void TArray<TMatrix4*>::SetAllocLength(int);
template TMatrix4** TArray<TMatrix4*>::Allocate(int);
