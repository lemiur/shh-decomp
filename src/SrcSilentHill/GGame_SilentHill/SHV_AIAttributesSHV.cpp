#include "SHV_AIAttributesSHV.h"
#include "SHV_AIDatabaseSHV.h"
#include "SHV_AIEnumValues.h"
#include "../../SrcCore/GCore/AIEnumStrings.h"
#include "../../SrcCore/GCore/AITools.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
#include "StdAssert.h"















// Starts with the default character class.
TAIAttributesSHV::TAIAttributesSHV() // FUNCTION: SHH 0x10e056f0
{
	m_Data.m_eCharClass = CHARCLASS_Default;
}










// Returns true if the AI can't join squads or if every squad activity is disabled for it.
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







// Takes all settings from a database record. Goals, activities and actions that are not in the AI's sets are
// disabled, and the stances toward the other character classes are copied. Returns false if the base settings
// can't be taken over.
bool TAIAttributesSHV::SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord) // FUNCTION: SHH 0x10e05890
{
	if (!Parent::SynchToAttribRecord(pRecord))
	{
		return false;
	}






	TAIDB_AttributeSetRecordSHV* pRecordSHV = static_cast<TAIDB_AttributeSetRecordSHV*>(pRecord);



	m_DataSHV = pRecordSHV->m_DataSHV;



	TAIDB_GoalSetRecord* pGoalSetRecord = TAIDatabaseMgr::GetInstance()->GetGoalSetRecord(*m_goalSetName);
	for (unsigned int iGoal = 0; iGoal < (unsigned int)TAITools::GetNumGoals(); iGoal++)
	{
		bool bIncluded = false;
		if (pGoalSetRecord)
		{
			bIncluded = pGoalSetRecord->dGoalTypes.Contains((EAIGoalType)iGoal);
		}
		TAIDB_GoalRecord* pGoalRecord = TAIDatabaseMgr::GetInstance()->GetGoalRecord((EAIGoalType)iGoal);


		ASSERTMSG(pGoalRecord, TString("AIAttributes::SynchToAttribRecord(): The database record for \"%s\" could not be located.", TAITools::GoalTypeNameFromEnum((EAIGoalType)iGoal)).GetBufPtr());

		TGoalOverrideData& goalOverride = m_dGoalOverrides[iGoal];
		goalOverride.eGoal = (EAIGoalType)iGoal;

		if (pGoalRecord)
		{
			goalOverride.bDisabled = !bIncluded;
			goalOverride.fRelevanceOverride = pGoalRecord->fIntrinsicRelevance;
		}
		else
		{
			goalOverride.bDisabled = true;
			goalOverride.fRelevanceOverride = 0.0f;
		}
	}



	TAIDB_ActivitySetRecord* pActivityRecord = TAIDatabaseMgr::GetInstance()->GetActivitySetRecord(*m_activitySetName);
	for (unsigned int iActivity = 0; iActivity < (unsigned int)TAITools::GetNumActivities(); iActivity++)
	{
		bool bIncluded = false;
		if (pActivityRecord)
		{
			bIncluded = pActivityRecord->dActivities.Contains((EAIActivityType)iActivity);
		}

		TActivityOverrideData& actOverride = m_dActivityOverrides[iActivity];
		actOverride.eActivity = (EAIActivityType)iActivity;
		actOverride.bDisabled = !bIncluded;
	}



	TAIDB_ActionSetRecord* pActionSetRecord = TAIDatabaseMgr::GetInstance()->GetActionSetRecord(*m_actionSetName);
	for (unsigned int iAction = 0; iAction < (unsigned int)TAITools::GetNumActions(); iAction++)
	{
		bool bIncluded = false;
		if (pActionSetRecord)
		{
			bIncluded = pActionSetRecord->dActions.Contains((EAIActionType)iAction);
		}

		TActionOverrideData& actionOverride = m_dActionOverrides[iAction];
		actionOverride.bDisabled = !bIncluded;
	}



	for (unsigned int iChar = 0; iChar < (unsigned int)TAITools::GetNumCharacterClasses(); iChar++)
	{
		m_dCharStanceOverrides[iChar] = pRecord->attributeData.m_dCharacterStances[iChar];
	}



	ASSERTMSG(m_Data.m_eCharClass != CHARCLASS_INVALID, TString("Invalid character class for \"%s\".", *pRecord->attribSetName));

	return true;
}







// Exposes the character class, the goals and activities, the stance toward each character class, the flying
// option for swarms, and the sight and hearing radius that apply while the player's flashlight is off and the
// AI is not alert yet.
void TAIAttributesSHV::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e05ce0
{
	Parent::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddDrp("Character Class", m_Data.m_eCharClass, 0, s_shvCharClassNames, CHARCLASS_MAX_SHV);

	pScriptDef->Prop_AddGrpBegin_(this, "Goals", 0, __FILE__, __LINE__);
	for (unsigned int iGoal = 0; iGoal < (unsigned int)TAITools::GetNumGoals(); iGoal++)
	{
		pScriptDef->Prop_AddGrp_(TAITools::GoalTypeNameFromEnum((EAIGoalType)iGoal), m_dGoalOverrides[iGoal], 0, __FILE__, __LINE__);
	}
	pScriptDef->Prop_AddGrpEnd();

	pScriptDef->Prop_AddGrpBegin_(this, "Activities", 0, __FILE__, __LINE__);
	for (unsigned int iActivity = 0; iActivity < (unsigned int)TAITools::GetNumActivities(); iActivity++)
	{
		pScriptDef->Prop_AddGrp_(TAITools::ActivityNameFromEnum((EAIActivityType)iActivity), m_dActivityOverrides[iActivity], 0, __FILE__, __LINE__);
	}
	pScriptDef->Prop_AddGrpEnd();

	pScriptDef->Prop_AddGrpBegin_(this, "Stances", 0, __FILE__, __LINE__);
	for (unsigned int iCharClass = 0; iCharClass < (unsigned int)TAITools::GetNumCharacterClasses(); iCharClass++)
	{
		const char* szCharClass = TAITools::CharClassNameFromEnum((EAICharClass)iCharClass);
		pScriptDef->Prop_AddDrp(szCharClass, m_dCharStanceOverrides[iCharClass], 0, s_stanceNames, STANCE_COUNT)->SetHelpText(TString("Defines this character's relationship with \"%s\" characters.").GetBufPtr());
	}
	pScriptDef->Prop_AddGrpEnd();

	pScriptDef->Prop_AddBool("Flying Character", m_DataSHV.m_bFlyingCharacter, 0)->SetHelpText("For Swarm: Can this swarm fly?");

	pScriptDef->Prop_AddFlt("Unaware Sight Radius", m_DataSHV.m_fUnawareSightRadius, 0, 0.0f, 5000.0f)->SetHelpText("Sight radius for creatures when flashlight is off, or they're unaware of the player.");
	pScriptDef->Prop_AddFlt("Unaware Hearing Radius", m_DataSHV.m_fUnawareHearingRadius, 0, 0.0f, 5000.0f)->SetHelpText("Hearing radius for creatures when flashlight is off, or they're unaware of the player.");
}








// Exposes whether the goal is disabled for this AI, and the relevance that it uses for the goal.
void TAIAttributesSHV::TGoalOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e05fd0
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this goal will not be considered.");
	pScriptDef->Prop_AddFlt("Relevance", fRelevanceOverride, 0, 0.0f, 1.0e38f)->SetHelpText("Allows overriding of goal relevance for this AI.  Be careful when changing this value as it may impact proper balancing of goals.");
}
// Exposes whether the activity is disabled for this AI.
void TAIAttributesSHV::TActivityOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06040
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this activity will not be considered.");
}
// Exposes whether the action is forbidden for this AI.
void TAIAttributesSHV::TActionOverrideData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06080
{
	pScriptDef->Prop_AddBool("Disabled", bDisabled, 0)->SetHelpText("If TRUE, this action will not be allowed.");
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06550 ??_GTAIAttributesSHV@@UAEPAXI@Z
// FUNCTION: SHH 0x10e06590

// FUNCTION: SHH 0x10e065f0

// FUNCTION: SHH 0x10e06650 ??$Prop_AddGrp__@UTGoalOverrideData@TAIAttributesSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTGoalOverrideData@TAIAttributesSHV@@GPBDH@Z
// FUNCTION: SHH 0x10e066f0 ??$Prop_AddGrp__@UTActivityOverrideData@TAIAttributesSHV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTActivityOverrideData@TAIAttributesSHV@@GPBDH@Z
