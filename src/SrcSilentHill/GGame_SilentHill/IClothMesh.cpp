#include "StdDynArray.hpp"
#include "IClothMesh.h"
#include "StdSequenceOptimizers.hpp"
struct TClothMesh;

// FUNCTION: SHH 0x10edc940 ?Reset@?$TArray@_N@@QAEXXZ
// FUNCTION: SHH 0x10edca80 ??$Add@PB_N@?$TArray@_N@@QAEXPB_N0@Z

template void TArray<bool>::Reset();
template void TArray<bool>::Add<bool const*>(bool const*, bool const*);
// FUNCTION: SHH 0x10edbb60 ??0?$TArray@UTClothMesh@@@@QAE@XZ
template TArray<TClothMesh>::TArray();
// FUNCTION: SHH 0x10edbbe0 ??1?$TArray@UTClothMesh@@@@UAE@XZ
template TArray<TClothMesh>::~TArray();
// FUNCTION: SHH 0x10edbce0 ?Clear@?$TArray@UTClothMesh@@@@QAEXXZ
template void TArray<TClothMesh>::Clear();
// FUNCTION: SHH 0x10edbd70 ?Reset@?$TArray@UTClothMesh@@@@QAEXXZ
template void TArray<TClothMesh>::Reset();
// FUNCTION: SHH 0x10edbe30 ?OnHeapSwitch@?$TArray@UTClothMesh@@@@UAEXXZ
template void TArray<TClothMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10edbe70 ?OnHeapReset@?$TArray@UTClothMesh@@@@UAEXXZ
template void TArray<TClothMesh>::OnHeapReset();
// FUNCTION: SHH 0x10edbf80 ?At@?$TArray@UTClothMesh@@@@QAEAAUTClothMesh@@H@Z
template TClothMesh& TArray<TClothMesh>::At(int);
// FUNCTION: SHH 0x10edc070 ?Add@?$TArray@UTClothMesh@@@@QAEHABUTClothMesh@@@Z
template int TArray<TClothMesh>::Add(TClothMesh const&);
// FUNCTION: SHH 0x10edc230 ??$Destroy@PAUTClothMesh@@@opt@@YAXPAUTClothMesh@@0@Z
template void opt::Destroy<TClothMesh*>(TClothMesh*, TClothMesh*);
// FUNCTION: SHH 0x10edc2a0 ?Expand@?$TArray@UTClothMesh@@@@AAEXH@Z
template void TArray<TClothMesh>::Expand(int);
// FUNCTION: SHH 0x10edc340 ?MoveToNewBuffer@?$TArray@UTClothMesh@@@@AAEXXZ
template void TArray<TClothMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x10edc3c0 ?SetAllocLength@?$TArray@UTClothMesh@@@@QAEXH@Z
template void TArray<TClothMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x10edc530 ?Allocate@?$TArray@UTClothMesh@@@@CAPAUTClothMesh@@H@Z
template TClothMesh* TArray<TClothMesh>::Allocate(int);
// FUNCTION: SHH 0x10edc640 ?Erase@?$TArray@UTClothMesh@@@@QAEXPAUTClothMesh@@0@Z
template void TArray<TClothMesh>::Erase(TClothMesh*, TClothMesh*);
// FUNCTION: SHH 0x10edbf40 ??_E?$TArray@UTClothMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10edc9f0 ?Add@?$TArray@_N@@QAEXABU1@@Z
template void TArray<bool>::Add(TArray<bool> const&);
// FUNCTION: SHH 0x10edc870 ??4?$TArray@_N@@QAEAAU0@ABU0@@Z
template TArray<bool>& TArray<bool>::operator=(TArray<bool> const&);
