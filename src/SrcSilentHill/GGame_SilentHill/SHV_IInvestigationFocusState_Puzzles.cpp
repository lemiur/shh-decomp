#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdRTTI.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "StdArchive.h"
#include "InstanceManager.h"

void TInvestigationFocusState_PuzzleDigitLock::Init() // STUB: SHH 0x10e6ece0 // body not recovered yet
{
	TPuzzleDigitLockStateMachineMessageRequestID req;
	TPuzzleDigitLockStateMachineMessage msg;
	(void)req;
	(void)msg;
}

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

bool TInvestigationFocusState_PuzzleDigitLock::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e6f660
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	aArchive << m_currentSlot;
	aArchive << m_fCurrentRotation;
	aArchive << m_fTargetRotation;
	aArchive << m_myID;
	if (aArchive.IsReading())
		m_bUpdateInitialOrientation = true;
	return aArchive.errorMessage == 0;
}

bool TInvestigationFocusState_PuzzleDigitLock::IsDone() // FUNCTION: SHH 0x10e6f700
{
	return unk120 > m_timer;
}

void TInvestigationFocusState_PuzzleDigitLock::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e6f740
{
}

void TInvestigationFocusState_PuzzleDigitLock::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e6f750
{
	IInvestigationFocusState::PuzzleControllerMessage(pMessage);
}

void TInvestigationFocusState_PuzzleKeyPad::Init() // FUNCTION: SHH 0x10e70d70
{
}

void TInvestigationFocusState_PuzzleKeyPad::StartState() // FUNCTION: SHH 0x10e70d80
{
	TPuzzleWireSwapActionMessage message;
	message.m_location = GetLocation();
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
	if (message.m_bStartActionDelay)
	{
		StartActionDelay();
		m_bMoveDone = false;
		m_pFP->GetInvestigationObject()->SetInputLockoutTimer();
	}
}

void TInvestigationFocusState_PuzzleKeyPad::NextState(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e70eb0
{
}

bool TInvestigationFocusState_PuzzleKeyPad::ProcessInterrupt() // FUNCTION: SHH 0x10e70ec0
{
	return true;
}

void TInvestigationFocusState_PuzzleKeyPad::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e70ed0
{
	ProcessActionDelay(elapsed);
	if (ActionDelayOver())
	{
		TPuzzleWireSwapActionDelayOverMessage message;
		m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
	}
}

void TInvestigationFocusState_PuzzleKeyPad::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e70fb0
{
	pDef->Prop_AddFltrGrp_Label("Keypad Puzzle");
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

void TInvestigationFocusState_PuzzleKeyPad::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e71030
{
	IInvestigationFocusState::PuzzleControllerMessage(pMessage);
	TWireSwapMessageActionOver* pActionOver = rtti_cast<TWireSwapMessageActionOver>(pMessage);
	if (pActionOver)
		m_bMoveDone = true;
	TWireSwapMessageTestSolution* pTestSolution = rtti_cast<TWireSwapMessageTestSolution>(pMessage);
	if (pTestSolution)
		m_pFP->GetInvestigationObject()->GetPuzzleController()->TestForSolution();
}

void TInvestigationFocusState_PuzzleKeyPad::Highlight() // FUNCTION: SHH 0x10e710d0
{
	TPuzzleWireSwapHighlightMessage message;
	message.m_location = GetLocation();
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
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

bool TInvestigationFocusState_PuzzleBlockSlider::ProcessInterrupt() // FUNCTION: SHH 0x10e71210
{
	TPuzzleBlockSliderInteruptStateMachineMessage message;
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
	return true;
}

void TInvestigationFocusState_PuzzleBlockSlider::ProcessState(TInvestigationInputEnum input, float elapsed) // STUB: SHH 0x10e712c0 // body not recovered yet
{
	TPuzzleBlockSliderStateMachineMessage message;
	(void)message;
}

bool TInvestigationFocusState_PuzzleBlockSlider::IsDone() // FUNCTION: SHH 0x10e71530
{
	if (m_bDone && m_fExitDelay == 0.0)
		return true;
	return false;
}

void TInvestigationFocusState_PuzzleBlockSlider::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e71570
{
	pDef->Prop_AddFltrGrp_Label("Block Slider");
}

bool TInvestigationFocusState_PuzzleBlockSlider::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10e715a0
{
	IInvestigationFocusState::SerializePersistentData(aArchive);
	aArchive << m_bDone;
	return aArchive.errorMessage == 0;
}

void TInvestigationFocusState_PuzzleBlockSlider::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e715e0
{
}

void TInvestigationFocusState_PuzzleBlockSlider::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e715f0
{
	IInvestigationFocusState::PuzzleControllerMessage(pMessage);
	TBlockSliderMessageDoneMoving* pDoneMoving = rtti_cast<TBlockSliderMessageDoneMoving>(pMessage);
	if (pDoneMoving)
		m_bDone = true;
}

bool TInvestigationFocusState_PuzzleBlockSlider::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e71630
{
	switch (input)
	{
	case INPUT_ACTION:
		m_eInput = INPUT_NONE;
		break;
	case INPUT_LSTICK_UP:
	case INPUT_LSTICK_DN:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
		m_eInput = input;
		return true;
	}
	return false;
}

bool TInvestigationFocusState_PuzzleBlockSlider::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e71680
{
	switch (m_eInput)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LSTICK_DN:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
		return true;
	}
	return false;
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

void TInvestigationFocusState_PuzzleWirePlacement::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e716f0
{
	ProcessActionDelay(elapsed);
	if (ActionDelayOver())
	{
		TPuzzleWireSwapActionDelayOverMessage message;
		m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
	}
}

void TInvestigationFocusState_PuzzleWirePlacement::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e717d0
{
	pDef->Prop_AddFltrGrp_Label("Wire Swap");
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

void TInvestigationFocusState_PuzzleWirePlacement::PuzzleControllerMessage(TPuzzleControllerMessage* pMessage) // FUNCTION: SHH 0x10e71850
{
	IInvestigationFocusState::PuzzleControllerMessage(pMessage);
	TWireSwapMessageActionOver* pActionOver = rtti_cast<TWireSwapMessageActionOver>(pMessage);
	if (pActionOver)
		m_bMoveDone = true;
	TWireSwapMessageTestSolution* pTestSolution = rtti_cast<TWireSwapMessageTestSolution>(pMessage);
	if (pTestSolution)
		pTestSolution->unk4 = m_pFP->GetInvestigationObject()->GetPuzzleController()->TestForSolution();
}

void TInvestigationFocusState_PuzzleWirePlacement::Highlight() // FUNCTION: SHH 0x10e718f0
{
	TPuzzleWireSwapHighlightMessage message;
	message.m_location = GetLocation();
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
}

// Header/compiler-generated RTTI message methods owned by this object:
// FUNCTION: SHH 0x10e72500 ?GetTypeInfo@TPuzzleStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72530 ?IsTypeOf@TPuzzleStateMachineMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e725d0 ?GetParentTypeInfo@TPuzzleStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72600 ?GetTypeName@TPuzzleStateMachineMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72620 ?GetTypeInfo@TPuzzleDigitLockStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72650 ?IsTypeOf@TPuzzleDigitLockStateMachineMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e726d0 ?GetParentTypeInfo@TPuzzleDigitLockStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72700 ?GetTypeName@TPuzzleDigitLockStateMachineMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72720 ?GetTypeInfo@TPuzzleDigitLockStateMachineMessageRequestID@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72750 ?IsTypeOf@TPuzzleDigitLockStateMachineMessageRequestID@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e727d0 ?GetParentTypeInfo@TPuzzleDigitLockStateMachineMessageRequestID@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72800 ?GetTypeName@TPuzzleDigitLockStateMachineMessageRequestID@@UAEPBDXZ
// FUNCTION: SHH 0x10e72820 ??_GTPuzzleStateMachineMessage@@UAEPAXI@Z
// STUB: SHH 0x10e72860 ??1TPuzzleDigitLockStateMachineMessageRequestID@@UAE@XZ
// STUB: SHH 0x10e72880 ??1TPuzzleDigitLockStateMachineMessage@@UAE@XZ
// FUNCTION: SHH 0x10e728a0 ??_GTPuzzleDigitLockStateMachineMessageRequestID@@UAEPAXI@Z
// FUNCTION: SHH 0x10e728e0 ??_GTPuzzleDigitLockStateMachineMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10e72920 ?GetTypeInfo@TPuzzleWireSwapActionMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72950 ?IsTypeOf@TPuzzleWireSwapActionMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e729d0 ?GetParentTypeInfo@TPuzzleWireSwapActionMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72a00 ?GetTypeName@TPuzzleWireSwapActionMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72a20 ??_GTPuzzleWireSwapActionMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10e72a60 ??1TPuzzleWireSwapActionMessage@@UAE@XZ
// FUNCTION: SHH 0x10e72a80 ?GetTypeInfo@TPuzzleWireSwapActionDelayOverMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72ab0 ?IsTypeOf@TPuzzleWireSwapActionDelayOverMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e72b30 ?GetParentTypeInfo@TPuzzleWireSwapActionDelayOverMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72b60 ?GetTypeName@TPuzzleWireSwapActionDelayOverMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72b80 ??1TPuzzleWireSwapActionDelayOverMessage@@UAE@XZ
// FUNCTION: SHH 0x10e72ba0 ??_GTPuzzleWireSwapActionDelayOverMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10e72be0 ?GetTypeInfo@TPuzzleWireSwapHighlightMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72c10 ?IsTypeOf@TPuzzleWireSwapHighlightMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e72c90 ?GetParentTypeInfo@TPuzzleWireSwapHighlightMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72cc0 ?GetTypeName@TPuzzleWireSwapHighlightMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72ce0 ??1TPuzzleWireSwapHighlightMessage@@UAE@XZ
// FUNCTION: SHH 0x10e72d00 ??_GTPuzzleWireSwapHighlightMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10e72d40 ?GetTypeInfo@TPuzzleBlockSliderInteruptStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72d70 ?IsTypeOf@TPuzzleBlockSliderInteruptStateMachineMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e72df0 ?GetParentTypeInfo@TPuzzleBlockSliderInteruptStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72e20 ?GetTypeName@TPuzzleBlockSliderInteruptStateMachineMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e72e40 ??1TPuzzleBlockSliderInteruptStateMachineMessage@@UAE@XZ
// FUNCTION: SHH 0x10e72e60 ??_ETPuzzleBlockSliderInteruptStateMachineMessage@@UAEPAXI@Z
// STUB: SHH 0x10e72ea0 ??0TPuzzleBlockSliderStateMachineMessage@@QAE@XZ
// FUNCTION: SHH 0x10e72f20 ?GetTypeInfo@TPuzzleBlockSliderStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72f50 ?IsTypeOf@TPuzzleBlockSliderStateMachineMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e72fd0 ?GetParentTypeInfo@TPuzzleBlockSliderStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e73000 ?GetTypeName@TPuzzleBlockSliderStateMachineMessage@@UAEPBDXZ
// STUB: SHH 0x10e73020 ??1TPuzzleBlockSliderStateMachineMessage@@UAE@XZ
// FUNCTION: SHH 0x10e73040 ??_GTPuzzleBlockSliderStateMachineMessage@@UAEPAXI@Z

// FUNCTION: SHH 0x10e73080 ??$rtti_cast@UTWireSwapMessageActionOver@@@@YAPAUTWireSwapMessageActionOver@@PAUTRTTI@@@Z
template TWireSwapMessageActionOver* rtti_cast<TWireSwapMessageActionOver>(TRTTI*);
// FUNCTION: SHH 0x10e730f0 ??$rtti_cast@UTWireSwapMessageTestSolution@@@@YAPAUTWireSwapMessageTestSolution@@PAUTRTTI@@@Z
template TWireSwapMessageTestSolution* rtti_cast<TWireSwapMessageTestSolution>(TRTTI*);
// FUNCTION: SHH 0x10e73160 ??$rtti_cast@UTBlockSliderMessageDoneMoving@@@@YAPAUTBlockSliderMessageDoneMoving@@PAUTRTTI@@@Z
template TBlockSliderMessageDoneMoving* rtti_cast<TBlockSliderMessageDoneMoving>(TRTTI*);
