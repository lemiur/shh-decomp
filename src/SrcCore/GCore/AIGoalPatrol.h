#ifndef AIGOALPATROL_H
#define AIGOALPATROL_H

#include "AIGoalUseHint.h"

struct TAIWorldState;
struct IPatrolPath;

struct TAIGoalPatrol : public TAIGoalUseHint
{
	typedef TAIGoalUseHint Parent;
	TAIGoalPatrol(); // aigoalpatrol.cpp:40
	virtual ~TAIGoalPatrol(); // override, aigoalpatrol.cpp:45
	virtual void CalculateGoalRelevance(); // override, aigoalpatrol.cpp:58
	virtual bool ReplanRequired(); // override, aigoalpatrol.cpp:223
	virtual void ActivateGoal(); // override, aigoalpatrol.cpp:236
	virtual void DeactivateGoal(); // override, aigoalpatrol.cpp:254
	virtual void HandleBuildPlanFailure(); // override, aigoalpatrol.cpp:272
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalpatrol.cpp:292
protected:
	void ClearPatrolTasks(bool bForceClear); // aigoalpatrol.cpp:351
	bool ClaimNode(IPatrolPath* pPath, int iNode); // aigoalpatrol.cpp:374
	void ReleaseNode(IPatrolPath* pPath, int iNode); // aigoalpatrol.cpp:394
	int m_iPatrolNode; /* +0x038 */
	bool m_bReverse; /* +0x03C */
	IPatrolPath* m_pCurrentPath; /* +0x040 */
}; // sizeof 0x48

#endif
