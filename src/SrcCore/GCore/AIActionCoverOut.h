#ifndef AIACTIONCOVEROUT_H
#define AIACTIONCOVEROUT_H

#include "AIActionBase.h"
#include "AIWorldState.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionCoverOut : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionCoverOut(); // aiactioncoverout.cpp:30
	virtual ~TAIActionCoverOut(); // override, aiactioncoverout.cpp:35
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactioncoverout.cpp:40
	virtual bool ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK); // override, aiactioncoverout.cpp:116
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactioncoverout.cpp:130
	virtual void DeactivateAction(TAI* pAI); // override, aiactioncoverout.cpp:151
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactioncoverout.cpp:54
	virtual bool IsActionComplete(TAI* pAI); // override, aiactioncoverout.cpp:157
	virtual bool ValidateAction(TAI* pAI); // override, aiactioncoverout.cpp:170
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactioncoverout.cpp:180
}; // sizeof 0xAC

#endif
