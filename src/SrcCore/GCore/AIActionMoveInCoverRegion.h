#ifndef AIACTIONMOVEINCOVERREGION_H
#define AIACTIONMOVEINCOVERREGION_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionMoveInCoverRegion : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionMoveInCoverRegion(); // aiactionmoveincoverregion.cpp:34
	virtual ~TAIActionMoveInCoverRegion(); // override, aiactionmoveincoverregion.cpp:39
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionmoveincoverregion.cpp:53
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionmoveincoverregion.cpp:67
	virtual bool ValidateAction(TAI* pAI); // override, aiactionmoveincoverregion.cpp:94
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionmoveincoverregion.cpp:111
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionmoveincoverregion.cpp:138
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactionmoveincoverregion.cpp:153
}; // sizeof 0xAC

#endif
