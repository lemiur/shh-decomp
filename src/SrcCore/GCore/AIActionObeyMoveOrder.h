#ifndef AIACTIONOBEYMOVEORDER_H
#define AIACTIONOBEYMOVEORDER_H

#include "AIActionBase.h"
#include "StdMathVector.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionObeyMoveOrder : public TAIActionBase
{
	typedef TAIActionBase Parent;
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionobeymoveorder.cpp:34
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionobeymoveorder.cpp:142
	virtual void DeactivateAction(TAI* pAI); // override, aiactionobeymoveorder.cpp:181
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionobeymoveorder.cpp:59
	virtual bool ValidateAction(TAI* pAI); // override, aiactionobeymoveorder.cpp:203
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionobeymoveorder.cpp:230
protected:
	TVector m_vCacheDest; /* +0x0B0 */
}; // sizeof 0xC0

#endif
