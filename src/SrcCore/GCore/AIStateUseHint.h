#ifndef AISTATEUSEHINT_H
#define AISTATEUSEHINT_H

#include "AIStateBase.h"
#include "IAIHint.h"
#include "IInstancePtr.hpp"
#include "StdIDString.hpp"

struct TAI;
struct TString;
template <class T> struct TArray;
namespace scripting { struct TSequence; }

struct TAIStateUseHint : public TAIStateBase
{
	typedef TAIStateBase Parent;
	TAIStateUseHint(); // aistateusehint.cpp:57
	virtual ~TAIStateUseHint(); // aistateusehint.cpp:62
	virtual bool Initialize(TAI* pAI); // aistateusehint.cpp:74
	virtual void Uninitialize(); // aistateusehint.cpp:101
	virtual void Update(); // aistateusehint.cpp:133
	virtual void OnMapUnload(); // aistateusehint.cpp:815
	virtual TAIStateBase* Clone(); // aistateusehint.cpp:224
	void SetHint(IAIHint* pHint); // aistateusehint.cpp:303
	IAIHint* GetHint() { return m_pUseHint.GetPtr(); }
	void SetUseHintBegun(); // aistateusehint.cpp:445
	void SetUseHintComplete(); // aistateusehint.cpp:426
	bool IsCommitted(); // aistateusehint.cpp:330
	bool IsPaused(); // aistateusehint.cpp:461
	virtual void NotifyActionComplete(); // aistateusehint.cpp:343
	void NotifyTaskComplete();
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // aistateusehint.cpp:830
	bool TasksComplete() const; // aistateusehint.cpp:239
protected:
	bool UpdateCurrentTask(); // aistateusehint.cpp:366
	bool UpdateCurrentTask_PlaySequence(const TAIHintDependency& hintDep); // aistateusehint.cpp:487
	bool UpdateCurrentTask_Pause(const TAIHintDependency& hintDep); // aistateusehint.cpp:579
	bool UpdateCurrentTask_Interact(const TAIHintDependency& hintDep); // aistateusehint.cpp:626
	void Interact_ShiftZ(const TAIHintDependency::TAIHintDependencyInfo_Interact* pTask); // aistateusehint.cpp:792
	TAIHintDependency* GetCurrentTask();
	bool IsFacingComplete() const; // aistateusehint.cpp:259
	void ClearHintTask(); // aistateusehint.cpp:773
	scripting::TSequence* m_pSeq;
	scripting::TSequence* m_pFullyCommittedSeq;
	float m_fPauseUntil;
	float m_fPauseTime;
	int m_iCurrentDependency;
	unsigned int m_nNumDependencies;
	bool m_bTaskInProgress;
	bool m_bScriptTaskComplete;
	TIDString m_currentIMSState;
	bool m_bHandledFacing;
	bool m_bNeedToShiftZAfterInteract;
	bool m_bIgnoreFacing;
	IInstancePtr<IAIHint> m_pUseHint;
};

#endif
