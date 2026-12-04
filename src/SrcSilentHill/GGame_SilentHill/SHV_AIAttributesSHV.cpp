#include "SHV_AIAttributesSHV.h"
#include "SHV_AIEnumValues.h"
#include "StdDynArray.hpp"






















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









void TAIAttributesSHV::TGoalOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10e05fd0
{
	// Pending property registration for goal relevance and enable state.

}

void TAIAttributesSHV::TActivityOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10e06040
{
	// Pending property registration for activity enable state.
}

void TAIAttributesSHV::TActionOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10e06080
{
	// Pending property registration for action enable state.
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06550 ??_GTAIAttributesSHV@@UAEPAXI@Z
// FUNCTION: SHH 0x10e06590
template bool TArray<EAIGoalType>::Contains(const EAIGoalType&) const;
// FUNCTION: SHH 0x10e065f0
template bool TArray<EAIActivityType>::Contains(const EAIActivityType&) const;
// STUB: SHH 0x10e06650 // Pending serialization of the goal override group.
// STUB: SHH 0x10e066f0 // Pending serialization of the activity override group.
