#include "SHV_IInvestigationFocusState_Inspect.h"
#include "../../SrcCore/GCore/GObjects/XMLSpecialFXManager.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#undef GetObject
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "../../SrcCore/GHavokPhysics/HavokRigidBody.h"
#include "InstanceManager.h"
#include "SHV_IInvestigationFocus.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"
#include "SHV_WpncomSHVInfo.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "StdMathTrig.h"
#include "../../SrcCore/GCore/GObjects/CameraTools.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"

// GLOBAL: SHH 0x118fc3b8
const char* pExtraStrings[] = {
	"None",
	"Inventory",
	"Book"
};















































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

void IInvestigationFocusState_Inspect::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e68c50
{
	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Inspect");

	pProp = pDef->Prop_AddIDStr("TID Invitation to Inspect", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to this inspect point.  This better make sense for inspecting an item here.");

	pProp = pDef->Prop_AddInstPtr("Item to Inspect", m_pObject, 0);
	pProp->SetHelpText("Item to inspect.");

	pProp = pDef->Prop_AddDrp("Extra Actions", (unsigned int&)m_eExtraMode, 0, pExtraStrings, 3);
	pProp->SetHelpText("Define extra actions that can be taken while inspecting.");

	pProp = pDef->Prop_AddInstPtrList("Inspect success activate focus points", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to activate when this focus point item has been inspected and inspection is exiting.");

	pProp = pDef->Prop_AddInstPtrList("Inspect success deactivate focus points", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to deactivate when this focus point item has been inspected and inspection is exiting.");

	pProp = pDef->Prop_AddInstPtrList("Inspect Success Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers when this focus point item has been inspected and inspection is exiting.");

	pProp = pDef->Prop_AddFlt("Inspect action delay", m_fActionDelay, 0, 0.0f, 1e38f);
	pProp->SetHelpText("Delay before action is actually taken and triggers are sent, so that hand grab will synchronize with the action.");

	pProp = pDef->Prop_AddFlt("Inspection Distance", m_fObjectDistance, 0, 0.0f, 100.0f);
	pProp->SetHelpText("Objects distance from the camera when inspecting.");

	pProp = pDef->Prop_AddBool("No Backup", m_bNoBackup, 0);
	pProp->SetHelpText("If true, only action can be taken, no backup, unless player is attacked.");

	pProp = pDef->Prop_AddFlt("Initial X Rotation", m_XInitialRot, 0, -180.0f, 180.0f);
	pProp->SetHelpText("Initial rotation around the X axis in degrees.  -180 to 180.  This will roll the object away from the viewer, or toward the viewer.");

	pProp = pDef->Prop_AddFlt("Initial Y Rotation", m_YInitialRot, 0, -180.0f, 180.0f);
	pProp->SetHelpText("Initial rotation around the Y axis in degrees.  -180 to 180.  This will spin the object to the left or right.");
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

void IInvestigationFocusState_Inspect::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e69170
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();

	bool bAdvance = true;
	switch (m_eState)
	{
	case INSPECT_HAND_SETUP:
		m_fDelayTimer = m_fActionDelay;
		NextState(INPUT_NONE);
		EnableScreenEffects();
	case INSPECT_DELAY_FOR_HAND:
		m_fDelayTimer -= elapsed;
		if (m_fDelayTimer > 0.0)
			bAdvance = false;
		break;

	case INSPECT_SCREEN_SETUP:
		MoveObjectToScreen();
		InviteToExtraAction();
		break;

	case INSPECT_ROTATE_OBJECT:
		UpdateObjectRotation(elapsed);
		break;

	case INSPECT_BOOK_MODE_SETUP:
		break;

	case INSPECT_BOOK_MODE_FLIP_PAGES:
		break;

	case INSPECT_BOOK_MODE_EXIT:
		break;

	case INSPECT_ADD_TO_INVENTORY:
		RestoreObjectToInvestigationScene(false);
		TakeItem();
		RemoveInviteToExtraAction();
		DisableScreenEffects();
		if (!m_bOutsideOfInvestigation && m_eExtraMode == INSPECT_EXTRA_NONE)
			SendAllTriggers();
		break;

	case INSPECT_SCREEN_REMOVE:
		RemoveInviteToExtraAction();
		if (m_bInspectFromInventory)
			RestoreObjectToInvestigationScene(false);
		else
			RestoreObjectToInvestigationScene(true);
		DisableScreenEffects();
		if (!m_bOutsideOfInvestigation && m_eExtraMode == INSPECT_EXTRA_NONE)
			SendAllTriggers();
		break;
	}

	if (bAdvance)
		NextState(input);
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

void IInvestigationFocusState_Inspect::SaveObjTM() // FUNCTION: SHH 0x10e693f0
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

void IInvestigationFocusState_Inspect::RestorObjTM() // FUNCTION: SHH 0x10e694e0
{
	if (!m_pObject)
		return;

	m_pObject->Mtx_SetWorld(m_SaveObjTM, true);

	if (m_pObject->m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_pObject->m_physicsRep->GetRigidBodies();
		unsigned int nBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < nBodies; i++)
		{
			rigidBodies[i]->SetWorldTransform(m_SaveObjTM);
			rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Dynamic);
		}
	}
}

void IInvestigationFocusState_Inspect::SetCollision(bool bEnable, bool bKeyframe, bool bWake) // FUNCTION: SHH 0x10e695f0
{
	if (!bEnable && m_pObject.GetPtr())
		m_pObject->GetPhysics()->EnableAllCollision(bEnable);

	if (m_pObject.GetPtr() && m_pObject->m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_pObject->m_physicsRep->GetRigidBodies();
		unsigned int nBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < nBodies; i++)
		{
			rigidBodies[i]->SetMotionType(bKeyframe ? physics::TRigidBodyProps::Keyframed : physics::TRigidBodyProps::Dynamic);
			if ((bEnable && bKeyframe) || !bEnable)
			{
				rigidBodies[i]->SetWorldTransform(m_pObject->Mtx_GetWorld());
				if (!bKeyframe)
				{
					rigidBodies[i]->SetLinearVelocity(TVector::ZERO);
					rigidBodies[i]->SetAngularVelocity(TVector::ZERO);
				}
			}
		}
	}

	if (bEnable && m_pObject.GetPtr())
		m_pObject->GetPhysics()->EnableAllCollision(bEnable);
}

void IInvestigationFocusState_Inspect::MoveObjectToScreen() // FUNCTION: SHH 0x10e697d0
{
	if (!m_pObject)
		return;

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_pObject.GetPtr());
	if (pWeapon)
	{
		TIDString tidGlow = TIDStringLiteral("Glow");
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->TriggerInspectionWeapon(pWeapon, tidGlow);
	}
	else
	{
		TGMMeshSpec* pMeshSpec;
		TGMMesh* pMesh;
		m_pObject->Mesh_Get(pMeshSpec, pMesh);
		if (!pMesh)
			return;
		if (!pMeshSpec)
			return;

		IStandard->base.pIF->pRes->BeginStreamGroup(pMesh->m_pModel.GetResourceBase()->m_streamGroup);
		static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->TriggerInspectionMesh(pMeshSpec->m_file.GetFile(REMOVE_EXT));
		IStandard->base.pIF->pRes->EndStreamGroup();
	}

	ResetRotation();
	m_XRotCur = m_XInitialRot;
	m_YRotCur = m_YInitialRot;
	m_XRotTarget = m_XInitialRot;
	m_YRotTarget = m_YInitialRot;

	if (pWeapon)
	{
		TArray<TWeaponComponentBase*> dComs;
		pWeapon->GetComponents("SHVInfo", dComs);
		if (dComs.Length() != 0)
		{
			TWeaponComponentSHVInfo* pInfo = rtti_cast<TWeaponComponentSHVInfo>(dComs[0]);
			if (pInfo)
			{
				m_fObjectDistance = pInfo->GetInspectionDepth();
				m_XRotCur = pInfo->GetInspectionXRotation();
				m_XRotTarget = m_XRotCur;
				m_YRotCur = pInfo->GetInspectionYRotation();
				m_YRotTarget = m_YRotCur;
			}
		}
		if (!pWeapon->IsHeld())
			pWeapon->BeginAction(WEAPON_ACTION_STOP_HEAD_TRACKING, 0);
	}

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshOrientation((int)m_XRotCur, (int)m_YRotCur, 0);
	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshDepth(m_fObjectDistance);
	SetCollision(false, true, false);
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

void IInvestigationFocusState_Inspect::UpdateObjectRotation(float elapsed) // FUNCTION: SHH 0x10e69c90
{
	if (!m_pObject)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	float x = 0.0f;
	float y = 0.0f;

	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		x = TGO::GetControl(0x4d, 0xff);
		y = TGO::GetControl(0x4e, 0xff);
		m_YRotRate = x * 160.0;
		m_XRotRate = y * 90.0;
	}
	else
	{
		if (m_bUIMode)
		{
			x = TGO::GetControl(0x13, 0xff);
			y = TGO::GetControl(0x14, 0xff);
		}
		else
		{
			x = TGO::GetControl(2, 0xff) + TGO::GetControl(3, 0xff);
			y = TGO::GetControl(0, 0xff) + TGO::GetControl(1, 0xff);
		}

		if (MAbs(x) < 0.2)
			x = 0.0f;
		if (x > 0.8)
			x = 1.0f;
		if (x < -0.8)
			x = -1.0f;

		if (MAbs(y) < 0.2)
			y = 0.0f;
		if (y > 0.8)
			y = 1.0f;
		if (y < -0.8)
			y = -1.0f;

		if (MAbs(x) > 0.001f)
			m_YRotRate += x * 11.25 * elapsed;
		else
			m_YRotRate = Smooth(m_YRotRate, 0.0f, m_RotYVel, 0.5f, elapsed);

		if (MAbs(y) > 0.001f)
			m_XRotRate += y * 11.25 * elapsed;
		else
			m_XRotRate = Smooth(m_XRotRate, 0.0f, m_RotXVel, 0.5f, elapsed);
	}

	m_XRotRate = MathRange(-6.0f, m_XRotRate, 6.0f);
	m_YRotRate = MathRange(-6.0f, m_YRotRate, 6.0f);

	m_XRotCur += m_XRotRate;
	m_YRotCur += m_YRotRate;

	static_cast<_UI::ISilentHillUIManager*>(_UI::ISilentHillUIManager::GetSingleton())->SetInspectionMeshOrientation((int)m_XRotCur, (int)m_YRotCur, 0);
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

void IInvestigationFocusState_Inspect::TakeItem() // FUNCTION: SHH 0x10e6a3f0
{
	if (m_pObject.GetPtr())
	{
		m_pObject->Ghost();
		IPickup* pPickup = rtti_cast<IPickup>(m_pObject.GetPtr());
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPickup && pPlayer)
		{
			pPickup->SetCanPickup(true);
			pPlayer->Inventory()->Pack(pPickup);
			SetObject(0);
		}
		if (!m_bOutsideOfInvestigation)
			SendAllTriggers();
	}
}
