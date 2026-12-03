#ifndef AIACTIONBASE_H
#define AIACTIONBASE_H

#include "AIDebug.h"
#include "AIWorldState.h"
#include "AIEnumValues.h"
#include "IAIHint.h"

struct TAIDB_ActionRecord;
struct TAI;
struct IAIHint;
template <class T> struct TArray;
struct TString;

struct TAIActionBase : public TAIObjectBase
{
	TAIActionBase();
	virtual ~TAIActionBase();

	virtual void InitAction(TAIDB_ActionRecord* pActionRecord);
	virtual bool CanSolvePlanWS(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal);
	virtual void ApplyWSEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal);
	void SolvePlanWSVariable(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal);

	float GetActionCost();
	float GetActionPrecedence();
	float GetActionProbability(TAI* pAI);
	float GetUpdateRate();

	virtual void FailActionProbability(TAI* pAI) {}
	virtual bool UpdateAction(TAI* pAI, float fElapsed);
	virtual void UpdateScript(TAI* pAI, float fElapsed);

	void SetPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal);
	virtual void SetDynPlanWSPreconditions(TAI* pAI, TAIWorldState& worldStateGoal)
	{
		m_dynWorldStatePreconditions.ResetWS();
	}
	virtual bool ValidateWSEffects(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal);
	virtual bool ValidateWSPreconditions(TAI* pAI, TAIWorldState& worldStateCur, TAIWorldState& worldStateGoal, EAIWorldStatePropKey* pFailedWSK);
	virtual bool ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning);
	virtual bool ValidateAction(TAI* pAI);

	bool IsAggressionValid(TAI* pAI);

	static bool AtValidHint(TAI* pAI, unsigned int coverFlags, EAIHintType eHintType, bool bMustBeUsing, EAITacticsStrictnessLevel eStrictness);
	static bool AtValidCoverHint(TAI* pAI, unsigned int coverFlags, bool bMustBeUsing, EAITacticsStrictnessLevel eStrictness);
	static bool HintIsValid(TAI* pAI, IAIHint* pHint, unsigned int coverFlags, EAITacticsStrictnessLevel eStrictness);

	virtual void ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal);
	virtual void DeactivateAction(TAI* pAI);
	virtual bool IsActionComplete(TAI* pAI) { return false; } // FUNCTION: SHH 0x1067a0f0
	virtual void ApplyContextEffect(TAI* pAI, TAIWorldState* pWorldStateCur, TAIWorldState* pWorldStateGoal) {}

	bool IsActionInterruptible(TAI* pAI);
	void RefreshHintFlags(TAI* pAI);

	TAIDB_ActionRecord* GetActionRecord() { return m_pActionRecord; }
	TAIWorldState* GetActionEffects() { return &m_worldStateEffects; }

	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const;
	virtual void NotifyDatabaseRefreshed();

protected:
	bool StateFailed(TAI* pAI, EAIState eState);
	bool StateComplete(TAI* pAI, EAIState eState);

	TAIWorldState m_worldStatePreconditions; /* +0x004 */
	TAIWorldState m_dynWorldStatePreconditions; /* +0x038 */
	TAIWorldState m_worldStateEffects; /* +0x06C */
	TAIDB_ActionRecord* m_pActionRecord; /* +0x0A0 */

public:
	EAIActionType m_eActionType; /* +0x0A4 */
	EAIActionType m_eActionClass; /* +0x0A8 */
}; // sizeof 0xAC

#endif
