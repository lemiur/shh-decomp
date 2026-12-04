#ifndef AIGOALKILLENEMY_H
#define AIGOALKILLENEMY_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalKillEnemy : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalKillEnemy(); // aigoalkillenemy.cpp:31
	virtual ~TAIGoalKillEnemy(); // override, aigoalkillenemy.cpp:36
	virtual void CalculateGoalRelevance(); // override, aigoalkillenemy.cpp:49
	virtual bool ReplanRequired(); // override, aigoalkillenemy.cpp:73
	virtual void ActivateGoal(); // override, aigoalkillenemy.cpp:93
	virtual void DeactivateGoal(); // override, aigoalkillenemy.cpp:103
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalkillenemy.cpp:116
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalkillenemy.cpp:132
}; // sizeof 0x28

#endif
