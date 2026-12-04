#ifndef SHV_AIACTIONDODGESTRAFE_H
#define SHV_AIACTIONDODGESTRAFE_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionDodgeStrafe : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionDodgeStrafe(); // shv_aiactiondodgestrafe.cpp:28
	virtual ~TAIActionDodgeStrafe(); // override, shv_aiactiondodgestrafe.cpp:33
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactiondodgestrafe.cpp:38
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactiondodgestrafe.cpp:113
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactiondodgestrafe.cpp:160
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactiondodgestrafe.cpp:147
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactiondodgestrafe.cpp:58
}; // sizeof 0xAC

#endif
