#include "IDialogCondition.h"
#include "InstanceManager.h"





enum { TRIGGER_TOGGLE, TRIGGER_SET_TRUE, TRIGGER_SET_FALSE, TRIGGER_MODE_COUNT }; // Enumerators named for the property choices.
const unsigned int MANAGERFLAG_UNK200000 = 0x200000;




INSTANCE_IMPLEMENT(IDialogCondition, IEntity) // FUNCTION: SHH 0x104d7f60 // FUNCTION: SHH 0x104d7f70 // FUNCTION: SHH 0x104d7f80 // FUNCTION: SHH 0x104d7f90 // FUNCTION: SHH 0x104d7fa0




// Starts as false, toggles on each trigger, and is called "Untitled" until a designer describes it.
IDialogCondition::IDialogCondition() // FUNCTION: SHH 0x104d7fe0
{
	managerFlags |= MANAGERFLAG_UNK200000;
	m_bState = false;
	m_triggerMode = TRIGGER_TOGGLE;
	m_description = "Untitled";
}
// Names the object after its description.
bool IDialogCondition::Init() // FUNCTION: SHH 0x104d8080
{
	if (!Parent::Init())
		return false;

	m_instanceName = TIDString(m_description);

	return true;
}
// Toggles the condition or sets it to true or false, depending on the trigger mode.
void IDialogCondition::Trigger() // FUNCTION: SHH 0x104d8110
{
	switch (m_triggerMode)
	{
	case TRIGGER_TOGGLE:
		m_bState = !m_bState;
		break;
	case TRIGGER_SET_TRUE:
		m_bState = true;
		break;
	case TRIGGER_SET_FALSE:
		m_bState = false;
		break;
	}
	Parent::Trigger();
}

// Sets the condition to false, whatever the trigger mode is.
void IDialogCondition::UnTrigger() // FUNCTION: SHH 0x104d8180
{
	m_bState = false;
	Parent::UnTrigger();
}
// Exposes the trigger mode, the starting state and the description that dialogue uses to find the condition.
void IDialogCondition::Prop_Serialize() // FUNCTION: SHH 0x104d81a0
{

	const char* pDescTriggerMode[] = { "Toggle", "Set True", "Set False", 0 };






	GetClassScriptDef()->Prop_AddDrp("Trigger Mode", m_triggerMode, 0, pDescTriggerMode, TRIGGER_MODE_COUNT)->SetHelpText("Choose how a trigger will affect the state.");
	GetClassScriptDef()->Prop_AddBool("State", m_bState, 0)->SetHelpText("Enter the string used by the dialog manager.");
	GetClassScriptDef()->Prop_AddStr("Description", m_description, 0)->SetHelpText("Enter the string used by the dialog manager.");

	Parent::Prop_Serialize();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104d8470 ??_EIDialogCondition@@UAEPAXI@Z
// FUNCTION: SHH 0x104d8840 ??_G?$TScriptDefTemplate@UIDialogCondition@@@@UAEPAXI@Z
