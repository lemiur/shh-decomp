#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"

struct TCameraControlComponentBase;
struct ICameraControlHelper;
struct ICameraControl;

// FUNCTION: SHH 0x10481c40 ??0?$TArray@PAUTCameraControlComponentBase@@@@QAE@XZ
// FUNCTION: SHH 0x10481cc0 ??1?$TArray@PAUTCameraControlComponentBase@@@@UAE@XZ
// FUNCTION: SHH 0x10481db0 ?OnHeapSwitch@?$TArray@PAUTCameraControlComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10481df0 ?OnHeapReset@?$TArray@PAUTCameraControlComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10482b60 ??_E?$TArray@PAUTCameraControlComponentBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104831f0 ?At@?$TArray@PAUTCameraControlComponentBase@@@@QAEAAPAUTCameraControlComponentBase@@H@Z

template TArray<TCameraControlComponentBase*>::TArray();
template TArray<TCameraControlComponentBase*>::~TArray();
template void TArray<TCameraControlComponentBase*>::OnHeapSwitch();
template void TArray<TCameraControlComponentBase*>::OnHeapReset();
template TCameraControlComponentBase*& TArray<TCameraControlComponentBase*>::At(int);
// FUNCTION: SHH 0x10481830 ??1?$IInstancePtr@UICameraControlHelper@@@@QAE@XZ
template IInstancePtr<ICameraControlHelper>::~IInstancePtr();
// FUNCTION: SHH 0x10483120 ??1?$IInstancePtr@UICameraControl@@@@QAE@XZ
template IInstancePtr<ICameraControl>::~IInstancePtr();
