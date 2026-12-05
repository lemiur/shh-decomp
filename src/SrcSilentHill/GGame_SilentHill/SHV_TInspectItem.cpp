#include "SHV_TInspectItem.h"


TInspectItem::TInspectItem() : m_input(INPUT_NONE), m_bPerformingAction(false) // FUNCTION: SHH 0x10ee3e20
{
}

void TInspectItem::Init(IInstancePtr<IObject> pItem, float depth, float xRotation, float yRotation, float zRotation, bool bInspectFromInventory) // FUNCTION: SHH 0x10ee3e50
{
	m_InspectStateMachine.SetFocusPoint(0);
	m_InspectStateMachine.SetObject(pItem);
	m_InspectStateMachine.Init();
	m_InspectStateMachine.SetToRunOutsideOfInvestigation();
	m_InspectStateMachine.SetUIMode(true);
	m_InspectStateMachine.SetInspectFromInventory(bInspectFromInventory);
	m_InspectStateMachine.SetObjectDistance(depth);
	m_InspectStateMachine.SetObjectRotation(xRotation, yRotation);
}

bool TInspectItem::Tick(float elapsed) // FUNCTION: SHH 0x10ee3f20
{
	if (m_bPerformingAction)
	{
		bool bExternalAction = false;
		if (CheckForExternalActions())
			bExternalAction = true;

		if (!bExternalAction)
			m_InspectStateMachine.ProcessState(m_input, elapsed);

		if (IsActionDone() || bExternalAction)
		{
			if (!bExternalAction)
				CompleteAction();
		}

	}



	m_input = INPUT_NONE;
	return m_bPerformingAction;
}

bool TInspectItem::IsPerformingAction() const // FUNCTION: SHH 0x10ee3fb0
{
	return m_bPerformingAction;
}

void TInspectItem::StartInspect() // FUNCTION: SHH 0x10ee3fd0
{
	m_InspectStateMachine.StartState();
	m_bPerformingAction = true;
}

void TInspectItem::PlayerInput_Action() // FUNCTION: SHH 0x10ee4000
{
	m_input = INPUT_ACTION;
}

void TInspectItem::PlayerInput_Back() // FUNCTION: SHH 0x10ee4020
{
	m_input = INPUT_BACK;
}

void TInspectItem::SystemInput_Interrupt() // FUNCTION: SHH 0x10ee4040
{
	m_input = INPUT_INTERRUPT;
}



bool TInspectItem::IsActionDone() // FUNCTION: SHH 0x10ee4060
{
	bool bDone = m_InspectStateMachine.IsDone();
	return bDone;
}

void TInspectItem::CompleteAction() // FUNCTION: SHH 0x10ee4090
{
	m_bPerformingAction = false;
}

bool TInspectItem::CheckForExternalActions() // FUNCTION: SHH 0x10ee40b0
{
	return m_InspectStateMachine.CheckForExternalActions();
}
