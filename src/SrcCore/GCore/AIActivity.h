#ifndef AIACTIVITY_H
#define AIACTIVITY_H

#include "AIDebug.h"
#include "AIEnumValues.h"
#include "StdDynArray.h"

struct TAIDB_ActivityRecord;
struct TAISquad;

enum EAIActivityStatus
{
	ACTIVITYSTATUS_INVALID = -1,
	ACTIVITYSTATUS_Ready = 0,
	ACTIVITYSTATUS_Complete = 1,
	ACTIVITYSTATUS_Failed = 2,
	ACTIVITYSTATUS_Advancing = 3,
	ACTIVITYSTATUS_Updating = 4,
};

struct TAIActivity : public TAIObjectBase
{
	typedef TAIObjectBase Parent;
	TAIActivity();
	virtual ~TAIActivity();
	bool Initialize(TAIDB_ActivityRecord* pRecord);
	virtual bool InitializeSquad();
	void SetParentSquad(TAISquad* pSquad); // aiactivity.h:67
	virtual void NotifyDatabaseRefreshed();
	unsigned int GetNumPotentialParticipants() const; // aiactivity.h:73
	virtual bool IsRelevant();
	virtual bool FindActivityParticipants();
	virtual bool Activate();
	virtual void Deactivate();
	virtual bool Update();
	virtual void ClearDeadMembers();
	virtual void IgnoreMember(TAI* pAI);
	EAIActivityType GetActivityType() const; // aiactivity.h:93
	int GetPriority() const; // aiactivity.h:94
	float GetNextUpdateTime() const; // aiactivity.h:95
	EAIActivityStatus GetStatus() const; // aiactivity.h:97
	static TAIActivity* AllocateActivity(EAIActivityType eActivityType);
	static bool IsActivityInActivitySet(EAIActivityType eActivity, TAI* pAI);
	EAIActivityType m_eActivityType;
protected:
	TAIDB_ActivityRecord* m_pActivityRecord;
	EAIActivityStatus m_eStatus;
	TAISquad* m_pSquad;
	float m_fNextUpdateTime;
	float m_fTimeActivated;
	float m_fExpirationTime;
	TArray<TAI *> m_dPotentialParticipants;
};

#endif
