#ifndef AIACTIONTARGETCHARACTER_H
#define AIACTIONTARGETCHARACTER_H

#include "AIActionTargetBase.h"

struct TAI;
struct TAIWMFact;
struct TAIWorldState;
struct TAIActionTargetCharacter : public TAIActionTargetBase
{
	typedef TAIActionTargetBase Parent;
	TAIActionTargetCharacter(); // aiactiontargetcharacter.cpp:37
	void TargetCharacter(TAI* pAI, TAIWMFact* pFact); // aiactiontargetcharacter.cpp:246
	void TargetObject(TAI*, TAIWMFact*);
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactiontargetcharacter.cpp:50
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal); // override, aiactiontargetcharacter.cpp:77
	virtual bool ValidateAction(TAI* pAI); // override, aiactiontargetcharacter.cpp:303
protected:
	virtual TAIWMFact* FindValidTarget(TAI* pAI); // vtbl slot 20, aiactiontargetcharacter.cpp:135
	bool m_bRecordFirstThreat; /* +0x0AC */
}; // sizeof 0xB0

#endif
