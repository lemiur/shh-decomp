#ifndef AIGOALREACTTOWEAPONDRAWN_H
#define AIGOALREACTTOWEAPONDRAWN_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalReactToWeaponDrawn : public TAIGoalBase
{
	TAIGoalReactToWeaponDrawn(); // aigoalreacttoweapondrawn.cpp:37
	virtual ~TAIGoalReactToWeaponDrawn(); // override, aigoalreacttoweapondrawn.cpp:42
	virtual void CalculateGoalRelevance(); // override, aigoalreacttoweapondrawn.cpp:55
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalreacttoweapondrawn.cpp:101
	virtual void DeactivateGoal(); // override, aigoalreacttoweapondrawn.cpp:106
}; // sizeof 0x28

#endif
