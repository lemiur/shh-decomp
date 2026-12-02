#include "SHV_IInvestigationFocusStates.h"
#include "SHV_IInvestigationPuzzleController.h"

































































void IInvestigationFocusState::SendAllTriggers() // FUNCTION: SHH 0x10e74950
{
	SendActivateFPTriggers();
	SendDeactivateFPTriggers();
	SendSuccessTriggers();
}







































void IInvestigationFocusState::Display_InvitationTID() // FUNCTION: SHH 0x10e74c00
{
}








void IInvestigationFocusState::Remove_InvitationTID() // FUNCTION: SHH 0x10e74c10
{
}








void IInvestigationFocusState::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e74c20
{
}


















void IInvestigationFocusState::ProcessActionDelay(float elapsed) // FUNCTION: SHH 0x10e75490
{
	if (m_fDelayTimer > 0.0 && !m_bDelayPaused)
		m_fDelayTimer -= elapsed;
}



void IInvestigationFocusState::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e754e0
{
	TFocusPointGridLocationMessage* pLocation = rtti_cast<TFocusPointGridLocationMessage>(pMessage);
	if (pLocation)
		m_location = pLocation->m_location;
}

// FUNCTION: SHH 0x10e75e60 ??$rtti_cast@UTFocusPointGridLocationMessage@@@@YAPAUTFocusPointGridLocationMessage@@PAUTRTTI@@@Z
