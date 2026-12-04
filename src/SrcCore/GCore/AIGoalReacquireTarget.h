#ifndef AIGOALREACQUIRETARGET_H
#define AIGOALREACQUIRETARGET_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct TAIGoalReacquireTarget : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalReacquireTarget(); // aigoalreacquiretarget.cpp:38
	virtual ~TAIGoalReacquireTarget(); // override, aigoalreacquiretarget.cpp:43
	virtual void ActivateGoal(); // override, aigoalreacquiretarget.cpp:121
	virtual void DeactivateGoal(); // override, aigoalreacquiretarget.cpp:129
	virtual void CalculateGoalRelevance(); // override, aigoalreacquiretarget.cpp:56
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalreacquiretarget.cpp:138
	virtual bool ReplanRequired(); // override, aigoalreacquiretarget.cpp:144
protected:
	unsigned int m_hReacquireTarget; /* +0x028 */
	bool m_bTask; /* +0x02C */
}; // sizeof 0x30

#endif
