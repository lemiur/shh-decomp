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
	virtual void HandleBuildPlanFailure() { m_fGoalRelevance = 0.0f; }
	bool GetReEvalOnSatisfaction() const;
	float GetGoalRelevance() const { return m_fGoalRelevance; }
	void ClearGoalRelevance() { m_fGoalRelevance = 0.0f; }
	virtual float GetNextRecalcTime() { return (float)m_fNextRecalcTime; }
	virtual void SetNextRecalcTime();
	float GetActivateChance() const;
	float GetInterruptPriority() const;
	virtual void ActivateGoal();
	virtual void DeactivateGoal();
	virtual bool UpdateGoal();
	virtual void SetWSSatisfaction(TAIWorldState& __formal) {} // FUNCTION: SHH 0x10686330
	virtual bool IsWSSatisfied(TAIWorldState& __formal) { return false; } // FUNCTION: SHH 0x10686340
	virtual void UpdateTaskStatus() {}
	virtual bool ReplanRequired() { return false; } // FUNCTION: SHH 0x10686360
	virtual bool IsPlanValid();
	bool BuildPlan();
	void SetAIPlan(TAIPlan* pPlan);
	void ActivatePlan();
	void ClearPlan();
	bool IsPlanInterruptible();
	TAIActionBase* GetCurrentAction();
	bool IsPermanentGoal() { return m_pGoalRecord != 0; }
	bool IsAwarenessValid();
	bool IsAggressionValid();
	EAIGoalType GetGoalType() const { return m_eGoalType; }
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
