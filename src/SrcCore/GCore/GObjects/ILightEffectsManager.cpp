#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ILightEffectsManager.h"

struct ILightEffectsManager;
struct TLightEffectInstance;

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
// FUNCTION: SHH 0x107c1dd0 ??0?$TArray@UTLightEffectInstance@@@@QAE@XZ
template TArray<TLightEffectInstance>::TArray();
// FUNCTION: SHH 0x107c1e50 ??1?$TArray@UTLightEffectInstance@@@@UAE@XZ
template TArray<TLightEffectInstance>::~TArray();
// FUNCTION: SHH 0x107c1f80 ?OnHeapSwitch@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x107c1fc0 ?OnHeapReset@?$TArray@UTLightEffectInstance@@@@UAEXXZ
template void TArray<TLightEffectInstance>::OnHeapReset();
// FUNCTION: SHH 0x107c29c0 ?At@?$TArray@UTLightEffectInstance@@@@QAEAAUTLightEffectInstance@@H@Z
template TLightEffectInstance& TArray<TLightEffectInstance>::At(int);
// FUNCTION: SHH 0x107c2ac0 ?Add@?$TArray@UTLightEffectInstance@@@@QAEHABUTLightEffectInstance@@@Z
template int TArray<TLightEffectInstance>::Add(TLightEffectInstance const&);
// FUNCTION: SHH 0x107c2d20 ?Erase@?$TArray@UTLightEffectInstance@@@@QAEXPAUTLightEffectInstance@@0@Z
template void TArray<TLightEffectInstance>::Erase(TLightEffectInstance*, TLightEffectInstance*);
// FUNCTION: SHH 0x107c71e0 ?Remove@?$TArray@UTLightEffectInstance@@@@QAE_NH@Z
template bool TArray<TLightEffectInstance>::Remove(int);
// FUNCTION: SHH 0x107c7250 ?Expand@?$TArray@UTLightEffectInstance@@@@AAEXH@Z
template void TArray<TLightEffectInstance>::Expand(int);
// FUNCTION: SHH 0x107c7f20 ?Allocate@?$TArray@UTLightEffectInstance@@@@CAPAUTLightEffectInstance@@H@Z
template TLightEffectInstance* TArray<TLightEffectInstance>::Allocate(int);
// FUNCTION: SHH 0x107c27a0 ??_E?$TArray@UTLightEffectInstance@@@@UAEPAXI@Z
