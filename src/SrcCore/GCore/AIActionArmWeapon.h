#ifndef AIACTIONARMWEAPON_H
#define AIACTIONARMWEAPON_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionArmWeapon : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionArmWeapon(); // aiactionarmweapon.cpp:32
	virtual ~TAIActionArmWeapon(); // override, aiactionarmweapon.cpp:37
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionarmweapon.cpp:51
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionarmweapon.cpp:78
	virtual bool ValidateAction(TAI* pAI); // override, aiactionarmweapon.cpp:123
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionarmweapon.cpp:139
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionarmweapon.cpp:156
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionarmweapon.cpp:96
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, aiactionarmweapon.cpp:162
}; // sizeof 0xAC

#endif
