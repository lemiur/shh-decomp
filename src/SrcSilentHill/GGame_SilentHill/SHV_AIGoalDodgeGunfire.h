#ifndef SHV_AIGOALDODGEGUNFIRE_H
#define SHV_AIGOALDODGEGUNFIRE_H

#include "../../SrcCore/GCore/AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalDodgeGunfire : public TAIGoalBase /* +0x0 */
{
	typedef TAIGoalBase Parent;
	TAIGoalDodgeGunfire();
	virtual ~TAIGoalDodgeGunfire();
	virtual void CalculateGoalRelevance();
	virtual bool ReplanRequired();
	virtual void ActivateGoal();
	virtual void DeactivateGoal();
	virtual void SetWSSatisfaction(TAIWorldState& worldState);
	virtual bool IsWSSatisfied(TAIWorldState& worldState);
	virtual void HandleBuildPlanFailure();
protected:
	void ClearDodgeDesire();
}; // sizeof 0x28

#endif
