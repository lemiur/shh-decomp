#ifndef AIACTIONCOVERIN_H
#define AIACTIONCOVERIN_H

#include "AIActionBase.h"
#include "AIWorldState.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionCoverIn : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionCoverIn(); // aiactioncoverin.cpp:32
	virtual ~TAIActionCoverIn(); // override, aiactioncoverin.cpp:37
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactioncoverin.cpp:42
	virtual bool ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK); // override, aiactioncoverin.cpp:107
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactioncoverin.cpp:121
	virtual void DeactivateAction(TAI* pAI); // override, aiactioncoverin.cpp:136
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactioncoverin.cpp:55
	virtual bool IsActionComplete(TAI* pAI); // override, aiactioncoverin.cpp:142
	virtual bool ValidateAction(TAI* pAI); // override, aiactioncoverin.cpp:155
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactioncoverin.cpp:165
}; // sizeof 0xAC

#endif
