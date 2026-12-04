#include "SHV_AIAttributesSHV.h"
#include "SHV_AIEnumValues.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"





















TAIAttributesSHV::TAIAttributesSHV() // FUNCTION: SHH 0x10e056f0
{
	m_Data.m_eCharClass = CHARCLASS_Default;
}











bool TAIAttributesSHV::HasNoActivities() // FUNCTION: SHH 0x10e05830
{


	if (!m_Data.m_bCanJoinSquads)

		return true;




	for (unsigned int i = 0; i < ACTIVITYTYPE_MAX_CORE; i++)
	{
		if (!m_dActivityOverrides[i].bDisabled)

			return false;
	}


	return true;
}










bool TAIAttributesSHV::SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord) // STUB: SHH 0x10e05890
{
	// Pending synchronization with the database's goal and action records.
	return false;






















































































}










void TAIAttributesSHV::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10e05ce0
{
	// Pending serialization of the attribute override arrays.





























}









void TAIAttributesSHV::TGoalOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e05fd0
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this goal will not be considered.");
	pScriptDef->Prop_AddFlt("Relevance", fRelevanceOverride, 0, 0.0f, 1.0e38f)->SetHelpText("Allows overriding of goal relevance for this AI.  Be careful when changing this value as it may impact proper balancing of goals.");
}

void TAIAttributesSHV::TActivityOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06040
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this activity will not be considered.");
}

void TAIAttributesSHV::TActionOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06080
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this action will not be allowed.");
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06550 ??_GTAIAttributesSHV@@UAEPAXI@Z
// FUNCTION: SHH 0x10e06590
template bool TArray<EAIGoalType>::Contains(const EAIGoalType&) const;
// FUNCTION: SHH 0x10e065f0
template bool TArray<EAIActivityType>::Contains(const EAIActivityType&) const;
// STUB: SHH 0x10e06650 // Pending serialization of the goal override group.
// STUB: SHH 0x10e066f0 // Pending serialization of the activity override group.
