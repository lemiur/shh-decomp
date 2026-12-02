#ifndef SHV_AIATTRIBUTESSHV_H
#define SHV_AIATTRIBUTESSHV_H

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
	virtual EAIStance Get_CharacterStance(EAICharClass eCharClass); // shv_aiattributesshv.h:78
	virtual void Set_CharacterStance(EAICharClass eCharClass, EAIStance eStance); // shv_aiattributesshv.h:79
	virtual bool ActionInSet(EAIActionType eAction); // shv_aiattributesshv.h:81
	virtual void AddAction(EAIActionType eAction); // shv_aiattributesshv.h:82
	virtual void RemoveAction(EAIActionType eAction); // shv_aiattributesshv.h:83
	virtual bool GoalInSet(EAIGoalType eGoal); // shv_aiattributesshv.h:85
	virtual void AddGoal(EAIGoalType eGoal); // shv_aiattributesshv.h:86
	virtual void RemoveGoal(EAIGoalType eGoal); // shv_aiattributesshv.h:87
	virtual float Get_GoalRelevance(EAIGoalType eGoal); // shv_aiattributesshv.h:88
	virtual bool HasNoActivities(); // shv_aiattributesshv.cpp:42
	virtual bool ActivityInSet(EAIActivityType eAct); // shv_aiattributesshv.h:91
	virtual void AddActivity(EAIActivityType eAct); // shv_aiattributesshv.h:92
	virtual void RemoveActivity(EAIActivityType eAct); // shv_aiattributesshv.h:93
	bool Get_FlyingCharacter(); // shv_aiattributesshv.h:95
	void Set_FylingCharacter(bool);
	float Get_MinSafeRangedDistance(); // shv_aiattributesshv.h:98
	void Set_MinSafeRangedDistance(float);
	float Get_UnawareSightRadius() const; // shv_aiattributesshv.h:101
	void Set_UnawareSightRadius(float);
	float Get_UnawareHearingRadius() const; // shv_aiattributesshv.h:104
	void Set_UnawareHearingRadius(float);
	struct TGoalOverrideData
	{
		EAIGoalType eGoal;
		bool bDisabled;
		float fRelevanceOverride;
		TGoalOverrideData(); // shv_aiattributesshv.h:117
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:216
	}; // sizeof 0x10
	struct TActivityOverrideData
	{
		EAIActivityType eActivity;
		bool bDisabled;
		TActivityOverrideData(); // shv_aiattributesshv.h:126
		virtual void Prop_Serialize(TScriptDef* pScriptDef); // shv_aiattributesshv.cpp:222
	}; // sizeof 0xC
	struct TActionOverrideData
	{
		bool bDisabled;
		TActionOverrideData(); // shv_aiattributesshv.h:134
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
