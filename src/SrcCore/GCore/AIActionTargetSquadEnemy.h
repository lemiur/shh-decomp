#ifndef AIACTIONTARGETSQUADENEMY_H
#define AIACTIONTARGETSQUADENEMY_H

#include "AIActionTargetBase.h"

struct TAI;
struct TAIWMFact;
struct TAIWorldState;
struct TAIActionTargetSquadEnemy : public TAIActionTargetBase
{
	typedef TAIActionTargetBase Parent;
	TAIActionTargetSquadEnemy(); // aiactiontargetsquadenemy.cpp:37
	virtual ~TAIActionTargetSquadEnemy(); // override, aiactiontargetsquadenemy.cpp:42
	void TargetCharacter(TAI* pAI, TAIWMFact* pFact); // aiactiontargetsquadenemy.cpp:181
	void TargetObject(TAI*, TAIWMFact*);
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiontargetsquadenemy.cpp:55
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiontargetsquadenemy.cpp:83
	virtual bool ValidateAction(TAI* pAI); // override, aiactiontargetsquadenemy.cpp:266
protected:
	virtual TAIWMFact* FindSquadTarget(TAI* pAI); // vtbl slot 20, aiactiontargetsquadenemy.cpp:126
	bool m_bRecordFirstThreat; /* +0x0AC */
}; // sizeof 0xB0

#endif
