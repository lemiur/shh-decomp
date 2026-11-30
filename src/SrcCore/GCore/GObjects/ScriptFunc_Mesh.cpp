#include "StdDynArray.hpp"

struct IDynamicMesh;

// FUNCTION: SHH 0x105c7d70 ??0?$TArray@PAUIDynamicMesh@@@@QAE@XZ
// FUNCTION: SHH 0x105c7df0 ??1?$TArray@PAUIDynamicMesh@@@@UAE@XZ
// FUNCTION: SHH 0x105c7ee0 ?OnHeapSwitch@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
// FUNCTION: SHH 0x105c7f20 ?OnHeapReset@?$TArray@PAUIDynamicMesh@@@@UAEXXZ
// FUNCTION: SHH 0x105c8020 ??_G?$TArray@PAUIDynamicMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105c82d0 ?At@?$TArray@PAUIDynamicMesh@@@@QAEAAPAUIDynamicMesh@@H@Z

template TArray<IDynamicMesh*>::TArray();
template TArray<IDynamicMesh*>::~TArray();
template void TArray<IDynamicMesh*>::OnHeapSwitch();
template void TArray<IDynamicMesh*>::OnHeapReset();
template IDynamicMesh*& TArray<IDynamicMesh*>::At(int);
