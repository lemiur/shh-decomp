#ifndef AIACTIONATTACKOBJECT_H
#define AIACTIONATTACKOBJECT_H

#include "AIActionAttack.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionAttackObject : public TAIActionAttack
{
	typedef TAIActionAttack Parent;
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattackobject.cpp:33
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattackobject.cpp:63
	virtual void DeactivateAction(TAI* pAI); // override, aiactionattackobject.cpp:83
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattackobject.cpp:139
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattackobject.cpp:174
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattackobject.cpp:96
}; // sizeof 0xAC

#endif
