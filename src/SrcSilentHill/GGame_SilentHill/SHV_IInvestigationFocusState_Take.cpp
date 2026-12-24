#include "SHV_IInvestigationFocusState_Take.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"




// Starts with the standard "take" prompt. The item is set to go into the player's hand until the exit delay is
// over and then into the inventory. The delay starts at 0, so by default the item is packed at once. The focus
// point deactivates itself afterwards.
IInvestigationFocusState_Take::IInvestigationFocusState_Take() // FUNCTION: SHH 0x10e731d0
	: m_bSwitchToPlaceWhenDone(false), m_bJustLoaded(false), m_bHoldInHand(true), m_pForcePassHighlight(0), m_takeSound(""), m_eState(TAKE_DELAY_ACTION_START)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_bDeactivateSelf = true;
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_TAKE");
}
// Loads the take sound. After a load, also shows the item if the point is to turn back into a place point.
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
// Exposes the prompt, the item, delays, triggers, highlights, sound and the focus point to select next.
void IInvestigationFocusState_Take::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e734e0
{
	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Take Item");

	pProp = pDef->Prop_AddIDStr("TID Invitation to Take", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to this take point.  This better make sense for this taking an object here.");

	pProp = pDef->Prop_AddInstPtr("Item to Take", m_pObject, 0);
	pProp->SetHelpText("Item that is attached here.");

	pProp = pDef->Prop_AddInstPtrList("Take success activate focus points", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to activate when the items is taken.");

	pProp = pDef->Prop_AddInstPtrList("Take success deactivate focus points", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to deactivate when the item is taken.");

	pProp = pDef->Prop_AddInstPtrList("Take success Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers when the attached item is taken.");

	pProp = pDef->Prop_AddFlt("Take action delay", m_fActionDelay, 0, 0.0f, 1e38f);
	pProp->SetHelpText("Delay before action is actually taken and triggers are sent, so that hand grab will synchronize with the action.");

	pProp = pDef->Prop_AddFlt("Delay after action taken", m_fExitDelay, 0, 0.0f, 1e38f);
	pProp->SetHelpText("Delay after action is actually taken and triggers are sent.  Allows something else to happen before really exiting.");

	pProp = pDef->Prop_AddBool("Take into Hand", m_bHoldInHand, 0);
	pProp->SetHelpText("Put the item in the players hand after action delay, then pack it away at the end.");

	pProp = pDef->Prop_AddInstPtr("Next selected FP after Take", m_pForcePassHighlight, 0);
	pProp->SetHelpText("When set this points to the FP that will be selected when item is taken");

	pProp = pDef->Prop_AddInstPtrList("Highlight Objects - Take", m_dAdditionalHighlightObjects, 256, 0);
	pProp->SetHelpText("Additional Objects to highlight when FP is the focus.");

	pProp = pDef->Prop_AddStr("Take Sound", m_takeSound, 0);
	pProp->SetHelpText("Generic sound triggered with object take.");
}







































// Also saves or loads the step that was reached and whether the point turns back into a place point.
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
// Returns false, so that an interrupt only pauses the action for one tick.
bool IInvestigationFocusState_Take::ProcessInterrupt() // FUNCTION: SHH 0x10e737f0
{
	return false;
}
// Waits, takes the item and fires the triggers. An item taken into the hand is packed after the exit delay.
void IInvestigationFocusState_Take::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e73800
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();

	if (bContinue)
	{
		if (m_eState == TAKE_DELAY_ACTION_START)
		{
			if (m_fActionDelay > 0.0)
			{
				m_eState = TAKE_DELAY_ACTION;
				m_fDelayTimer = m_fActionDelay;
			}
			else
			{
				m_eState = TAKE_ACTION;
			}
		}

		if (m_eState == TAKE_DELAY_ACTION)
		{
			m_fDelayTimer -= elapsed;
			if (m_fDelayTimer <= 0.0)
				m_eState = TAKE_ACTION;
		}

		if (m_eState == TAKE_ACTION)
		{
			if (m_bPerformAction)
			{
				IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
				if (pPickup)
				{
					if (m_bHoldInHand)
					{
						ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
						Detach();
						pPickup->SetCanPickup(true);
						pPickup->SetOwner(0);
						if (pPlayer)
							pPlayer->Inventory()->Equip(pPickup, false, false);

						IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
						if (pWeapon)
						{
							pWeapon->GlowDisabled(false);
							pWeapon->EndAction(WEAPON_ACTION_STOP_HEAD_TRACKING);
						}
					}
					else
					{
						Detach();
						m_pObject->Ghost();
						pPickup->SetCanPickup(true);
						pPickup->SetOwner(0);
						static_cast<ICharacter*>(TGO::GetPlayer())->Inventory()->Pack(pPickup);
						SetObject(0);

						IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
						if (pWeapon)
						{
							pWeapon->GlowDisabled(false);
							pWeapon->EndAction(WEAPON_ACTION_STOP_HEAD_TRACKING);
						}
					}
				}
			}

			if (m_fExitDelay == 0.0)
			{
				if (m_bHoldInHand)
				{
					Detach();
					m_pObject->Ghost();
					IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
					if (pPickup)
					{
						pPickup->SetCanPickup(true);
						pPickup->SetOwner(0);
						static_cast<ICharacter*>(TGO::GetPlayer())->Inventory()->Pack(pPickup);

						IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
						if (pWeapon)
						{
							pWeapon->GlowDisabled(false);
							pWeapon->EndAction(WEAPON_ACTION_STOP_HEAD_TRACKING);
						}
					}
					SetObject(0);
				}

				SendAllTriggers();
				FinishAction();
			}
			else
			{
				SendSuccessTriggers();
				m_eState = TAKE_DELAY_COMPLETION;
				m_fDelayTimer = m_fExitDelay;
			}
		}

		if (m_eState == TAKE_DELAY_COMPLETION)
		{
			m_fDelayTimer -= elapsed;
			if (m_fDelayTimer <= 0.0)
				m_eState = TAKE_DELAY_DONE;
		}

		if (m_eState == TAKE_DELAY_DONE)
		{
			if (m_bHoldInHand)
			{
				Detach();
				m_pObject->Ghost();
				IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
				if (pPickup)
				{
					pPickup->SetCanPickup(true);
					pPickup->SetOwner(0);
					static_cast<ICharacter*>(TGO::GetPlayer())->Inventory()->Pack(pPickup);

					IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
					if (pWeapon)
					{
						pWeapon->GlowDisabled(false);
						pWeapon->EndAction(WEAPON_ACTION_STOP_HEAD_TRACKING);
					}
				}
				SetObject(0);
			}

			SendActivateFPTriggers();
			if (m_bPerformAction)
				SendDeactivateFPTriggers();
			FinishAction();
		}
	}
}



















































































































































// Returns true when no take is running. A point that turns back into a place point never counts as done; it
// ends by changing its kind.
bool IInvestigationFocusState_Take::IsDone() // FUNCTION: SHH 0x10e73d70
{
	if (m_bSwitchToPlaceWhenDone)
		return false;
	return m_eState == TAKE_DELAY_ACTION_START;
}
// Takes the item off the attachment point that it is fixed to, if there is one.
void IInvestigationFocusState_Take::Detach() // FUNCTION: SHH 0x10e73da0
{
	if (m_pAttachTo.GetPtr() && m_idsAttachPntName != TIDStringLiteral("[not attached]"))
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pObject.GetPtr());
		if (pWeapon)
		{
			TArray<TWeaponComponentBase*> dAttachComs;
			pWeapon->GetComponents("Attach", dAttachComs);
			if (dAttachComs.Length() != 0)
			{
				dAttachComs[0]->EndAction(WEAPON_ACTION_ATTACH);
			}
		}
	}
}
// Selects the next focus point, turns back into a place point if asked to and plays the take sound.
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
