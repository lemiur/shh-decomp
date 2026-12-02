#include "SHV_IInvestigationFocusState_Move.h"
















IInvestigationFocusState_Move::IInvestigationFocusState_Move() // STUB: SHH 0x10e6abb0 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
	: m_fMovementTime(0.78f), m_movementSound(""), m_eState(MOVE_WAITING_FOR_ACTION),
	  m_targetmat(true), m_fTweenTime(0.0f)
{
	m_dSuccessTriggerList.Clear();
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_MOVE");
}





































































void IInvestigationFocusState_Move::StartState() // FUNCTION: SHH 0x10e6b250
{
	NextState(INPUT_NONE);
}


























































































bool IInvestigationFocusState_Move::IsDone() // FUNCTION: SHH 0x10e6b4a0
{
	return m_eState == MOVE_DONE_MOVING_ITEM;
}

















































































bool IInvestigationFocusState_Move::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6ba30
{
	if (input == INPUT_ACTION)
		return false;
	return true;
}


bool IInvestigationFocusState_Move::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e6ba50
{
	return false;
}
