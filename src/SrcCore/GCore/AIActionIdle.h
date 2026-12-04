#ifndef AIACTIONIDLE_H
#define AIACTIONIDLE_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionIdle : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionIdle(); // aiactionidle.cpp:37
	virtual ~TAIActionIdle(); // override, aiactionidle.cpp:42
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionidle.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionidle.cpp:86
	virtual bool UpdateAction(TAI* pAI, float fElapsed); // override, aiactionidle.cpp:119
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionidle.cpp:132
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionidle.cpp:99
}; // sizeof 0xAC

#endif
