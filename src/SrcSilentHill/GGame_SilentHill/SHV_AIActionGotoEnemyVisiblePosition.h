#ifndef SHV_AIACTIONGOTOENEMYVISIBLEPOSITION_H
#define SHV_AIACTIONGOTOENEMYVISIBLEPOSITION_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionGotoEnemyVisiblePosition : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionGotoEnemyVisiblePosition(); // shv_aiactiongotoenemyvisibleposition.cpp:28
	virtual ~TAIActionGotoEnemyVisiblePosition(); // override, shv_aiactiongotoenemyvisibleposition.cpp:33
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactiongotoenemyvisibleposition.cpp:38
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactiongotoenemyvisibleposition.cpp:104
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactiongotoenemyvisibleposition.cpp:127
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactiongotoenemyvisibleposition.cpp:137
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactiongotoenemyvisibleposition.cpp:54
}; // sizeof 0xAC

#endif
