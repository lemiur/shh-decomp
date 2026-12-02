#include "SHV_IInvestigationFocusState_Examine.h"







IInvestigationFocusState_Examine::IInvestigationFocusState_Examine() // STUB: SHH 0x10e687c0 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_EXAMINE");
}






bool IInvestigationFocusState_Examine::ProcessInterrupt() // FUNCTION: SHH 0x10e68870
{
	return false;
}

void IInvestigationFocusState_Examine::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e68880
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();
	if (bContinue)
		SendAllTriggers();
}
