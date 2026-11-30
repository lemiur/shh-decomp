#include "StdDynArray.hpp"

struct IMapNotation;

// FUNCTION: SHH 0x10d9d6c0 ??0?$TArray@PAUIMapNotation@@@@QAE@XZ
// FUNCTION: SHH 0x10d9d740 ??1?$TArray@PAUIMapNotation@@@@UAE@XZ
// FUNCTION: SHH 0x10d9d830 ?Clear@?$TArray@PAUIMapNotation@@@@QAEXXZ
// FUNCTION: SHH 0x10d9d8b0 ?OnHeapSwitch@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d8f0 ?OnHeapReset@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d9b0 ?Add@?$TArray@PAUIMapNotation@@@@QAEHABQAUIMapNotation@@@Z
// FUNCTION: SHH 0x10d9dbf0 ??_E?$TArray@PAUIMapNotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d9dc30 ?At@?$TArray@PAUIMapNotation@@@@QAEAAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9dd20 ?Expand@?$TArray@PAUIMapNotation@@@@AAEXH@Z
// FUNCTION: SHH 0x10d9ddc0 ?MoveToNewBuffer@?$TArray@PAUIMapNotation@@@@AAEXXZ
// FUNCTION: SHH 0x10d9dee0 ?SetAllocLength@?$TArray@PAUIMapNotation@@@@QAEXH@Z
// FUNCTION: SHH 0x10d9e090 ?Allocate@?$TArray@PAUIMapNotation@@@@CAPAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9e0e0 ?Erase@?$TArray@PAUIMapNotation@@@@QAEXPAPAUIMapNotation@@0@Z

template TArray<IMapNotation*>::TArray();
template TArray<IMapNotation*>::~TArray();
template void TArray<IMapNotation*>::Clear();
template void TArray<IMapNotation*>::OnHeapSwitch();
template void TArray<IMapNotation*>::OnHeapReset();
template int TArray<IMapNotation*>::Add(IMapNotation* const&);
template IMapNotation*& TArray<IMapNotation*>::At(int);
template void TArray<IMapNotation*>::Expand(int);
template void TArray<IMapNotation*>::MoveToNewBuffer();
template void TArray<IMapNotation*>::SetAllocLength(int);
template IMapNotation** TArray<IMapNotation*>::Allocate(int);
template void TArray<IMapNotation*>::Erase(IMapNotation**, IMapNotation**);
