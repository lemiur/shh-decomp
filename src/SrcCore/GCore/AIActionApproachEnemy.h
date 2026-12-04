#ifndef AIACTIONAPPROACHENEMY_H
#define AIACTIONAPPROACHENEMY_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionApproachEnemy : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionApproachEnemy(); // aiactionapproachenemy.cpp:38
	virtual ~TAIActionApproachEnemy(); // override, aiactionapproachenemy.cpp:43
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionapproachenemy.cpp:57
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionapproachenemy.cpp:86
	virtual void DeactivateAction(TAI* pAI); // override, aiactionapproachenemy.cpp:290
	virtual bool ValidateAction(TAI* pAI); // override, aiactionapproachenemy.cpp:221
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionapproachenemy.cpp:268
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionapproachenemy.cpp:303
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionapproachenemy.cpp:121
protected:
	virtual bool TargetInMeleeRange(TAI* pAI); // vtbl slot 19, aiactionapproachenemy.cpp:191
}; // sizeof 0xAC

#endif
