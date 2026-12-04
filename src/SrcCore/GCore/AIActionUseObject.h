#ifndef AIACTIONUSEOBJECT_H
#define AIACTIONUSEOBJECT_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionUseObject : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionUseObject(); // aiactionuseobject.cpp:18
	virtual ~TAIActionUseObject(); // override, aiactionuseobject.cpp:23
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionuseobject.cpp:28
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionuseobject.cpp:46
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionuseobject.cpp:60
	virtual void DeactivateAction(TAI* pAI); // override, aiactionuseobject.cpp:74
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionuseobject.cpp:97
	virtual bool ValidateAction(TAI* pAI); // override, aiactionuseobject.cpp:82
}; // sizeof 0xAC

#endif
