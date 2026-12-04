#ifndef AIACTIONGOTODISTURBANCE_H
#define AIACTIONGOTODISTURBANCE_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionGotoDisturbance : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionGotoDisturbance(); // aiactiongotodisturbance.cpp:38
	virtual ~TAIActionGotoDisturbance(); // override, aiactiongotodisturbance.cpp:43
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactiongotodisturbance.cpp:56
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactiongotodisturbance.cpp:107
	virtual void DeactivateAction(TAI* pAI); // override, aiactiongotodisturbance.cpp:140
	virtual bool ValidateAction(TAI* pAI); // override, aiactiongotodisturbance.cpp:232
	virtual bool IsActionComplete(TAI* pAI); // override, aiactiongotodisturbance.cpp:266
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiongotodisturbance.cpp:161
	virtual void SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiongotodisturbance.cpp:82
}; // sizeof 0xAC

#endif
