#ifndef AIGOALRELOAD_H
#define AIGOALRELOAD_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalReload : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalReload(); // aigoalreload.cpp:35
	virtual ~TAIGoalReload(); // override, aigoalreload.cpp:40
	virtual void ActivateGoal(); // override, aigoalreload.cpp:122
	virtual void DeactivateGoal(); // override, aigoalreload.cpp:127
	virtual void CalculateGoalRelevance(); // override, aigoalreload.cpp:53
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalreload.cpp:95
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalreload.cpp:108
}; // sizeof 0x28

#endif
