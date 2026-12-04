#ifndef AIACTIONFACETARGET_H
#define AIACTIONFACETARGET_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionFaceTarget : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionFaceTarget(); // aiactionfacetarget.cpp:31
	virtual ~TAIActionFaceTarget(); // override, aiactionfacetarget.cpp:36
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionfacetarget.cpp:50
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionfacetarget.cpp:75
	virtual bool ValidateAction(TAI* pAI); // override, aiactionfacetarget.cpp:123
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionfacetarget.cpp:158
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionfacetarget.cpp:90
}; // sizeof 0xAC

#endif
