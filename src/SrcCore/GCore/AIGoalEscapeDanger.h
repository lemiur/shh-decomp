#ifndef AIGOALESCAPEDANGER_H
#define AIGOALESCAPEDANGER_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalEscapeDanger : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalEscapeDanger(); // aigoalescapedanger.cpp:46
	virtual ~TAIGoalEscapeDanger(); // override, aigoalescapedanger.cpp:51
	virtual void Save(); // override, aigoalescapedanger.cpp:64
	virtual void Load(); // override, aigoalescapedanger.cpp:69
	virtual void CalculateGoalRelevance(); // override, aigoalescapedanger.cpp:82
	virtual bool ReplanRequired(); // override, aigoalescapedanger.cpp:127
	virtual void ActivateGoal(); // override, aigoalescapedanger.cpp:144
	virtual void DeactivateGoal(); // override, aigoalescapedanger.cpp:162
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalescapedanger.cpp:175
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalescapedanger.cpp:188
	virtual void HandleBuildPlanFailure(); // override, aigoalescapedanger.cpp:207
protected:
	void ClearDangerFacts(); // aigoalescapedanger.cpp:221
}; // sizeof 0x28

#endif
