#include "ITriggerMonitorHealth.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "StdSimple.h"
#include "TInstRenderData.h"
#include "StdMem_Track.h"
#include "StdDynArray.hpp"
#include "XMLHeader.h"
#include "VariableOperationNames.h"












INSTANCE_IMPLEMENT(ITriggerMonitorHealth, IEntity) // FUNCTION: SHH 0x106d49d0 // FUNCTION: SHH 0x106d49e0 // FUNCTION: SHH 0x106d49f0 // FUNCTION: SHH 0x106d4a00 // FUNCTION: SHH 0x106d4a10

// GLOBAL: SHH 0x11a9f6c8
int ITriggerMonitorHealth::s_MonitorCharacterID = 0;




// Starts without a character. One has to be set in the editor, or Init() fails.
ITriggerMonitorHealth::ITriggerMonitorHealth() : m_pEnableCharacter(0) // FUNCTION: SHH 0x106d4a50
{

}
// Returns false, with a warning for the level designer, if no character is set.
bool ITriggerMonitorHealth::Init() // FUNCTION: SHH 0x106d4a90
{


	if (!m_pEnableCharacter)
	{
		Warning(WARNING_LevelDesign, "An ITriggerMonitorHealth is Init'ing with no character specified.");
		return false;
	}

	return true;
}
// Stores the ID of the character whose health should be monitored. Nothing in the game reads it.
void ITriggerMonitorHealth::Trigger() // FUNCTION: SHH 0x106d4b40
{
	if (m_pEnableCharacter != 0)
	{
		s_MonitorCharacterID = m_pEnableCharacter->GetID();
	}
}
// Clears the ID of the monitored character.
void ITriggerMonitorHealth::UnTrigger() // FUNCTION: SHH 0x106d4ba0
{
	s_MonitorCharacterID = 0;
}
// Exposes the character whose health is monitored.
void ITriggerMonitorHealth::Prop_Serialize() // FUNCTION: SHH 0x106d4bc0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInstPtr("Monitor Character", m_pEnableCharacter, 0)->SetHelpText("The character whose health to monitor.");
}
// Draws a red line in the editor to the monitored character.
void ITriggerMonitorHealth::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106d4c00
{
	Parent::SlayEd_QueryDrawInfo(dList);


	dList.Add(new TInstRenderDataLink(this, m_pEnableCharacter, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106d4f60 ??_EITriggerMonitorHealth@@UAEPAXI@Z
// FUNCTION: SHH 0x106d4fa0 ?CreateInstance@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d5120 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106d5150 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerMonitorHealth@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d52f0 ??_E?$TScriptDefTemplate@UITriggerMonitorHealth@@@@UAEPAXI@Z
