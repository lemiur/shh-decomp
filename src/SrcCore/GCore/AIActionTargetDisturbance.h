#ifndef AIACTIONTARGETDISTURBANCE_H
#define AIACTIONTARGETDISTURBANCE_H

#include "AIActionTargetBase.h"

struct TAI;
struct TAIWMFact;
struct TAIWorldState;
struct TAIActionTargetDisturbance : public TAIActionTargetBase
{
	typedef TAIActionTargetBase Parent;
	TAIActionTargetDisturbance(); // aiactiontargetdisturbance.cpp:39
	void TargetDisturbance(TAI* pAI, TAIWMFact* pFact); // aiactiontargetdisturbance.cpp:151
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiontargetdisturbance.cpp:52
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiontargetdisturbance.cpp:79
	virtual bool ValidateAction(TAI* pAI); // override, aiactiontargetdisturbance.cpp:196
protected:
	virtual TAIWMFact* FindValidTarget(TAI* pAI); // vtbl slot 20, aiactiontargetdisturbance.cpp:119
}; // sizeof 0xAC

#endif
