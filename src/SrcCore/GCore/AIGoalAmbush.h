#ifndef AIGOALAMBUSH_H
#define AIGOALAMBUSH_H

#include "AIGoalBase.h"
enum EAIAmbushStatus
{
	AMBUSHSTATUS_INVALID = -1,
	AMBUSHSTATUS_Waiting = 0,
	AMBUSHSTATUS_Attacking = 1,
};

struct TAIWorldState;
struct TAIWMFact;
struct TAIGoalAmbush : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalAmbush(); // aigoalambush.cpp:37
	virtual ~TAIGoalAmbush(); // override, aigoalambush.cpp:42
	virtual void CalculateGoalRelevance(); // override, aigoalambush.cpp:55
	virtual bool ReplanRequired(); // override, aigoalambush.cpp:93
	virtual void ActivateGoal(); // override, aigoalambush.cpp:113
	virtual void DeactivateGoal(); // override, aigoalambush.cpp:120
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalambush.cpp:135
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalambush.cpp:164
	virtual void UpdateTaskStatus(); // override, aigoalambush.cpp:175
	virtual void HandleBuildPlanFailure(); // override, aigoalambush.cpp:185
protected:
	void ClearTasks(bool bForceClear); // aigoalambush.cpp:191
	TAIWMFact* m_pAmbushFact; /* +0x028 */
	EAIAmbushStatus m_eAmbushStatus; /* +0x02C */
	EAIAmbushStatus m_eAmbushStatusActive; /* +0x030 */
}; // sizeof 0x38

#endif
