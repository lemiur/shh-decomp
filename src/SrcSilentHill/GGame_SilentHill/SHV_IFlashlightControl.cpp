#include "SHV_IFlashlightControl.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects

INSTANCE_IMPLEMENT(IFlashlightControl, IEntity) // FUNCTION: SHH 0x10e28750 // FUNCTION: SHH 0x10e28760 // FUNCTION: SHH 0x10e28770 // FUNCTION: SHH 0x10e28780 // FUNCTION: SHH 0x10e28790





IFlashlightControl::IFlashlightControl() : m_triggerAction(No_Action), m_untriggerAction(No_Action) // FUNCTION: SHH 0x10e287d0
{
}

void IFlashlightControl::Prop_Serialize() // FUNCTION: SHH 0x10e28810
{
	Parent::Prop_Serialize();

	TScriptDef* pScriptDef = GetClassScriptDef();

	const char* actions[] =
	{
		"None",
		"Block Player Control",
		"Unblock Player Control",
		"Turn Flashlight On",
		"Turn Flashlight Off",
		"Force Flashlight Off",
		"Force Flashlight On",
		"Force Flashlight On And Save",
		"Force Flashlight Off And Save",
		"Force Flashlight Restore",
		0
	};

	enum { ACTION_COUNT = sizeof(actions) / sizeof(actions[0]) - 1 };
	TProperty* pProperty = pScriptDef->Prop_AddDrp("Action on Trigger", reinterpret_cast<unsigned int&>(m_triggerAction), 0, actions, ACTION_COUNT);
	pProperty->SetHelpText("Action to take when this controller is triggered.");

	pProperty = pScriptDef->Prop_AddDrp("Action on Untrigger", reinterpret_cast<unsigned int&>(m_untriggerAction), 0, actions, ACTION_COUNT);
	pProperty->SetHelpText("Action to take when this controller is untriggered.");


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
// FUNCTION: SHH 0x10e28ea0 ?CreateInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e29020 ?GetTypeInfo@?$TScriptDefTemplate@UIFlashlightControl@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e29050 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@MAEPAUIInstance@@XZ
