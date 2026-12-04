#ifndef SHV_AIACTIONEVADEBACKPEDAL_H
#define SHV_AIACTIONEVADEBACKPEDAL_H

#include "../../SrcCore/GCore/AIActionBase.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
struct TVector;
struct TAIWMFact;
struct TAIActionEvadeBackpedal : public TAIActionBase
{
	typedef TAIActionBase Parent;
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, shv_aiactionevadebackpedal.cpp:30
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, shv_aiactionevadebackpedal.cpp:115
	virtual void DeactivateAction(TAI* pAI); // override, shv_aiactionevadebackpedal.cpp:160
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, shv_aiactionevadebackpedal.cpp:47
	virtual bool ValidateAction(TAI* pAI); // override, shv_aiactionevadebackpedal.cpp:176
	virtual bool IsActionComplete(TAI* pAI); // override, shv_aiactionevadebackpedal.cpp:234
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal); // override, shv_aiactionevadebackpedal.cpp:267
	virtual bool UpdateAction(TAI* pAI, float fElapsed); // override, shv_aiactionevadebackpedal.cpp:204
protected:
	void GetBackpedalPosition(TAI* pAI, TVector& vBehindPos); // shv_aiactionevadebackpedal.cpp:250
	TAIWMFact* GetValidDangerFact(TAI* pAI); // shv_aiactionevadebackpedal.cpp:283
}; // sizeof 0xAC

#endif
