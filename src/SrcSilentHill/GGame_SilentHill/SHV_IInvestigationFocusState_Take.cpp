#include "SHV_IInvestigationFocusState_Take.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/GO.h"










IInvestigationFocusState_Take::IInvestigationFocusState_Take() // FUNCTION: SHH 0x10e731d0
	: m_bSwitchToPlaceWhenDone(false), m_bJustLoaded(false), m_bHoldInHand(true), m_pForcePassHighlight(0), m_takeSound(""), m_eState(TAKE_DELAY_ACTION_START)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_bDeactivateSelf = true;
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE");
}

void IInvestigationFocusState_Take::Init() // FUNCTION: SHH 0x10e73300
{
	if (TGO::RunningEngine())
	{
		if (m_bJustLoaded && m_pFP)
		{
			m_pFP->HandleTakePlaceSerialize();
			if (HasObjectAttached())
			{
				IWeapon* pWeapon = rtti_cast<IWeapon>(m_pObject.GetPtr());
				if (pWeapon)
				{
					pWeapon->BeginAction(WEAPON_ACTION_GLOW_OFF, 0);
					pWeapon->BeginAction(WEAPON_ACTION_STOP_HEAD_TRACKING, 0);
					pWeapon->GlowDisabled(true);
					pWeapon->UnGhost();
				}
			}
		}

		if (!m_takeSound.IsEmpty())
		{
			if (!m_SndTake.Init(m_takeSound))
				Warning(WARNING_Programming, TString("Place Focus Point - Place Sound Failed Init"));
		}
	}
}








































bool IInvestigationFocusState_Take::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e73740
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	aArchive << m_bSwitchToPlaceWhenDone;











	if (aArchive.IsReading())
	{
		unsigned char state;
		aArchive << state;
		m_eState = static_cast<TTakeStateEnum>(state);



		if (m_bSwitchToPlaceWhenDone)

			m_bJustLoaded = true;
	}
	else
	{

		unsigned char state = static_cast<unsigned char>(m_eState);
		aArchive << state;
	}

	return !aArchive.errorMessage;
}

bool IInvestigationFocusState_Take::ProcessInterrupt() // FUNCTION: SHH 0x10e737f0
{
	return false;
}





















































































































































bool IInvestigationFocusState_Take::IsDone() // FUNCTION: SHH 0x10e73d70
{
	if (m_bSwitchToPlaceWhenDone)
		return false;
	return m_eState == TAKE_DELAY_ACTION_START;
}

















void IInvestigationFocusState_Take::FinishAction() // FUNCTION: SHH 0x10e73f90
{
	if (m_pForcePassHighlight)
		m_pFP->GetInvestigationObject()->SelectNewFocus(m_pForcePassHighlight);


	if (m_bSwitchToPlaceWhenDone)
		m_pFP->ConvertToAction(IInvestigationFocusPoint::TYPE_PLACE, false);

	if (m_SndTake.IsValid())
	{
		m_SndTake.Set3DPosition(m_pFP->Mtx_GetWorld());
		m_SndTake.Play();
	}


	m_eState = TAKE_DELAY_ACTION_START;
}
