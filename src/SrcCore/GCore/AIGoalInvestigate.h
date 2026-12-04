#ifndef AIGOALINVESTIGATE_H
#define AIGOALINVESTIGATE_H

#include "AIGoalBase.h"
#include "StdMathVector.h"

struct TAIWorldState;
struct TAIGoalInvestigate : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalInvestigate(); // aigoalinvestigate.cpp:38
	virtual ~TAIGoalInvestigate(); // override, aigoalinvestigate.cpp:43
	virtual void Save(); // override, aigoalinvestigate.cpp:56
	virtual void Load(); // override, aigoalinvestigate.cpp:61
	virtual void CalculateGoalRelevance(); // override, aigoalinvestigate.cpp:74
	virtual bool ReplanRequired(); // override, aigoalinvestigate.cpp:97
	virtual void ActivateGoal(); // override, aigoalinvestigate.cpp:140
	virtual void DeactivateGoal(); // override, aigoalinvestigate.cpp:172
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalinvestigate.cpp:187
	virtual void HandleBuildPlanFailure(); // override, aigoalinvestigate.cpp:200
	virtual void OnMapUnload(); // override, aigoalinvestigate.cpp:215
protected:
	unsigned int m_hTarget; /* +0x028 */
	TVector m_vDisturbancePos; /* +0x030 */
}; // sizeof 0x40

#endif
