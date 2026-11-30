#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"

struct ILightEffectsManager;

// FUNCTION: SHH 0x107c2410 ??0?$TArray@PAUILightEffectsManager@@@@QAE@XZ
// FUNCTION: SHH 0x107c2490 ??1?$TArray@PAUILightEffectsManager@@@@UAE@XZ
// FUNCTION: SHH 0x107c2580 ?OnHeapSwitch@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c25c0 ?OnHeapReset@?$TArray@PAUILightEffectsManager@@@@UAEXXZ
// FUNCTION: SHH 0x107c2820 ??_G?$TArray@PAUILightEffectsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107c3310 ?At@?$TArray@PAUILightEffectsManager@@@@QAEAAPAUILightEffectsManager@@H@Z

template TArray<ILightEffectsManager*>::TArray();
template TArray<ILightEffectsManager*>::~TArray();
template void TArray<ILightEffectsManager*>::OnHeapSwitch();
template void TArray<ILightEffectsManager*>::OnHeapReset();
template ILightEffectsManager*& TArray<ILightEffectsManager*>::At(int);
// FUNCTION: SHH 0x107c1b30 ??1?$IInstancePtr@UILightEffectsManager@@@@QAE@XZ
template IInstancePtr<ILightEffectsManager>::~IInstancePtr();
