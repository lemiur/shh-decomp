#include "ILightEffectsManager.h"
#include "StdDynArray.hpp"
#include "IPoint.h"
#include "InstanceManager.h"

struct IPointWarp;

// FUNCTION: SHH 0x1046e570 ?Clear@?$TArray@UTLightEffectInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1046e9a0 ??1?$TArray@PAUIPointWarp@@@@UAE@XZ
// FUNCTION: SHH 0x1046ea90 ?OnHeapSwitch@?$TArray@PAUIPointWarp@@@@UAEXXZ
// FUNCTION: SHH 0x1046ead0 ?OnHeapReset@?$TArray@PAUIPointWarp@@@@UAEXXZ
// FUNCTION: SHH 0x1046eb90 ??_G?$TArray@PAUIPointWarp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1046f170 ?At@?$TArray@PAUIPointWarp@@@@QAEAAPAUIPointWarp@@H@Z
// FUNCTION: SHH 0x1046f4f0 ?CreateInstance@?$TScriptDefTemplate@UIPoint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1046f670 ?GetTypeInfo@?$TScriptDefTemplate@UIPoint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1046fc30 ?CreateInstance@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1046fdb0 ?GetTypeInfo@?$TScriptDefTemplate@UIPointSpawnPlayer@@@@UAE?AUTTypeInfoPrim@@XZ

template void TArray<TLightEffectInfo>::Clear();
template TArray<IPointWarp*>::~TArray();
template void TArray<IPointWarp*>::OnHeapSwitch();
template void TArray<IPointWarp*>::OnHeapReset();
template IPointWarp*& TArray<IPointWarp*>::At(int);
template IInstance* TScriptDefTemplate<IPoint>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IPoint>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IPointSpawnPlayer>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IPointSpawnPlayer>::GetTypeInfo();
