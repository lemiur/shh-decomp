#ifndef SHV_TINSPECTITEM_H
#define SHV_TINSPECTITEM_H

#include "SHV_IInvestigationFocusState_Inspect.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TInspectItem
{
	TInspectItem();
	void Init(IInstancePtr<IObject> object, float fDistance, float fDistanceScale, float fXRot, float fYRot, bool bFromInventory);
	void StartInspect();
	bool Tick(float elapsed);
	bool IsPerformingAction() const;
	void PlayerInput_Action();
	void PlayerInput_Back();
	void SystemInput_Interrupt();
	int GetState() { return m_InspectStateMachine.GetState(); }
	bool IsDone() { return m_InspectStateMachine.IsDone(); }
	bool IsInspecting() const { return m_InspectStateMachine.IsInspecting(); }

protected:
	TInvestigationInputEnum m_input;
	bool m_bPerformingAction;
	IInvestigationFocusState_Inspect m_InspectStateMachine;
	bool IsActionDone();
	void CompleteAction();
	bool CheckForExternalActions();
};

#endif
