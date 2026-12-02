#include "IPickup.h"
#include "InstanceManager.h"

// FUNCTION: SHH 0x10438050 ?GetTypeInfo@?$TScriptDefTemplate@UIPickup@@@@UAE?AUTTypeInfoPrim@@XZ

template TTypeInfoPrim TScriptDefTemplate<IPickup>::GetTypeInfo();

// STUB: SHH 0x10437ed0 ?CreateInstance@?$TScriptDefTemplate@UIPickup@@@@UAEPAUIInstance@@XZ
// blocked: TScriptDefTemplate<IPickup>::CreateInstance at 99.3%, codegen difference
template IInstance* TScriptDefTemplate<IPickup>::CreateInstance();
// STUB: SHH 0x10438080 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPickup@@@@MAEPAUIInstance@@XZ
// blocked: TScriptDefTemplate<IPickup>::CreateDefaultInstance at 73.5% (344 vs 332 bytes)
template IInstance* TScriptDefTemplate<IPickup>::CreateDefaultInstance();
