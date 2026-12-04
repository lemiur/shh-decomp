#ifndef AIACTIONATTACKMELEE_H
#define AIACTIONATTACKMELEE_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionAttackMelee : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionAttackMelee(); // aiactionattackmelee.cpp:36
	virtual ~TAIActionAttackMelee(); // override, aiactionattackmelee.cpp:41
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattackmelee.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattackmelee.cpp:82
	virtual void DeactivateAction(TAI* pAI); // override, aiactionattackmelee.cpp:246
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattackmelee.cpp:175
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattackmelee.cpp:225
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionattackmelee.cpp:259
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattackmelee.cpp:113
}; // sizeof 0xAC

#endif
