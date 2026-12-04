#ifndef SHV_AIACTIONFOLLOW_H
#define SHV_AIACTIONFOLLOW_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionFollow : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionFollow(); // shv_aiactionfollow.cpp:31
	virtual ~TAIActionFollow(); // override, shv_aiactionfollow.cpp:36
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactionfollow.cpp:50
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactionfollow.cpp:75
	virtual void DeactivateAction(TAI* pAI); // override, shv_aiactionfollow.cpp:99
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactionfollow.cpp:155
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactionfollow.cpp:181
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactionfollow.cpp:114
}; // sizeof 0xAC

#endif
