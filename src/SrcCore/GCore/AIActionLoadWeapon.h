#ifndef AIACTIONLOADWEAPON_H
#define AIACTIONLOADWEAPON_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionLoadWeapon : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionLoadWeapon(); // aiactionloadweapon.cpp:35
	virtual ~TAIActionLoadWeapon(); // override, aiactionloadweapon.cpp:40
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionloadweapon.cpp:54
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionloadweapon.cpp:83
	virtual bool ValidateAction(TAI* pAI); // override, aiactionloadweapon.cpp:132
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionloadweapon.cpp:158
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionloadweapon.cpp:105
}; // sizeof 0xAC

#endif
