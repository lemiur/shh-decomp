#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_IInvestigationFocus.h"
#include "InstanceManager.h"
#include "InstanceManager.h"
#include "SHV_IInvestigation.h"
#include "SHV_IInvestigationPuzzleController.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "VariableOperationNames.h"
// flags: /D RND_EXTERNAL
const char* pActionStrings[] = { "Inspect", "Examine", "Move", "Take", "Place", "Interact", "Puzzle Key Pad" "Puzzle Lock Digit", "Puzzle Block Sliders", "Puzzle Wire Swap", "Puzzle Book", 0 }; // GLOBAL: SHH 0x118fc0f0



INSTANCE_IMPLEMENT(IInvestigationFocusPoint, IEntity) // FUNCTION: SHH 0x10e5f580 // FUNCTION: SHH 0x10e5f590 // FUNCTION: SHH 0x10e5f5a0 // FUNCTION: SHH 0x10e5f5b0 // FUNCTION: SHH 0x10e5f5c0


















// Starts as an inactive "examine" point that belongs to no investigation. It gets its state object from
// CreateStateMachine.
IInvestigationFocusPoint::IInvestigationFocusPoint() // FUNCTION: SHH 0x10e5f600
	: m_input(INPUT_NONE), m_eAction(TYPE_EXAMINE), m_bActive(false), m_bSwitchedStates(false),
	  m_bPerformingAction(false), m_pInvestigationObject(0), m_pStateMachine(0), m_nDisplayCount(0)
{
	m_dActionTriggerList.Clear();
}

// Exposes the active flag, the objects to trigger and the kind of action, with the settings of each kind. It
// also links the state objects to this focus point.
void IInvestigationFocusPoint::Prop_Serialize() // FUNCTION: SHH 0x10e5f7d0
{
	IObject::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = 0;

	pProperty = pDef->Prop_AddBool("Active", m_bActive, 0);
	pProperty->SetHelpText("Is this focus initially active.");

	pProperty = pDef->Prop_AddInstPtrList("Action Triggers", m_dActionTriggerList, 256, 0);
	pProperty->SetHelpText("List of object to trigger when the user takes action.");



	pProperty = pDef->Prop_AddFltrGrpBegin_("Action Type", (int&)m_eAction, 0, __FILE__, __LINE__);
	if (pProperty)
	{
		pProperty->SetHelpText("The action of this focus point.");
		m_InspectStateMachine.Prop_Serialize(pDef);
		m_InspectStateMachine.SetFocusPoint(this);
		m_ExamineStateMachine.Prop_Serialize(pDef);
		m_ExamineStateMachine.SetFocusPoint(this);
		m_MovementStateMachine.Prop_Serialize(pDef);
		m_MovementStateMachine.SetFocusPoint(this);
		m_TakeStateMachine.Prop_Serialize(pDef);
		m_TakeStateMachine.SetFocusPoint(this);
		m_PlacementStateMachine.Prop_Serialize(pDef);
		m_PlacementStateMachine.SetFocusPoint(this);
		pDef->Prop_AddFltrGrp_Label("Interact");
		m_puzzleKeyPadStateMachine.Prop_Serialize(pDef);
		m_puzzleKeyPadStateMachine.SetFocusPoint(this);
		m_puzzleDigitLockStateMachine.Prop_Serialize(pDef);
		m_puzzleDigitLockStateMachine.SetFocusPoint(this);
		m_puzzleBlockSliderStateMachine.Prop_Serialize(pDef);
		m_puzzleBlockSliderStateMachine.SetFocusPoint(this);
		m_puzzleWireSwapStateMachine.Prop_Serialize(pDef);
		m_puzzleWireSwapStateMachine.SetFocusPoint(this);
		GetScriptDef()->Prop_AddFltrGrp_End();
	}
}


// After loading, picks the state object for the chosen kind of action.
void IInvestigationFocusPoint::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e5fa30
{
	IObject::Serialize(aArchive);

	if (aArchive.IsReading())
		CreateStateMachine();
}
// Saves or loads the kind of action, the active flag and the state of the action.
bool IInvestigationFocusPoint::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e5fa70
{
	unsigned int startPos = aArchive.Pos();
	IObject::SerializePersistentData(aArchive);

	if (aArchive.IsReading())
	{
		unsigned char action;
		aArchive << action;
		m_eAction = static_cast<TIPActionEnum>(action);
	}
	else
	{
		unsigned char action = static_cast<unsigned char>(m_eAction);
		aArchive << action;
	}

	aArchive << m_bActive;

	if (aArchive.IsReading())
		CreateStateMachine();

	m_pStateMachine->SerializePersistentData(aArchive);

	if (m_eAction == TYPE_TAKE)
	{
		bool bSwitch = m_TakeStateMachine.WillSwitchToPlaceWhenDone();
		if (bSwitch)
		{
			m_PlacementStateMachine.SerializePersistentData(aArchive);
			if (aArchive.IsReading())
			{
				m_eAction = TYPE_PLACE;
				ConvertToAction(TYPE_TAKE, true);
			}
		}
	}

	return !aArchive.errorMessage;
}
// Lets the state object of the chosen action draw its links in the editor.
void IInvestigationFocusPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e5fbc0
{
	IEntity::SlayEd_QueryDrawInfo(dList);

	switch (m_eAction)
	{
	case TYPE_EXAMINE:
		m_ExamineStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_INSPECT:
		m_InspectStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_MOVE:
		m_MovementStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PLACE:
		m_PlacementStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_TAKE:
		m_TakeStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_KEYPAD:
		m_puzzleKeyPadStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_BLOCK_SLIDER:
		m_puzzleBlockSliderStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_LOCK_DIGIT:
		m_puzzleDigitLockStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	case TYPE_PUZZLE_WIRE_SWAP:
		m_puzzleWireSwapStateMachine.SlayEd_QueryDrawInfo(dList);
		break;
	}
}
// Picks the state object that fits the kind of action and puts the focus point to sleep.
void IInvestigationFocusPoint::CreateStateMachine() // FUNCTION: SHH 0x10e5fd40
{
	switch (m_eAction)
	{
	case TYPE_EXAMINE:
		m_pStateMachine = &m_ExamineStateMachine;
		break;
	case TYPE_INSPECT:
		m_pStateMachine = &m_InspectStateMachine;
		break;
	case TYPE_MOVE:
		m_pStateMachine = &m_MovementStateMachine;
		break;
	case TYPE_PLACE:
		m_pStateMachine = &m_PlacementStateMachine;
		break;
	case TYPE_TAKE:
		m_pStateMachine = &m_TakeStateMachine;
		break;
	case TYPE_PUZZLE_KEYPAD:
		m_pStateMachine = &m_puzzleKeyPadStateMachine;
		break;
	case TYPE_PUZZLE_BLOCK_SLIDER:
		m_pStateMachine = &m_puzzleBlockSliderStateMachine;
		break;
	case TYPE_PUZZLE_LOCK_DIGIT:
		m_pStateMachine = &m_puzzleDigitLockStateMachine;
		break;
	case TYPE_PUZZLE_WIRE_SWAP:
		m_pStateMachine = &m_puzzleWireSwapStateMachine;
		break;
	}
	Sleep();
}
// Runs the action, tells the investigation when it has finished and tints the item of the selected point.
void IInvestigationFocusPoint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e5fe60 // VisualHint_Tint missing inline body in RndRenderable.h:484 (120 bytes frame reserve)
{
	if (!m_pInvestigationObject || m_pInvestigationObject != IInvestigation::GetActiveInvestigation())
		return;

	if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::GetActiveInvestigation()->IsOverInteractionTarget())
		return;

	if (m_bPerformingAction)
	{
		bool bExternalAction = false;
		if (CheckForExternalActions())
			bExternalAction = true;

		if (IsPuzzle() && m_pInvestigationObject->GetPuzzleController())
		{
			if (!m_pInvestigationObject->GetPuzzleController()->ProcessState(m_input, params.elapsed))
			{
				if (m_pStateMachine && !bExternalAction)
					m_pStateMachine->ProcessState(INPUT_NONE, params.elapsed);
			}
		}
		else
		{
			if (m_pStateMachine && !bExternalAction)
				m_pStateMachine->ProcessState(m_input, params.elapsed);
		}

		if (m_bSwitchedStates || IsActionDone() || bExternalAction)
		{
			if (m_pInvestigationObject.GetPtr())
				m_pInvestigationObject->Trigger();
			if (!bExternalAction)
				CompleteAction();
		}
	}

	if (m_pStateMachine && m_pInvestigationObject->GetActiveFocusPoint() == this)
	{
		TRGB color(0.996f, 0.9098f, 0.4196f);
		if (m_pStateMachine->HasObjectAttached())
		{
			TGMMesh* pMesh = m_pStateMachine->m_pObject->Mesh();
			if (pMesh && pMesh->m_pModel.IsResourceValid())
			{
				pMesh->m_pModel->VisualHint_Tint(1.0f, color, TRGB(0.0f, 0.0f, 0.0f), false);
			}
		}
		m_pStateMachine->HighlightAdditionalObjects(params.elapsed, color);
	}

	m_input = INPUT_NONE;
}





















































































































































































// Makes the focus point tick.
void IInvestigationFocusPoint::WakeUp() // FUNCTION: SHH 0x10e602e0
{

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}
// Stops the focus point's ticks.
void IInvestigationFocusPoint::Sleep() // FUNCTION: SHH 0x10e60300
{

	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}
// Fires the action triggers and starts the action.
void IInvestigationFocusPoint::PerformAction() // FUNCTION: SHH 0x10e60320
{
	m_bSwitchedStates = false;



	SendActionTriggers();

	if (m_pStateMachine)
		m_pStateMachine->StartState();

	m_bPerformingAction = true;
}
// True for a puzzle until it is done, else while the point is active. After a switch of state, false once.
bool IInvestigationFocusPoint::IsPreformingAction() // FUNCTION: SHH 0x10e60370
{
	if (IsPuzzle())
	{
		return !m_pStateMachine->IsDone();
	}
	else
	{
		if (m_bSwitchedStates)
		{
			m_bSwitchedStates = false;
			return false;
		}

		return IsActive();
	}
}
// Returns true if the state object says that its action is done; false without a state object.
bool IInvestigationFocusPoint::IsActionDone() // FUNCTION: SHH 0x10e603e0
{
	bool result = false;

	if (m_pStateMachine)
		result = m_pStateMachine->IsDone();

	return result;
}

// Marks the action as finished.
void IInvestigationFocusPoint::CompleteAction() // FUNCTION: SHH 0x10e60420
{
	m_bPerformingAction = false;
}
bool IInvestigationFocusPoint::CheckForExternalActions() // FUNCTION: SHH 0x10e60440
{
	if (m_pStateMachine)
		return m_pStateMachine->CheckForExternalActions();

	return false;
}

// Also activates the focus point, so that it can be selected.
void IInvestigationFocusPoint::Trigger() // FUNCTION: SHH 0x10e60480
{
	Parent::Trigger();
	Activate();
}
void IInvestigationFocusPoint::UnTrigger() // FUNCTION: SHH 0x10e604a0
{
	Parent::UnTrigger();
	Deactivate();
}
void IInvestigationFocusPoint::Ghost() // FUNCTION: SHH 0x10e604c0
{
	Deactivate();
}
void IInvestigationFocusPoint::UnGhost() // FUNCTION: SHH 0x10e604e0
{
	Activate();

	if (m_pInvestigationObject.GetPtr())
	{
		m_pInvestigationObject->UnGhost();
	}
}

// Makes the focus point unavailable to the player.
void IInvestigationFocusPoint::Deactivate() // FUNCTION: SHH 0x10e60530
{
	m_bActive = false;
}
// Makes the focus point available to the player.
void IInvestigationFocusPoint::Activate() // FUNCTION: SHH 0x10e60550
{
	m_bActive = true;
}
// Returns true if the player can select this focus point.
bool IInvestigationFocusPoint::IsActive() // FUNCTION: SHH 0x10e60570
{
	return m_bActive;
}
// Returns true from the start of the action until the focus point has seen its end.
bool IInvestigationFocusPoint::IsPerformingAction() // FUNCTION: SHH 0x10e60590
{
	return m_bPerformingAction;
}
void IInvestigationFocusPoint::AttachItem(IInstancePtr<IObject> pItem) // FUNCTION: SHH 0x10e605b0
{
	if (m_pStateMachine)
		m_pStateMachine->SetObject(pItem);
}

// Returns true if the current action has an item. Needs a state object.
bool IInvestigationFocusPoint::HasItemAttached() // FUNCTION: SHH 0x10e60620
{
	return m_pStateMachine->HasObjectAttached();
}
// Returns the state object of the current action, or null before one was picked.
IInvestigationFocusState* IInvestigationFocusPoint::GetState() // FUNCTION: SHH 0x10e60650
{
	return m_pStateMachine;
}
// Stores the player's input for the next tick, which uses it up.
void IInvestigationFocusPoint::PlayerInput(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e60670
{
	m_input = input;
}
// Interrupts the running action at the next tick.
void IInvestigationFocusPoint::SystemInput_Interrupt() // FUNCTION: SHH 0x10e60690
{
	m_input = INPUT_INTERRUPT;
}
void IInvestigationFocusPoint::SendActionTriggers() // FUNCTION: SHH 0x10e606b0
{
	for (int i = 0; i < m_dActionTriggerList.Length(); ++i)
	{
		if (m_dActionTriggerList.At(i) == this)
			Trigger();
		else
			SendTrigger(m_dActionTriggerList.At(i), false);
	}
}

// Returns true for lock digit, book, block slider, wire swap and keypad points.
bool IInvestigationFocusPoint::IsPuzzle() // FUNCTION: SHH 0x10e60760
{
	if (m_eAction == TYPE_PUZZLE_LOCK_DIGIT || m_eAction == TYPE_PUZZLE_BOOK
		|| m_eAction == TYPE_PUZZLE_BLOCK_SLIDER || m_eAction == TYPE_PUZZLE_WIRE_SWAP
		|| m_eAction == TYPE_PUZZLE_KEYPAD)
		return true;
	return false;
}



// Returns true if the action wants this input for itself. The back button is never taken.
bool IInvestigationFocusPoint::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e607b0
{

	if (input == INPUT_BACK)
		return false;



	return m_pStateMachine->IsThisInputConsumed(input);
}
// Turns the point into another kind that keeps the item and attach point, then activates it.
void IInvestigationFocusPoint::ConvertToAction(TIPActionEnum eNewAction, bool bSetForTransitionBack) // FUNCTION: SHH 0x10e607f0
{
	IInvestigationFocusState* pNewState = 0;

	switch (eNewAction)
	{
	case TYPE_INSPECT:
		pNewState = &m_InspectStateMachine;
		break;
	case TYPE_EXAMINE:
		pNewState = &m_ExamineStateMachine;
		break;
	case TYPE_MOVE:
		pNewState = &m_MovementStateMachine;
		break;
	case TYPE_TAKE:
		if (bSetForTransitionBack && m_eAction == TYPE_PLACE)
		{
			m_TakeStateMachine.SetHoldInHand(false);
			m_TakeStateMachine.SwitchToPlaceWhenDone();
			if (!m_TakeStateMachine.m_SndTake.IsValid() && !m_PlacementStateMachine.m_takeSound.IsEmpty())
				m_TakeStateMachine.m_SndTake.Init(m_PlacementStateMachine.m_takeSound);
			m_TakeStateMachine.ReplicateTriggerList(m_PlacementStateMachine.GetTakeTriggers());
		}
		pNewState = &m_TakeStateMachine;
		break;
	case TYPE_PLACE:
		pNewState = &m_PlacementStateMachine;
		break;
	}

	if (pNewState)
	{
		pNewState->SetObject(m_pStateMachine->m_pObject.GetPtr());
		pNewState->m_dAdditionalHighlightObjects.Clear();
		for (int i = 0; i < m_pStateMachine->m_dAdditionalHighlightObjects.Length(); ++i)
			pNewState->m_dAdditionalHighlightObjects.Add(m_pStateMachine->m_dAdditionalHighlightObjects[i]);
		pNewState->m_pAttachTo = m_pStateMachine->m_pAttachTo;
		pNewState->m_idsAttachPntName = m_pStateMachine->m_idsAttachPntName;
		m_pStateMachine = pNewState;
	}

	m_pStateMachine->SetFocusPoint(this);
	m_eAction = eNewAction;
	m_bSwitchedStates = true;
	Activate();
}











































































// Changes only the kind of action. The matching state object is not picked before CreateStateMachine runs.
void IInvestigationFocusPoint::SetAction(TIPActionEnum action) // FUNCTION: SHH 0x10e60a50
{
	m_eAction = action;
}
void IInvestigationFocusPoint::HandleTakePlaceSerialize() // FUNCTION: SHH 0x10e60a70
{
	m_eAction = TYPE_PLACE;
	m_pStateMachine = &m_PlacementStateMachine;
	ConvertToAction(TYPE_TAKE, true);
}
// Sets the delay before the action for every kind of action, so it survives a change of kind.
void IInvestigationFocusPoint::SetActionDelay(float actionDelay) // FUNCTION: SHH 0x10e60ab0
{
	m_InspectStateMachine.SetActionDelay(actionDelay);
	m_MovementStateMachine.SetActionDelay(actionDelay);
	m_TakeStateMachine.SetActionDelay(actionDelay);
	m_PlacementStateMachine.SetActionDelay(actionDelay);
	m_ExamineStateMachine.SetActionDelay(actionDelay);
	m_puzzleKeyPadStateMachine.SetActionDelay(actionDelay);
	m_puzzleBlockSliderStateMachine.SetActionDelay(actionDelay);
	m_puzzleDigitLockStateMachine.SetActionDelay(actionDelay);
	m_puzzleWireSwapStateMachine.SetActionDelay(actionDelay);
}
// Sets the exit delay for every kind of action, so it survives a change of kind.
void IInvestigationFocusPoint::SetExitDelay(float exitDelay) // FUNCTION: SHH 0x10e60c30
{


	m_InspectStateMachine.SetExitDelay(exitDelay);
	m_MovementStateMachine.SetExitDelay(exitDelay);
	m_TakeStateMachine.SetExitDelay(exitDelay);
	m_PlacementStateMachine.SetExitDelay(exitDelay);
	m_ExamineStateMachine.SetExitDelay(exitDelay);
	m_puzzleKeyPadStateMachine.SetExitDelay(exitDelay);
	m_puzzleBlockSliderStateMachine.SetExitDelay(exitDelay);
	m_puzzleDigitLockStateMachine.SetExitDelay(exitDelay);
	m_puzzleWireSwapStateMachine.SetExitDelay(exitDelay);
}
// Asks the action whether the current input should start it.
bool IInvestigationFocusPoint::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e60db0
{
	return m_pStateMachine->DoesThisInputActivateThisFocusPoint();
}



// Returns the name of the editor icon, the one for trigger bounds.
const char* IInvestigationFocusPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e60de0
{
	return "TriggerBound";
}
// Adds nothing to the base object's links.
void IInvestigationFocusPoint::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x10e60df0
{
	Parent::UpdateIDLinks(aIDLinkHash, nUpdateTypes);
}
void IInvestigationFocusPoint::InitInLevel() // FUNCTION: SHH 0x10e60e10
{
	IObject::InitInLevel();
	if (m_pStateMachine)
	{
		m_pStateMachine->SetFocusPoint(this);
		m_pStateMachine->Init();
	}
}

// Does nothing.
void IInvestigationFocusPoint::DisplayInvitation() // FUNCTION: SHH 0x10e60e60
{
}




// Does nothing.
void IInvestigationFocusPoint::RemoveInvitation() // FUNCTION: SHH 0x10e60e70
{
}





// Does nothing.
void IInvestigationFocusPoint::RemoveAllMessages() // FUNCTION: SHH 0x10e60e80
{
}





// FUNCTION: SHH 0x10e61aa0 ??_GIInvestigationFocusPoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e61ed0 ??1IInvestigationFocusPoint@@UAE@XZ


// FUNCTION: SHH 0x10e61ae0 ??1IInvestigationFocusState_Inspect@@QAE@XZ
// FUNCTION: SHH 0x10e61b10 ??1IInvestigationFocusState_Move@@QAE@XZ
// FUNCTION: SHH 0x10e61bb0 ??1IInvestigationFocusState_Take@@QAE@XZ
// FUNCTION: SHH 0x10e61c50 ??1IInvestigationFocusState_Place@@QAE@XZ
// FUNCTION: SHH 0x10e61d80 ??1IInvestigationFocusState_Examine@@QAE@XZ
// FUNCTION: SHH 0x10e61db0 ??1TInvestigationFocusState_PuzzleKeyPad@@QAE@XZ
// FUNCTION: SHH 0x10e61de0 ??1TInvestigationFocusState_PuzzleBlockSlider@@QAE@XZ
// FUNCTION: SHH 0x10e61e10 ??1TInvestigationFocusState_PuzzleDigitLock@@QAE@XZ
// FUNCTION: SHH 0x10e61ea0 ??1TInvestigationFocusState_PuzzleWirePlacement@@QAE@XZ

// FUNCTION: SHH 0x10e62160 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e622e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e62310 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@MAEPAUIInstance@@XZ


#include "SHV_TBlurJitter.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e620e0 ??0?$TArray@UTBlurJitter@@@@QAE@XZ


// FUNCTION: SHH 0x10e624b0 ??_G?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAXI@Z
