#include "ISectorInfo.h"
#include "InstanceManager.h"

// FUNCTION: SHH 0x10380800 ?CreateInstance@?$TScriptDefTemplate@UISectorInfo@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10380980 ?GetTypeInfo@?$TScriptDefTemplate@UISectorInfo@@@@UAE?AUTTypeInfoPrim@@XZ

template IInstance* TScriptDefTemplate<ISectorInfo>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ISectorInfo>::GetTypeInfo();
