#ifndef AIACTIONLOOKATDISTURBANCE_H
#define AIACTIONLOOKATDISTURBANCE_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionLookAtDisturbance : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionLookAtDisturbance() {} // aiactionlookatdisturbance.h:31
	virtual ~TAIActionLookAtDisturbance() {} // override, aiactionlookatdisturbance.h:32
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionlookatdisturbance.cpp:24
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionlookatdisturbance.cpp:105
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionlookatdisturbance.cpp:42
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionlookatdisturbance.cpp:152
	virtual bool ValidateAction(TAI* pAI); // override, aiactionlookatdisturbance.cpp:99
}; // sizeof 0xAC

#endif
