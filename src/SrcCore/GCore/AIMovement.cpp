#include "StdDynArray.hpp"

struct TAIMovementControllerBase;

// FUNCTION: SHH 0x1069b000 ??0?$TArray@PAUTAIMovementControllerBase@@@@QAE@XZ
// FUNCTION: SHH 0x1069b080 ??1?$TArray@PAUTAIMovementControllerBase@@@@UAE@XZ
// FUNCTION: SHH 0x1069b170 ?Clear@?$TArray@PAUTAIMovementControllerBase@@@@QAEXXZ
// FUNCTION: SHH 0x1069b1f0 ?OnHeapSwitch@?$TArray@PAUTAIMovementControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x1069b230 ?OnHeapReset@?$TArray@PAUTAIMovementControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x1069b2f0 ?Add@?$TArray@PAUTAIMovementControllerBase@@@@QAEHABQAUTAIMovementControllerBase@@@Z
// FUNCTION: SHH 0x1069b450 ??_G?$TArray@PAUTAIMovementControllerBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1069b490 ?Expand@?$TArray@PAUTAIMovementControllerBase@@@@AAEXH@Z
// FUNCTION: SHH 0x1069b530 ?MoveToNewBuffer@?$TArray@PAUTAIMovementControllerBase@@@@AAEXXZ
// FUNCTION: SHH 0x1069b5e0 ?SetAllocLength@?$TArray@PAUTAIMovementControllerBase@@@@QAEXH@Z
// FUNCTION: SHH 0x1069b790 ?Allocate@?$TArray@PAUTAIMovementControllerBase@@@@CAPAPAUTAIMovementControllerBase@@H@Z
// FUNCTION: SHH 0x1069b7e0 ?Erase@?$TArray@PAUTAIMovementControllerBase@@@@QAEXPAPAUTAIMovementControllerBase@@0@Z

template TArray<TAIMovementControllerBase*>::TArray();
template TArray<TAIMovementControllerBase*>::~TArray();
template void TArray<TAIMovementControllerBase*>::Clear();
template void TArray<TAIMovementControllerBase*>::OnHeapSwitch();
template void TArray<TAIMovementControllerBase*>::OnHeapReset();
template int TArray<TAIMovementControllerBase*>::Add(TAIMovementControllerBase* const&);
template void TArray<TAIMovementControllerBase*>::Expand(int);
template void TArray<TAIMovementControllerBase*>::MoveToNewBuffer();
template void TArray<TAIMovementControllerBase*>::SetAllocLength(int);
template TAIMovementControllerBase** TArray<TAIMovementControllerBase*>::Allocate(int);
template void TArray<TAIMovementControllerBase*>::Erase(TAIMovementControllerBase**, TAIMovementControllerBase**);
