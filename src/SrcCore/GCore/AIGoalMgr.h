#ifndef AIGOALMGR_H
#define AIGOALMGR_H

#include "AIDebug.h"
#include "AIEnumValues.h"
#include "StdDynArray.h"

struct TAI;
struct TAIGoalBase;

struct TAIGoalMgr : public TAIObjectBase
{
	TAIGoalMgr(); // aigoalmgr.cpp:39
	virtual ~TAIGoalMgr(); // aigoalmgr.cpp:44
	void Save(); // aigoalmgr.cpp:57
	void Load(); // aigoalmgr.cpp:62
	void Initialize(TAI* pAI); // aigoalmgr.cpp:75
	void Terminate(bool bDestroyAll); // aigoalmgr.cpp:91
	void SetGoalSet(unsigned int nGoalSetID, bool bClearGoals); // aigoalmgr.cpp:122
	float GetGoalSetTime();
	TAIGoalBase* AllocateGoal(EAIGoalType eGoalType); // aigoalmgr.cpp:198
	TAIGoalBase* AddGoal(EAIGoalType eGoalType, float fTime); // aigoalmgr.cpp:220
	void RemoveGoal(EAIGoalType eGoalType); // aigoalmgr.cpp:279
	TAIGoalBase* FindGoalByType(EAIGoalType eGoalType); // aigoalmgr.cpp:320
	void SelectRelevantGoal(); // aigoalmgr.cpp:584
	void UpdateGoal(); // aigoalmgr.cpp:692
	bool IsCurGoal(const TAIGoalBase* pGoal);
	TAIGoalBase* GetCurrentGoal() const;
	unsigned int GetNumGoals(); // aigoalmgr.h:68
	TAIGoalBase* GetGoalAtIndex(unsigned int iGoal) const;
	virtual void OnMapUnload(); // vtbl slot 4, aigoalmgr.cpp:719
protected:
	void UpdateGoalRelevances(bool bReplan); // aigoalmgr.cpp:347
	TAIGoalBase* FindMostRelevantGoal(bool bRecalculate); // aigoalmgr.cpp:495
	TAI* m_pAI; /* +0x004 */
	TArray<TAIGoalBase*> m_dGoals; /* +0x008 */
	TAIGoalBase* m_pCurrentGoal; /* +0x028 */
	unsigned int m_nGoalSet; /* +0x02C */
	float m_fGoalSetTime; /* +0x030 */
}; // sizeof 0x34

#endif
