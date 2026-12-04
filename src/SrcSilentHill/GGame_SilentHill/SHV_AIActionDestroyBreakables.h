#ifndef SHV_AIACTIONDESTROYBREAKABLES_H
#define SHV_AIACTIONDESTROYBREAKABLES_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionDestroyBreakables : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionDestroyBreakables(); // shv_aiactiondestroybreakables.cpp:29
	virtual ~TAIActionDestroyBreakables(); // override, shv_aiactiondestroybreakables.cpp:34
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactiondestroybreakables.cpp:48
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactiondestroybreakables.cpp:77
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactiondestroybreakables.cpp:120
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactiondestroybreakables.cpp:146
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactiondestroybreakables.cpp:98
}; // sizeof 0xAC

#endif
