#include "SHV_IInvestigationFocusState_Inspect.h"
#include "../../SrcCore/GCore/GObjects/XMLSpecialFXManager.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#undef GetObject
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "../../SrcCore/GHavokPhysics/HavokRigidBody.h"















































IInvestigationFocusState_Inspect::IInvestigationFocusState_Inspect() // FUNCTION: SHH 0x10e68a80
	: m_eExtraMode(INSPECT_EXTRA_NONE), m_bNoBackup(false), m_bUIMode(false), m_bInspectFromInventory(false),
	  m_XInitialRot(0.0f), m_YInitialRot(0.0f), m_fObjectDistance(20.0f), m_eState(INSPECT_HAND_SETUP),
	  m_XRotCur(0.0f), m_YRotCur(0.0f), m_XRotRate(0.0f), m_YRotRate(0.0f),
	  m_XRotTarget(0.0f), m_YRotTarget(0.0f), m_RotXVel(0.0f), m_RotYVel(0.0f),
	  m_bOutsideOfInvestigation(false)
{
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_dSuccessTriggerList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_INSPECT");
}





































bool IInvestigationFocusState_Inspect::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e68ee0
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	if (aArchive.IsReading())
	{
		unsigned char state;
		aArchive << state;
		m_eState = static_cast<TInspectStateEnum>(state);
	}
	else
	{
		unsigned char state = static_cast<unsigned char>(m_eState);
		aArchive << state;
	}
	return aArchive.errorMessage == 0;
}

void IInvestigationFocusState_Inspect::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e68f60
{
	TInspectStateEnum eNextState = m_eState;
	switch (m_eState)
	{
	case INSPECT_HAND_SETUP:
		eNextState = INSPECT_DELAY_FOR_HAND;
		break;
	case INSPECT_DELAY_FOR_HAND:
		eNextState = INSPECT_SCREEN_SETUP;
		break;
	case INSPECT_SCREEN_SETUP:
		eNextState = INSPECT_ROTATE_OBJECT;
		break;
	case INSPECT_ROTATE_OBJECT:
		if (!m_bNoBackup && input == INPUT_BACK)
			eNextState = INSPECT_SCREEN_REMOVE;
		else if (input == INPUT_ACTION)
		{
			if (m_eExtraMode == INSPECT_EXTRA_BOOK)
				eNextState = INSPECT_BOOK_MODE_SETUP;
			else if (m_eExtraMode == INSPECT_EXTRA_INVENTORY || m_bOutsideOfInvestigation)
				eNextState = INSPECT_ADD_TO_INVENTORY;
		}
		break;
	case INSPECT_BOOK_MODE_SETUP:
		eNextState = INSPECT_BOOK_MODE_FLIP_PAGES;
		break;
	case INSPECT_BOOK_MODE_FLIP_PAGES:
		if (!m_bNoBackup && input == INPUT_BACK)
			eNextState = INSPECT_BOOK_MODE_EXIT;
		break;
	case INSPECT_BOOK_MODE_EXIT:
		eNextState = INSPECT_SCREEN_SETUP;
		break;
	case INSPECT_ADD_TO_INVENTORY:
		eNextState = INSPECT_EXIT;
		break;
	case INSPECT_SCREEN_REMOVE:
		eNextState = INSPECT_EXIT;
		break;
	case INSPECT_EXIT:
		eNextState = INSPECT_DONE;
		break;
	}
	m_fDelayTimer = m_fActionDelay;
	m_eState = eNextState;
}




bool IInvestigationFocusState_Inspect::ProcessInterrupt() // FUNCTION: SHH 0x10e690b0
{
	switch (m_eState)
	{
	case INSPECT_HAND_SETUP:
	case INSPECT_DELAY_FOR_HAND:
	case INSPECT_SCREEN_SETUP:
		m_eState = INSPECT_DONE;
		break;
	case INSPECT_ROTATE_OBJECT:
		RemoveInviteToExtraAction();
		m_eState = INSPECT_SCREEN_REMOVE;
		break;
	case INSPECT_BOOK_MODE_SETUP:
		m_eState = INSPECT_SCREEN_REMOVE;
		break;
	case INSPECT_BOOK_MODE_FLIP_PAGES:
		m_eState = INSPECT_BOOK_MODE_EXIT;
		break;
	case INSPECT_BOOK_MODE_EXIT:
		break;
	case INSPECT_ADD_TO_INVENTORY:
		RemoveInviteToExtraAction();
		m_eState = INSPECT_SCREEN_REMOVE;
		break;
	}



	m_fDelayTimer = m_fActionDelay;
	return true;
}































































void IInvestigationFocusState_Inspect::ResetRotation() // FUNCTION: SHH 0x10e69340
{
	m_RotYVel = 0.0f;
	m_RotXVel = 0.0f;
	m_XRotCur = 0.0f;
	m_YRotCur = 0.0f;
	m_XRotRate = 0.0f;
	m_YRotRate = 0.0f;
	m_XRotTarget = 0.0f;
	m_YRotTarget = 0.0f;




}

void IInvestigationFocusState_Inspect::SaveObjTM() // STUB: SHH 0x10e693f0 // Lock-free bytes agree; not yet confirmed by a match run.
{
	if (!m_pObject)
		return;

	m_SaveObjTM = m_pObject->Mtx_GetWorld();

	if (m_pObject->m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_pObject->m_physicsRep->GetRigidBodies();
		unsigned int nBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < nBodies; i++)
			rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
	}
}

































































































































void IInvestigationFocusState_Inspect::RestoreObjectToInvestigationScene(bool bUnGhost) // FUNCTION: SHH 0x10e69b40
{
	if (!m_pObject)
		return;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->UntriggerInspectionMesh();
	if (bUnGhost)
		m_pObject->UnGhost();
	SetCollision(true, true, false);

	IWeapon* pWeapon = rtti_cast<IWeapon>(GetObject());
	if (pWeapon && !m_bInspectFromInventory)
		pWeapon->EndAction(WEAPON_ACTION_INSPECT);
}








void IInvestigationFocusState_Inspect::EnableScreenEffects() // FUNCTION: SHH 0x10e69c00
{
	enum { INVESTIGATION_BLUR_CHANNEL = 6 };

	if (m_bUIMode)
	{
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect("SFX_DepthOfField", "InvestigationBlur_UI", INVESTIGATION_BLUR_CHANNEL);
	}
	else
	{
		static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect("SFX_DepthOfField", "InvestigationBlur", INVESTIGATION_BLUR_CHANNEL);
	}

	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->SetTriggerableEffect("SFX_CinemaFilterTint", "InvestigationTint", INVESTIGATION_BLUR_CHANNEL);
}

void IInvestigationFocusState_Inspect::DisableScreenEffects() // FUNCTION: SHH 0x10e69c70
{
	enum { INVESTIGATION_BLUR_CHANNEL = 6 };
	static_cast<TXMLSpecialFXManager*>(TXMLSpecialFXManager::GetSingleton())->ClearEffectChannel(INVESTIGATION_BLUR_CHANNEL);
}

































































void IInvestigationFocusState_Inspect::InviteToExtraAction() // FUNCTION: SHH 0x10e6a210
{
	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
	TIDString tidMsg;
	if (m_eExtraMode == INSPECT_EXTRA_INVENTORY || m_bOutsideOfInvestigation)
	{
		if (m_bNoBackup || m_bOutsideOfInvestigation)
			tidMsg = m_idsAddToInventoryMsg2;
		else
			tidMsg = m_idsAddToInventoryMsg;
		m_bDeactivateSelf = true;
		Remove_InvitationTID();
		if (!m_bUIMode)
			pUIManager->TriggerTip(tidMsg, 0.0f, false, 0x5D);
	}
}

void IInvestigationFocusState_Inspect::RemoveInviteToExtraAction() // FUNCTION: SHH 0x10e6a310
{
	_UI::ISilentHillUIManager* pUIManager = static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton());
	TIDString tidMsg;
	if (m_eExtraMode == INSPECT_EXTRA_INVENTORY || m_bOutsideOfInvestigation)
	{
		if (m_bNoBackup || m_bOutsideOfInvestigation)
			tidMsg = m_idsAddToInventoryMsg2;
		else
			tidMsg = m_idsAddToInventoryMsg;
		if (!m_bUIMode)
			pUIManager->UntriggerTip(tidMsg);
	}
}
