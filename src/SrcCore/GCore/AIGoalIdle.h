#ifndef AIGOALIDLE_H
#define AIGOALIDLE_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalIdle : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalIdle(); // aigoalidle.cpp:32
	virtual ~TAIGoalIdle(); // override, aigoalidle.cpp:37
	virtual void CalculateGoalRelevance(); // override, aigoalidle.cpp:50
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalidle.cpp:67
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalidle.cpp:80
}; // sizeof 0x28

#endif
