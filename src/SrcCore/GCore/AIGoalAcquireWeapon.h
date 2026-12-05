#ifndef AIGOALACQUIREWEAPON_H
#define AIGOALACQUIREWEAPON_H

#include "AIGoalBase.h"
#include "StdDynArray.h"

struct TAIWorldState;
struct TAIWMFact;
struct TAIGoalAcquireWeapon : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalAcquireWeapon(); // aigoalacquireweapon.cpp:35
	virtual ~TAIGoalAcquireWeapon(); // override, aigoalacquireweapon.cpp:40
	virtual void CalculateGoalRelevance(); // override, aigoalacquireweapon.cpp:45
	virtual bool ReplanRequired(); // override, aigoalacquireweapon.cpp:86
	virtual void ActivateGoal(); // override, aigoalacquireweapon.cpp:101
	virtual void DeactivateGoal(); // override, aigoalacquireweapon.cpp:111
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalacquireweapon.cpp:122
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalacquireweapon.cpp:128
	virtual void UpdateTaskStatus(); // override, aigoalacquireweapon.cpp:141
	virtual void HandleBuildPlanFailure(); // override, aigoalacquireweapon.cpp:150
	unsigned int GetWeapon() const { return m_hWeaponToPickup; } // aigoalacquireweapon.h:51
protected:
	TAIWMFact* FindBetterWeapon(); // aigoalacquireweapon.cpp:189
	void ClearTasks(bool bForceClear); // aigoalacquireweapon.cpp:158
	bool IsWeaponOwned(unsigned int hWeapon); // aigoalacquireweapon.cpp:320
	void ClaimWeapon(unsigned int hWeapon); // aigoalacquireweapon.cpp:298
	void ReleaseWeapon(unsigned int hWeapon); // aigoalacquireweapon.cpp:309
	TAIWMFact* m_pTask; /* +0x028 */
	unsigned int m_hWeaponToPickup; /* +0x02C */
	bool m_bScripted; /* +0x030 */
	TArray<TAIWMFact *> m_dWeaponFactList; /* +0x034 */
}; // sizeof 0x58

#endif
