#ifndef AIACTIONCOVERINSUPPRESSED_H
#define AIACTIONCOVERINSUPPRESSED_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionCoverInSuppressed : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionCoverInSuppressed(); // aiactioncoverinsuppressed.cpp:31
	virtual ~TAIActionCoverInSuppressed(); // override, aiactioncoverinsuppressed.cpp:36
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactioncoverinsuppressed.cpp:41
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactioncoverinsuppressed.cpp:89
	virtual void DeactivateAction(TAI* pAI); // override, aiactioncoverinsuppressed.cpp:104
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactioncoverinsuppressed.cpp:52
	virtual bool IsActionComplete(TAI* pAI); // override, aiactioncoverinsuppressed.cpp:110
	virtual bool ValidateAction(TAI* pAI); // override, aiactioncoverinsuppressed.cpp:123
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactioncoverinsuppressed.cpp:138
}; // sizeof 0xAC

#endif
