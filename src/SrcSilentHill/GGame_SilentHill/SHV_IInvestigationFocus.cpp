#include "SHV_IInvestigationFocus.h"
#include "../../SrcCore/GCore/GObjects/InstanceManager.h"
#include "InstanceManager.h"
#include "SHV_IInvestigation.h"












INSTANCE_IMPLEMENT(IInvestigationFocusPoint, IEntity) // FUNCTION: SHH 0x10e5f580 // FUNCTION: SHH 0x10e5f590 // FUNCTION: SHH 0x10e5f5a0 // FUNCTION: SHH 0x10e5f5b0 // FUNCTION: SHH 0x10e5f5c0




















IInvestigationFocusPoint::IInvestigationFocusPoint() // FUNCTION: SHH 0x10e5f600
	: m_input(INPUT_NONE), m_eAction(TYPE_EXAMINE), m_bActive(false), m_bSwitchedStates(false),
	  m_bPerformingAction(false), m_pInvestigationObject(0), m_pStateMachine(0), m_nDisplayCount(0)
{
	m_dActionTriggerList.Clear();
}














































void IInvestigationFocusPoint::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e5fa30
{
	IObject::Serialize(aArchive);

	if (aArchive.IsReading())
		CreateStateMachine();
}






















































































































































































void IInvestigationFocusPoint::WakeUp() // FUNCTION: SHH 0x10e602e0
{

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}

void IInvestigationFocusPoint::Sleep() // FUNCTION: SHH 0x10e60300
{

	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}

void IInvestigationFocusPoint::PerformAction() // FUNCTION: SHH 0x10e60320
{
	m_bSwitchedStates = false;



	SendActionTriggers();

	if (m_pStateMachine)
		m_pStateMachine->StartState();

	m_bPerformingAction = true;
}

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

bool IInvestigationFocusPoint::IsActionDone() // FUNCTION: SHH 0x10e603e0
{
	bool result = false;

	if (m_pStateMachine)
		result = m_pStateMachine->IsDone();

	return result;
}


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


void IInvestigationFocusPoint::Deactivate() // FUNCTION: SHH 0x10e60530
{
	m_bActive = false;
}

void IInvestigationFocusPoint::Activate() // FUNCTION: SHH 0x10e60550
{
	m_bActive = true;
}

bool IInvestigationFocusPoint::IsActive() // FUNCTION: SHH 0x10e60570
{
	return m_bActive;
}

bool IInvestigationFocusPoint::IsPerformingAction() // FUNCTION: SHH 0x10e60590
{
	return m_bPerformingAction;
}
void IInvestigationFocusPoint::AttachItem(IInstancePtr<IObject> pItem) // FUNCTION: SHH 0x10e605b0
{
	if (m_pStateMachine)
		m_pStateMachine->SetObject(pItem);
}


bool IInvestigationFocusPoint::HasItemAttached() // FUNCTION: SHH 0x10e60620
{
	return m_pStateMachine->HasObjectAttached();
}

IInvestigationFocusState* IInvestigationFocusPoint::GetState() // FUNCTION: SHH 0x10e60650
{
	return m_pStateMachine;
}

void IInvestigationFocusPoint::PlayerInput(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e60670
{
	m_input = input;
}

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


bool IInvestigationFocusPoint::IsPuzzle() // FUNCTION: SHH 0x10e60760
{
	if (m_eAction == TYPE_PUZZLE_LOCK_DIGIT || m_eAction == TYPE_PUZZLE_BOOK
		|| m_eAction == TYPE_PUZZLE_BLOCK_SLIDER || m_eAction == TYPE_PUZZLE_WIRE_SWAP
		|| m_eAction == TYPE_PUZZLE_KEYPAD)
		return true;
	return false;
}




bool IInvestigationFocusPoint::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e607b0
{

	if (input == INPUT_BACK)
		return false;



	return m_pStateMachine->IsThisInputConsumed(input);
}












































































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

bool IInvestigationFocusPoint::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e60db0
{
	return m_pStateMachine->DoesThisInputActivateThisFocusPoint();
}




const char* IInvestigationFocusPoint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e60de0
{
	return "TriggerBound";
}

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


void IInvestigationFocusPoint::DisplayInvitation() // FUNCTION: SHH 0x10e60e60
{
}





void IInvestigationFocusPoint::RemoveInvitation() // FUNCTION: SHH 0x10e60e70
{
}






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
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateInstance();
// FUNCTION: SHH 0x10e622e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IInvestigationFocusPoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e62310 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IInvestigationFocusPoint>::CreateDefaultInstance();

#include "SHV_TBlurJitter.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10e620e0 ??0?$TArray@UTBlurJitter@@@@QAE@XZ
template TArray<TBlurJitter>::TArray();

// FUNCTION: SHH 0x10e624b0 ??_G?$TScriptDefTemplate@UIInvestigationFocusPoint@@@@UAEPAXI@Z
