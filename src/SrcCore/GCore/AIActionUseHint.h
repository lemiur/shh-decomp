#ifndef AIACTIONUSEHINT_H
#define AIACTIONUSEHINT_H

#include "AIActionBase.h"
#include "AIWorldState.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionUseHint : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionUseHint(); // aiactionusehint.cpp:32
	virtual ~TAIActionUseHint(); // override, aiactionusehint.cpp:37
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionusehint.cpp:42
	virtual void SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionusehint.cpp:56
	virtual bool ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK); // override, aiactionusehint.cpp:116
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactionusehint.cpp:161
	virtual void DeactivateAction(TAI* pAI); // override, aiactionusehint.cpp:215
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionusehint.cpp:79
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionusehint.cpp:223
	virtual bool ValidateAction(TAI* pAI); // override, aiactionusehint.cpp:235
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionusehint.cpp:259
}; // sizeof 0xAC

#endif
