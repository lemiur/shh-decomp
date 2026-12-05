#ifndef AIGOALATTACKOPPORTUNITY_H
#define AIGOALATTACKOPPORTUNITY_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct IAttackOpportunity;
struct TAIGoalAttackOpportunity : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalAttackOpportunity(); // aigoalattackopportunity.cpp:40
	virtual void CalculateGoalRelevance(); // override, aigoalattackopportunity.cpp:53
	virtual void ActivateGoal(); // override, aigoalattackopportunity.cpp:101
	virtual void DeactivateGoal(); // override, aigoalattackopportunity.cpp:125
	virtual bool ReplanRequired(); // override, aigoalattackopportunity.cpp:81
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalattackopportunity.cpp:140
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalattackopportunity.cpp:164
	bool OpportunityStillExists(); // aigoalattackopportunity.cpp:226
	unsigned int GetPrimaryTarget() { return m_hPrimaryTarget; } // aigoalattackopportunity.h:42
protected:
	IAttackOpportunity* FindBestAttackOpportunity(); // aigoalattackopportunity.cpp:201
	IAttackOpportunity* m_pAttackOpportunity; /* +0x028 */
	unsigned int m_hPrimaryTarget; /* +0x02C */
	unsigned int m_hAttackObj; /* +0x030 */
}; // sizeof 0x38

#endif
