#ifndef AIACTIONPEEKFROMHINT_H
#define AIACTIONPEEKFROMHINT_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionPeekFromHint : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionPeekFromHint(); // aiactionpeekfromhint.cpp:35
	virtual ~TAIActionPeekFromHint(); // override, aiactionpeekfromhint.cpp:40
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionpeekfromhint.cpp:53
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionpeekfromhint.cpp:78
	virtual bool ValidateAction(TAI* pAI); // override, aiactionpeekfromhint.cpp:135
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionpeekfromhint.cpp:162
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionpeekfromhint.cpp:183
	virtual void DeactivateAction(TAI* pAI); // override, aiactionpeekfromhint.cpp:213
}; // sizeof 0xAC

#endif
