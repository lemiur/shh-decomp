#include "ITrigger.h"
#include "InstanceManager.h"

// FUNCTION: SHH 0x104ebee0 ?CreateInstance@?$TScriptDefTemplate@UITrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec060 ?GetTypeInfo@?$TScriptDefTemplate@UITrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec090 ?CreateDefaultInstance@?$TScriptDefTemplate@UITrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec7b0 ?CreateInstance@?$TScriptDefTemplate@UITriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ec930 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ec960 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerBound@@@@MAEPAUIInstance@@XZ

template IInstance* TScriptDefTemplate<ITrigger>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITrigger>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITrigger>::CreateDefaultInstance();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ITriggerBound>::GetTypeInfo();
template IInstance* TScriptDefTemplate<ITriggerBound>::CreateDefaultInstance();
