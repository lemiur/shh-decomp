#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "StdRTTI.h"
#include "SHV_IInvestigationPuzCtlrBlockSlider.h"
#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "SHV_IInvestigationFocus.h"
#include "SHV_IInvestigation.h"
#include "StdArchive.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathTrig.h"
#include "StdMathInclude.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GMesh/GMMesh.h"
#include <limits.h>





void TInvestigationFocusState_PuzzleDigitLock::Init() // FUNCTION: SHH 0x10e6ece0
{
	TString mapName;
	TGO::Map_QueryName(mapName);
	bool mapClock = false;
	if (StrICmp(*mapName, "M09_Alex2") == 0)
		mapClock = true;
	else if (StrICmp(*mapName, "M14_Lair") == 0)
		mapClock = true;
	if (mapClock)
		m_tidInvitation = TIDStringLiteral("IDS_INVESTIGATION_INVITE_WOF_CLOCK");

	TPuzzleDigitLockStateMachineMessageRequestID message;
	message.m_bSolved = (m_currentSlot == m_successSlot);
	ASSERTMSG(m_pFP->GetInvestigationObject(), TString("Investigation Object not set for focus points"));
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
	m_myID = message.m_id;

	TPuzzleDigitLockStateMachineMessage SolutionMsg;
	SolutionMsg.m_id = m_myID;
	SolutionMsg.m_bSolved = (m_currentSlot == m_successSlot);
	m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&SolutionMsg);

	if (TGO::RunningEngine() && !m_turnSound.IsEmpty())
	{
		if (!m_SndTurn.Init(m_turnSound))
			Warning(WARNING_Programming, TString("Digit Lock Turn Sound Failed Init"));
	}
	m_timer = m_rotationTime;
	if (m_bUpdateInitialOrientation)
	{
		unk120 = m_timer;
		m_sourceMatrix = m_pObject->Mtx_GetWorld();
		UpdateLockMechanism(0.1f);
		m_bUpdateInitialOrientation = false;
	}
}

void TInvestigationFocusState_PuzzleDigitLock::StartState() // FUNCTION: SHH 0x10e6f1a0
{
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (StrICmp("M09_Alex2", *IStandard->base.pIF->pStaticParams->strLevelName) == 0)
		{
			int diff = unk1A0 - m_currentSlot;
			if (diff > m_numberOfSlots / 2)
				diff -= m_numberOfSlots;
			else if (-diff > m_numberOfSlots / 2)
				diff += m_numberOfSlots;
			TurnLockMechanism(diff);
		}
		else if (unk1A0 > 0)
		{
			TurnLockMechanism((unk1A0 <= 4) ? -unk1A0 : 8 - unk1A0);
		}
	}
	else if (m_bLeftRight)
	{
		switch (m_eInput)
		{
		case INPUT_LSTICK_LT:
		case INPUT_LDPAD_LT:
			TurnLockMechanism(-1);
			break;
		case INPUT_LSTICK_RT:
		case INPUT_LDPAD_RT:
			TurnLockMechanism(1);
			break;
		default:
			unk120 = m_timer + 1.0;
			break;
		}
	}
	else
	{
		switch (m_eInput)
		{
		case INPUT_LSTICK_UP:
		case INPUT_LDPAD_UP:
			TurnLockMechanism(1);
			break;
		case INPUT_LSTICK_DN:
		case INPUT_LDPAD_DN:
			TurnLockMechanism(-1);
			break;
		default:
			unk120 = m_timer + 1.0;
			break;
		}
	}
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

void TInvestigationFocusState_PuzzleDigitLock::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10e6f420
{
	TProperty* pProp = 0;
	pDef->Prop_AddFltrGrp_Label("Digit Lock Puzzle");

	pProp = pDef->Prop_AddInstPtr("Digit Lock Object", m_pObject, 0);
	pProp->SetHelpText("The object that will be rotated to the slot");

	pProp = pDef->Prop_AddIDStr("TID Invitation to Digit Lock Puzzle", m_tidInvitation, 0);
	pProp->SetHelpText("TID string tag for invitation to turn this dial puzzle.");

	pProp = pDef->Prop_AddInstPtrList("Digit Changed Focus Points To Activate", m_dSuccessActivateFPList, 256, 0);
	pProp->SetHelpText("Focus points to activate as soon as this digit is changed");

	pProp = pDef->Prop_AddInstPtrList("Digit Changed Focus Points To Deactivate", m_dSuccessDeactivateFPList, 256, 0);
	pProp->SetHelpText("Focus points to Dectivate as soon as this digit is changed");

	pProp = pDef->Prop_AddInstPtrList("Digit Changed Action Triggers", m_dSuccessTriggerList, 256, 0);
	pProp->SetHelpText("Triggers to send as soon as this this digit is changed");

	pProp = pDef->Prop_AddInt("Number Of Digits", m_numberOfSlots, 0, 0, INT_MAX);
	pProp->SetHelpText("How many digits does this puzzle have");

	pProp = pDef->Prop_AddInt("Solution Slot", m_successSlot, 0, 0, INT_MAX);
	pProp->SetHelpText("Which slot should we be in to be solved, the 0 slot is straight up/forward");

	pProp = pDef->Prop_AddFlt("Rotation Time", m_rotationTime, 0, 0.01f, 1e38f);
	pProp->SetHelpText("How long does it take to rotate this objects");

	pProp = pDef->Prop_AddBool("Rotate Left/Right", m_bLeftRight, 0);
	pProp->SetHelpText("Should we use up/down as the rotation or left/right as the rotation");

	pProp = pDef->Prop_AddStr("turn Sound", m_turnSound, 0);
	pProp->SetHelpText("Generic sound triggered with initial movement.");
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

bool TInvestigationFocusState_PuzzleDigitLock::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e6f770
{
	if (static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) && !static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (m_bLeftRight)
		{
			switch (input)
			{
			case INPUT_LSTICK_LT:
			case INPUT_LSTICK_RT:
			case INPUT_LDPAD_LT:
			case INPUT_LDPAD_RT:
				m_eInput = input;
				return true;
			}
		}
		else
		{
			switch (input)
			{
			case INPUT_LSTICK_UP:
			case INPUT_LSTICK_DN:
			case INPUT_LDPAD_UP:
			case INPUT_LDPAD_DN:
				m_eInput = input;
				return true;
			}
		}
	}

	if (input == INPUT_ACTION)
	{
		m_eInput = INPUT_NONE;
		return true;
	}

	return false;
}

void TInvestigationFocusState_PuzzleDigitLock::TurnLockMechanism(int nSlots) // FUNCTION: SHH 0x10e6f870
{
	SendSuccessTriggers();
	if (StrICmp("M09_Alex2", *IStandard->base.pIF->pStaticParams->strLevelName) == 0)
		m_currentSlot = (m_currentSlot + nSlots) % m_numberOfSlots;
	else
		m_currentSlot = (m_currentSlot - nSlots) % m_numberOfSlots;
	if (m_currentSlot < 0)
		m_currentSlot = m_numberOfSlots + m_currentSlot;
	m_fTargetRotation = ((double)6.28318530717958647692f / (float)m_numberOfSlots) * (float)nSlots;
	unk120 = 0.0f;
	m_timer = m_rotationTime * (float)MAbs(nSlots);
	m_sourceMatrix = m_pObject->Mtx_GetWorld();
	if (m_SndTurn.IsValid())
	{
		m_SndTurn.Set3DPosition(m_sourceMatrix);
		m_SndTurn.Play();
	}
}

void TInvestigationFocusState_PuzzleDigitLock::UpdateLockMechanism(float elapsed) // FUNCTION: SHH 0x10e6fa20
{
	if (unk120 <= m_timer)
	{
		unk120 += elapsed;
		float t = unk120 / m_timer;
		t = MClamp(t, 0.0f, 1.0f);
		m_fCurrentRotation = m_fTargetRotation * t;
		TMatrix4 rotMat;
		Matrix4Construct(rotMat, 0.0f, 0.0f, m_fCurrentRotation, TVector(0.0f, 0.0f, 0.0f));
		TMatrix4 finalMat;
		Matrix4Mul(&finalMat, &rotMat, &m_sourceMatrix);
		TMatrix4 worldMat(finalMat);
		m_pObject->Mtx_SetWorld(worldMat, true);
		m_pObject->Mesh()->Update_Base(worldMat, 0.1f, 1.0f, TVector::ZERO);
		if (unk120 > m_timer)
		{
			TPuzzleDigitLockStateMachineMessage msg;
			msg.m_id = m_myID;
			if (StrICmp("M09_Alex2", *IStandard->base.pIF->pStaticParams->strLevelName) == 0)
				msg.m_bSolved = (m_currentSlot == m_numberOfSlots - m_successSlot);
			else
				msg.m_bSolved = (m_currentSlot == m_successSlot);
			m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&msg);
		}
	}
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












































































































































































































































































































































































































void TInvestigationFocusState_PuzzleBlockSlider::ProcessState(TInvestigationInputEnum input, float elapsed) // FUNCTION: SHH 0x10e712c0
{
	ProcessActionDelay(elapsed);
	if (ActionDelayOver() && m_bInAction)
	{
		if (m_eInput != INPUT_ACTION)
		{
			TPuzzleBlockSliderStateMachineMessage message;
			message.m_from = GetLocation();
			switch (m_eInput)
			{
			case INPUT_LSTICK_UP:
				message.m_to.SetYCoord(GetLocation().GetYCoord() - 1);
				message.m_to.SetXCoord(GetLocation().GetXCoord());
				break;
			case INPUT_LSTICK_DN:
				message.m_to.SetYCoord(GetLocation().GetYCoord() + 1);
				message.m_to.SetXCoord(GetLocation().GetXCoord());
				break;
			case INPUT_LSTICK_LT:
				message.m_to.SetYCoord(GetLocation().GetYCoord());
				message.m_to.SetXCoord(GetLocation().GetXCoord() - 1);
				break;
			case INPUT_LSTICK_RT:
				message.m_to.SetYCoord(GetLocation().GetYCoord());
				message.m_to.SetXCoord(GetLocation().GetXCoord() + 1);
				break;
			}
			ASSERT(m_pFP->GetInvestigationObject()->GetPuzzleController());
			m_pFP->GetInvestigationObject()->GetPuzzleController()->PuzzleStateMachineMessage(&message);
		}
		m_bInAction = false;
		m_pFP->GetInvestigationObject()->SetInputLockoutTimer();
	}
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
// FUNCTION: SHH 0x10e72860 ??1TPuzzleDigitLockStateMachineMessageRequestID@@UAE@XZ
// FUNCTION: SHH 0x10e72880 ??1TPuzzleDigitLockStateMachineMessage@@UAE@XZ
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
// FUNCTION: SHH 0x10e72ea0 ??0TPuzzleBlockSliderStateMachineMessage@@QAE@XZ
// FUNCTION: SHH 0x10e72f20 ?GetTypeInfo@TPuzzleBlockSliderStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e72f50 ?IsTypeOf@TPuzzleBlockSliderStateMachineMessage@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e72fd0 ?GetParentTypeInfo@TPuzzleBlockSliderStateMachineMessage@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e73000 ?GetTypeName@TPuzzleBlockSliderStateMachineMessage@@UAEPBDXZ
// FUNCTION: SHH 0x10e73020 ??1TPuzzleBlockSliderStateMachineMessage@@UAE@XZ
// FUNCTION: SHH 0x10e73040 ??_GTPuzzleBlockSliderStateMachineMessage@@UAEPAXI@Z

// FUNCTION: SHH 0x10e73080 ??$rtti_cast@UTWireSwapMessageActionOver@@@@YAPAUTWireSwapMessageActionOver@@PAUTRTTI@@@Z
template TWireSwapMessageActionOver* rtti_cast<TWireSwapMessageActionOver>(TRTTI*);
// FUNCTION: SHH 0x10e730f0 ??$rtti_cast@UTWireSwapMessageTestSolution@@@@YAPAUTWireSwapMessageTestSolution@@PAUTRTTI@@@Z
template TWireSwapMessageTestSolution* rtti_cast<TWireSwapMessageTestSolution>(TRTTI*);
// FUNCTION: SHH 0x10e73160 ??$rtti_cast@UTBlockSliderMessageDoneMoving@@@@YAPAUTBlockSliderMessageDoneMoving@@PAUTRTTI@@@Z
template TBlockSliderMessageDoneMoving* rtti_cast<TBlockSliderMessageDoneMoving>(TRTTI*);

static bool s_bMouseCrapCalculated = false;
// Original unused octagon center; retail initializes it at 0x115275b0 (0x11deefe0).
static TVector2 s_octCenter(0.496093f, 0.566658f);
static TVector2 s_octPts[8] =
{
	TVector2(0.428123f, 0.301386f),
	TVector2(0.564058f, 0.299995f),
	TVector2(0.644526f, 0.466662f),
	TVector2(0.6289f, 0.65555f),
	TVector2(0.547649f, 0.772216f),
	TVector2(0.443742f, 0.773604f),
	TVector2(0.360148f, 0.662492f),
	TVector2(0.344523f, 0.465269f)
};
static TVector2 s_octBoundPts[8] =
{
	TVector2(0.460932f, 0.422214f),
	TVector2(0.533588f, 0.422213f),
	TVector2(0.580461f, 0.502768f),
	TVector2(0.57421f, 0.619434f),
	TVector2(0.530459f, 0.690266f),
	TVector2(0.464052f, 0.688877f),
	TVector2(0.416395f, 0.616654f),
	TVector2(0.411708f, 0.505543f)
};
static TVector2 s_octDiagNormals[8];
static TVector2 s_octBoundEdgeNormals[8];
static TVector2 s_octEdgeNormals[8];
static TVector2 s_clockCenter(0.468293f, 0.50345f);
static TVector2 s_clockMinPts[12] =
{
	TVector2(0.465929f, 0.270006f),
	TVector2(0.537019f, 0.297783f),
	TVector2(0.586237f, 0.382505f),
	TVector2(0.603423f, 0.49917f),
	TVector2(0.584671f, 0.615835f),
	TVector2(0.534668f, 0.697777f),
	TVector2(0.469824f, 0.729721f),
	TVector2(0.402636f, 0.703332f),
	TVector2(0.351854f, 0.618608f),
	TVector2(0.330759f, 0.504717f),
	TVector2(0.347945f, 0.38666f),
	TVector2(0.397163f, 0.299159f)
};
static TVector2 s_clockHourPts[12] =
{
	TVector2(0.440913f, 0.324158f),
	TVector2(0.497942f, 0.324157f),
	TVector2(0.542469f, 0.372766f),
	TVector2(0.569029f, 0.451932f),
	TVector2(0.568246f, 0.546375f),
	TVector2(0.540119f, 0.619984f),
	TVector2(0.494806f, 0.665817f),
	TVector2(0.442461f, 0.664427f),
	TVector2(0.397148f, 0.622759f),
	TVector2(0.369022f, 0.54498f),
	TVector2(0.36746f, 0.456091f),
	TVector2(0.394022f, 0.374146f)
};
static TVector2 s_clockMinDiagNormals[12];
static TVector2 s_clockHourNormals[12];
static TVector2 s_clockHourEdgeNormals[12];
static TVector2 s_clockMinEdgeNormals[12];

inline float operator^(const TVector2& a, const TVector2& b)
{
	return a.x * b.x + a.y * b.y;
}

void CalculateBullshitMouseCrap() // FUNCTION: SHH 0x10e6fe00
{
	for (int i = 0; i < 8; ++i)
	{
		TVector2 diff = s_octPts[(i + 4) % 8] - s_octPts[i];
		s_octDiagNormals[i] = TVector2(diff.y, -diff.x);
		s_octDiagNormals[i].Normalize();

		diff = s_octPts[i] - s_octPts[(i + 1) % 8];
		s_octEdgeNormals[i] = TVector2(diff.y, -diff.x);
		s_octEdgeNormals[i].Normalize();

		diff = s_octBoundPts[i] - s_octBoundPts[(i + 1) % 8];
		s_octBoundEdgeNormals[i] = TVector2(diff.y, -diff.x);
		s_octBoundEdgeNormals[i].Normalize();
	}

	for (int i = 0; i < 12; ++i)
	{
		TVector2 diff = s_clockMinPts[(i + 6) % 12] - s_clockMinPts[i];
		s_clockMinDiagNormals[i] = TVector2(diff.y, -diff.x);
		s_clockMinDiagNormals[i].Normalize();

		diff = s_clockHourPts[(i + 6) % 12] - s_clockHourPts[i];
		s_clockHourNormals[i] = TVector2(diff.y, -diff.x);
		s_clockHourNormals[i].Normalize();

		diff = s_clockMinPts[i] - s_clockMinPts[(i + 1) % 12];
		s_clockMinEdgeNormals[i] = TVector2(diff.y, -diff.x);
		s_clockMinEdgeNormals[i].Normalize();

		diff = s_clockHourPts[i] - s_clockHourPts[(i + 1) % 12];
		s_clockHourEdgeNormals[i] = TVector2(diff.y, -diff.x);
		s_clockHourEdgeNormals[i].Normalize();
	}
}
static inline int RoundToInt(float fValue) { return (int)(fValue + 0.5); } // The original rounding inline; its name is not recorded.
bool TInvestigationFocusState_PuzzleDigitLock::DoesThisInputActivateThisFocusPoint() // FUNCTION: SHH 0x10e70540
{
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		TVector2 mousePos;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(mousePos.x, mousePos.y);
		if (!s_bMouseCrapCalculated)
		{
			CalculateBullshitMouseCrap();
			s_bMouseCrapCalculated = true;
		}
		bool bClockFace = (StrICmp("M09_Alex2", *IStandard->base.pIF->pStaticParams->strLevelName) == 0);
		int nSlotCount;
		TVector2* pDialPoints;
		TVector2* pDialNormals;
		if (bClockFace)
		{
			nSlotCount = 12;
			if (m_numberOfSlots == 60)
			{
				pDialPoints = s_clockMinPts;
				pDialNormals = s_clockMinDiagNormals;
			}
			else
			{
				pDialPoints = s_clockHourPts;
				pDialNormals = s_clockHourNormals;
			}
		}
		else
		{
			pDialPoints = s_octPts;
			pDialNormals = s_octDiagNormals;
			nSlotCount = 8;
		}
		int nSlot = nSlotCount - 1;
		bool bPrevPos = false;
		for (int i = 0; i < nSlotCount; ++i)
		{
			TVector2 toMouse = mousePos - pDialPoints[i];
			float dot = toMouse ^ pDialNormals[i];
			if (bPrevPos && dot < 0.0)
			{
				nSlot = i - 1;
				break;
			}
			if (dot >= 0.0)
				bPrevPos = true;
			else
				bPrevPos = false;
		}
		if (bClockFace)
		{
			if (m_numberOfSlots == 60)
			{
				TVector2 vPt = s_clockMinPts[nSlot] - s_clockCenter;
				TVector2 vNextPt = s_clockMinPts[(nSlot + 1) % 12] - s_clockCenter;
				TVector2 vToMouse = mousePos - s_clockCenter;
				vPt.Normalize();
				vNextPt.Normalize();
				vToMouse.Normalize();
				float totalAngle = MACos(vNextPt ^ vPt);
				float curAngle = MACos(vToMouse ^ vPt);
				int minute = RoundToInt((curAngle / totalAngle) * 5.0);
				unk1A0 = nSlot * 5 + minute;
				return true;
			}
			if (nSlot != m_currentSlot)
			{
				unk1A0 = nSlot;
				return true;
			}
		}
		else
		{
			bool bInside = true;
			bInside = true;
			for (int i = 0; i < 8; ++i)
			{
				if (((mousePos - pDialPoints[i]) ^ s_octEdgeNormals[i]) < 0.0)
				{
					bInside = false;
					break;
				}
			}
			if (bInside && nSlot != 0)
			{
				unk1A0 = nSlot;
				return true;
			}
		}
	}
	else if (m_bLeftRight)
	{
		switch (m_eInput)
		{
		case INPUT_LSTICK_LT:
		case INPUT_LSTICK_RT:
		case INPUT_LDPAD_LT:
		case INPUT_LDPAD_RT:
			return true;
		}
	}
	else
	{
		switch (m_eInput)
		{
		case INPUT_LSTICK_UP:
		case INPUT_LSTICK_DN:
		case INPUT_LDPAD_UP:
		case INPUT_LDPAD_DN:
			return true;
		}
	}
	return false;
}

bool TInvestigationFocusState_PuzzleDigitLock::IsCursorInBounds(int mode) // FUNCTION: SHH 0x10e70b70
{
	if (!s_bMouseCrapCalculated)
	{
		CalculateBullshitMouseCrap();
		s_bMouseCrapCalculated = true;
	}

	TVector2 mousePos;
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(mousePos.x, mousePos.y);

	bool result = true;
	if (StrICmp("M09_Alex2", *IStandard->base.pIF->pStaticParams->strLevelName) == 0)
	{
		for (int i = 0; i < 12; ++i)
		{
			if (((mousePos - s_clockHourPts[i]) ^ s_clockHourEdgeNormals[i]) < 0.0)
			{
				result = false;
				break;
			}
		}
	}
	else
	{
		for (int i = 0; i < 8; ++i)
		{
			if (((mousePos - s_octBoundPts[i]) ^ s_octBoundEdgeNormals[i]) < 0.0)
			{
				result = false;
				break;
			}
		}
	}

	if (mode == 0)
		return result;
	return true;
}
