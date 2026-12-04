#ifndef AIACTIONATTACKMELEEWAIT_H
#define AIACTIONATTACKMELEEWAIT_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionAttackMeleeWait : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionAttackMeleeWait(); // aiactionattackmeleewait.cpp:36
	virtual ~TAIActionAttackMeleeWait(); // override, aiactionattackmeleewait.cpp:41
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionattackmeleewait.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionattackmeleewait.cpp:82
	virtual bool UpdateAction(TAI* pAI, float fElapsed); // override, aiactionattackmeleewait.cpp:268
	virtual void DeactivateAction(TAI* pAI); // override, aiactionattackmeleewait.cpp:246
	virtual bool ValidateAction(TAI* pAI); // override, aiactionattackmeleewait.cpp:176
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionattackmeleewait.cpp:225
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionattackmeleewait.cpp:275
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionattackmeleewait.cpp:113
}; // sizeof 0xAC

#endif
