#ifndef AIACTIONFINDSQUADTARGET_H
#define AIACTIONFINDSQUADTARGET_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionFindSquadTarget : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionFindSquadTarget(); // aiactionfindsquadtarget.cpp:44
	virtual ~TAIActionFindSquadTarget(); // override, aiactionfindsquadtarget.cpp:49
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionfindsquadtarget.cpp:62
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionfindsquadtarget.cpp:104
	virtual void DeactivateAction(TAI* pAI); // override, aiactionfindsquadtarget.cpp:289
	virtual bool ValidateAction(TAI* pAI); // override, aiactionfindsquadtarget.cpp:231
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionfindsquadtarget.cpp:266
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionfindsquadtarget.cpp:154
	virtual void SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionfindsquadtarget.cpp:84
protected:
	unsigned int m_hCachedPartner; /* +0x0AC */
}; // sizeof 0xB0

#endif
