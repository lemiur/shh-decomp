#ifndef SHV_AIACTIONNEEDLERCEILINGJUMP_H
#define SHV_AIACTIONNEEDLERCEILINGJUMP_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionNeedlerCeilingJump : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionNeedlerCeilingJump(); // shv_aiactionneedlerceilingjump.cpp:28
	virtual ~TAIActionNeedlerCeilingJump(); // override, shv_aiactionneedlerceilingjump.cpp:33
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactionneedlerceilingjump.cpp:46
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, shv_aiactionneedlerceilingjump.cpp:91
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactionneedlerceilingjump.cpp:105
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactionneedlerceilingjump.cpp:124
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactionneedlerceilingjump.cpp:71
}; // sizeof 0xAC

#endif
