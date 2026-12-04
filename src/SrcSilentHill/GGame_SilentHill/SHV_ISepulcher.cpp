#include "SHV_TBossGlass.h"
#include "StdRTTI.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IParticleSynthEffect;
struct TRTTI;

// FUNCTION: SHH 0x10cd8d60 ??0?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::TArray();
// FUNCTION: SHH 0x10cd8de0 ??1?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::~TArray();
// FUNCTION: SHH 0x10cd8f10 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapSwitch();
// FUNCTION: SHH 0x10cd8f50 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapReset();
// FUNCTION: SHH 0x10cd91c0 ?At@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAEAAU?$IInstancePtr@UIParticleSynthEffect@@@@H@Z
template IInstancePtr<IParticleSynthEffect>& TArray<IInstancePtr<IParticleSynthEffect> >::At(int);
// FUNCTION: SHH 0x10cd9180 ??_G?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd9110 ??$rtti_cast@UTBossGlass@@@@YAPAUTBossGlass@@PAUTRTTI@@@Z
template TBossGlass* rtti_cast<TBossGlass>(TRTTI*);
