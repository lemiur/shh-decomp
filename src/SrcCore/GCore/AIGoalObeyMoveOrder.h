#ifndef AIGOALOBEYMOVEORDER_H
#define AIGOALOBEYMOVEORDER_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalObeyMoveOrder : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	virtual void CalculateGoalRelevance(); // override, aigoalobeymoveorder.cpp:28
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalobeymoveorder.cpp:52
	virtual void HandleBuildPlanFailure(); // override, aigoalobeymoveorder.cpp:65
}; // sizeof 0x28

#endif
