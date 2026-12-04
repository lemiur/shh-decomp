#include "SHV_IInvestigationFocusState_Place.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/GObjects/GO.h"





























IInvestigationFocusState_Place::IInvestigationFocusState_Place() // STUB: SHH 0x10e6bed0 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
	: m_takeSound(""), m_tsExpectedObject("none"), m_bHoldInHand(true), m_eTakeMode(DONT_TAKE),
	  m_placeSound(""), m_bExpectedItemIsPlaced(false), m_eState(PLACE_AVAILABLE)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_INVENTORY");
	m_tidPlace = TIDStringLiteral("IDS_INVESTIGATION_INVITE_PLACE");
	m_tidBadItem = TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD");
}

void IInvestigationFocusState_Place::Init() // FUNCTION: SHH 0x10e6c150
{
	if (TGO::RunningEngine() && !m_placeSound.IsEmpty())
	{
		if (!m_SndPlace.Init(m_placeSound))
			Warning(WARNING_Programming, TString("Place Focus Point - Place Sound Failed Init"));
	}
}






















































































































bool IInvestigationFocusState_Place::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e6c810
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	aArchive << m_bExpectedItemIsPlaced;
	if (!aArchive.IsReading())
	{
		unsigned char state = static_cast<unsigned char>(m_eState);
		aArchive << state;
	}
	else
	{
		unsigned char state;
		aArchive << state;
		m_eState = static_cast<TPlaceStateEnum>(state);
	}
	return !aArchive.errorMessage;
}































































































































































































































bool IInvestigationFocusState_Place::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6d550
{
	if (input == INPUT_BACK)
		TInvestigationInputEnum input = INPUT_INTERRUPT; // The original shadows the parameter here.
	if (m_eState == PLACE_AVAILABLE)
		return false;
	return true;
}






bool IInvestigationFocusState_Place::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e6d580
{

	if (m_eState == PLACE_OBJECT_WAS_PLACED || m_eState == PLACE_UNACCEPTABLE_ITEM_1 || m_eState == PLACE_OFFER_INVENTORY_2)
		return true;

	return false;
}

void IInvestigationFocusState_Place::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e6d5c0
{
	IInvestigationFocusState::Remove_AllMessageTIDs();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_NO_ITEMS"));
}



void IInvestigationFocusState_Place::StartState() // FUNCTION: SHH 0x10e6d650
{
	NextState(INPUT_NONE);
}






































































































































































































bool IInvestigationFocusState_Place::IsDone() // FUNCTION: SHH 0x10e6e030
{
	bool bDone = m_eState == PLACE_DONE;
	return bDone;
}
void IInvestigationFocusState_Place::Display_BadItemTID() // FUNCTION: SHH 0x10e6e060
{
	m_pFP->GetInvestigationObject()->m_InvitationMgr.Push(m_tidBadItem, 4.0f);


}
