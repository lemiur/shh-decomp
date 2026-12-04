#include "SHV_IInvestigationFocusState_Move.h"
#include "../../SrcCore/GCore/GObjects/GO.h"















IInvestigationFocusState_Move::IInvestigationFocusState_Move() // STUB: SHH 0x10e6abb0 // Open. The base-state call, invitation temporary or constructor unwind frame differs from retail.
	: m_fMovementTime(0.78f), m_movementSound(""), m_eState(MOVE_WAITING_FOR_ACTION),
	  m_targetmat(true), m_fTweenTime(0.0f)
{
	m_dSuccessTriggerList.Clear();
	m_dSuccessActivateFPList.Clear();
	m_dSuccessDeactivateFPList.Clear();
	m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_MOVE");
}

void IInvestigationFocusState_Move::Init() // FUNCTION: SHH 0x10e6ad30
{
	if (TGO::RunningEngine() && !m_movementSound.IsEmpty())
	{
		if (!m_SndMovement.Init(m_movementSound))
			Warning(WARNING_Programming, TString("movement Sound Failed Init"));
	}
}



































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









void IInvestigationFocusState_Move::StartState() // FUNCTION: SHH 0x10e6b250
{
	NextState(INPUT_NONE);
}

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













































bool IInvestigationFocusState_Move::IsDone() // FUNCTION: SHH 0x10e6b4a0
{
	return m_eState == MOVE_DONE_MOVING_ITEM;
}

















































































bool IInvestigationFocusState_Move::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6ba30
{
	if (input == INPUT_ACTION)
		return false;
	return true;
}


bool IInvestigationFocusState_Move::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e6ba50
{
	return false;
}
