#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdRTTI.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "StdArchive.h"








































































































void TInvestigationFocusState_PuzzleDigitLock::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6f3c0
{
}


bool TInvestigationFocusState_PuzzleDigitLock::ProcessInterrupt() // FUNCTION: SHH 0x10e6f3d0
{
	return true;
}

void TInvestigationFocusState_PuzzleDigitLock::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e6f3e0
{
	if (input == INPUT_INTERRUPT)
		UpdateLockMechanism(m_timer);
	else
		UpdateLockMechanism(elapsed);
}




































































void TInvestigationFocusState_PuzzleDigitLock::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e6f750
{
	IInvestigationFocusState::PuzzleControllerMessage(pMessage);
}



























































































































void TInvestigationFocusState_PuzzleKeyPad::Init() // FUNCTION: SHH 0x10e70d70
{
}














void TInvestigationFocusState_PuzzleKeyPad::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e70eb0
{
}

bool TInvestigationFocusState_PuzzleKeyPad::ProcessInterrupt() // FUNCTION: SHH 0x10e70ec0
{
	return true;
}
















bool TInvestigationFocusState_PuzzleKeyPad::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e70fe0
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	return aArchive.errorMessage == 0;
}


bool TInvestigationFocusState_PuzzleKeyPad::IsDone() // FUNCTION: SHH 0x10e71010
{
	return m_bMoveDone;
}





































































void TInvestigationFocusState_PuzzleBlockSlider::Init() // FUNCTION: SHH 0x10e711a0
{
}


void TInvestigationFocusState_PuzzleBlockSlider::StartState() // FUNCTION: SHH 0x10e711b0
{
	m_fActionDelay = 0.0f;
	StartActionDelay();
	m_bDone = false;
	m_bInAction = true;
}

void TInvestigationFocusState_PuzzleBlockSlider::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e71200
{
}










































bool TInvestigationFocusState_PuzzleBlockSlider::IsDone() // FUNCTION: SHH 0x10e71530
{
	if (m_bDone && m_fExitDelay == 0.0)
		return true;
	return false;
}









bool TInvestigationFocusState_PuzzleBlockSlider::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e715a0
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	aArchive << m_bDone;
	return aArchive.errorMessage == 0;
}






















































void TInvestigationFocusState_PuzzleWirePlacement::Init() // FUNCTION: SHH 0x10e716b0
{
}

void TInvestigationFocusState_PuzzleWirePlacement::StartState() // FUNCTION: SHH 0x10e716c0
{
}

void TInvestigationFocusState_PuzzleWirePlacement::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e716d0
{
}

bool TInvestigationFocusState_PuzzleWirePlacement::ProcessInterrupt() // FUNCTION: SHH 0x10e716e0
{
	return true;
}
















bool TInvestigationFocusState_PuzzleWirePlacement::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e71800
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	return aArchive.errorMessage == 0;
}


bool TInvestigationFocusState_PuzzleWirePlacement::IsDone() // FUNCTION: SHH 0x10e71830
{
	return m_bMoveDone;
}

struct TRTTI;
// STUB: SHH 0x10e73080 ??$rtti_cast@UTWireSwapMessageActionOver@@@@YAPAUTWireSwapMessageActionOver@@PAUTRTTI@@@Z
template TWireSwapMessageActionOver* rtti_cast<TWireSwapMessageActionOver>(TRTTI*);
// STUB: SHH 0x10e730f0 ??$rtti_cast@UTWireSwapMessageTestSolution@@@@YAPAUTWireSwapMessageTestSolution@@PAUTRTTI@@@Z
template TWireSwapMessageTestSolution* rtti_cast<TWireSwapMessageTestSolution>(TRTTI*);
// STUB: SHH 0x10e73160 ??$rtti_cast@UTBlockSliderMessageDoneMoving@@@@YAPAUTBlockSliderMessageDoneMoving@@PAUTRTTI@@@Z
template TBlockSliderMessageDoneMoving* rtti_cast<TBlockSliderMessageDoneMoving>(TRTTI*);
