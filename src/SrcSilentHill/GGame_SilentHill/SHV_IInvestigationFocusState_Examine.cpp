#include "SHV_IInvestigationFocusState_Examine.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "SHV_IInvestigationFocus.h"



// Starts with the standard "examine" prompt and no triggers.
IInvestigationFocusState_Examine::IInvestigationFocusState_Examine() // FUNCTION: SHH 0x10e687c0
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_EXAMINE");
}





// Returns false, so that an interrupted examination sends no triggers.
bool IInvestigationFocusState_Examine::ProcessInterrupt() // FUNCTION: SHH 0x10e68870
{
	return false;
}
// Sends the success triggers at once; examining has no other steps. An interrupt suppresses them.
void IInvestigationFocusState_Examine::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e68880
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();
	if (bContinue)
		SendAllTriggers();
}
// Exposes the prompt, the item and what an examination activates, deactivates or triggers.
void IInvestigationFocusState_Examine::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e688c0
{
	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Examine");

	pProp = pDef->Prop_AddIDStr("TID Invitation to Examine", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to this examine point.  This better make sense for examining an item here.");

	pProp = pDef->Prop_AddInstPtr("Item to Examine", m_pObject, 0);
	pProp->SetHelpText("Item that is to be examined here.  You dont actually need to set an item here.  It's here for future expansion.");

	pProp = pDef->Prop_AddInstPtrList("Examine success activate focus points", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to activate as soon as this focus point is examined.");

	pProp = pDef->Prop_AddInstPtrList("Examine success deactivate focus points", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to deactivate as soon as this focus point is examined.");

	pProp = pDef->Prop_AddInstPtrList("Examine success Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers to send as soon as this focus point is examined.");
}
