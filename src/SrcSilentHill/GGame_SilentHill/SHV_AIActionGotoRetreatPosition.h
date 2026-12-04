#ifndef SHV_AIACTIONGOTORETREATPOSITION_H
#define SHV_AIACTIONGOTORETREATPOSITION_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionGotoRetreatPosition : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionGotoRetreatPosition(); // shv_aiactiongotoretreatposition.cpp:32
	virtual ~TAIActionGotoRetreatPosition(); // override, shv_aiactiongotoretreatposition.cpp:37
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactiongotoretreatposition.cpp:50
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactiongotoretreatposition.cpp:115
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactiongotoretreatposition.cpp:138
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactiongotoretreatposition.cpp:162
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactiongotoretreatposition.cpp:75
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, shv_aiactiongotoretreatposition.cpp:180
}; // sizeof 0xAC

#endif
