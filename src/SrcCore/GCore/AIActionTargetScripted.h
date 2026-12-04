#ifndef AIACTIONTARGETSCRIPTED_H
#define AIACTIONTARGETSCRIPTED_H

#include "AIActionTargetBase.h"

struct TAI;
struct TAIWMFact;
struct TAIWorldState;
struct TAIActionTargetScripted : public TAIActionTargetBase
{
	typedef TAIActionTargetBase Parent;
	TAIActionTargetScripted(); // aiactiontargetscripted.cpp:37
	virtual ~TAIActionTargetScripted(); // override, aiactiontargetscripted.cpp:42
	void TargetObject(TAI* pAI, TAIWMFact* pFact); // aiactiontargetscripted.cpp:128
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiontargetscripted.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiontargetscripted.cpp:83
	virtual bool ValidateAction(TAI* pAI); // override, aiactiontargetscripted.cpp:181
}; // sizeof 0xAC

#endif
