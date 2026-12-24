#include "SHV_IInvestigationFocusState_Move.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "SHV_IInvestigationFocus.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GHavokPhysics/HavokCollisionSystem.h"
#include "../../SrcCore/GHavokPhysics/HavokRigidBody.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"








// Starts with the standard "move" prompt, no target and a movement time of 0.78 seconds.
IInvestigationFocusState_Move::IInvestigationFocusState_Move() // FUNCTION: SHH 0x10e6abb0
	: m_pTargetFP(0), m_fMovementTime(0.78f), m_movementSound(""), m_eState(MOVE_WAITING_FOR_ACTION),
	  m_targetmat(true), m_fTweenTime(0.0f)
{
	m_dSuccessTriggerList.Clear();
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_MOVE");
}
// Loads the movement sound when the game itself runs, and warns if that fails.
void IInvestigationFocusState_Move::Init() // FUNCTION: SHH 0x10e6ad30
{
	if (TGO::RunningEngine() && !m_movementSound.IsEmpty())
	{
		if (!m_SndMovement.Init(m_movementSound))
			Warning(WARNING_Programming, TString("movement Sound Failed Init"));
	}
}
// Exposes the prompt, the item, the target focus point, movement time, sound and triggers to the editor.
void IInvestigationFocusState_Move::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e6ae70
{
	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Move Item");


	pProp = pDef->Prop_AddIDStr("TID Invitation to Move", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to this movement point.  This better make sense for offering to move an item here.");

	pProp = pDef->Prop_AddInstPtr("Item to Move", m_pObject, 0);
	pProp->SetHelpText("Item that is attached here.");

	pProp = pDef->Prop_AddInstPtr("Move target", m_pTargetFP, 0);
	pProp->SetHelpText("Focus point that the item will move to.  Also attaches to it when movement is done.");

	pProp = pDef->Prop_AddFlt("Movement time", m_fMovementTime, 0, 0.0f, 1e38f);
	pProp->SetHelpText("Amount of time it takes the item to get to the target focus point");

	pProp = pDef->Prop_AddInstPtrList("Move success activate focus points", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to activate upon the items arrival at its movement target.");

	pProp = pDef->Prop_AddInstPtrList("Move success deactivate focus points", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("List of focus points to deactivate upon the items arrival at its movement target.");

	pProp = pDef->Prop_AddInstPtrList("Move Success Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers when the attached item is moved to the target focus point.");

	pProp = pDef->Prop_AddStr("Move Sound", m_movementSound, 0);
	pProp->SetHelpText("Generic sound triggered with initial movement.");



}
// Also saves or loads the step that the movement has reached.
bool IInvestigationFocusState_Move::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e6b030
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	if (aArchive.IsReading())
	{
		unsigned char state;
		aArchive << state;
		m_eState = static_cast<TMoveStateEnum>(state);
	}
	else
	{
		unsigned char state = static_cast<unsigned char>(m_eState);
		aArchive << state;
	}
	return aArchive.errorMessage == 0;
}
// Also draws a red link to the focus point that the item will move to.
void IInvestigationFocusState_Move::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e6b0b0
{
	IInvestigationFocusState::SlayEd_QueryDrawInfo(dList);

	dList.Add(new TInstRenderDataLink(m_pFP, m_pTargetFP.GetPtr(), TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}

// Starts the delay that comes before the movement.
void IInvestigationFocusState_Move::StartState() // FUNCTION: SHH 0x10e6b250
{
	NextState(INPUT_NONE);
}
// Moves on to the next step and restarts the delay. The last step, "done", is final.
void IInvestigationFocusState_Move::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6b270
{
	TMoveStateEnum eNextState = m_eState;
	switch (m_eState)
	{
	case MOVE_WAITING_FOR_ACTION:
		eNextState = MOVE_DELAY_ACTION;
		break;
	case MOVE_DELAY_ACTION:
		eNextState = MOVE_START_MOVE;
		break;
	case MOVE_START_MOVE:
		eNextState = MOVE_MOVING_ITEM;
		break;
	case MOVE_MOVING_ITEM:
		eNextState = MOVE_DONE_MOVING_ITEM;
		break;
	}



	m_eState = eNextState;
	m_fDelayTimer = m_fActionDelay;
}
// Finishes a running movement at once and cancels one that has not begun. Always returns false.
bool IInvestigationFocusState_Move::ProcessInterrupt() // FUNCTION: SHH 0x10e6b300
{
	switch (m_eState)
	{
	case MOVE_WAITING_FOR_ACTION:
		break;
	case MOVE_DELAY_ACTION:
		m_eState = MOVE_DONE_MOVING_ITEM;
		break;
	case MOVE_START_MOVE:
		m_eState = MOVE_DONE_MOVING_ITEM;
		break;
	case MOVE_MOVING_ITEM:
		TweenToTarget(m_fTweenTime);
		m_eState = MOVE_DONE_MOVING_ITEM;
		break;
	}
	return false;
}
// Waits for the delay, starts the movement and advances it until the item has arrived.
void IInvestigationFocusState_Move::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e6b380
{
	bool bContinue = true;
	if (input == INPUT_INTERRUPT)
		bContinue = ProcessInterrupt();

	if (bContinue)
	{
		switch (m_eState)
		{
		case MOVE_WAITING_FOR_ACTION:
			break;

		case MOVE_DELAY_ACTION:
			if (m_fDelayTimer == 0.0)
				m_fDelayTimer = m_fActionDelay;
			m_fDelayTimer -= elapsed;
			if (m_fDelayTimer <= 0.0)
			{
				m_fDelayTimer = 0.0f;
				NextState(INPUT_NONE);
			}
			break;

		case MOVE_START_MOVE:
			StartMoveToTarget();
			NextState(INPUT_NONE);
			break;

		case MOVE_MOVING_ITEM:
			if (!TweenToTarget(elapsed))
				NextState(INPUT_NONE);
			break;
		}
	}
}








// Returns true once the item has arrived or the movement was cancelled.
bool IInvestigationFocusState_Move::IsDone() // FUNCTION: SHH 0x10e6b4a0
{
	return m_eState == MOVE_DONE_MOVING_ITEM;
}
// Moves the item on towards its target. On arrival, attaches it there, sends the triggers and returns false.
bool IInvestigationFocusState_Move::TweenToTarget(float elapsed) // FUNCTION: SHH 0x10e6b4c0
{
	if (!m_pObject)
		return false;

	bool bResult = true;
	TMatrix4 newmat = m_pObject->Mtx_GetWorld();

	if (m_fTweenTime <= elapsed)
	{
		newmat.rl = m_targetmat.rl;
		m_fTweenTime = 0.0f;
		m_pFP->Deactivate();
		if (m_pTargetFP.GetPtr())
		{
			m_pTargetFP->AttachItem(m_pObject);
			m_pFP = m_pTargetFP.GetPtr();
		}
		SendAllTriggers();
		bResult = false;
	}
	else
	{
		float fRatio = elapsed / m_fTweenTime;
		if (fRatio > 1.0)
			fRatio = 1.0f;

		newmat.rl += (m_targetmat.rl - newmat.rl) * fRatio;
		m_fTweenTime -= elapsed;
	}

	m_pObject->Mtx_SetWorld(newmat, true);
	if (m_SndMovement.IsValid())
		m_SndMovement.Set3DPosition(newmat);

	return bResult;
}
// Starts the movement to the target focus point: freezes the item's physics and plays the sound.
void IInvestigationFocusState_Move::StartMoveToTarget() // FUNCTION: SHH 0x10e6b8d0
{
	if (!m_pTargetFP || !m_pObject)
		return;

	m_targetmat = m_pTargetFP->Mtx_GetWorld();
	m_fTweenTime = m_fMovementTime;

	if (m_pObject->m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_pObject->m_physicsRep->GetRigidBodies();
		unsigned int nBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < nBodies; i++)
			rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
	}

	if (m_SndMovement.IsValid())
	{
		m_SndMovement.Set3DPosition(m_targetmat);
		m_SndMovement.Play();
	}
}
// Takes every input except the action button, although none of it has an effect here.
bool IInvestigationFocusState_Move::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6ba30
{
	if (input == INPUT_ACTION)
		return false;
	return true;
}

// Always returns false: none of the inputs this state takes for itself can start the movement.
bool IInvestigationFocusState_Move::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e6ba50
{
	return false;
}

// FUNCTION: SHH 0x10e6be10 ??$Prop_AddInstPtr@UIInvestigationFocusPoint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@G@Z
