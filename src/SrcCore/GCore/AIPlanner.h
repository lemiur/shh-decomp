#ifndef AIPLANNER_H
#define AIPLANNER_H

#include "AIDebug.h"
#include "StdDynArray.h"
#include "AIAStarPlanner.h"
#include "AIWorldState.h"
#include "StdMemory.h"
#include "StdMem_Track.h"

struct TAI;
struct TAIActionBase;
struct TAIGoalBase;
// One step of a plan: the action to run and the world state it should lead to.
struct TAIPlanStep : public TAIObjectBase
{
	TAIPlanStep() // FUNCTION: SHH 0x10608b60
	{
		eAIAction = ACTIONTYPE_INVALID;
		worldState.ResetWS();
	}
	// Has nothing to release beyond the members.
	virtual ~TAIPlanStep() {} // FUNCTION: SHH 0x10608c00 ??_ETAIPlanStep@@UAEPAXI@Z
	EAIActionType eAIAction; /* +0x004 */
	TAIWorldState worldState; /* +0x008 */
	// Creates an empty plan step, counted under the AI planner's memory category; the plan deletes it.
	static TAIPlanStep* AllocatePlanStep() // FUNCTION: SHH 0x10608aa0
	{
		Mem_PushCategory("AI_AI_MEMCAT_PLANNER", MEMORYGROUP_PROGRAMMING);
		TAIPlanStep* pPlanStep = new TAIPlanStep;
		Mem_PopCategory("AI_AI_MEMCAT_PLANNER");
		return pPlanStep;
	}
}; // sizeof 0x3C
// The series of actions an AI follows to reach its current goal.
struct TAIPlan : public TAIObjectBase
{
protected:
	TAIPlan();
public:
	virtual ~TAIPlan();
	void Save();
	void Load();
	void ActivatePlan(TAI* pAI);
	void DeactivatePlan();
	bool PlanStepIsComplete();
	bool PlanStepIsInterruptible();
	bool AdvancePlan();
	bool IsPlanValid();
	double GetPlanActivationTime() const { return m_fPlanActivationTime; }
	bool UpdatePlan(float fElapsed);
	TAIActionBase* GetCurrentPlanStepAction();
	static TAIPlan* AllocatePlan() // FUNCTION: SHH 0x10608c90
	{
		Mem_PushCategory("AI_AI_MEMCAT_PLANNER", MEMORYGROUP_PROGRAMMING);
		TAIPlan* pPlan = new TAIPlan;
		Mem_PopCategory("AI_AI_MEMCAT_PLANNER");
		return pPlan;
	}

	TAI* m_pAI; /* +0x004 */
	TArray<TAIPlanStep*> m_dAIPlanSteps; /* +0x008 */
	unsigned int m_iPlanStep; /* +0x028 */
	double m_fPlanActivationTime; /* +0x030 */
}; // sizeof 0x38
// Finds a series of actions that satisfies a goal, with an A* search over world states.
struct TAIPlanner : public TAIObjectBase
{
protected: friend struct TAIMgr;
	TAIPlanner();
	virtual ~TAIPlanner();
public:
	void Reset();
	void InitAIPlanner();
	bool BuildPlan(TAI* pAI, TAIGoalBase* pGoal);
	void MergeWorldStates(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal);
protected:
	void EvaluateWorldStateProp(TAI* pAI, TAIWorldStateProperty& prop);
	TAIAStarPlanner m_AStar; /* +0x004 */
	TAIAStarMapPlanner m_AStarMapPlanner; /* +0x020 */
	TAIAStarStoragePlanner m_AStarStoragePlanner; /* +0x06C */
	TAIAStarGoalPlanner m_AStarGoalPlanner; /* +0x0A4 */
}; // sizeof 0xB4

#endif
