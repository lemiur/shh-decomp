#ifndef AIACTIONATTACKEXPOSED_H
#define AIACTIONATTACKEXPOSED_H

#include "AIActionAttack.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionAttackExposed : public TAIActionAttack
{
	typedef TAIActionAttack Parent;
	TAIActionAttackExposed(); // aiactionattackexposed.cpp:34
	virtual ~TAIActionAttackExposed(); // override, aiactionattackexposed.cpp:39
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattackexposed.cpp:53
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattackexposed.cpp:86
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattackexposed.cpp:169
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattackexposed.cpp:225
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionattackexposed.cpp:241
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattackexposed.cpp:112
protected:
	static bool TooCloseToDestination(TAI* pAI); // aiactionattackexposed.cpp:246
}; // sizeof 0xAC

#endif
