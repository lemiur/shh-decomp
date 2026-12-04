#ifndef AIACTIONSTALKENEMY_H
#define AIACTIONSTALKENEMY_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionStalkEnemy : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionStalkEnemy(); // aiactionstalkenemy.cpp:41
	virtual ~TAIActionStalkEnemy(); // override, aiactionstalkenemy.cpp:46
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionstalkenemy.cpp:60
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionstalkenemy.cpp:88
	virtual void DeactivateAction(TAI* pAI); // override, aiactionstalkenemy.cpp:271
	virtual bool ValidateAction(TAI* pAI); // override, aiactionstalkenemy.cpp:206
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionstalkenemy.cpp:248
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionstalkenemy.cpp:285
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionstalkenemy.cpp:127
	bool TargetInMeleeRange(TAI* pAI); // aiactionstalkenemy.cpp:312
}; // sizeof 0xAC

#endif
