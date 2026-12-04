#ifndef AIACTIONATTACK_H
#define AIACTIONATTACK_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TVector;
struct TAIActionAttack : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionAttack(); // aiactionattack.cpp:36
	virtual ~TAIActionAttack(); // override, aiactionattack.cpp:41
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattack.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattack.cpp:87
	virtual void DeactivateAction(TAI* pAI); // override, aiactionattack.cpp:172
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattack.cpp:130
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattack.cpp:156
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionattack.cpp:182
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattack.cpp:103
	static bool PartnerInWay(TAI* pAI, TAI* pSquadPartner, const TVector& vMyPos, const TVector& vToTarget, float fDistToTargetSq); // aiactionattack.cpp:249
	static bool SafeToAttack(TAI* pAI, const TVector* pvAltFromPos); // aiactionattack.cpp:188
	static void CreateDesireToMove(TAI* pAI); // aiactionattack.cpp:306
}; // sizeof 0xAC

#endif
