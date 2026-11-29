#ifndef AIGOALBASE_H
#define AIGOALBASE_H

#include "AIDebug.h"
#include "AIEnumValues.h"

struct TAI;
struct TAIDB_GoalRecord;
struct TAIWorldState;
struct TAIPlan;
struct TAIActionBase;
template <class T> struct TArray;
struct TString;
struct TAIGoalBase : public TAIObjectBase /* +0x0 */
{
	TAIGoalBase();
	virtual ~TAIGoalBase();
	virtual void Save();
	virtual void Load();
	virtual void InitGoal(TAI* pAI, EAIGoalType eGoalType, TAIDB_GoalRecord* pRecord);
	virtual void TermGoal();
	virtual void CalculateGoalRelevance() = 0;
	virtual void HandleBuildPlanFailure();
	bool GetReEvalOnSatisfaction() const;
	float GetGoalRelevance() const;
	void ClearGoalRelevance() { m_fGoalRelevance = 0.0f; }
	virtual float GetNextRecalcTime();
	virtual void SetNextRecalcTime();
	float GetActivateChance() const;
	float GetInterruptPriority() const;
	virtual void ActivateGoal();
	virtual void DeactivateGoal();
	virtual bool UpdateGoal();
	virtual void SetWSSatisfaction(TAIWorldState&);
	virtual bool IsWSSatisfied(TAIWorldState&);
	virtual void UpdateTaskStatus();
	virtual bool ReplanRequired();
	virtual bool IsPlanValid();
	bool BuildPlan();
	void SetAIPlan(TAIPlan* pPlan);
	void ActivatePlan();
	void ClearPlan();
	bool IsPlanInterruptible();
	TAIActionBase* GetCurrentAction();
	bool IsPermanentGoal();
	bool IsAwarenessValid();
	bool IsAggressionValid();
	EAIGoalType GetGoalType() const;
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;
	virtual void NotifyDatabaseRefreshed();
	virtual void OnMapUnload();
protected:
	TAI* m_pAI; /* +0x004 */
	float m_fGoalRelevance; /* +0x008 */
	TAIDB_GoalRecord* m_pGoalRecord; /* +0x00C */
	double m_fNextRecalcTime; /* +0x010 */
	double m_fActivationTime; /* +0x018 */
	bool m_bScripted; /* +0x020 */
public:
	EAIGoalType m_eGoalType; /* +0x024 */
}; // sizeof 0x28

#endif
