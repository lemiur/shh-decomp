#include "SHV_IFlashlightControl.h"
#include "InstanceManager.h"


INSTANCE_IMPLEMENT(IFlashlightControl, IEntity) // FUNCTION: SHH 0x10e28750 // FUNCTION: SHH 0x10e28760 // FUNCTION: SHH 0x10e28770 // FUNCTION: SHH 0x10e28780 // FUNCTION: SHH 0x10e28790





IFlashlightControl::IFlashlightControl() : m_triggerAction(No_Action), m_untriggerAction(No_Action) // FUNCTION: SHH 0x10e287d0
{
}

void IFlashlightControl::Prop_Serialize() // STUB: SHH 0x10e28810
{
	// Pending the original property registrations and defaults.


























}

void IFlashlightControl::Trigger() // FUNCTION: SHH 0x10e288f0
{
	HandleAction(m_triggerAction);
}


void IFlashlightControl::UnTrigger() // FUNCTION: SHH 0x10e28910
{
	HandleAction(m_untriggerAction);
}



void IFlashlightControl::HandleAction(IFlashlightControl::E_ACTION eAction) // STUB: SHH 0x10e28930
{
	// Pending the flashlight state dispatch and blocking rules.














































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28e60 ??_GIFlashlightControl@@UAEPAXI@Z
// FUNCTION: SHH 0x10e291f0 ??_G?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAXI@Z
// STUB: SHH 0x10e28ea0 ?CreateInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e29020 ?GetTypeInfo@?$TScriptDefTemplate@UIFlashlightControl@@@@UAE?AUTTypeInfoPrim@@XZ
// STUB: SHH 0x10e29050 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@MAEPAUIInstance@@XZ
