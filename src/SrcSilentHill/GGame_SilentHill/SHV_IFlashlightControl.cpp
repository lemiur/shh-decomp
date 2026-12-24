#include "SHV_IFlashlightControl.h"
#include "InstanceManager.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "GO.h"
#include "gobjects\ICharacter.h"
#include "SHV_TFlashlight.h"
#include "XMLHeader.h"
// GLOBAL: SHH 0x11ded020
bool IFlashlightControl::m_bSave = false;
#include "SHV_CharClassNames.h"
INSTANCE_IMPLEMENT(IFlashlightControl, IEntity) // FUNCTION: SHH 0x10e28750 // FUNCTION: SHH 0x10e28760 // FUNCTION: SHH 0x10e28770 // FUNCTION: SHH 0x10e28780 // FUNCTION: SHH 0x10e28790
#include "VariableOperationNames.h"



// Does nothing by default: neither triggering nor untriggering has an action until one is chosen.
IFlashlightControl::IFlashlightControl() : m_triggerAction(No_Action), m_untriggerAction(No_Action) // FUNCTION: SHH 0x10e287d0
{
}
// Lets the level designer choose one flashlight action for Trigger and one for UnTrigger.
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
// Carries out the action chosen for triggering. It works on the player's flashlight.
void IFlashlightControl::Trigger() // FUNCTION: SHH 0x10e288f0
{
	HandleAction(m_triggerAction);
}

// Carries out the action chosen for untriggering, which can differ from the trigger action.
void IFlashlightControl::UnTrigger() // FUNCTION: SHH 0x10e28910
{
	HandleAction(m_untriggerAction);
}

// Runs the player's scripts that switch the flashlight on or off and block or restore its input. The save
// actions remember the current state, in one slot shared by all controls, and Restore switches back to it.
void IFlashlightControl::HandleAction(IFlashlightControl::E_ACTION eAction) // FUNCTION: SHH 0x10e28930
{
	static TIDString s_block = TIDStringLiteral("Flashlight_BlockPlayerInput");
	static TIDString s_restore = TIDStringLiteral("Flashlight_RestorePlayerInput");
	static TIDString s_turnOn = TIDStringLiteral("Flashlight_TurnOn");
	static TIDString s_turnOff = TIDStringLiteral("Flashlight_TurnOff");

	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

	switch (eAction)
	{
	case Blocking_On:
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Blocking_Off:
		pPlayer->ExecuteScript(s_restore, 0.0f, 0);
		break;
	case Turn_On:
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		break;
	case Turn_Off:
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	case Turn_Off_And_Block:
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Turn_On_And_Block:
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		pPlayer->ExecuteScript(s_block, 0.0f, 0);
		break;
	case Turn_On_And_Save:
		m_bSave = TFlashlight::m_bOn;
		pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		break;
	case Turn_Off_And_Save:
		m_bSave = TFlashlight::m_bOn;
		pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	case Restore:
		if (m_bSave)
			pPlayer->ExecuteScript(s_turnOn, 0.0f, 0);
		else
			pPlayer->ExecuteScript(s_turnOff, 0.0f, 0);
		break;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e28e60 ??_GIFlashlightControl@@UAEPAXI@Z
// FUNCTION: SHH 0x10e291f0 ??_G?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e28ea0 ?CreateInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e29020 ?GetTypeInfo@?$TScriptDefTemplate@UIFlashlightControl@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e29050 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFlashlightControl@@@@MAEPAUIInstance@@XZ
