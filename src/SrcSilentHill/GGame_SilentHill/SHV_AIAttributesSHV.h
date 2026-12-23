#ifndef SHV_AIATTRIBUTESSHV_H
#define SHV_AIATTRIBUTESSHV_H
#include "SHV_CharClassNames.h"
#include "../../SrcCore/GCore/AIAttributes.h"

struct TAIAttributesSHV : public TAIAttributes
{
	typedef TAIAttributes Parent;
	struct TAIAttributeDataSHV
	{
		TAIAttributeDataSHV()
		{
			m_bFlyingCharacter = false;
			m_fMinSafeRangedDist = 96.0f;
			m_fUnawareSightRadius = 400.0f;
			m_fUnawareHearingRadius = 400.0f;
		}
		bool m_bFlyingCharacter;
		float m_fMinSafeRangedDist;
		float m_fUnawareSightRadius;
		float m_fUnawareHearingRadius;
	}; // sizeof 0x10
	TAIAttributesSHV(); // shv_aiattributesshv.cpp:27
	virtual EAIStance Get_CharacterStance(EAICharClass eCharClass) { if (eCharClass <= CHARCLASS_INVALID) return STANCE_INVALID; return static_cast<EAIStance>(m_dCharStanceOverrides[eCharClass]); } // FUNCTION: SHH 0x10e06330
	virtual void Set_CharacterStance(EAICharClass eCharClass, EAIStance eStance) { if (eCharClass <= CHARCLASS_INVALID) return; m_dCharStanceOverrides[eCharClass] = eStance; } // FUNCTION: SHH 0x10e06360
	virtual bool ActionInSet(EAIActionType eAction) { return !m_dActionOverrides[eAction].bDisabled; } // FUNCTION: SHH 0x10e06390
	virtual void AddAction(EAIActionType eAction) { m_dActionOverrides[eAction].bDisabled = false; } // FUNCTION: SHH 0x10e063c0
	virtual void RemoveAction(EAIActionType eAction) { m_dActionOverrides[eAction].bDisabled = false; } // FUNCTION: SHH 0x10e063e0 // BUG: The original clears the disabled flag.
	virtual bool GoalInSet(EAIGoalType eGoal) { return !m_dGoalOverrides[eGoal].bDisabled; } // FUNCTION: SHH 0x10e06400
	virtual void AddGoal(EAIGoalType eGoal) { m_dGoalOverrides[eGoal].bDisabled = false; } // FUNCTION: SHH 0x10e06430
	virtual void RemoveGoal(EAIGoalType eGoal) { m_dGoalOverrides[eGoal].bDisabled = true; } // FUNCTION: SHH 0x10e06460
	virtual float Get_GoalRelevance(EAIGoalType eGoal) { return m_dGoalOverrides[eGoal].fRelevanceOverride; } // FUNCTION: SHH 0x10e06490
	virtual bool HasNoActivities(); // shv_aiattributesshv.cpp:42
	virtual bool ActivityInSet(EAIActivityType eAct) { return !m_dActivityOverrides[eAct].bDisabled; } // FUNCTION: SHH 0x10e064c0
	virtual void AddActivity(EAIActivityType eAct) { m_dActivityOverrides[eAct].bDisabled = false; } // FUNCTION: SHH 0x10e064f0
	virtual void RemoveActivity(EAIActivityType eAct) { m_dActivityOverrides[eAct].bDisabled = false; } // FUNCTION: SHH 0x10e06520 // BUG: The original clears the disabled flag.
	bool Get_FlyingCharacter() { return m_DataSHV.m_bFlyingCharacter; } // shv_aiattributesshv.h:95
	void Set_FylingCharacter(bool);
	float Get_MinSafeRangedDistance() { return m_DataSHV.m_fMinSafeRangedDist; } // shv_aiattributesshv.h:98
	void Set_MinSafeRangedDistance(float);
	float Get_UnawareSightRadius() const { return m_DataSHV.m_fUnawareSightRadius; } // shv_aiattributesshv.h:101
	void Set_UnawareSightRadius(float);
	float Get_UnawareHearingRadius() const { return m_DataSHV.m_fUnawareHearingRadius; } // shv_aiattributesshv.h:104
	void Set_UnawareHearingRadius(float);
	struct TGoalOverrideData
	{
		EAIGoalType eGoal;
		bool bDisabled;
		float fRelevanceOverride;
		TGoalOverrideData() : eGoal(GOALTYPE_INVALID), bDisabled(false), fRelevanceOverride(0.0f) {}
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:216
	}; // sizeof 0x10
	struct TActivityOverrideData
	{
		EAIActivityType eActivity;
		bool bDisabled;
		TActivityOverrideData() : eActivity(ACTIVITYTYPE_INVALID), bDisabled(false) {}
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:222
	}; // sizeof 0xC
	struct TActionOverrideData
	{
		bool bDisabled;
		TActionOverrideData() : bDisabled(false) {}
		void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:227
	}; // sizeof 0x1
	unsigned int m_dCharStanceOverrides[26];
	TAIAttributesSHV::TGoalOverrideData m_dGoalOverrides[27];
	TAIAttributesSHV::TActivityOverrideData m_dActivityOverrides[3];
	TAIAttributesSHV::TActionOverrideData m_dActionOverrides[62];
	TAIAttributesSHV::TAIAttributeDataSHV m_DataSHV;
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:174
	virtual bool SynchToAttribRecord(TAIDB_AttributeSetRecord* pRecord); // shv_aiattributesshv.cpp:73
}; // sizeof 0x4A4

#endif
