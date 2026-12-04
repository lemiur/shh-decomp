#ifndef AIACTIONATTACKFROMCOVER_H
#define AIACTIONATTACKFROMCOVER_H

#include "AIActionAttack.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionAttackFromCover : public TAIActionAttack
{
	typedef TAIActionAttack Parent;
	TAIActionAttackFromCover(); // aiactionattackfromcover.cpp:40
	virtual ~TAIActionAttackFromCover(); // override, aiactionattackfromcover.cpp:45
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattackfromcover.cpp:59
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattackfromcover.cpp:95
	virtual void DeactivateAction(TAI* pAI); // override, aiactionattackfromcover.cpp:252
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattackfromcover.cpp:187
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattackfromcover.cpp:223
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionattackfromcover.cpp:262
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattackfromcover.cpp:121
}; // sizeof 0xAC

#endif
