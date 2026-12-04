#ifndef AISTATEUSEHINT_H
#define AISTATEUSEHINT_H

#include "AIStateBase.h"
#include "IAIHint.h"
#include "IInstancePtr.hpp"
#include "StdIDString.hpp"

struct TAI;
template <class T> struct TArray;
struct TString;
namespace scripting { struct TSequence; }

struct TAIStateUseHint : public TAIStateBase
{
	typedef TAIStateBase Parent;
	TAIStateUseHint(); // aistateusehint.cpp:57
	virtual ~TAIStateUseHint(); // override, aistateusehint.cpp:62
	virtual bool Initialize(TAI* pAI); // override, aistateusehint.cpp:74
	virtual void Uninitialize(); // override, aistateusehint.cpp:101
	virtual void Update(); // override, aistateusehint.cpp:133
	virtual void OnMapUnload(); // override, aistateusehint.cpp:815
	virtual TAIStateBase* Clone(); // override, aistateusehint.cpp:224
	void SetHint(IAIHint* pHint); // aistateusehint.cpp:303
	IAIHint* GetHint(); // aistateusehint.h:57
	virtual ~TAIStateUseHint(); // aistateusehint.cpp:62
	virtual bool Initialize(TAI* pAI); // aistateusehint.cpp:74
	virtual void Uninitialize(); // aistateusehint.cpp:101
	virtual void Update(); // aistateusehint.cpp:133
	virtual void OnMapUnload(); // aistateusehint.cpp:815
	virtual TAIStateBase* Clone(); // aistateusehint.cpp:224
	IAIHint* GetHint();
	void SetUseHintBegun(); // aistateusehint.cpp:445
	void SetUseHintComplete(); // aistateusehint.cpp:426
	bool IsCommitted(); // aistateusehint.cpp:330
	bool IsPaused(); // aistateusehint.cpp:461
	virtual void NotifyActionComplete(); // override, aistateusehint.cpp:343
	void NotifyTaskComplete();
	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const; // override, aistateusehint.cpp:830
	virtual void NotifyActionComplete(); // aistateusehint.cpp:343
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
	scripting::TSequence* m_pSeq; /* +0x020 */
	scripting::TSequence* m_pFullyCommittedSeq; /* +0x024 */
	float m_fPauseUntil; /* +0x028 */
	float m_fPauseTime; /* +0x02C */
	int m_iCurrentDependency; /* +0x030 */
	unsigned int m_nNumDependencies; /* +0x034 */
	bool m_bTaskInProgress; /* +0x038 */
	bool m_bScriptTaskComplete; /* +0x039 */
	TIDString m_currentIMSState; /* +0x03C */
	bool m_bHandledFacing; /* +0x048 */
	bool m_bNeedToShiftZAfterInteract; /* +0x049 */
	bool m_bIgnoreFacing; /* +0x04A */
	IInstancePtr<IAIHint> m_pUseHint; /* +0x04C */
}; // sizeof 0x50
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
