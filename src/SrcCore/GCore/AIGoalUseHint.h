#ifndef AIGOALUSEHINT_H
#define AIGOALUSEHINT_H
#include "VariableOperationNames.h"
#include "AIGoalBase.h"
#include "IInstancePtr.hpp"

struct TAIWorldState;
struct IAIHint;
struct TAIGoalUseHint : public TAIGoalBase
{
	typedef TAIGoalBase Parent;
	TAIGoalUseHint(); // aigoalusehint.cpp:54
	virtual ~TAIGoalUseHint(); // override, aigoalusehint.cpp:59
	virtual void Save(); // override, aigoalusehint.cpp:72
	virtual void Load(); // override, aigoalusehint.cpp:77
	virtual void CalculateGoalRelevance(); // override, aigoalusehint.cpp:90
	virtual bool ReplanRequired(); // override, aigoalusehint.cpp:208
	virtual void ActivateGoal(); // override, aigoalusehint.cpp:238
	virtual void DeactivateGoal(); // override, aigoalusehint.cpp:275
	virtual void SetWSSatisfaction(TAIWorldState& worldState); // override, aigoalusehint.cpp:324
	virtual bool IsWSSatisfied(TAIWorldState& worldState); // override, aigoalusehint.cpp:337
	virtual void UpdateTaskStatus(); // override, aigoalusehint.cpp:355
	virtual void HandleBuildPlanFailure(); // override, aigoalusehint.cpp:365
	const IAIHint* GetCurrentHint();
	virtual void OnMapUnload(); // override, aigoalusehint.cpp:308
protected:
	void ClearTasks(bool bForceClear); // aigoalusehint.cpp:380
	bool IsHintValid(IAIHint* pHint); // aigoalusehint.cpp:192
	IInstancePtr<IAIHint> m_pTaskHint; /* +0x028 */
	IInstancePtr<IAIHint> m_pCurrentHint; /* +0x02C */
	IInstancePtr<IAIHint> m_pPrimaryHint; /* +0x030 */
	bool m_bScripted; /* +0x034 */
}; // sizeof 0x38

#endif
