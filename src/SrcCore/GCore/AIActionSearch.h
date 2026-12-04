#ifndef AIACTIONSEARCH_H
#define AIACTIONSEARCH_H

#include "AIActionBase.h"

struct TIDString;
struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIWMFact;
struct TAIActionSearch : public TAIActionBase
{
	typedef TAIActionBase Parent;
	static TIDString PASSIVE_ID;
	TAIActionSearch(); // aiactionsearch.cpp:43
	virtual ~TAIActionSearch(); // override, aiactionsearch.cpp:48
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionsearch.cpp:62
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionsearch.cpp:107
	virtual void DeactivateAction(TAI* pAI); // override, aiactionsearch.cpp:288
	virtual bool ValidateAction(TAI* pAI); // override, aiactionsearch.cpp:237
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionsearch.cpp:265
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionsearch.cpp:167
	virtual void SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionsearch.cpp:84
protected:
	static void ClearSearchTask(TAI* pAI, TAIWMFact* pFact); // aiactionsearch.cpp:311
	static void SetSearchTarget(TAI* pAI, unsigned int hTarget); // aiactionsearch.cpp:334
}; // sizeof 0xAC

#endif
