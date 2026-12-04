#ifndef AIACTIONRUSHENEMY_H
#define AIACTIONRUSHENEMY_H

#include "AIActionBase.h"
#include "StdMathVector.h"

struct TAIDB_ActionRecord;
struct TAI;
struct TAIWorldState;
template <class T> struct TArray;
struct TString;
struct TAIActionRushEnemy : public TAIActionBase
{
	typedef TAIActionBase Parent;
	TAIActionRushEnemy(); // aiactionrushenemy.cpp:40
	virtual ~TAIActionRushEnemy(); // override, aiactionrushenemy.cpp:45
	virtual void InitAction(TAIDB_ActionRecord* pActionRecord); // override, aiactionrushenemy.cpp:59
	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldState); // override, aiactionrushenemy.cpp:92
	virtual void DeactivateAction(TAI* pAI); // override, aiactionrushenemy.cpp:338
	virtual bool ValidateAction(TAI* pAI); // override, aiactionrushenemy.cpp:280
	virtual bool IsActionComplete(TAI* pAI); // override, aiactionrushenemy.cpp:313
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aiactionrushenemy.cpp:351
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning); // override, aiactionrushenemy.cpp:151
protected:
	virtual bool TargetInMeleeRange(TAI* pAI); // vtbl slot 19, aiactionrushenemy.cpp:259
	enum EApproachType
{
		APPROACH_Target = 0,
		APPROACH_OuterRadius = 1,
		APPROACH_InnerRadius = 2,
	}; // sizeof 0x4
	TVector m_vPositionToUse; /* +0x0B0 */
	TAIActionRushEnemy::EApproachType m_eApproachType; /* +0x0C0 */
}; // sizeof 0xD0

#endif
