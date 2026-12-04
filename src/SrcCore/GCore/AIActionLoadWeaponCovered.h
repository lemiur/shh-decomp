#ifndef AIACTIONLOADWEAPONCOVERED_H
#define AIACTIONLOADWEAPONCOVERED_H

#include "AIActionLoadWeapon.h"

struct TAI;
struct TAIWorldState;
struct TAIActionLoadWeaponCovered : public TAIActionLoadWeapon
{
	typedef TAIActionLoadWeapon Parent;
	TAIActionLoadWeaponCovered(); // aiactionloadweaponcovered.cpp:31
	virtual ~TAIActionLoadWeaponCovered(); // override, aiactionloadweaponcovered.cpp:36
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionloadweaponcovered.cpp:49
	virtual bool ValidateAction(TAI* pAI); // override, aiactionloadweaponcovered.cpp:76
}; // sizeof 0xAC

#endif
