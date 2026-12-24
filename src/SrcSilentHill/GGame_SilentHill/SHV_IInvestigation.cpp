#include "RenderAPI.h"
#include <standard\TPropertySystem.h>
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRtti.h"
#include "ICameraControl.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "SHV_IAlex.h"
#include "StdMathTrig.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "SHV_Swarm.h"
#include "TInstRenderData.h"
#include <float.h>
#include "../../SrcCore/GMesh/GMAttachment.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "Geometry/rndModel.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "SHV_CamComInvestigation.h"
#undef GetObject
TIDString IInvestigation::m_idsScriptFn_Start = TIDStringLiteral("InvestigationActivate"); /* GLOBAL: SHH 0x11deebec */ TSList<IInvestigation*> IInvestigation::s_m_dActiveInvestigations;
bool IInvestigation::m_bShowRig = false; // GLOBAL: SHH 0x11deebe8
struct TRTTI;
// include: c:\slayer\PC\Slayer

INSTANCE_IMPLEMENT(IInvestigation, ITriggerBound) // FUNCTION: SHH 0x10e51ce0 // FUNCTION: SHH 0x10e51cf0 // FUNCTION: SHH 0x10e51d00 // FUNCTION: SHH 0x10e51d10 // FUNCTION: SHH 0x10e51d20




























// Returns the investigation that has been active the longest, or null if none is active.
IInvestigation* IInvestigation::GetActiveInvestigation() // FUNCTION: SHH 0x10e51d60
{
	TNodeS_<IInvestigation*>* pHead = s_m_dActiveInvestigations.GetHead();
	if (!pHead)
		return 0;
	return pHead->item;
}

// Adds the investigation to the end of the active list, unless it is already there.
void IInvestigation::SetActiveInvestigation(IInvestigation* pInvestigation) // FUNCTION: SHH 0x10e51d80
{
	if (!s_m_dActiveInvestigations.Contains(pInvestigation))
		s_m_dActiveInvestigations.PushBack(pInvestigation);
}
// Takes the investigation off the active list.
void IInvestigation::RemoveActiveInvestigation(IInvestigation* pInvestigation) // FUNCTION: SHH 0x10e51de0
{
	s_m_dActiveInvestigations.Remove(pInvestigation);
}






























// Starts switched off. The bound can be triggered any number of times and ends the investigation when the
// player leaves it. By default the flashlight is off during the investigation. The pose switches and the 12
// degree focus angle have no effect: no code looks at the pose to limit Alex, and because the camera view is
// fixed, the first active focus point is picked without a look at the aim.
IInvestigation::IInvestigation() // FUNCTION: SHH 0x10e51e00
	: m_eState(INVESTIGATION_STATE_OFF)
	, m_bInterrupted(false)
	, m_highlightedAction(IInvestigationFocusPoint::TYPE_NONE)
	, m_lastHighlightedAction(IInvestigationFocusPoint::TYPE_NONE)
	, m_pActiveFocusPoint(0)
	, m_pLastFP(0)
	, m_input(INPUT_NONE)
	, m_idsInvitationMsg(TIDStringLiteral("IDS_INVESTIGATION_INVITE"))
	, m_fFocusAngleCOS(0.0f)
	, m_bPrevFlashlightState(false)
	, m_bFlashlightStateSaved(false)
	, m_fSelectionLockoutTimer(0.0f)
	, m_FocusPointSelectionMode(FP_SELECTION_MODE_LOOK)
	, m_bFixedCameraView(true)
	, m_CurrentIndex(0)
	, m_bTransSeq(false)
	, m_bPlayerPositioned(false)
	, m_bAllowStand(true)
	, m_bAllowCrouch(false)
	, m_bAllowKneel(false)
	, m_fFocusAngle(12.0f)
	, m_nLightBrightness(0)
	, m_nAcceptanceAngle(60)
	, m_PuzzleController(0)
	, m_nCountDown(0)
	, m_pItemQueuedForFP(0)
	, m_pRigMesh(0)
{
	m_RiggingMeshSpec.m_file.SetPath("");
	m_dPointsOfFocus.Clear();
	m_dSurpriseTriggerList.Clear();
	m_dExitTriggerList.Clear();
	m_triggerOnlyOnce = false;
	m_NoTriggerWhenOccupied = false;
	m_untriggerUponExit = true;
	m_timerGroup = 0x10;
}
// Takes itself off the active list and deletes the editor's rig mesh.
IInvestigation::~IInvestigation() // FUNCTION: SHH 0x10e520a0
{
	RemoveActiveInvestigation(this);
	delete m_pRigMesh;
	m_pRigMesh = 0;
}
// Returns true if the active investigation highlights a place for an item and that place is still empty.
bool IInvestigation::CanUseItemNow() // FUNCTION: SHH 0x10e52220
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (!pInvestigation)
		return false;
	if (pInvestigation->m_eState != INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS && pInvestigation->m_eState != INVESTIGATION_STATE_INVITE_TO_ACTION_POINT
		&& pInvestigation->m_eState != INVESTIGATION_STATE_WAIT_FOR_ACTION && pInvestigation->m_eState != INVESTIGATION_STATE_INVITATION_STANDS)
		return false;
	IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
	if (!pFP)
		return false;
	if (pInvestigation->m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE)
		return !pFP->GetState()->HasObjectAttached();
	return false;
}
// Puts an inventory item down at once: on the offered focus point, or on any suitable one when none is offered.
bool IInvestigation::UseItemExternally(IWeapon* pItem) // FUNCTION: SHH 0x10e522d0
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation)
	{
		if (!pInvestigation->IsInvitingToFocusPoint())
		{
			return pInvestigation->UseItemOnAllFP(pItem);
		}
		else
		{
			if (pInvestigation->GetActiveFocusPoint()->GetAction() != IInvestigationFocusPoint::TYPE_PLACE)
				return false;
			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(pInvestigation->GetActiveFocusPoint()->GetState());
			if (pPlaceState->m_pObject.GetPtr())
				return false;
			return pPlaceState->PlaceItemImmediate(pItem);
		}
	}
	return false;
}
// Puts the item on the first empty place, or in M04_SGTown2 on the first place that expects this item.
bool IInvestigation::UseItemOnAllFP(IWeapon* pItem) // FUNCTION: SHH 0x10e523e0
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		if (m_dPointsOfFocus[i]->GetAction() == IInvestigationFocusPoint::TYPE_PLACE)
		{
			TString mapName;
			TGO::Map_QueryName(mapName);
			int nLevel = 0;
			if (StrICmp(*mapName, "M13_Church") == 0)
				nLevel = 13;
			else if (StrICmp(*mapName, "M04_SGTown2") == 0)
				nLevel = 4;

			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(m_dPointsOfFocus.At(i)->GetState());
			switch (nLevel)
			{
			case 4:
				if (pPlaceState->ExpectedItem(pItem))
				{
					return pPlaceState->PlaceItemImmediate(pItem);
				}
				break;
			default:
				if (!pPlaceState->HasObjectAttached())
				{
					return pPlaceState->PlaceItemImmediate(pItem);
				}
				break;
			}
		}
	}
	return false;
}
// Queues an item for the focus point, or places it now if the point's action is running. False if neither.
bool IInvestigation::UseItem(IWeapon* pItem) // FUNCTION: SHH 0x10e526a0
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation && !pInvestigation->m_pItemQueuedForFP)
	{
		IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
		if (pFP)
		{
			if (CanUseItemNow() && pInvestigation->CharWithinAcceptableAngle())
			{
				if (pInvestigation->m_eState == INVESTIGATION_STATE_INVITATION_STANDS || (pInvestigation->m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS && !pInvestigation->m_pItemQueuedForFP))
				{
					pInvestigation->QueueItemForFP(pItem);
					return true;
				}
				return PlaceItem(pItem);
			}
		}
		else if (pInvestigation->FindActiveFocusPoint(false))
		{
			pFP = pInvestigation->GetActiveFocusPoint();
			if (pFP && pFP->GetAction() == IInvestigationFocusPoint::TYPE_PLACE && CanUseItemNow())
			{
				return UseItem(pItem);
			}
			else if (pInvestigation->PreInvitationActive() && pInvestigation->CharWithinAcceptableAngle())
			{
				pInvestigation->QueueItemForFP(pItem);
				return true;
			}
			else if (pInvestigation->InvitationActive() && pInvestigation->CharWithinAcceptableAngle())
			{
				pInvestigation->QueueItemForFP(pItem);
				return true;
			}
		}
	}
	return false;
}











// Puts the item on the active focus point. Returns false if the point is not waiting for an item, the player
// faces the wrong way or the item does not belong there.
bool IInvestigation::PlaceItem(IWeapon* pItem) // FUNCTION: SHH 0x10e52810
{
	IInvestigation* pInvestigation = GetActiveInvestigation();
	if (pInvestigation && !pInvestigation->m_pItemQueuedForFP)
	{
		IInvestigationFocusPoint* pFP = pInvestigation->GetActiveFocusPoint();
		ASSERT(pFP);
		if (CanUseItemNow() && pInvestigation->CharWithinAcceptableAngle())
		{
			IInvestigationFocusState_Place* pPlaceState = static_cast<IInvestigationFocusState_Place*>(pFP->GetState());
			bool bPlaced = pPlaceState->PlaceItem(pItem);
			if (!bPlaced && pInvestigation->m_pItemQueuedForFP)
			{
				pInvestigation->m_eState = INVESTIGATION_STATE_PERFORM_ACTION;
				ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
				if (pPlayer)
				{
					pInvestigation->m_pItemQueuedForFP->SetOwner(0);
					pPlayer->Inventory()->Pack(pInvestigation->m_pItemQueuedForFP);
				}
				pInvestigation->m_pItemQueuedForFP = 0;
			}
			return bPlaced;
		}
	}
	return false;
}



















// Links the focus points to this investigation and adds a box that keeps loose physics objects out of the area.
// In the editor it also loads the rig mesh; a missing mesh only gives a warning.
bool IInvestigation::Init() // FUNCTION: SHH 0x10e52990
{
	Mem_PushCategory("IInvestigation", MEMORYGROUP_LEVEL_DESIGN);
	if (TGO::RunningEditor() && StrLen(m_RiggingMeshSpec.m_file.GetFilePath(KEEP_EXT)))
	{
		m_pRigMesh = new TGMMesh();
		if (!m_pRigMesh->Load(m_RiggingMeshSpec))
		{
			Warning(WARNING_LevelDesign, TString("IInvestigation could not load specified mesh '%s'", m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT)));
			delete m_pRigMesh;
			m_pRigMesh = 0;
		}
	}
	TMatrix4 saveMatrix(Mtx_GetWorld());
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
		m_dPointsOfFocus.At(i)->SetInvestigationObject(this);
	if (ITriggerBound::Init())
	{
		Mtx_SetWorld(saveMatrix, true);
		Mem_PopCategory("IInvestigation");
		BoundDescriptor PreventDynamicsInterferenceBound;
		PreventDynamicsInterferenceBound.m_matrix.Set(Mtx_GetWorld());
		PreventDynamicsInterferenceBound.m_physclass = PHYSICS_CLASS_DYNAMICS_ONLY;
		PreventDynamicsInterferenceBound.m_boundType = 1;
		PreventDynamicsInterferenceBound.m_boundShape = 2;
		PreventDynamicsInterferenceBound.m_length = 54.0f;
		PreventDynamicsInterferenceBound.CreateBounds(this);
		return true;
	}
	Mem_PopCategory("IInvestigation");
	return false;
}














// Adds nothing to the base object's data.
void IInvestigation::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e52e60
{
	IObject::Serialize(aArchive);
}
// Also brings the sequence names in the animation controllers up to date.
void IInvestigation::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10e52e80
{
	for (int i = 0; i < m_dSequences.Length(); ++i)
		m_dSequences.At(i).m_controller.Serialize();
	IObject::SerializeProperties(aArchive);
}

// Exposes focus points, triggers, poses, flashlight, angles, prompt, animations and puzzle to the editor.
void IInvestigation::Prop_Serialize() // FUNCTION: SHH 0x10e52ee0
{
	ITriggerBound::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProp;
	pProp = pDef->Prop_AddInstPtrList("Focus Points", m_dPointsOfFocus, 100, 0);
	pProp->SetHelpText("List of focus points involved in this Investigation Area.");
	pProp->nSlayEdPropType = 2;
	pProp = pDef->Prop_AddFlt("Focus Angle", m_fFocusAngle, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Make this angle smaller to require the camera to face the focus points more before the action is availbable.");
	pProp = pDef->Prop_AddInstPtrList("Trigger Surpise", m_dSurpriseTriggerList, 256, 0);
	pProp->SetHelpText("List of objects to trigger for a surprise.  Sent just as investigation is entered.");
	pProp = pDef->Prop_AddInstPtrList("Exit Triggers", m_dExitTriggerList, 256, 0);
	pProp->SetHelpText("List of object to trigger when this investigation is exited");
	pProp = pDef->Prop_AddBool("Stand", m_bAllowStand, 0);
	pProp->SetHelpText("Is Alex allowed to stand during this investigation.");
	pProp = pDef->Prop_AddBool("Crouch", m_bAllowCrouch, 0);
	pProp->SetHelpText("Is Alex allowed to crouch during this investigation.");
	pProp = pDef->Prop_AddBool("Kneel", m_bAllowKneel, 0);
	pProp->SetHelpText("Is Alex allowed to kneel during this investigation.");
	pProp = pDef->Prop_AddInt("Flashlight Brightness", m_nLightBrightness, 0, 0, 100);
	pProp->SetHelpText("Integer value: 0 means the flashlight is off.  100 means fully on flashlight.");
	pProp = pDef->Prop_AddInt("Acceptance Angle", m_nAcceptanceAngle, 0, 0, 180);
	pProp->SetHelpText("The character must be in the investigation bound and facing less that this integer angle before investigation will be offered.  0 to 180, angle is both right and left from investigation facing.  180 means any direction is acceptable. greater than 90 is facing away.");
	pProp = pDef->Prop_AddIDStr("TID Normal Invitation", m_idsInvitationMsg, 0);
	pProp->SetHelpText("TIDString tag for invitation to enter this investigation.");
	pProp = pDef->Prop_AddMesh("Setup Rig", m_RiggingMeshSpec.m_file.GetPath(), m_RiggingMeshSpec, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("Alignment Rigging for setup");
	pProp = pDef->Prop_AddGrpList_("Animations", m_dSequences, 256, 0, __FILE__, __LINE__);
	pProp->SetHelpText("Add each animation sequences that you want to use for this investigation");
	pProp = pDef->Prop_AddInstPtr("Puzzle Controller", m_PuzzleController, 0);
	pProp->SetHelpText("Puzzle Controller if there are any focus points that are for a puzzle.");
	pProp->nSlayEdPropType = 2;
	m_triggerOnlyOnce = false;
	m_NoTriggerWhenOccupied = false;
	m_untriggerUponExit = true;
}




static const double DEGREES_TO_RADIANS = 0.017453292f;
// Prepares the focus angle, puts the rig mesh (editor only) in the scene and sleeps until it is triggered.
void IInvestigation::InitInLevel() // FUNCTION: SHH 0x10e53200
{
	m_pItemQueuedForFP = 0;
	m_fSelectionLockoutTimer = 0.0f;
	m_fFocusAngleCOS = MCos(static_cast<float>(m_fFocusAngle * DEGREES_TO_RADIANS));

	if (m_pRigMesh && m_pRigMesh->m_pModel != 0)
	{
		m_pRigMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
		m_pRigMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
		float fAlpha = 0.0f;
		if (m_bShowRig)
			fAlpha = 0.5f;
	}

	DeactivateTick();
}

// On an interrupt, goes back to the invitation or leaves first person. Returns true if there was one.
bool IInvestigation::HandleInterrupt() // FUNCTION: SHH 0x10e53340
{
	bool bInterrupt = false;
	if (m_input == INPUT_INTERRUPT)
		bInterrupt = true;

	if (bInterrupt)
	{
		switch (m_eState)
		{
		case INVESTIGATION_STATE_SURPRISE:
			break;
		case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_INVITATION_EXIT:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
			break;
		case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
			m_eState = INVESTIGATION_STATE_INVITATION_STANDS;
			break;
		case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_FP_CONSUME_ACTION:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		case INVESTIGATION_STATE_PERFORM_ACTION:
			m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			break;
		}
	}
	return bInterrupt;
}




























// Returns the state that follows the current one, depending on the last input and on the puzzle controller. The
// caller has to switch to it. A queued item is dropped from the queue when it leads to an action.
IInvestigation::TInvestigationStateEnum IInvestigation::NextState() // FUNCTION: SHH 0x10e53470
{
	TInvestigationStateEnum eNext = m_eState;
	switch (m_eState)
	{
	case INVESTIGATION_STATE_OFF:
		eNext = INVESTIGATION_STATE_INVITE;
		break;
	case INVESTIGATION_STATE_INVITE:
		eNext = INVESTIGATION_STATE_INVITATION_STANDS;
		break;
	case INVESTIGATION_STATE_INVITATION_STANDS:
		if (m_input == INPUT_ACTION)
			eNext = INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION;
		break;
	case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
		if (m_input == INPUT_INTERRUPT)
			eNext = INVESTIGATION_STATE_INVITATION_STANDS;
		else
			eNext = INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION;
		break;
	case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
		eNext = INVESTIGATION_STATE_INVITATION_EXIT;
		break;
	case INVESTIGATION_STATE_INVITATION_EXIT:
		eNext = INVESTIGATION_STATE_BEGIN_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_SURPRISE:
		eNext = INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
		eNext = INVESTIGATION_STATE_BEGIN_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
		if (m_PuzzleController && m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_PuzzleController && m_PuzzleController->DoesThisInputCauseAction(m_input))
				eNext = INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION;
		}
		else if (m_input == INPUT_BACK)
			eNext = INVESTIGATION_STATE_END_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
		eNext = INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS;
		break;
	case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
		if (m_pItemQueuedForFP)
		{
			eNext = INVESTIGATION_STATE_PERFORM_ACTION;
			m_pItemQueuedForFP = 0;
			break;
		}
		if (m_input == INPUT_NONE)
			break;
		if (m_PuzzleController && !m_PuzzleController->IsSolved() && m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_PuzzleController->DoesThisInputCauseAction(m_input))
				eNext = INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION;
		}
		else if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsThisInputConsumed(m_input))
		{
			if (GetActiveFocusPoint()->DoesThisInputActivateThisFocusPoint())
				eNext = INVESTIGATION_STATE_PERFORM_ACTION;
		}
		else if (m_input == INPUT_ACTION)
			eNext = INVESTIGATION_STATE_PERFORM_ACTION;
		else if (m_input == INPUT_BACK)
			eNext = INVESTIGATION_STATE_END_FIRST_PERSON;
		break;
	case INVESTIGATION_STATE_FP_CONSUME_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_ACTION;
		break;
	case INVESTIGATION_STATE_PERFORM_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_ACTION;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_ACTION:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION:
		eNext = INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION;
		break;
	case INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION:
		eNext = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
		break;
	case INVESTIGATION_STATE_END_FIRST_PERSON:
		eNext = INVESTIGATION_STATE_INVITE;
		break;
	}
	return eNext;
}
































// Adds this to the active investigations and starts to offer it, taking down an invitation that is still up. If
// it was waiting for an action, it looks for focus points again and goes on with the next animation, if any. An
// investigation that has ended starts over if it has active focus points.
void IInvestigation::HasBeenTriggered() // FUNCTION: SHH 0x10e53810
{
	SetActiveInvestigation(this);
	if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
	{
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		m_eState = INVESTIGATION_STATE_OFF;
	}
	if (NumActiveFocusPoints() > 0 && m_eState == INVESTIGATION_STATE_EXIT)
		m_eState = INVESTIGATION_STATE_OFF;

	m_input = INPUT_NONE;
	TInvestigationStateEnum ePrevState = m_eState;
	m_eState = NextState();
	if (ePrevState == INVESTIGATION_STATE_WAIT_FOR_ACTION && m_eState == INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS && GetSequenceIndex(m_CurrentIndex + 1) != -1)
	{
		m_CurrentIndex++;
		m_bTransSeq = true;
	}
	ActivateTick();
}








// Ends the investigation: removes the prompt, gives the camera, the flashlight and the player's position back
// and stops ticking.
void IInvestigation::HasBeenUnTriggered() // FUNCTION: SHH 0x10e53900
{
	RemoveActiveInvestigation(this);
	Character_ClearInvestigationBound();
	RemoveInvitation();
	m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;

	if (m_eState != INVESTIGATION_STATE_EXIT)
	{
		RestoreCamera();
		StopFlashlight();
	}

	m_eState = INVESTIGATION_STATE_OFF;
	DeactivateTick();
	Character_EndTween();
}


// Runs the investigation while it is the active one. A cutscene ends it once the player has entered, and the
// player's death ends it at any time. Both also ghost it, but only the cutscene fires the exit triggers.
void IInvestigation::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e53970
{
	TScopeTimer st_IInvestigation_Tick(__FILE__, __LINE__, "IInvestigation_Tick");
	if (CurrentlyActive() && !InvitingOrOff() && TGO::Cine_IsCutsceneRunning())
	{
		DisableAllFocusPoints();
		Character_EndTween();
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		StopFlashlight();
		RestoreCamera();
		SendExitTriggers();
		Character_StartHeadTracking();
		Ghost();
		m_eState = INVESTIGATION_STATE_EXIT;
	}
	else if (CurrentlyActive() && TGO::GetPlayer()->IsDeathInitiated())
	{
		DisableAllFocusPoints();
		Character_EndTween();
		m_InvitationMgr.RemoveAll();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		StopFlashlight();
		RestoreCamera();
		Character_StartHeadTracking();
		Ghost();
		m_eState = INVESTIGATION_STATE_EXIT;
	}

	if (m_fSelectionLockoutTimer > 0.0f)
		m_fSelectionLockoutTimer -= params.elapsed;
	else
		m_fSelectionLockoutTimer = 0.0f;

	ITrigger::Tick(params);
	CheckForCharacterNotTouchingBound();
	if (!m_bAllowStand && !m_bAllowCrouch)
		m_bAllowStand = true;

	if (GetActiveInvestigation() == this && m_eState != INVESTIGATION_STATE_OFF)
		ProcessState(params.elapsed);

	if (GetActiveFocusPoint())
		GetActiveFocusPoint()->HighlightFocusPoint();
}
// Draws the rig, a facing arrow and links to focus points, triggers and puzzle controller in the editor.
void IInvestigation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e53c60
{
	if (*m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT))
	{
		TInstRenderDataMesh* pMesh = new TInstRenderDataMesh(m_RiggingMeshSpec.m_file.GetPath(), m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT), false, 0);
		if (!m_RiggingMeshSpec.m_baseMeshName.IsEmpty())
			pMesh->subName = m_RiggingMeshSpec.m_baseMeshName;
		dList.Add(pMesh);
	}

	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dPointsOfFocus[i].GetPtr(), g_colorBlue, true, 1.0f, false));
	}

	for (unsigned int i = 0; i < (unsigned int)m_dSurpriseTriggerList.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dSurpriseTriggerList[i], g_colorRed, true, 1.0f, false));
	}

	for (unsigned int i = 0; i < (unsigned int)m_dExitTriggerList.Length(); ++i)
	{
		dList.Add(new TInstRenderDataLink(this, m_dExitTriggerList[i], TRGB(0.8f, 0.8f, 0.0f), true, 1.0f, false));
	}

	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zPos));
	dList.Add(new TInstRenderDataLink(this, m_PuzzleController, g_colorBlack, true, 1.0f, false));

	for (int i = 0; i < m_dSequences.Length(); ++i)
	{
		m_dSequences[i].m_controller.Update();
	}

	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_PuzzleController.GetPtr())
	{
		m_PuzzleController.GetPtr()->SetInvestigationObject(this);
		m_PuzzleController.GetPtr()->SetFocusPoints(m_dPointsOfFocus);
	}
}
// Hides the investigation exactly like the base object.
void IInvestigation::Ghost() // FUNCTION: SHH 0x10e54900
{
	IObject::Ghost();
}
// Shows it again. If it was asleep, it wakes up and is offered at once to a player inside the bound.
void IInvestigation::UnGhost() // FUNCTION: SHH 0x10e54920
{
	if (Ghosted())
		IObject::UnGhost();

	if (!(managerFlags & MANAGERFLAG_UNK8))
	{
		ActivateTick();

		IObject* pPlayer = TGO::GetPlayer();
		bool bInBound = false;

		for (int i = 0; i < pPlayer->m_dTouching.Length(); i++)
		{
			TOverlapData& overlap = pPlayer->m_dTouching.At(i);
			if (overlap.objectId == id)
				bInBound = true;
		}

		if (bInBound)
		{
			SetActiveInvestigation(this);
			m_eState = INVESTIGATION_STATE_INVITE;
		}
	}
}inline bool IInvestigation::Camera_IsTweenDone() { return true; }
// Makes the investigation tick every frame.
void IInvestigation::ActivateTick() // FUNCTION: SHH 0x10e549e0
{
	SetManagerFlags(managerFlags | 8);
}
// Stops the investigation's ticks.
void IInvestigation::DeactivateTick() // FUNCTION: SHH 0x10e54a00
{
	SetManagerFlags(managerFlags & ~8);
}




































































// Returns true if the active focus point is not the one that was active before.
inline bool IInvestigation::ActiveFPHasChanged() { return m_pLastFP != m_pActiveFocusPoint; }
inline void IInvestigation::AcceptNewFP() { m_pLastFP = m_pActiveFocusPoint; m_lastHighlightedAction = m_pActiveFocusPoint->GetAction(); }
// Runs the states of the investigation until one has to wait for the next tick, then forgets the input.
void IInvestigation::ProcessState(float elapsed) // FUNCTION: SHH 0x10e54a20
{
	bool bDone = false;
	if (CheckForExternalActions())
	{
		if (GetActiveFocusPoint())
		{
			GetActiveFocusPoint()->RemoveAllMessages();
			GetActiveFocusPoint()->Deactivate();
		}
		RemoveInvitation();
		m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
		m_eState = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
	}

	m_bInterrupted |= HandleInterrupt();

	while (!bDone)
	{
		if (m_pItemQueuedForFP)
		{
			if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
			{
				m_eState = INVESTIGATION_STATE_ITEM_PLACED_EXTERNALLY;
				m_nCountDown = 5;
			}
			if (m_eState == INVESTIGATION_STATE_INVITE)
			{
				PlayerInput_Action();
			}
			else if (m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
			{
				IWeapon* pItem = m_pItemQueuedForFP;
				m_pItemQueuedForFP = 0;
				bool bPlaced = PlaceItem(pItem);
				m_pItemQueuedForFP = pItem;
				if (!bPlaced)
				{
					ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
					if (pPlayer)
					{
						m_pItemQueuedForFP->SetOwner(0);
						pPlayer->Inventory()->Pack(m_pItemQueuedForFP);
					}
				}
			}
		}

		switch (m_eState)
		{
		case INVESTIGATION_STATE_INVITE:
			if (CharacterStatePreventsEntry())
			{
				bDone = true;
				break;
			}
			m_bInterrupted = false;
			m_highlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			SetNewActiveFP(0);
			if (!CharWithinAcceptableAngle())
			{
				bDone = true;
				break;
			}
			if (FindActiveFocusPoint(false))
			{
				DisplayInvitation(INVITE_TO_INVESTIGATE);
				Character_SetInvestigationBound(this);
				Character_InformOfInvitation();
				m_eState = NextState();
			}
			else
			{
				m_eState = INVESTIGATION_STATE_EXIT;
			}
			break;

		case INVESTIGATION_STATE_ITEM_PLACED_EXTERNALLY:
			--m_nCountDown;
			if (m_nCountDown != 0)
				break;
			{
				ICharacter* pPlayer = (ICharacter*)TGO::GetPlayer();
				if (pPlayer->m_script)
					pPlayer->m_script->SwitchState(9, true);
				m_eState = INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION;
			}
			break;

		case INVESTIGATION_STATE_INVITATION_STANDS:
			if (!CharWithinAcceptableAngle())
			{
				RemoveInvitation();
				m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
				Character_SetInvestigationBound(0);
				Character_ClearInvestigationBound();
				m_eState = INVESTIGATION_STATE_INVITE;
				bDone = false;
			}
			else
			{
				m_eState = NextState();
				if (m_eState == INVESTIGATION_STATE_INVITATION_STANDS)
					bDone = true;
				else
					bDone = false;
			}
			break;

		case INVESTIGATION_STATE_BEGIN_MOVING_PLAYER_INTO_POSITION:
			Character_BeginTween();
			Character_StopHeadTracking();
			SetInputLockoutTimer();
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_MOVE_PLAYER_INTO_POSITION:
			m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_INVITATION_EXIT:
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			if (m_dSurpriseTriggerList.Length() != 0)
				m_eState = INVESTIGATION_STATE_SURPRISE;
			else
				m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_SURPRISE:
			SendSurpriseTriggers();
			m_eState = NextState();
			bDone = false;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_SURPRISE_END:
			bDone = true;
			break;

		case INVESTIGATION_STATE_BEGIN_FIRST_PERSON:
			StartFirstPersonCamera();
			StartFlashlight();
			WakeAllFocusPoints();
			m_eState = NextState();
			bDone = true;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_FIRST_PERSON:
			bDone = true;
			{
				ICameraControl* pInvCam = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
				TCameraControlComponentBase* pCamCom = pInvCam->FindComponent(0x24); // R36: unused local kept by /Od
				m_eState = NextState();
				if (m_PuzzleController.GetPtr())
					m_PuzzleController.GetPtr()->Start();
			}
			break;

		case INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS:
			bDone = true;
			if (Camera_IsTweenDone())
			{
				if (FindActiveFocusPoint(!m_bFixedCameraView))
				{
					if (m_input != INPUT_NONE && m_input != INPUT_ACTION)
					{
						m_eState = NextState();
					}
					else if (m_highlightedAction != IInvestigationFocusPoint::TYPE_NONE)
					{
						m_eState = INVESTIGATION_STATE_INVITE_TO_ACTION_POINT;
						bDone = false;
					}
				}
				else
				{
					m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
				}
			}
			break;

		case INVESTIGATION_STATE_INVITE_TO_ACTION_POINT:
			if (ActiveFPHasChanged())
			{
				if (m_pLastFP)
				{
					m_pLastFP->RemoveAllMessages();
					RemoveInvitation();
				}
				AcceptNewFP();
				bDone = false;
			}
			bDone = false;
			DisplayInvitation(INVITE_TO_ACTION);
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS:
			bDone = true;
			if (m_PuzzleController.GetPtr())
				m_PuzzleController.GetPtr()->Tick();
			if (FindActiveFocusPoint(!m_bFixedCameraView))
			{
				if (m_highlightedAction == IInvestigationFocusPoint::TYPE_NONE)
				{
					RemoveInvitation();
					m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
					m_eState = INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS;
				}
				else
				{
					if (m_lastHighlightedAction != m_highlightedAction || m_pLastFP != m_pActiveFocusPoint)
					{
						if (m_pLastFP)
							RemoveInvitation();
						AcceptNewFP();
						bDone = false;
						m_eState = INVESTIGATION_STATE_INVITE_TO_ACTION_POINT;
						break;
					}
					m_eState = NextState();
					if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
						static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) &&
						m_highlightedAction != IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER)
					{
						_UI::IUIManager::Instance()->EnableCursor();
					}
					if (m_eState == INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION)
						bDone = false;
				}
			}
			else
			{
				m_eState = INVESTIGATION_STATE_END_FIRST_PERSON;
			}
			break;

		case INVESTIGATION_STATE_PERFORM_ACTION:
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			if (PerformAction())
				m_eState = NextState();
			else
				m_eState = INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS;
			break;

		case INVESTIGATION_STATE_WAIT_FOR_ACTION:
			bDone = true;
			if (!m_pActiveFocusPoint->IsPreformingAction())
			{
				HideInactiveInvitations();
				m_eState = NextState();
			}
			break;

		case INVESTIGATION_STATE_PERFORM_PUZZLE_CONTROLLER_ACTION:
			if (m_PuzzleController.GetPtr())
				m_PuzzleController.GetPtr()->ActionStart();
			m_eState = NextState();
			break;

		case INVESTIGATION_STATE_WAIT_FOR_PUZZLE_CONTROLLER_ACTION:
			bDone = true;
			if (m_PuzzleController.GetPtr())
			{
				if (!m_PuzzleController.GetPtr()->ActionTick(elapsed))
					m_eState = NextState();
			}
			else
			{
				m_eState = NextState();
			}
			break;

		case INVESTIGATION_STATE_END_FIRST_PERSON:
			Character_EndTween();
			RemoveInvitation();
			m_lastHighlightedAction = IInvestigationFocusPoint::TYPE_NONE;
			StopFlashlight();
			RestoreCamera();
			SendExitTriggers();
			Character_StartHeadTracking();
			if (FindActiveFocusPoint(false))
				m_eState = NextState();
			else
				m_eState = INVESTIGATION_STATE_EXIT;
			break;

		case INVESTIGATION_STATE_EXIT:
			bDone = true;
			Character_EndTween();
			HasBeenUnTriggered();
			SleepAllFocusPoints();
			if (Ghosted())
				DeactivateTick();
			break;

		default:
			bDone = true;
			break;
		}

		if (m_pItemQueuedForFP)
			bDone = true;
	}

	m_input = INPUT_NONE;
}
// Returns true if the player faces the same way as the investigation, to within the acceptance angle.
bool IInvestigation::CharWithinAcceptableAngle() // FUNCTION: SHH 0x10e55440
{
	IObject* pPlayer = TGO::GetPlayer();

	float angle = MACos(pPlayer->Mtx_GetWorld().rz ^ Mtx_GetWorld().rz) * static_cast<float>(180.0 / 3.14159265358979323846);
	if (angle < m_nAcceptanceAngle)
		return true;

	return false;
}
// Runs the player's "InvestigationActivate" script, but no character script knows it, so nothing happens.
void IInvestigation::Character_InformOfInvitation() // FUNCTION: SHH 0x10e554b0
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());
	pChar->ExecuteScript(m_idsScriptFn_Start, 0.0f, 0);
}
// Tells Alex which investigation he can enter; null for none.
void IInvestigation::Character_SetInvestigationBound(IInvestigation* ptr) // FUNCTION: SHH 0x10e554e0
{
	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());
	pAlex->SetInvestigationBound(ptr);
}
// Makes Alex forget this investigation. Another one that he has been told about stays.
void IInvestigation::Character_ClearInvestigationBound() // FUNCTION: SHH 0x10e55510
{
	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());
	if (pAlex->GetInvestigationBound() == this)
		pAlex->SetInvestigationBound(0);
}
// Blocks the player's head tracking and runs the script that remembers the item in his hand.
void IInvestigation::Character_StopHeadTracking() // FUNCTION: SHH 0x10e55550
{
	IAlex* pChar = static_cast<IAlex*>(TGO::GetPlayer());

	pChar->m_headtrackmgr.GetController_BlockAllTargeting().Block();

	pChar->ExecuteScript(TIDString("Investigation_SaveHeldItem"), 0.0f, 0);
}
// Allows head tracking again and runs the script that gives the player his held item back.
void IInvestigation::Character_StartHeadTracking() // FUNCTION: SHH 0x10e555d0
{
	IAlex* pChar = static_cast<IAlex*>(TGO::GetPlayer());

	pChar->m_headtrackmgr.GetController_BlockAllTargeting().Unblock();
	pChar->ExecuteScript(TIDString("Investigation_RestoreOriginalHeldItem"), 0.0f, 0);


}
// Moves the player to the investigation's position at once, without a tween, and remembers where he stood.
void IInvestigation::Character_BeginTween() // FUNCTION: SHH 0x10e55650
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	m_SavePlayerMtx = pChar->Mtx_GetWorld();
	TMatrix4 DstMtx(Mtx_GetWorld());

	pChar->SetRigidBodiesKeyframed(true);

	pChar->Teleport(DstMtx, true, false, false, true, false, false);


	m_bPlayerPositioned = true;
}
// Teleports the player back to where he stood before the investigation, if it had moved him.
void IInvestigation::Character_EndTween() // FUNCTION: SHH 0x10e556e0
{
	if (!m_bPlayerPositioned)


		return;

	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	pChar->SetRigidBodiesKeyframed(false);
	pChar->Teleport(m_SavePlayerMtx, true, false, true, true, false, false);

	pChar->m_bStrickToGround = true;

	m_bPlayerPositioned = false;
}
// Makes this the active focus point (null for none) and remembers the one before it.
void IInvestigation::SetNewActiveFP(IInvestigationFocusPoint* pNewFP) // FUNCTION: SHH 0x10e55750
{
	m_pLastFP = m_pActiveFocusPoint;
	if (!m_pActiveFocusPoint)
		m_highlightedAction = IInvestigationFocusPoint::TYPE_NONE;
	m_pActiveFocusPoint = pNewFP;
}
// Takes over the active focus point's action. Returns true if it differs from the last highlighted one.
bool IInvestigation::UpdateActiveFPAction() // FUNCTION: SHH 0x10e557a0
{
	IInvestigationFocusPoint::TIPActionEnum eSavedLastAction = m_lastHighlightedAction;
	m_lastHighlightedAction = m_highlightedAction;
	if (m_pActiveFocusPoint)
		m_highlightedAction = m_pActiveFocusPoint->GetAction();
	return m_highlightedAction != eSavedLastAction;
}
// Picks the focus point nearest to the aim, or the first one. True if any is active, even if none was picked.
bool IInvestigation::FindActiveFocusPoint(bool bSelectClosestToCamera) // FUNCTION: SHH 0x10e55810
{
	if (m_FocusPointSelectionMode != FP_SELECTION_MODE_LOOK)
	{
		IInvestigationFocusPoint* pNewFP = 0;
		if (HasActiveFocusPoint())
		{
			if (!UpdateActiveFPAction())
				return true;
		}
		else
		{
			TArray<IInvestigationFocusPoint*> active;
			GetActiveFocusPoints(active);
			if (active.Length() != 0)
			{
				if (bSelectClosestToCamera)
					pNewFP = GetNearestToCameraAim(active);
				else
					pNewFP = active.At(0);
			}
			SetNewActiveFP(pNewFP);
		}
		UpdateActiveFPAction();
		return m_pActiveFocusPoint != 0;
	}

	TArray<IInvestigationFocusPoint*> active;
	IInvestigationFocusPoint* pNewFP = 0;
	if (GetActiveFocusPoints(active) > 0)
	{
		if (!InvitingOrOff())
		{
			if (bSelectClosestToCamera)
				pNewFP = GetNearestToCameraAim(active);
			else
				pNewFP = active.At(0);
		}
		SetNewActiveFP(pNewFP);
		UpdateActiveFPAction();
		return true;
	}
	SetNewActiveFP(pNewFP);
	return false;
}
// Records the action button. Ignored while an item is queued or the short input lockout is running.
void IInvestigation::PlayerInput_Action() // FUNCTION: SHH 0x10e55aa0
{
	if (m_pItemQueuedForFP)
		return;
	if (m_fSelectionLockoutTimer > 0.0f)
		return;

	m_input = INPUT_ACTION;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}
// Records the second action button, under the same conditions as the first.
void IInvestigation::PlayerInput_Action2() // FUNCTION: SHH 0x10e55b20
{
	if (m_pItemQueuedForFP)
		return;
	if (m_fSelectionLockoutTimer > 0.0f)
		return;

	m_input = INPUT_ACTION2;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}
// Records the back button. Ignored while an item is queued or the short input lockout is running.
void IInvestigation::PlayerInput_Back() // FUNCTION: SHH 0x10e55ba0
{
	if (m_pItemQueuedForFP)
		return;
	if (m_fSelectionLockoutTimer > 0.0f)
		return;

	m_input = INPUT_BACK;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->PlayerInput(m_input);
}
// Records a left stick direction as the current input, unless an item is queued.
void IInvestigation::PlayerInput_SetLStickInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55c20
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_LSTICK_UP;
		break;
	case DOWN:
		m_input = INPUT_LSTICK_DN;
		break;
	case LEFT:
		m_input = INPUT_LSTICK_LT;
		break;
	case RIGHT:
		m_input = INPUT_LSTICK_RT;
		break;
	}
}
// Records a right stick direction as the current input, unless an item is queued.
void IInvestigation::PlayerInput_SetRStickInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55cb0
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_RSTICK_UP;
		break;
	case DOWN:
		m_input = INPUT_RSTICK_DN;
		break;
	case LEFT:
		m_input = INPUT_RSTICK_LT;
		break;
	case RIGHT:
		m_input = INPUT_RSTICK_RT;
		break;
	}
}
// Records a d-pad direction as the current input, unless an item is queued.
void IInvestigation::PlayerInput_LDPadInputFromDirection(E_DIRECTION dir) // FUNCTION: SHH 0x10e55d40
{
	if (m_pItemQueuedForFP)
		return;
	switch (dir)
	{
	case UP:
		m_input = INPUT_LDPAD_UP;
		break;
	case DOWN:
		m_input = INPUT_LDPAD_DN;
		break;
	case LEFT:
		m_input = INPUT_LDPAD_LT;
		break;
	case RIGHT:
		m_input = INPUT_LDPAD_RT;
		break;
	}
}
// Gives a left stick step to the current puzzle or, in the stick selection modes, moves to another focus point.
void IInvestigation::PlayerInput_LStick(E_DIRECTION dir) // FUNCTION: SHH 0x10e55dd0
{
	if (m_pItemQueuedForFP)
		return;
	if (m_fSelectionLockoutTimer > 0.0 || dir == NONE)
		return;
	PlayerInput_SetLStickInputFromDirection(dir);
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
	{
		if (GetActiveFocusPoint()->IsPuzzle() && GetActiveFocusPoint()->IsThisInputConsumed(m_input))
			GetActiveFocusPoint()->PlayerInput(m_input);
		else if (!m_PuzzleController.GetPtr() || !m_PuzzleController->IsThisInputConsumed(m_input))
		{
			if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_GRID)
				SelectNewFocusBasedOnLocation();
			else if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_DIRECTION)
				SelectNewFocusBasedOnStick();
		}
	}
}
// Only records a right stick step; it does not change the selected focus point.
void IInvestigation::PlayerInput_RStick(E_DIRECTION dir) // FUNCTION: SHH 0x10e55f20
{
	if (m_pItemQueuedForFP)
		return;
	if (m_fSelectionLockoutTimer > 0.0 || dir == NONE)
		return;
	PlayerInput_SetRStickInputFromDirection(dir);
}
// Records a d-pad step and passes it on to a puzzle focus point, even during the input lockout.
void IInvestigation::PlayerInput_DPad(E_DIRECTION dir) // FUNCTION: SHH 0x10e55f70
{
	if (m_pItemQueuedForFP)
		return;

	PlayerInput_LDPadInputFromDirection(dir);


	if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsPuzzle() &&
		(m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS))
		GetActiveFocusPoint()->PlayerInput(m_input);

}
// Interrupts the investigation, along with a focus point action or puzzle that is in progress.
void IInvestigation::SystemInput_Interrupt() // FUNCTION: SHH 0x10e56000
{

	m_input = INPUT_INTERRUPT;
	if (GetActiveFocusPoint() && m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION)
		GetActiveFocusPoint()->SystemInput_Interrupt();

	if (GetActiveFocusPoint() && GetActiveFocusPoint()->IsPuzzle() && (m_eState == INVESTIGATION_STATE_WAIT_FOR_ACTION || m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS))
	{
		GetActiveFocusPoint()->SystemInput_Interrupt();
		if (GetPuzzleController())
			GetPuzzleController()->ProcessInterrupt();
	}
}






































#include "../../SrcCore/GCore/MouseCursor.h"






































































#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"


static const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79;
static const unsigned char COMMAND_MOUSE_RIGHT_CLICK = 80;

static void ExtractDirection(unsigned int input, E_DIRECTION& dir, int shift);
// Selects the closest active focus point in the pressed direction, measured only along that axis.
void IInvestigation::SelectNewFocusBasedOnLocation() // FUNCTION: SHH 0x10e560f0
{
	IInvestigationFocusPoint* pFP = GetActiveFocusPoint();
	IObject* pObj = pFP->GetState()->m_pObject.GetPtr();
	bool bAttach = (pFP->GetState()->m_pAttachTo.GetPtr() != 0);
	TMatrix4 objMtx;
	if (pObj && !bAttach)
	{
		objMtx = Mtx_GetWorld();
		objMtx.rl = pObj->Mtx_GetWorld().rl;
	}
	else if (bAttach)
	{
		pObj = pFP->GetState()->m_pAttachTo.GetPtr();
		TGMAttachment* pAttach = pObj->Attachment_Get(pFP->GetState()->m_idsAttachPntName, false);
		if (pAttach)
		{
			TMatrix4 tmp(pFP->Mtx_GetWorld()); // R36: unused local kept by /Od
			objMtx = pAttach->GetWorld();
		}
		else
		{
			objMtx = pFP->Mtx_GetWorld();
		}
	}
	else
	{
		objMtx = pFP->Mtx_GetWorld();
	}

	TVector vRt(objMtx.rx);
	TVector vUp(objMtx.ry);

	TVector vAxis, vDir, vAxisAbs;
	switch (m_input)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LDPAD_UP:
		vAxis = vUp;
		vDir = vAxis;
		break;
	case INPUT_LSTICK_DN:
	case INPUT_LDPAD_DN:
		vAxis = vUp;
		vDir = vUp * -1.0f;
		break;
	case INPUT_LSTICK_LT:
	case INPUT_LDPAD_LT:
		vAxis = vRt;
		vDir = vRt * -1.0f;
		break;
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_RT:
		vAxis = vRt;
		vDir = vAxis;
		break;
	}

	vAxisAbs = vAxis.Abs();
	TArray<IInvestigationFocusPoint*> dActive;
	GetActiveFocusPoints(dActive);
	int numActive = dActive.Length();
	TArray<TVector> dPos;
	int activeIdx = -1;
	for (int i = 0; i < numActive; ++i)
	{
		if (dActive[i] == GetActiveFocusPoint())
			activeIdx = i;
		dPos.Add(dActive[i]->Mtx_GetPosition() * vAxisAbs);
	}
	if (activeIdx == -1)
		return;

	int bestWrapIdx = -1; // R36: unused local kept by /Od
	int bestIdx = -1;
	TVector vDirMax(10000.0f, 10000.0f, 10000.0f);
	vDirMax *= vDir;
	float fBestWrap = FLT_MAX; // R36: unused local kept by /Od
	float fBestDist = FLT_MAX;
	float fActiveDist = FLT_MAX;
	TVector vActivePos = dPos[activeIdx];
	if (activeIdx != -1)
		fActiveDist = (vDirMax - vActivePos).LengthSquared();

	for (int i = 0; i < numActive; ++i)
	{
		float fDistToMax = (vDirMax - dPos[i]).LengthSquared();
		if (activeIdx != -1 && fDistToMax < fActiveDist)
		{
			float fDistToActive = (vActivePos - dPos[i]).LengthSquared();
			if (fDistToActive < fBestDist)
			{
				fBestDist = fDistToActive;
				bestIdx = i;
			}
		}
	}
	if (bestIdx > -1)
		SelectNewFocus(dActive[bestIdx]);
}



// Decodes a direction from four input bits: right at the given shift, then left, down and up above it. If
// several are set, up wins, then down, then left. Gives NONE if no bit is set.
static void ExtractDirection(unsigned int input, E_DIRECTION& dir, int shift) // FUNCTION: SHH 0x10e59250 static ExtractDirection
{
	dir = NONE;
	if (input & (1 << (shift + 3)))
		dir = UP;
	else if (input & (1 << (shift + 2)))
		dir = DOWN;
	else if (input & (1 << (shift + 1)))
		dir = LEFT;
	else if (input & (1 << shift))
		dir = RIGHT;
}
// Selects the closest active focus point that lies further in the direction the sticks point to.
void IInvestigation::SelectNewFocusBasedOnStick() // FUNCTION: SHH 0x10e56df0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TVector vStick(pPlayer->pState->pLocals->replicatedControls.ctrlX, pPlayer->pState->pLocals->replicatedControls.ctrlZ, 0.0f);
	if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_GRID || m_FocusPointSelectionMode == FP_SELECTION_MODE_LEFT_STICK_DIRECTION)
	{
		vStick.x = MathAbs(vStick.x) > MathAbs(pPlayer->pState->pLocals->replicatedControls.ctrlCameraX) ? vStick.x : pPlayer->pState->pLocals->replicatedControls.ctrlCameraX;
		vStick.y = MathAbs(vStick.y) > MathAbs(pPlayer->pState->pLocals->replicatedControls.ctrlCameraY) ? vStick.y : pPlayer->pState->pLocals->replicatedControls.ctrlCameraY;
		if (MathAbs(vStick.x) < 0.05f && MathAbs(vStick.y) < 0.05f)
		{
			switch (m_input)
			{
			case INPUT_LSTICK_RT:
				vStick.x = 1.0f;
				break;
			case INPUT_LSTICK_LT:
				vStick.x = -1.0f;
				break;
			case INPUT_LSTICK_UP:
				vStick.y = 1.0f;
				break;
			case INPUT_LSTICK_DN:
				vStick.y = -1.0f;
				break;
			}
		}
	}

	IInvestigationFocusPoint* pFP = GetActiveFocusPoint();
	IObject* pObj = pFP->GetState()->m_pObject.GetPtr();
	bool bAttach = (pFP->GetState()->m_pAttachTo.GetPtr() != 0);
	TMatrix4 objMtx;
	if (pObj && !bAttach)
	{
		objMtx = Mtx_GetWorld();
		objMtx.rl = pObj->Mtx_GetWorld().rl;
	}
	else if (bAttach)
	{
		pObj = pFP->GetState()->m_pAttachTo.GetPtr();
		TGMAttachment* pAttach = pObj->Attachment_Get(pFP->GetState()->m_idsAttachPntName, false);
		if (pAttach)
		{
			TMatrix4 FPMat(pFP->Mtx_GetWorld());
			objMtx = FPMat;
		}
		else
		{
			objMtx = pFP->GetInvestigationObject()->Mtx_GetWorld();
			objMtx = pFP->Mtx_GetWorld();
		}
	}
	else
	{
		objMtx = pFP->GetInvestigationObject()->Mtx_GetWorld();
		objMtx.rl = pFP->Mtx_GetWorld().rl;
	}

	TVector vStickDir;
	Matrix3Transform(&vStickDir, objMtx.Get_Matrix3(), &vStick);
	// R36: vRt, vUp, vAxis, vDir and vAxisAbs are never read here; the block repeats SelectNewFocusBasedOnLocation.
	TVector vRt(objMtx.rx);
	TVector vUp(objMtx.ry);
	TVector vAxis, vDir, vAxisAbs;
	vAxis = vStickDir;
	vDir = vAxis;
	vAxisAbs = vAxis.Abs();

	TArray<IInvestigationFocusPoint*> dActive;
	GetActiveFocusPoints(dActive);
	int numActive = dActive.Length();
	if (numActive == 0)
		return;

	TArray<TVector> dPos;
	int activeIdx = -1;
	TVector vCenter(0.0f, 0.0f, 0.0f);
	for (int i = 0; i < numActive; ++i)
	{
		if (dActive[i] == GetActiveFocusPoint())
			activeIdx = i;
		TVector pos = dActive[i]->Mtx_GetPosition();
		dPos.Add(pos);
		vCenter += pos;
	}
	vCenter /= numActive;

	int bestWrapIdx = -1; // R36: unused local kept by /Od
	int bestIdx = -1;
	TVector vDirMax(100.0f, 100.0f, 100.0f);
	vDirMax *= vStickDir;
	vDirMax += vCenter;
	float fBestWrap = FLT_MAX; // R36: unused local kept by /Od
	float fBestDist = FLT_MAX;
	float fActiveDist = FLT_MAX;
	TVector vActivePos = dPos[activeIdx];
	if (activeIdx != -1)
		fActiveDist = (vDirMax - vActivePos).LengthSquared();

	for (int i = 0; i < numActive; ++i)
	{
		float fDistToMax = (vDirMax - dPos[i]).LengthSquared();
		if (activeIdx != -1 && fDistToMax < fActiveDist)
		{
			float fDistToActive = (vActivePos - dPos[i]).LengthSquared();
			if (fDistToActive < fBestDist)
			{
				fBestDist = fDistToActive;
				bestIdx = i;
			}
		}
	}
	if (bestIdx > -1 && pFP != dActive[bestIdx])
		SelectNewFocus(dActive[bestIdx]);
}

// Selects the first active focus point that is under the mouse cursor, if there is one.
void IInvestigation::SelectNewFocusBasedOnCursor() // FUNCTION: SHH 0x10e57de0
{
	IInvestigationFocusPoint* pCursorFocus = 0;
	TArray<IInvestigationFocusPoint*> dActiveFPs;
	GetActiveFocusPoints(dActiveFPs);
	int numActiveFPs = dActiveFPs.Length();
	for (int i = 0; i < numActiveFPs; ++i)
	{
		IInvestigationFocusPoint* pFP = dActiveFPs.At(i);
		if (pFP->GetAction() == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT)
		{
			if (pFP->GetState()->IsCursorInBounds(i))
			{
				pCursorFocus = pFP;
				break;
			}
		}
		else if (IsCursorInBounds(pFP))
		{
			pCursorFocus = pFP;
			break;
		}
	}
	if (pCursorFocus)
		SelectNewFocus(pCursorFocus);
}
// Switches to another focus point and its action, and ignores most input for the next 0.17 seconds.
void IInvestigation::SelectNewFocus(IInvestigationFocusPoint* pObj) // FUNCTION: SHH 0x10e57ee0
{
	if (m_pActiveFocusPoint == pObj)
		return;
	if (m_pLastFP)
	{
		m_pLastFP = m_pActiveFocusPoint;
		m_lastHighlightedAction = m_pActiveFocusPoint->GetAction();
	}
	m_pActiveFocusPoint = pObj;
	if (m_pActiveFocusPoint)
		m_highlightedAction = m_pActiveFocusPoint->GetAction();
	if (!m_pLastFP)
	{
		m_pLastFP = m_pActiveFocusPoint;
		if (m_pActiveFocusPoint)
			m_lastHighlightedAction = m_pActiveFocusPoint->GetAction();
	}
	SetInputLockoutTimer();
}
// Makes all focus points of the investigation tick.
void IInvestigation::WakeAllFocusPoints() // FUNCTION: SHH 0x10e57fd0
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->WakeUp();
	}
}
// Stops the ticks of all focus points of the investigation.
void IInvestigation::SleepAllFocusPoints() // FUNCTION: SHH 0x10e58040
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->Sleep();
	}
}
// Deactivates all focus points, so that none of them can be selected.
void IInvestigation::DisableAllFocusPoints() // FUNCTION: SHH 0x10e580b0
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		pFP->Deactivate();
	}
}
// Returns what the active focus point lets the player do, or TYPE_NONE without a focus point.
IInvestigationFocusPoint::TIPActionEnum IInvestigation::GetActiveFocusPointAction() // FUNCTION: SHH 0x10e58120
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		return pFocusPoint->GetAction();
	return IInvestigationFocusPoint::TYPE_NONE;
}
// Returns true while an inspect, place, wire, digit lock or block slider action is starting.
bool IInvestigation::IsGrabInitiated() // FUNCTION: SHH 0x10e58160
{
	if (m_eState == INVESTIGATION_STATE_PERFORM_ACTION)
	{
		int i = 0; // Original quirk: the grab check leaves this index unused.
	}

	bool bGrab = false;
	bGrab = m_eState == INVESTIGATION_STATE_PERFORM_ACTION &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_INSPECT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER);
	return bGrab;
}
// Returns true when an inspect, place, wire, digit lock or block slider action is about to be offered again.
bool IInvestigation::IsGrabDone() // FUNCTION: SHH 0x10e581f0
{
	bool bGrabDone = false; // The original writes this initial value before assigning the result.
	bGrabDone = m_eState == INVESTIGATION_STATE_INVITE_TO_ACTION_POINT &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_INSPECT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PLACE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_BLOCK_SLIDER);
	return bGrabDone;
}
// Returns true while a take or move action is starting.
bool IInvestigation::IsSwipeInitiated() // FUNCTION: SHH 0x10e58270
{
	return m_eState == INVESTIGATION_STATE_PERFORM_ACTION &&
		(m_highlightedAction == IInvestigationFocusPoint::TYPE_TAKE ||
		 m_highlightedAction == IInvestigationFocusPoint::TYPE_MOVE);
}
// Triggers every object on the surprise list; it can contain the investigation itself.
void IInvestigation::SendSurpriseTriggers() // FUNCTION: SHH 0x10e582c0
{
	for (int i = 0; i < m_dSurpriseTriggerList.Length(); ++i)
	{
		if (m_dSurpriseTriggerList.At(i).GetPtr() == this)
			Trigger();
		else
			SendTrigger(m_dSurpriseTriggerList.At(i).GetPtr(), false);
	}
}
// Triggers every object on the exit list; it can contain the investigation itself.
void IInvestigation::SendExitTriggers() // FUNCTION: SHH 0x10e58370
{
	for (int i = 0; i < m_dExitTriggerList.Length(); ++i)
	{
		if (m_dExitTriggerList.At(i).GetPtr() == this)
			Trigger();
		else
			SendTrigger(m_dExitTriggerList.At(i).GetPtr(), false);
	}
}
// Does nothing.
void IInvestigation::HideInactiveInvitations() // FUNCTION: SHH 0x10e58420
{
}
// Does nothing.
void IInvestigation::HideAllInvitations() // FUNCTION: SHH 0x10e58430
{
}
// Shows the prompt of the whole investigation or of the active focus point, until it is removed.
void IInvestigation::DisplayInvitation(IInvestigation::TInvestigationMessageEnum eMsg) // FUNCTION: SHH 0x10e58440
{
	switch (eMsg)
	{
	case INVITE_TO_INVESTIGATE:
		m_InvitationMgr.Push(m_idsInvitationMsg, 0.0f);
		break;
	case INVITE_TO_ACTION:
		m_InvitationMgr.Push(*GetActiveFocusPoint()->GetInvitationTID(), 0.0f);
		break;
	}


}
// Takes the newest prompt off the screen.
void IInvestigation::RemoveInvitation() // FUNCTION: SHH 0x10e58500
{
	m_InvitationMgr.Pop();
}
// Switches the investigation camera off.
void IInvestigation::RestoreCamera() // FUNCTION: SHH 0x10e58520
{
	TGO::GetCameraManager()->UnTriggerDefaultCamera("Investigation");
}
// Switches to the investigation camera.
void IInvestigation::StartFirstPersonCamera() // FUNCTION: SHH 0x10e58540
{
	// The original looks up the camera before triggering it by name.
	ICameraControl* pCamera = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TGO::GetCameraManager()->TriggerDefaultCamera("Investigation", false, true);
}
// Saves the flashlight's state and sets the investigation's own brightness; 0 turns it off.
void IInvestigation::StartFlashlight() // FUNCTION: SHH 0x10e58580
{
	if (m_bFlashlightStateSaved)
		return;

	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());

	m_bPrevFlashlightState = TFlashlight::m_bOn;
	TFlashlightProperties* pLightProps = pAlex->m_LightFlashlight.GetProperties();
	m_SavedLightProps = *pLightProps;

	if (m_nLightBrightness > 0 && !m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = true;
		pAlex->m_LightFlashlight.SnapInterpToTarget();
	}
	else if (m_nLightBrightness == 0 && m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = false;
	}

	if (m_nLightBrightness > 0 && m_nLightBrightness <= 100)
	{
		pLightProps->m_rgbColor *= static_cast<float>(m_nLightBrightness) * 0.01;
		pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}
	m_bFlashlightStateSaved = true;
}
// Puts the flashlight back to the state and color that StartFlashlight saved.
void IInvestigation::StopFlashlight() // FUNCTION: SHH 0x10e58690
{
	if (!m_bFlashlightStateSaved)
		return;

	IAlex* pAlex = static_cast<IAlex*>(TGO::GetPlayer());

	if (m_nLightBrightness > 0 && m_nLightBrightness <= 100)
	{
		TFlashlightProperties* pProps = pAlex->m_LightFlashlight.GetProperties();
		*pProps = m_SavedLightProps;
		pAlex->m_LightFlashlight.UpdateProjectorProperties();
	}

	if (m_nLightBrightness > 0 && !m_bPrevFlashlightState)
		TFlashlight::m_bOn = false;
	else if (m_bPrevFlashlightState)
	{
		TFlashlight::m_bOn = true;
		pAlex->m_LightFlashlight.SnapInterpToTarget();
	}
	m_bFlashlightStateSaved = false;
}
// Counts the focus points that are active.
unsigned int IInvestigation::NumActiveFocusPoints() // FUNCTION: SHH 0x10e58760
{
	unsigned int nCount = 0;
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus.At(i).GetPtr();
		if (pFP->IsActive())
			++nCount;
	}
	return nCount;
}
// Appends the active focus points to the array and returns how many it added.
unsigned int IInvestigation::GetActiveFocusPoints(TArray<IInvestigationFocusPoint *>& active) // FUNCTION: SHH 0x10e587e0
{
	unsigned int nActive = 0;

	for (int i = 0; i < m_dPointsOfFocus.Length(); i++)
	{
		IInvestigationFocusPoint* pFP = m_dPointsOfFocus[i];
		if (pFP->IsActive())
		{
			unsigned int nPrev = active.Length();
			active.Add(pFP);
			if (nPrev != active.Length())
				nActive++;
		}
	}

	return nActive;
}
// Returns the focus point closest to the camera's line of sight, or null if none is close enough to it.
IInvestigationFocusPoint* IInvestigation::GetNearestToCameraAim(TArray<IInvestigationFocusPoint *>& active) // FUNCTION: SHH 0x10e58890
{
	enum { INVESTIGATION_COMPONENT_ID = 0x24 };
	ICameraControl* pDefaultCamera = TGO::GetCameraManager()->FindDefaultCamera("Investigation");
	TCamComInvestigation* pInvestigationCam = static_cast<TCamComInvestigation*>(pDefaultCamera->FindComponent(INVESTIGATION_COMPONENT_ID));
	TVector vCameraSource = pInvestigationCam->GetAimSource();
	TVector vCameraFocus = pInvestigationCam->GetAimFocus();
	TVector vCameraDir = vCameraFocus - vCameraSource;
	vCameraDir.Normalize();
// FUNCTION: SHH 0x10e5c9b0 ??_E?$TArray@UTInvestigationAnimationEvent@@@@UAEPAXI@Z
	IInvestigationFocusPoint* pNearest = 0;
	float fBestDot = FLT_MIN;
	for (int i = 0; i < active.Length(); ++i)
	{
		TVector vToFocus = active[i]->Mtx_GetPosition() - vCameraSource;
		vToFocus.Normalize();
		float fDot = vToFocus ^ vCameraDir;
		if (fDot > fBestDot)
		{
			pNearest = active.At(i);
			fBestDot = fDot;
		}
	}
	if (m_FocusPointSelectionMode == FP_SELECTION_MODE_LOOK && fBestDot < m_fFocusAngleCOS)
		pNearest = 0;
	return pNearest;
}
// Starts the active focus point's action. Returns false if there is none or it is already running.
bool IInvestigation::PerformAction() // FUNCTION: SHH 0x10e58a00
{
	if (GetActiveFocusPoint() && !GetActiveFocusPoint()->IsPerformingAction())
	{
		GetActiveFocusPoint()->PerformAction();
		return true;
	}
	return false;
}
// Asks the active focus point about changes from outside. No kind of focus point reports any, so it is false.
bool IInvestigation::CheckForExternalActions() // FUNCTION: SHH 0x10e58a60
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		return GetActiveFocusPoint()->CheckForExternalActions();
	return false;
}
// Always returns true and sets the input to "interrupt", because it assigns instead of comparing.
bool IInvestigation::CheckForInterruption() // FUNCTION: SHH 0x10e58aa0
{
	// Original quirk: assignment instead of comparison.
	if (m_input = INPUT_INTERRUPT)
		return true;
	return false;
}
// Ends the investigation if the player has left the bound while it was offered or waited for a focus point.
void IInvestigation::CheckForCharacterNotTouchingBound() // FUNCTION: SHH 0x10e58ad0
{
	IObject* pPlayer = TGO::GetPlayer();
	bool bFound = false;

	for (int i = 0; i < pPlayer->m_dTouching.Length(); i++)
	{
		TOverlapData& overlap = pPlayer->m_dTouching.At(i);
		if (overlap.objectId == id)
			bFound = true;
	}



	if (!bFound && (m_eState == INVESTIGATION_STATE_INVITATION_STANDS || m_eState == INVESTIGATION_STATE_LOOK_FOR_ACTION_POINTS) && !s_m_dActiveInvestigations.IsEmpty())
	{
		HasBeenUnTriggered();
	}

}
// Returns the player's script sequence for the given investigation animation, or -1 if there is none.
short IInvestigation::GetSequenceIndex(int index) // FUNCTION: SHH 0x10e58b80
{
	ICharacter* pChar = static_cast<ICharacter*>(TGO::GetPlayer());

	if (m_dSequences.Length() == 0 || index >= m_dSequences.Length())
		return -1;

	return pChar->m_script->FindSequenceIndex(m_dSequences[index].m_controller.GetSequence().GetBufPtr());
}
// Returns how many ticks the given investigation animation tweens in, or 0 if there is no such animation.
int IInvestigation::GetSequenceTweenTicks(int index) // FUNCTION: SHH 0x10e58c50
{
	// Original quirk: unused local pChar kept under /Od.
	ICharacter* pChar = (ICharacter*)TGO::GetPlayer();
	if (m_dSequences.Length() == 0 || index >= m_dSequences.Length())
		return 0;
	return (int)m_dSequences[index].m_TweenValue;
}
// Changes how many ticks the given investigation animation tweens in.
void IInvestigation::SetSequenceTweenTicks(int index, int tween) // FUNCTION: SHH 0x10e58cb0
{
	// Original quirk: unused local pChar kept under /Od.
	ICharacter* pChar = (ICharacter*)TGO::GetPlayer();
	if (m_dSequences.Length() == 0)
		return;
	m_dSequences.At(index).m_TweenValue = (float)tween;
}
// Sets whether take actions pick up the item; others ignore it. An item bound for the hand is taken anyway.
void IInvestigation::SetPerformAction(bool bPerformAction) // FUNCTION: SHH 0x10e58d10
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); ++i)
	{
		m_dPointsOfFocus.At(i).GetPtr()->SetPerformAction(bPerformAction);
	}
}
// Turns mouse, stick and d-pad input into investigation input, and switches the focus point selection mode.
void IInvestigation::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10e58d90
{
	switch (MessageId)
	{
	case SCRIPT_MESSAGE_INVESTIGATION_EVENT_INPUT:
		if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(IStandard->base.pIF->pDynamicParams->inputstream, COMMAND_MOUSE_LEFT_CLICK, false, 0);
			if (m_pActiveFocusPoint && m_pActiveFocusPoint->GetID() == 0x350e && state.m_Info.m_FirstOn)
			{
				if (static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsInBounds(TRectangle(839.0f, 366.0f, 46.0f, 75.0f)))
					PlayerInput_Action();
			}
			if (state.m_Info.m_FirstOn && (IsCursorInBounds(m_pActiveFocusPoint) || m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_WIRE_SWAP || m_highlightedAction == IInvestigationFocusPoint::TYPE_PUZZLE_LOCK_DIGIT))
				PlayerInput_Action();
			else if (TGO::GetButton(COMMAND_MOUSE_RIGHT_CLICK, 0xff, false))
				PlayerInput_Action2();
			else if (TGO::GetButton(0x31, 0xff, false))
				PlayerInput_Back();

			if (!state.m_Info.m_on && m_eState == INVESTIGATION_STATE_INVITATION_TO_ACTION_POINT_STANDS)
				SelectNewFocusBasedOnCursor();

			if (state.m_Info.m_on && !state.m_Info.m_FirstOn && m_highlightedAction != IInvestigationFocusPoint::TYPE_TAKE && m_highlightedAction != IInvestigationFocusPoint::TYPE_PLACE)
			{
				float dragX, dragY;
				static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorDrag(dragX, dragY);
				E_DIRECTION dir = NONE;
				if (dragX > 0.008f)
				{
					dir = RIGHT;
					dragX -= 0.008f;
				}
				else if (dragX < -0.008f)
				{
					dir = LEFT;
					dragX += 0.008f;
				}
				else if (dragY > 0.008f * (9.0f / 16.0f))
				{
					dir = DOWN;
					dragY -= 0.008f * (9.0f / 16.0f);
				}
				else if (dragY < -(0.008f * (9.0f / 16.0f)))
				{
					dir = UP;
					dragY += 0.008f * (9.0f / 16.0f);
				}
				if (dir != NONE)
				{
					PlayerInput_LStick(dir);
					static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->SetCursorDrag(dragX, dragY);
				}
			}
		}
		else
		{
			TDualUlongMessage* pMsg = static_cast<TDualUlongMessage*>(pScriptMessage);
			if (pMsg)
			{
				E_DIRECTION LStickDir = NONE;
				E_DIRECTION RStickDir = NONE;
				E_DIRECTION DPadDir = NONE;
				unsigned int LStickAndDPad = (pMsg->m_Value1 & 0xf0) | (pMsg->m_Value2 & 0xf0);
				unsigned int RStickInput = (pMsg->m_Value1 & 0xf) << 4;
				E_DIRECTION LStickAndDPadDir = NONE;
				ExtractDirection(pMsg->m_Value1, LStickDir, 4);
				ExtractDirection(pMsg->m_Value1, RStickDir, 0);
				ExtractDirection(pMsg->m_Value2, DPadDir, 4);
				ExtractDirection(LStickAndDPad, LStickAndDPadDir, 4);
				switch (m_FocusPointSelectionMode)
				{
				case FP_SELECTION_MODE_LOOK:
					if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				case FP_SELECTION_MODE_LEFT_STICK_GRID:
				case FP_SELECTION_MODE_LEFT_STICK_DIRECTION:
					LStickAndDPad |= RStickInput;
					ExtractDirection(LStickAndDPad, LStickAndDPadDir, 4);
					if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				case FP_SELECTION_MODE_RIGHT_STICK:
					if (RStickDir != NONE)
						PlayerInput_RStick(RStickDir);
					else if (LStickAndDPadDir != NONE)
						PlayerInput_LStick(LStickAndDPadDir);
					break;
				}
			}
		}
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_GRID:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_LEFT_STICK_GRID;
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_LT_STICK_DIR:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_LEFT_STICK_DIRECTION;
		break;
	case SCRIPT_MESSAGE_INVESTIGATION_UNLOCK_FP_MODE_RT_STICK:
		m_FocusPointSelectionMode = FP_SELECTION_MODE_RIGHT_STICK;
		break;
	}
}
// Adds a focus point and passes the new list on to the puzzle controller, if there is one.
void IInvestigation::AddFocusPoint(IInvestigationFocusPoint* pFP) // FUNCTION: SHH 0x10e592d0
{
	m_dPointsOfFocus.Add(pFP);
	if (GetPuzzleController())
	{
		GetPuzzleController()->SetFocusPoints(m_dPointsOfFocus);
	}
}
// Sets the delay in seconds before the active point's inspect, move, take or keypad action. Others have none.
void IInvestigation::SetActionDelay(float actionDelay) // FUNCTION: SHH 0x10e593a0
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		GetActiveFocusPoint()->SetActionDelay(actionDelay);
}
// Sets the exit delay of the active focus point, in seconds.
void IInvestigation::SetExitDelay(float exitDelay) // FUNCTION: SHH 0x10e593e0
{
	IInvestigationFocusPoint* pFocusPoint = GetActiveFocusPoint();
	if (pFocusPoint)
		GetActiveFocusPoint()->SetExitDelay(exitDelay);
}
// Preloads the model of the setup rig, if one is chosen.
void IInvestigation::PreCache() // FUNCTION: SHH 0x10e59420
{


	if (StrLen(m_RiggingMeshSpec.m_file.GetFile(REMOVE_EXT)))
	{

		TFileName lockName;
		m_RiggingMeshSpec.GetResourceLockName(lockName);
		StdGetInterface()->base.pIF->pRes->PreCache(lockName, RESOURCETYPE_MODEL, 0);
	}
}
// Returns true if swarm creatures cling to the player or he is attacking, blocking, grabbing or being hit.
bool IInvestigation::CharacterStatePreventsEntry() // FUNCTION: SHH 0x10e594c0
{
	ICharacterSilentHill* pChar = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pChar)
	{
		if (pChar->GetSwarmAttachmentManager()->IsAnyAttachmentPointOccupied())
			return true;
		TBitField<96> categories;
		categories.Set(_sqcat_attack); categories.Set(_sqcat_reaction);
		categories.Set(_sqcat_grab); categories.Set(_sqcat_grabreact);
		categories.Set(_sqcat_block); categories.Set(_sqcat_counter);
		if (pChar->m_script->CurSequence_IsCategories(categories, 0))
			return true;
	}
	return false;
}
// Hides the items that are attached to the focus points.
void IInvestigation::GhostAllPlacedItems() // FUNCTION: SHH 0x10e59570
{
	for (int i = 0; i < m_dPointsOfFocus.Length(); i++)
		if (m_dPointsOfFocus.At(i)->GetState()->HasObjectAttached())
			m_dPointsOfFocus.At(i)->GetState()->GetObject()->Ghost();
}

// Returns true if the mouse cursor is over the focus point's item, or over the area a puzzle gives for it.
bool IInvestigation::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e59650
{
	bool bInBounds = false;
	if (m_PuzzleController)
	{
		if (m_PuzzleController->IsCursorInBounds(pFocusPoint))
			bInBounds = true;
	}
	else
	{
		TGMMesh* pMesh = 0;
		if (pFocusPoint->GetState()->HasObjectAttached())
			pMesh = pFocusPoint->GetState()->m_pObject->Mesh();
		else if (pFocusPoint->GetState()->m_dAdditionalHighlightObjects.Length() > 0)
			pMesh = pFocusPoint->GetState()->m_dAdditionalHighlightObjects[0]->Mesh();

		if (pMesh)
		{
			TBoundBox bounds;
			pMesh->GetLocalBounds(0, bounds);
			bounds.m_vMin = pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
			bounds.m_vMax = pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
			TVector2 min;
			TVector2 max;
			IInvestigationPuzzleController::ConvertToScreenBounds(bounds, min, max);
			float x, y;
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
			if (x >= min.x && x < max.x && y >= min.y && y < max.y)
				bInBounds = true;
		}
	}
	return bInBounds;
}
// Offers only Alex's "Alex_Investigation_Enter_" animations and tweens over 12 ticks.
TInvestigationAnimationEvent::TInvestigationAnimationEvent() : m_TweenValue(12.0f), m_LimitToChar("Alex") // FUNCTION: SHH 0x10e59ae0
{
	m_controller.LimitToSpecificCharacter(*m_LimitToChar);
	m_controller.LimitToSpecificAnimations("Alex_Investigation_Enter_");
}
// Exposes the animation and its tween time to the editor.
void TInvestigationAnimationEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e59b80
{
	m_controller.Prop_SerializeSequenceController(pScriptDef, "Animation", "m_controller");
	pScriptDef->Prop_AddFlt("Tween", m_TweenValue, 0, -1e38f, 1e38f);
}


















































































































































































































































































































































































#include "Geometry/rndModel.h"






































































































































































































































































































































































#include <float.h>
#include "../../SrcCore/GMesh/GMAttachment.h"

// FUNCTION: SHH 0x10e5bb90 ?GetTypeInfo@IInvestigation@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e5bbc0 ?IsTypeOf@IInvestigation@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e5bc60 ?GetParentTypeInfo@IInvestigation@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e5bc90 ?GetTypeName@IInvestigation@@UAEPBDXZ
// FUNCTION: SHH 0x10e5bcb0 ?IsEditorType@IInvestigation@@UBE_NXZ
// FUNCTION: SHH 0x10e5bcf0 ??_GIInvestigation@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5f170 ?CreateInstance@?$TScriptDefTemplate@UIInvestigation@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e5f2f0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigation@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e5f320 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigation@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e5f4c0 ??_G?$TScriptDefTemplate@UIInvestigation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5c0b0 ?Remove@?$TSList@PAUIInvestigation@@@@QAE?AUiterator@1@ABQAUIInvestigation@@@Z
// FUNCTION: SHH 0x10e5c130 ?PushBack@?$TSList@PAUIInvestigation@@@@QAEXABQAUIInvestigation@@@Z
// FUNCTION: SHH 0x10e5cca0 ?Remove@?$TSList@PAUIInvestigation@@@@QAE?AUiterator@1@U21@@Z
// FUNCTION: SHH 0x10e5f510 ?Clear@?$TSList@PAUIInvestigation@@@@QAEXXZ
// FUNCTION: SHH 0x10e5c460 ??$Prop_AddInstPtrList@UIInvestigationFocusPoint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@FG@Z
// FUNCTION: SHH 0x10e5c520 ??$Prop_AddInstPtr@UIInvestigationPuzzleController@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIInvestigationPuzzleController@@@@G@Z
// FUNCTION: SHH 0x10e5cf00 ??$Prop_AddGrpList__@UTInvestigationAnimationEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTInvestigationAnimationEvent@@@@FG0H@Z
// FUNCTION: SHH 0x10e5e000 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5f030 ??$Move@PAUTInvestigationAnimationEvent@@PAU1@@opt@@YAXPAUTInvestigationAnimationEvent@@00@Z
// FUNCTION: SHH 0x10e5f0c0 ??$placement_new@UTInvestigationAnimationEvent@@U1@@@YAPAUTInvestigationAnimationEvent@@PAXABU0@@Z
// FUNCTION: SHH 0x10e5d480 ??1TInvestigationAnimationEvent@@QAE@XZ
// FUNCTION: SHH 0x10e5c5e0 ??0?$TArray@PAUIInvestigationFocusPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c660 ??1?$TArray@PAUIInvestigationFocusPoint@@@@UAE@XZ
// FUNCTION: SHH 0x10e5c750 ?OnHeapSwitch@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c790 ?OnHeapReset@?$TArray@PAUIInvestigationFocusPoint@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c850 ?Add@?$TArray@PAUIInvestigationFocusPoint@@@@QAEHABQAUIInvestigationFocusPoint@@@Z
// FUNCTION: SHH 0x10e5c9f0 ??_E?$TArray@PAUIInvestigationFocusPoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e5d220 ?At@?$TArray@PAUIInvestigationFocusPoint@@@@QAEAAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5d310 ?Expand@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXH@Z
// FUNCTION: SHH 0x10e5d3b0 ?MoveToNewBuffer@?$TArray@PAUIInvestigationFocusPoint@@@@AAEXXZ
// FUNCTION: SHH 0x10e5e6c0 ?SetAllocLength@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXH@Z
// FUNCTION: SHH 0x10e5e870 ?Allocate@?$TArray@PAUIInvestigationFocusPoint@@@@CAPAPAUIInvestigationFocusPoint@@H@Z
// FUNCTION: SHH 0x10e5ed60 ?Erase@?$TArray@PAUIInvestigationFocusPoint@@@@QAEXPAPAUIInvestigationFocusPoint@@0@Z
// FUNCTION: SHH 0x10e5bdb0 ??0?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAE@XZ
// FUNCTION: SHH 0x10e5be30 ?Clear@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXXZ
// FUNCTION: SHH 0x10e5c090 ??1?$IInstancePtr@UIInvestigationFocusPoint@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c0a0 ??1?$IInstancePtr@UIInvestigation@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c450 ??1?$IInstancePtr@UIInvestigationPuzzleController@@@@QAE@XZ
// FUNCTION: SHH 0x10e5ca30 ?At@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEAAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
// FUNCTION: SHH 0x10e5cb20 ?Expand@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXH@Z
// FUNCTION: SHH 0x10e5e210 ?Allocate@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@CAPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@H@Z
// FUNCTION: SHH 0x10e5e930 ?Erase@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@0@Z
// FUNCTION: SHH 0x10e5bef0 ?Add@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEHABU?$IInstancePtr@UIInvestigationFocusPoint@@@@@Z
// FUNCTION: SHH 0x10e5cbc0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@AAEXXZ
// FUNCTION: SHH 0x10e5e040 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10e5ea50 ??$Move@PAU?$IInstancePtr@UIInvestigationFocusPoint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIInvestigationFocusPoint@@@@00@Z
// FUNCTION: SHH 0x10e5c1c0 ??0?$TArray@UTInvestigationAnimationEvent@@@@QAE@XZ
// FUNCTION: SHH 0x10e5c240 ??1?$TArray@UTInvestigationAnimationEvent@@@@UAE@XZ
// FUNCTION: SHH 0x10e5c340 ?OnHeapSwitch@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ
// FUNCTION: SHH 0x10e5c380 ?OnHeapReset@?$TArray@UTInvestigationAnimationEvent@@@@UAEXXZ
// FUNCTION: SHH 0x10e5cdb0 ?At@?$TArray@UTInvestigationAnimationEvent@@@@QAEAAUTInvestigationAnimationEvent@@H@Z
// FUNCTION: SHH 0x10e5cea0 ??$Destroy@PAUTInvestigationAnimationEvent@@@opt@@YAXPAUTInvestigationAnimationEvent@@0@Z
// FUNCTION: SHH 0x10e5d460 ??1?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAE@XZ
// FUNCTION: SHH 0x10e5d510 ?GetTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e5d540 ?IsTypeOf@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e5d5c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e5d5f0 ?GetTypeName@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPBDXZ
// FUNCTION: SHH 0x10e5d610 ?NewProperty@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e5d6f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAXQAXF@Z
// FUNCTION: SHH 0x10e5d720 ?GetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UBEPAUTInvestigationAnimationEvent@@QAXF@Z
// FUNCTION: SHH 0x10e5d7c0 ?SetValue@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEXPAXABQAUTInvestigationAnimationEvent@@F@Z
// FUNCTION: SHH 0x10e5d8d0 ?SerializeList@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1@Z
// FUNCTION: SHH 0x10e5da00 ?SerializeItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e5da60 ?ConstrainItem@?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x10e5daa0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10e5db50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
// FUNCTION: SHH 0x10e5dc10 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
// FUNCTION: SHH 0x10e5dc50 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
// FUNCTION: SHH 0x10e5dc90 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
// FUNCTION: SHH 0x10e5dcf0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10e5dd70 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
// FUNCTION: SHH 0x10e5de20 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTInvestigationAnimationEvent@@@@QAX@Z
// FUNCTION: SHH 0x10e5de80 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTInvestigationAnimationEvent@@QAXF@Z
// FUNCTION: SHH 0x10e5df40 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UTInvestigationAnimationEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
// FUNCTION: SHH 0x10e5e260 ?SetLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXHABUTInvestigationAnimationEvent@@@Z
// FUNCTION: SHH 0x10e5e3e0 ?Add@?$TArray@UTInvestigationAnimationEvent@@@@QAEHABUTInvestigationAnimationEvent@@@Z
// FUNCTION: SHH 0x10e5e650 ?Remove@?$TArray@UTInvestigationAnimationEvent@@@@QAE_NH@Z
// FUNCTION: SHH 0x10e5e8c0 ??$rtti_cast@U?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@@@YAPAU?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10e5eaf0 ?Erase@?$TArray@UTInvestigationAnimationEvent@@@@QAEXPAUTInvestigationAnimationEvent@@0@Z
// FUNCTION: SHH 0x10e5ec00 ?Expand@?$TArray@UTInvestigationAnimationEvent@@@@AAEXH@Z
// FUNCTION: SHH 0x10e5eca0 ?MoveToNewBuffer@?$TArray@UTInvestigationAnimationEvent@@@@AAEXXZ
// FUNCTION: SHH 0x10e5ee40 ?SetAllocLength@?$TArray@UTInvestigationAnimationEvent@@@@QAEXH@Z
// FUNCTION: SHH 0x10e5efe0 ?Allocate@?$TArray@UTInvestigationAnimationEvent@@@@CAPAUTInvestigationAnimationEvent@@H@Z
// FUNCTION: SHH 0x10e5dfc0 ??_E?$TProperty_GroupList@UTInvestigationAnimationEvent@@@@UAEPAXI@Z
