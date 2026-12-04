#ifndef AIGOALSATISFYINTEREST_H
#define AIGOALSATISFYINTEREST_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalSatisfyInterest : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalSatisfyInterest(); // aigoalsatisfyinterest.cpp:36
	virtual ~TAIGoalSatisfyInterest(); // override, aigoalsatisfyinterest.cpp:41
	virtual void ActivateGoal(); // override, aigoalsatisfyinterest.cpp:139
	virtual void DeactivateGoal(); // override, aigoalsatisfyinterest.cpp:146
	virtual void CalculateGoalRelevance(); // override, aigoalsatisfyinterest.cpp:54
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalsatisfyinterest.cpp:84
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalsatisfyinterest.cpp:98
protected:
	bool FindBestHint(); // aigoalsatisfyinterest.cpp:111
	int m_nBestHintID; /* +0x028 */
	int m_nCurrentHintID; /* +0x02C */
}; // sizeof 0x30

#endif
