#include "SHV_IInvestigationFocusState_Place.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/WpnComAttach.h"
#include "../../SrcCore/GCore/GObjects/TWeaponManager.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "StdDynArray.hpp"

// GLOBAL: SHH 0x118fc540
const char* s_takeModes[] = {
	"Dont allow take",
	"Take always",
	"Take until expected", 0
};
static inline TEInterface* IEngine() { return IStandard->base.pIF; }


























// Starts out empty with the standard prompts. No item is expected. By default, an item put down through
// PlaceItem cannot be taken back; one put down through PlaceItemImmediate always can.
IInvestigationFocusState_Place::IInvestigationFocusState_Place() // FUNCTION: SHH 0x10e6bed0
	: m_takeSound(""), m_tsExpectedObject("none"), m_bHoldInHand(true), m_eTakeMode(DONT_TAKE),
	  m_placeSound(""), m_bExpectedItemIsPlaced(false), m_pQueuedObject(0), m_eState(PLACE_AVAILABLE)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_INVENTORY");
	m_tidPlace = TIDStringLiteral("IDS_INVESTIGATION_INVITE_PLACE");
	m_tidBadItem = TIDStringLiteral("IDS_INVESTIGATION_PLACE_BAD");
}
// Loads the sound for placing an item when the game itself runs, and warns if that fails.
void IInvestigationFocusState_Place::Init() // FUNCTION: SHH 0x10e6c150
{
	if (TGO::RunningEngine() && !m_placeSound.IsEmpty())
	{
		if (!m_SndPlace.Init(m_placeSound))
			Warning(WARNING_Programming, TString("Place Focus Point - Place Sound Failed Init"));
	}
}
// Exposes the required and acceptable items, take mode, attachment, highlights, triggers and sounds.
void IInvestigationFocusState_Place::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e6c290
{
	if (unk2C.Length() == 0)
		unk2C.Add(TIDStringLiteral("[not attached]"));

	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Place Item");

	pProp = pDef->Prop_AddIDStr("TID Invitation to Place", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to this placement point.  This better make sense for placing an item here.");

	if (TGO::RunningEditor())
	{
		TWeaponManager* pMgr = TWeaponManager::GetInstance();
		if (pMgr->GetAllWeaponsList().Length())
		{
			pProp = pDef->Prop_AddDynDrpStr("Required placement item", m_tsExpectedObject, 0, pMgr->GetAllWeaponsList());
		}
		else
		{
			TArray<const char*> dList;
			dList.Add("None");
			pProp = pDef->Prop_AddDrpStr("Required placement item", m_tsExpectedObject, 0, dList);
		}
		pProp->SetHelpText("Select an object that must be placed on this focus point before it will considered a success. This one item will trigger the success triggers below.");
	}
	else
	{
		m_tsExpectedObject.Set("None");
		pProp = pDef->Prop_AddStr("Required placement item", m_tsExpectedObject, 0);
	}

	if (TGO::RunningEditor())
	{
		TWeaponManager* pMgr = TWeaponManager::GetInstance();
		if (pMgr->GetAllWeaponsList().Length())
		{
			pProp = pDef->Prop_AddDynDrpStrList("Acceptable placement item", m_dtsAcceptableObjects, 256, 0, pMgr->GetAllWeaponsList());
		}
		else
		{
			TArray<const char*> dList;
			dList.Add("None");
			pProp = pDef->Prop_AddDrpStrList("Acceptable placement items", m_dtsAcceptableObjects, 256, 0, dList);
		}
		pProp->SetHelpText("Select objects that can be placed on this focus point.  It's optional to place the Required placement item in this list.");
	}
	else
	{
		m_dtsAcceptableObjects.Add("None");
		pProp = pDef->Prop_AddStrList("Acceptable placement item", m_dtsAcceptableObjects, 5, 0);
	}

	pProp = pDef->Prop_AddInstPtrList("Place success activate focus points", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to activate when an item is placed here.");

	pProp = pDef->Prop_AddInstPtrList("Place success deactivate focus points", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to deactivate when an item is placed here.");

	pProp = pDef->Prop_AddInstPtrList("Place success Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers to send when an item is placed here");

	pProp = pDef->Prop_AddBool("Hold In Hand", m_bHoldInHand, 2);
	pProp->SetHelpText("Put the item in the players hand before starting the placement sequence.");

	pProp = pDef->Prop_AddDrp("Take mode", m_eTakeMode, 0, s_takeModes, 3);
	pProp->SetHelpText("Once an item is placed, do we accept picking it back up again?  And if so, do we ever stop?");

	pProp = pDef->Prop_AddInstPtrList("Highlight Objects - Place", m_dAdditionalHighlightObjects, 256, 0);
	pProp->SetHelpText("Additional Objects to highlight when FP is the focus.");

	pProp = pDef->Prop_AddInstPtr("Attach Object to - Place", m_pAttachTo, 0);
	pProp->SetHelpText("Additional Objects to highlight when FP is the focus.");
	pProp->nSlayEdPropType = 2;

	pProp = pDef->Prop_AddDataDrpIDStr("AttachmentPoint", m_idsAttachPntName, 0, unk2C);
	pProp->SetHelpText("Place - Select an object to attach our objects to");
	pProp->SetHelpText("This is the name of the attachment point you want placed objects to attach to");

	pProp = pDef->Prop_AddInstPtrList("Place - Success triggers for take", m_dTakeTriggers, 256, 0);
	pProp->SetHelpText("List of object to trigger upon success of take.  Only valid when take modes are active.");

	pProp = pDef->Prop_AddStr("Place Sound", m_placeSound, 0);
	pProp->SetHelpText("Generic sound triggered with object placement.");

	pProp = pDef->Prop_AddStr("Place - Sound for Take", m_takeSound, 0);
	pProp->SetHelpText("Generic sound triggered with object take.");
}





















































































































// Also saves or loads the step of the placement and whether the expected item is in place.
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
// Draws a green link to the object to attach to and lists that object's attachment points for the editor.
void IInvestigationFocusState_Place::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e6c8b0
{
	if (m_pAttachTo.GetPtr())
	{
		dList.Add(new TInstRenderDataLink(m_pFP, m_pAttachTo, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
		unk2C.Clear();
		unk2C.Add(TIDStringLiteral("[not attached]"));

		TMeshAttachmentInfo* pInfo = 0;
		IObject* pObj = m_pAttachTo.GetPtr();
		TGMMesh* pMesh = 0;
		TGMMeshSpec* pMeshSpec = 0;
		pObj->Mesh_Get(pMeshSpec, pMesh);
		if (pMeshSpec)
		{
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(pMeshSpec->m_file, RESOURCETYPE_BINARY_GAT))
				pInfo = (TMeshAttachmentInfo*)IEngine()->Res()->Lock(pMeshSpec->m_file, RESOURCETYPE_BINARY_GAT, 0x1000);
			else if (IStandard->base.pIF->pRes->QueryResourceExists(pMeshSpec->m_file, RESOURCETYPE_GAT))
				pInfo = (TMeshAttachmentInfo*)IEngine()->Res()->Lock(pMeshSpec->m_file, RESOURCETYPE_GAT, 0x1000);

			if (pInfo)
			{

				for (unsigned int i = 0, numAttachments = pInfo->m_attachmentPoints.Length(); i < numAttachments; ++i)
				{
					TMeshAttachmentInfo::TAttachment& att = pInfo->m_attachmentPoints.At(i);
					unk2C.Add(att.m_name);
				}
				IEngine()->Res()->Unlock(pInfo);
			}
		}
	}
	else
	{
		unk2C.Clear();
		unk2C.Add(TIDStringLiteral("[not attached]"));
	}
}





























































































































































































































// Queues an item that the player chose in the inventory; ProcessState then puts it down. An item that does not
// belong here is refused with a message. Returns true if the item was accepted.
bool IInvestigationFocusState_Place::PlaceItem(IInstancePtr<IWeapon> pItem) // FUNCTION: SHH 0x10e6cca0
{
	bool bPlaced = false;
	bool bExpected = ExpectedItem(pItem);
	bool bAcceptable = AcceptableItem(pItem);
	m_pQueuedObject = 0;
	m_bHoldInHand = false;

	if (bExpected || bAcceptable)
	{
		m_eState = PLACE_OBJECT_WAS_PLACED;
		if (bExpected)
			m_bExpectedItemIsPlaced = true;
		else
			m_bExpectedItemIsPlaced = false;

		if (pItem.GetPtr())
		{
			m_pQueuedObject = pItem;
			if (!m_bHoldInHand)
				m_pQueuedObject->Ghost();
		}
		bPlaced = true;
	}

	if (!bPlaced)
	{
		if (m_eState == PLACE_AWAIT_INVENTORY_SELECTION || m_eState == PLACE_AVAILABLE)
		{
			Display_BadItemTID();
			m_eState = PLACE_OFFER_INVENTORY_2;
		}
		else
		{
			m_eState = PLACE_UNACCEPTABLE_ITEM_1;
		}
	}

	m_pFP->Activate();
	m_pFP->WakeUp();

	return bPlaced;
}
// Puts the item down at once and turns this into a take point. Returns false if it does not belong here.
bool IInvestigationFocusState_Place::PlaceItemImmediate(IInstancePtr<IWeapon> pWpn) // FUNCTION: SHH 0x10e6ce90
{
	IPickup* pPickup = rtti_cast<IPickup>(pWpn);
	bool bExpected = ExpectedItem(pWpn);
	bool bAcceptable = AcceptableItem(pWpn);
	m_pQueuedObject = 0;
	m_bHoldInHand = false;

	if (bExpected || bAcceptable)
	{
		SetObject(pPickup);
		pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
		pWpn = rtti_cast<IWeapon>(m_pObject.GetPtr());
		pWpn->Mtx_SetWorld(m_pFP->Mtx_GetWorld(), true);

		if (m_pAttachTo.GetPtr() && pPickup && m_idsAttachPntName != TIDStringLiteral("[not attached]"))
		{
			if (pWpn.GetPtr())
			{
				TWeaponAttachMsg attachmsg;
				attachmsg.m_pAttachTo = m_pAttachTo.GetPtr();
				attachmsg.m_idsAttachPntName = m_idsAttachPntName;
				pWpn->BeginAction(WEAPON_ACTION_ATTACH, &attachmsg);
			}
		}

		pWpn->UnGhost();
		if (pPickup)
		{
			pPickup->SetSetupMode(SETUPMODE_STOPPED);
			pPickup->SetCanPickup(false);
			pPickup->SetCollision(false, true, true, false);
			pPickup->SetOwner(m_pFP);
		}
		if (m_SndPlace.IsValid())
		{
			m_SndPlace.Set3DPosition(m_pFP->Mtx_GetWorld());
			m_SndPlace.Play();
		}
		if (pWpn.GetPtr())
		{
			pWpn->BeginAction(WEAPON_ACTION_GLOW_OFF, 0);
			pWpn->BeginAction(WEAPON_ACTION_STOP_HEAD_TRACKING, 0);
			pWpn->GlowDisabled(true);
		}

		m_pQueuedObject = 0;
		if (bExpected)
			m_bExpectedItemIsPlaced = true;
		else
			m_bExpectedItemIsPlaced = false;

		if (m_bExpectedItemIsPlaced)
			SendAllTriggers();

		m_pFP->ConvertToAction(IInvestigationFocusPoint::TYPE_TAKE, true);
		m_pFP->SwitchedStates();
		m_eState = PLACE_AVAILABLE;

		IInvestigation* pInv = m_pFP->GetInvestigationObject();
		if (pInv->InvitingOrOff())
			pInv->SendExitTriggers();

		return true;
	}

	return false;
}
// Takes every input while a placement is under way, and none before it has begun.
bool IInvestigationFocusState_Place::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6d550
{
	if (input == INPUT_BACK)
		TInvestigationInputEnum input = INPUT_INTERRUPT; // The original shadows the parameter here.
	if (m_eState == PLACE_AVAILABLE)
		return false;
	return true;
}





// Returns true right after an item was accepted or refused, when the placement has to go on.
bool IInvestigationFocusState_Place::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e6d580
{

	if (m_eState == PLACE_OBJECT_WAS_PLACED || m_eState == PLACE_UNACCEPTABLE_ITEM_1 || m_eState == PLACE_OFFER_INVENTORY_2)
		return true;

	return false;
}
// Also removes the message that says the player has no items.
void IInvestigationFocusState_Place::Remove_AllMessageTIDs() // FUNCTION: SHH 0x10e6d5c0
{
	IInvestigationFocusState::Remove_AllMessageTIDs();
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Remove(TIDStringLiteral("IDS_INVESTIGATION_NO_ITEMS"));
}


// Takes the next step of the placement, which is to open the inventory if nothing has happened yet.
void IInvestigationFocusState_Place::StartState() // FUNCTION: SHH 0x10e6d650
{
	NextState(INPUT_NONE);
}
// Moves on to the next step; only the choice of an item waits for input. The step with the delay is skipped.
void IInvestigationFocusState_Place::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6d670
{
	TPlaceStateEnum eNextState = m_eState;
	switch (m_eState)
	{
	case PLACE_AVAILABLE:
		eNextState = PLACE_OFFER_INVENTORY;
		break;
	case PLACE_OFFER_INVENTORY:
		eNextState = PLACE_AWAIT_INVENTORY_SELECTION;
		break;
	case PLACE_OFFER_INVENTORY_2:
		eNextState = PLACE_AWAIT_INVENTORY_SELECTION;
		break;
	case PLACE_AWAIT_INVENTORY_SELECTION:
		if (input == INPUT_BACK)
			eNextState = PLACE_AVAILABLE;
		break;
	case PLACE_UNACCEPTABLE_ITEM_1:
		eNextState = PLACE_UNACCEPTABLE_ITEM_2;
		break;
	case PLACE_UNACCEPTABLE_ITEM_2:
		eNextState = PLACE_AVAILABLE;
		break;
	case PLACE_OBJECT_WAS_PLACED:
		eNextState = PLACE_ITEM;
		break;
	case PLACE_START_PLACEMENT_ACTION:
		eNextState = PLACE_DELAY_WHILE_BEING_PLACED;
		break;
	case PLACE_DELAY_WHILE_BEING_PLACED:
		eNextState = PLACE_ITEM;
		break;
	case PLACE_ITEM:
		if (m_eTakeMode == DONT_TAKE || (m_eTakeMode == TAKE_UNTIL_EXPECTED && m_bExpectedItemIsPlaced))
			eNextState = PLACE_DONE;
		else
			eNextState = PLACE_CONVERT_TO_TAKE;
		break;
	case PLACE_CONVERT_TO_TAKE:
		eNextState = PLACE_AVAILABLE;
		break;
	case PLACE_DONE:
		eNextState = PLACE_AVAILABLE;
		break;
	}

	m_eState = eNextState;
	m_fDelayTimer = m_fActionDelay;
}
// Opens the quick inventory, waits for a choice, puts the item down and fires triggers for the expected one.
void IInvestigationFocusState_Place::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e6d7a0
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();

	if (bContinue)
	{
		switch (m_eState)
		{
		case PLACE_AVAILABLE:
			NextState(INPUT_NONE);
			break;
		case PLACE_OFFER_INVENTORY:
			static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_Activate();
			if (static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_IsActive())
			{
				Remove_InvitationTID();
				NextState(INPUT_NONE);
			}
			else
			{
				static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->TextMessage_Queue(TIDStringLiteral("IDS_INVESTIGATION_NO_ITEMS"), TIDStringLiteral("White"), 2.0f, 1, 3, false);
				m_eState = PLACE_AVAILABLE;
				m_pFP->SwitchedStates();
			}
			break;
		case PLACE_OFFER_INVENTORY_2:
			NextState(INPUT_NONE);
			break;
		case PLACE_AWAIT_INVENTORY_SELECTION:
			if (!static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->QuickInventory_IsActive())
				input = INPUT_BACK;
			NextState(input);
			if (m_eState != PLACE_AWAIT_INVENTORY_SELECTION)
			{
				m_pFP->SwitchedStates();
				m_pFP->GetInvestigationObject()->m_InvitationMgr.Push(m_tidInvitation, 0.0f);
			}
			break;
		case PLACE_UNACCEPTABLE_ITEM_1:
			Display_BadItemTID();
			NextState(INPUT_NONE);
			break;
		case PLACE_UNACCEPTABLE_ITEM_2:
			NextState(INPUT_NONE);
			break;
		case PLACE_OBJECT_WAS_PLACED:
			NextState(INPUT_NONE);
			break;
		case PLACE_START_PLACEMENT_ACTION:
			NextState(INPUT_NONE);
			break;
		case PLACE_DELAY_WHILE_BEING_PLACED:
			if (m_fDelayTimer == 0.0)
				m_fDelayTimer = m_fActionDelay;
			m_fDelayTimer -= elapsed;
			if (m_fDelayTimer <= 0.0)
			{
				m_fDelayTimer = 0.0f;
				NextState(INPUT_NONE);
			}
			break;
		case PLACE_ITEM:
			if (m_pQueuedObject.GetPtr())
			{
				SetObject(m_pQueuedObject.GetPtr());
				m_pQueuedObject = m_pObject;
				m_pQueuedObject->Mtx_SetWorld(m_pFP->Mtx_GetWorld(), true);
				IPickup* pPickup = rtti_cast<IPickup>(m_pQueuedObject.GetPtr());
				IWeapon* pWeapon = rtti_cast<IWeapon>(m_pQueuedObject.GetPtr());
				if (m_pAttachTo.GetPtr() && pPickup && m_idsAttachPntName != TIDStringLiteral("[not attached]"))
				{
					if (pWeapon)
					{
						TWeaponAttachMsg attachmsg;
						attachmsg.m_pAttachTo = m_pAttachTo.GetPtr();
						attachmsg.m_idsAttachPntName = m_idsAttachPntName;
						pWeapon->BeginAction(WEAPON_ACTION_ATTACH, &attachmsg);
					}
				}
				m_pQueuedObject->UnGhost();
				if (pPickup)
				{
					pPickup->SetSetupMode(SETUPMODE_STOPPED);
					pPickup->SetCanPickup(false);
					pPickup->SetCollision(false, true, true, false);
					pPickup->SetOwner(m_pFP);
				}
				if (m_SndPlace.IsValid())
				{
					m_SndPlace.Set3DPosition(m_pFP->Mtx_GetWorld());
					m_SndPlace.Play();
				}
				if (pWeapon)
				{
					pWeapon->BeginAction(WEAPON_ACTION_GLOW_OFF, 0);
					pWeapon->BeginAction(WEAPON_ACTION_STOP_HEAD_TRACKING, 0);
					pWeapon->GlowDisabled(true);
				}
				m_pQueuedObject = 0;
			}
			if (m_bExpectedItemIsPlaced)
				SendAllTriggers();
			NextState(INPUT_NONE);
			break;
		case PLACE_CONVERT_TO_TAKE:
			m_pFP->ConvertToAction(IInvestigationFocusPoint::TYPE_TAKE, true);
			m_pFP->SwitchedStates();
			NextState(INPUT_NONE);
			break;
		case PLACE_DONE:
			NextState(INPUT_NONE);
			break;
		}
	}
}





































































































































































































// Returns true in the short moment after an item was placed that cannot be taken back.
bool IInvestigationFocusState_Place::IsDone() // FUNCTION: SHH 0x10e6e030
{
	bool bDone = m_eState == PLACE_DONE;
	return bDone;
}
void IInvestigationFocusState_Place::Display_BadItemTID() // FUNCTION: SHH 0x10e6e060
{
	m_pFP->GetInvestigationObject()->m_InvitationMgr.Push(m_tidBadItem, 4.0f);


}
// Returns true if the item's name or file name is that of the required item.
bool IInvestigationFocusState_Place::ExpectedItem(IInstancePtr<IWeapon> pItem) // FUNCTION: SHH 0x10e6e0d0
{
	if (!*m_tsExpectedObject)
		return false;

	if (StrICmp(*m_tsExpectedObject, "none") != 0)
	{
		if (StrCmp(pItem->GetName(), *m_tsExpectedObject) == 0 ||
			(pItem.GetPtr() && StrCmp(*pItem->m_fileName, *m_tsExpectedObject) == 0))
			return true;
	}

	return false;
}
// Returns true if the item's name or file name is on the list of acceptable items.
bool IInvestigationFocusState_Place::AcceptableItem(IInstancePtr<IWeapon> pItem) // FUNCTION: SHH 0x10e6e200
{
	if (m_dtsAcceptableObjects.Length() != 0)
	{
		for (int i = 0; i < m_dtsAcceptableObjects.Length(); ++i)
		{
			if (StrCmp("none", *m_dtsAcceptableObjects[i]) != 0)
			{
				if (StrCmp(pItem->GetName(), *m_dtsAcceptableObjects[i]) == 0 ||
					(pItem.GetPtr() && StrCmp(*pItem->m_fileName, *m_dtsAcceptableObjects[i]) == 0))
					return true;
			}
		}
	}

	return false;
}

// FUNCTION: SHH 0x10e6ecc0 ??1TWeaponAttachMsg@@QAE@XZ
