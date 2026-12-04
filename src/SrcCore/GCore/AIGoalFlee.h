#ifndef AIGOALFLEE_H
#define AIGOALFLEE_H

#include "AIGoalBase.h"

struct TAIWorldState;
struct IAIHint;
struct TAIGoalFlee : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalFlee(); // aigoalflee.cpp:30
	virtual ~TAIGoalFlee(); // override, aigoalflee.cpp:35
	virtual void Save() {} // FUNCTION: SHH 0x10687530
	virtual void Load() {} // FUNCTION: SHH 0x10687540
	virtual void CalculateGoalRelevance(); // override, aigoalflee.cpp:40
	virtual void ActivateGoal(); // override, aigoalflee.cpp:78
	virtual void DeactivateGoal(); // override, aigoalflee.cpp:89
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalflee.cpp:94
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalflee.cpp:99
protected:
	IAIHint* FindValidFleeHint(); // aigoalflee.cpp:113
	IAIHint* m_pFleeHint; /* +0x028 */
}; // sizeof 0x30

#endif
