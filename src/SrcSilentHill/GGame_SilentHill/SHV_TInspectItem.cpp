#include "SHV_TInspectItem.h"

// Starts idle, with no input waiting.
TInspectItem::TInspectItem() : m_input(INPUT_NONE), m_bPerformingAction(false) // FUNCTION: SHH 0x10ee3e20
{
}
// Sets up the close-up view of an item: its distance and starting rotation. The Z rotation is ignored.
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
// Advances the inspection with the last player input, then clears it. Returns false once it has ended.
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
// Returns true from the start of the inspection until it has finished.
bool TInspectItem::IsPerformingAction() const // FUNCTION: SHH 0x10ee3fb0
{
	return m_bPerformingAction;
}
// Begins showing the item that was passed to Init.
void TInspectItem::StartInspect() // FUNCTION: SHH 0x10ee3fd0
{
	m_InspectStateMachine.StartState();
	m_bPerformingAction = true;
}
// Records that the player pressed the action button, for the next Tick.
void TInspectItem::PlayerInput_Action() // FUNCTION: SHH 0x10ee4000
{
	m_input = INPUT_ACTION;
}
// Records that the player pressed the back button, for the next Tick.
void TInspectItem::PlayerInput_Back() // FUNCTION: SHH 0x10ee4020
{
	m_input = INPUT_BACK;
}
// Records that the game wants to interrupt the inspection, for the next Tick.
void TInspectItem::SystemInput_Interrupt() // FUNCTION: SHH 0x10ee4040
{
	m_input = INPUT_INTERRUPT;
}


// Returns true when the inspection has reached its end.
bool TInspectItem::IsActionDone() // FUNCTION: SHH 0x10ee4060
{
	bool bDone = m_InspectStateMachine.IsDone();
	return bDone;
}
// Marks the inspection as finished, so Tick stops updating it.
void TInspectItem::CompleteAction() // FUNCTION: SHH 0x10ee4090
{
	m_bPerformingAction = false;
}
// Asks the inspect state whether something outside it has taken over, in which case Tick skips its update.
bool TInspectItem::CheckForExternalActions() // FUNCTION: SHH 0x10ee40b0
{
	return m_InspectStateMachine.CheckForExternalActions();
}
