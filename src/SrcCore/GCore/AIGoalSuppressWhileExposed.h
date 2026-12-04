#ifndef AIGOALSUPPRESSWHILEEXPOSED_H
#define AIGOALSUPPRESSWHILEEXPOSED_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalSuppressWhileExposed : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalSuppressWhileExposed(); // aigoalsuppresswhileexposed.cpp:38
	virtual ~TAIGoalSuppressWhileExposed(); // override, aigoalsuppresswhileexposed.cpp:43
	virtual void CalculateGoalRelevance(); // override, aigoalsuppresswhileexposed.cpp:57
	virtual bool ReplanRequired(); // override, aigoalsuppresswhileexposed.cpp:137
	virtual void ActivateGoal(); // override, aigoalsuppresswhileexposed.cpp:166
	virtual void DeactivateGoal(); // override, aigoalsuppresswhileexposed.cpp:179
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalsuppresswhileexposed.cpp:192
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalsuppresswhileexposed.cpp:205
}; // sizeof 0x28

#endif
