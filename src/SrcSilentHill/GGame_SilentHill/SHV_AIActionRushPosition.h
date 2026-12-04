#ifndef SHV_AIACTIONRUSHPOSITION_H
#define SHV_AIACTIONRUSHPOSITION_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TIDString;
struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TAIActionRushPosition : public TAIActionBase
{
	typedef TAIActionBase Parent;
	static TIDString AGGRESSIVE_ID;
	TAIActionRushPosition(); // shv_aiactionrushposition.cpp:39
	virtual ~TAIActionRushPosition(); // override, shv_aiactionrushposition.cpp:44
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactionrushposition.cpp:58
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactionrushposition.cpp:82
	virtual void DeactivateAction(TAI* pAI); // override, shv_aiactionrushposition.cpp:220
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactionrushposition.cpp:164
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactionrushposition.cpp:192
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactionrushposition.cpp:110
}; // sizeof 0xAC

#endif
