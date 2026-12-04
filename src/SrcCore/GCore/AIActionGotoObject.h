#ifndef AIACTIONGOTOOBJECT_H
#define AIACTIONGOTOOBJECT_H

#include "AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionGotoObject : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionGotoObject(); // aiactiongotoobject.cpp:31
	virtual ~TAIActionGotoObject(); // override, aiactiongotoobject.cpp:36
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactiongotoobject.cpp:49
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiongotoobject.cpp:75
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactiongotoobject.cpp:125
	virtual void DeactivateAction(TAI* pAI); // override, aiactiongotoobject.cpp:153
	virtual bool ValidateAction(TAI* pAI); // override, aiactiongotoobject.cpp:168
	virtual bool IsActionComplete(TAI* pAI); // override, aiactiongotoobject.cpp:194
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactiongotoobject.cpp:212
protected:
	unsigned int GetWorldStateObject(TAIWorldState& worldStateGoal); // aiactiongotoobject.cpp:232
}; // sizeof 0xAC

#endif
