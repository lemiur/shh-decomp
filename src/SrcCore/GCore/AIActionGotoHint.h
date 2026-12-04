#ifndef AIACTIONGOTOHINT_H
#define AIACTIONGOTOHINT_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct IAIHint;
struct TAIActionGotoHint : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionGotoHint(); // aiactiongotohint.cpp:37
	virtual ~TAIActionGotoHint(); // override, aiactiongotohint.cpp:42
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactiongotohint.cpp:56
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactiongotohint.cpp:85
	virtual void DeactivateAction(TAI* pAI); // override, aiactiongotohint.cpp:280
	virtual bool ValidateAction(TAI* pAI); // override, aiactiongotohint.cpp:230
	virtual bool IsActionComplete(TAI* pAI); // override, aiactiongotohint.cpp:256
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactiongotohint.cpp:145
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactiongotohint.cpp:331
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiongotohint.cpp:158
protected:
	IAIHint* GetWorldStateHint(TAIWorldState& worldStateGoal); // aiactiongotohint.cpp:300
}; // sizeof 0xAC

#endif
