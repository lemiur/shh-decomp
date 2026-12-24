#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_IInvestigationPuzCtlrKeypad.h"
#include "SHV_IInvestigationFocusState_Puzzles.h"
#include "SHV_IInvestigationPuzCtlrWireSwap.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "InstanceManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../SrcCore/GCore/TFontManager.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "VariableOperationNames.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"
#ifdef FindResource
#undef FindResource
#endif

// flags: /D RND_EXTERNAL
// GLOBAL: SHH 0x11def83c
TArray<TString> IInvestigationPuzzle_Keypad::s_dVariableArray;
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

INSTANCE_IMPLEMENT(IInvestigationPuzzle_Keypad, IInvestigationPuzzleController) // FUNCTION: SHH 0x10e82ef0 // FUNCTION: SHH 0x10e82f00 // FUNCTION: SHH 0x10e82f10 // FUNCTION: SHH 0x10e82f20 // FUNCTION: SHH 0x10e82f30


// Starts with nothing entered and no button pressed, and creates the data that the puzzle file fills. In the
// editor, also prepares the list of variables to choose from.
IInvestigationPuzzle_Keypad::IInvestigationPuzzle_Keypad() // FUNCTION: SHH 0x10e82f70
	: m_textOffset(0.0f, 0.0f, 0.0f), m_textHeightScale(1.0f), m_textWidthScale(1.0f),
	  m_solutionEntered(""), m_pHighlightedButton(0), m_pButton(0), m_bButtonDown(false), m_timer(0.0f),
	  m_bSolutionTimerStarted(false), m_bInAction(false), m_bColorTextForFailure(false), m_ActionTimer(0.0f)
{
	m_pXMLData = new TXMLKeypadPuzzleControllerData;
	m_pXMLData->SetFocusPointType(TYPE_PUZZLE_KEYPAD);
	unk331 = true;
	if (TGO::RunningEditor() && s_dVariableArray.IsEmpty())
		s_dVariableArray.Add("None");
}
// Deletes the puzzle data, including the buttons.
IInvestigationPuzzle_Keypad::~IInvestigationPuzzle_Keypad() // FUNCTION: SHH 0x10e831c0
{
	delete m_pXMLData;
	m_pXMLData = 0;
}
// Sets the keypad prompt and takes the names of the two code variables out of their "name, type" text.
bool IInvestigationPuzzle_Keypad::Init() // FUNCTION: SHH 0x10e832c0
{
	if (!IInvestigationPuzzleController::Init())
		return false;

	GetPuzzleControllerData()->GetFocusPointGrid().SetInvitation(TIDStringLiteral("IDS_INVESTIGATION_KEYPAD"));

	const int BufferLength = 256;
	char ConvertBuffer[256];

	if (!m_UpperdigitsVariable.IsEmpty())
	{
		int StringLength = StrChr(*m_UpperdigitsVariable, ',') - *m_UpperdigitsVariable;
		StrNCpy(ConvertBuffer, *m_UpperdigitsVariable, StringLength);
		ASSERT(StringLength < BufferLength);
		ConvertBuffer[StringLength] = 0;
		m_upperDigitsVarTID = TIDString(ConvertBuffer);
	}

	if (!m_LowerdigitsVariable.IsEmpty())
	{
		int StringLength = StrChr(*m_LowerdigitsVariable, ',') - *m_LowerdigitsVariable;
		StrNCpy(ConvertBuffer, *m_LowerdigitsVariable, StringLength);
		ASSERT(StringLength < BufferLength);
		ConvertBuffer[StringLength] = 0;
		m_lowerDigitsVarTID = TIDString(ConvertBuffer);
	}
	return true;
}

// Runs the button press and the delay before success, and draws the entered digits: gray while typing, green
// for the right code and red for a wrong one.
void IInvestigationPuzzle_Keypad::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e83660
{
	if (m_bSolutionTimerStarted)
	{
		if (m_timer < 0.0f)
		{
			if (!m_bButtonDown && !m_bSolved)
			{
				m_bSolved = true;
				if (GetPuzzleControllerData()->m_successSound.IsValid())
				{
					GetPuzzleControllerData()->m_successSound.Play();
				}
				SendAllTriggers();
			}
		}
		else
		{
			m_timer -= params.elapsed;
		}
	}

	IInvestigationPuzzleController::Tick(params);

	if (m_bInAction)
	{
		if (!m_bButtonDown && !AMeshIsMoving())
		{
			m_bButtonDown = true;
			m_timer = GetPuzzleControllerData()->m_buttonDepressedTime - params.elapsed;
			if (m_pButton->m_sound.IsValid())
			{
				m_pButton->m_sound.Play();
			}
		}
		else if (m_bButtonDown && m_timer > 0.0f)
		{
			m_timer -= params.elapsed;
		}
		else if (m_bButtonDown && m_timer <= 0.0f)
		{
			UnpressButton();
		}
	}
	else if (m_bButtonDown && !AMeshIsMoving())
	{
		m_bButtonDown = false;
		TWireSwapMessageActionOver message;
		GetInvestigationPtr()->GetActiveFocusPoint()->GetState()->PuzzleControllerMessage(&message);
		m_pButton = 0;
	}

	TMatrix4 textMat;
	m_textOffset.z += 0.1f;
	Matrix4Construct(textMat, 0.0f, 3.1415927f, 0.0f, m_textOffset);
	m_textOffset.z -= 0.1f;
	textMat = textMat * Mtx_GetWorld();

	unsigned short* pUnicodeString = new unsigned short[m_solutionEntered.Length() + 1];
	TIDString fontName(GetPuzzleControllerData()->m_fontName);
	float stringWidth;
	if (m_solutionEntered.Length() > 0)
	{
		TString temp;
		temp.SetToChar((*m_solutionEntered)[0], 1);
		temp.UnicodeString(pUnicodeString, 2);
		stringWidth = TGO::GetFontManager()->GetStringWidth(fontName, pUnicodeString) * m_textWidthScale;
		textMat.rl += textMat.rx * stringWidth;
	}
	m_solutionEntered.UnicodeString(pUnicodeString, m_solutionEntered.Length() + 1);
	stringWidth = TGO::GetFontManager()->GetStringWidth(fontName, pUnicodeString) * m_textWidthScale;
	textMat.rl -= textMat.rx * stringWidth;

	TFontRenderParams fontRenderParams(textMat);
	unsigned char AlphaValue = (unsigned char)((GetPuzzleControllerData()->m_fFontAlpha / 100.0f) * 255.0f);
	if (m_bColorTextForFailure && m_timer > 0.0f)
	{
		fontRenderParams.startColor = TColor(AlphaValue, 255, 0, 0);
		fontRenderParams.renderColor = TColor(AlphaValue, 255, 0, 0);
		m_timer -= params.elapsed;
	}
	else if (m_bSolutionTimerStarted)
	{
		fontRenderParams.startColor = TColor(AlphaValue, 0, 255, 0);
		fontRenderParams.renderColor = TColor(AlphaValue, 0, 255, 0);
	}
	else
	{
		fontRenderParams.startColor = TColor(AlphaValue, 175, 175, 175);
		fontRenderParams.renderColor = TColor(AlphaValue, 175, 175, 175);
		m_bColorTextForFailure = false;
	}

	fontRenderParams.widthScale = m_textWidthScale;
	fontRenderParams.heightScale = m_textHeightScale;
	fontRenderParams.pUnicodeString = pUnicodeString;
	fontRenderParams.renderList = TRndScene::GetDefaultWorldListID();
	fontRenderParams.fontName = fontName;
	TGO::GetFontManager()->RenderString(fontRenderParams);

	delete [] pUnicodeString;
	pUnicodeString = 0;

	GetPuzzleControllerData()->HighlightButtons(m_pHighlightedButton);
	if (!IInvestigation::GetActiveInvestigation())
	{
		End();
	}
}





// Exposes the position and scale of the digits on the display and the two variables that hold the upper and
// lower half of the code.
void IInvestigationPuzzle_Keypad::Prop_Serialize() // FUNCTION: SHH 0x10e841f0
{
	TScriptDef* pScriptDef = GetClassScriptDef();
	IInvestigationPuzzleController::Prop_Serialize();
	pScriptDef->Prop_AddFlt("Text Offset X", m_textOffset.x, 4, -1e+38f, 1e+38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Text Offset Y", m_textOffset.y, 4, -1e+38f, 1e+38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Text Height Scale", m_textHeightScale, 4, 0.0001f, 1e+38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddFlt("Text Width Scale", m_textWidthScale, 4, 0.0001f, 1e+38f)->nSlayEdPropType = 2;
	TProperty* pProp = 0;
	if (TGO::RunningEditor())
	{
		pProp = pScriptDef->Prop_AddDynDrpStr("Upper Digits Variable", m_UpperdigitsVariable, 0, s_dVariableArray);
		pProp->nSlayEdPropType = 0x102;
		pProp->SetHelpText("Variable containing the upper 3 digits of the keypad code.");
		pProp = pScriptDef->Prop_AddDynDrpStr("Lower Digits Variable", m_LowerdigitsVariable, 0, s_dVariableArray);
		pProp->nSlayEdPropType = 0x102;
		pProp->SetHelpText("Variable containing the lower 3 digits of the keypad code.");
	}
	else
	{
		pProp = pScriptDef->Prop_AddStr("Upper Digits Variable", m_UpperdigitsVariable, 0);
		pProp = pScriptDef->Prop_AddStr("Lower Digits Variable", m_LowerdigitsVariable, 0);
	}
}





// Returns whether the keypad has been solved. The digits themselves are checked when a button comes back up.
bool IInvestigationPuzzle_Keypad::TestForSolution() // FUNCTION: SHH 0x10e843d0
{
	return m_bSolved;
}
// Presses a button, lets a waiting button move or remembers the highlighted one. Ignored once solved.
void IInvestigationPuzzle_Keypad::PuzzleStateMachineMessage(TPuzzleStateMachineMessage* pMessage) // FUNCTION: SHH 0x10e843f0
{
	if (m_bSolved)
		return;
	TPuzzleWireSwapActionMessage* pAction = rtti_cast<TPuzzleWireSwapActionMessage>(pMessage);
	if (pAction && !m_bSolutionTimerStarted && !m_bSolved)
	{
		pAction->m_bStartActionDelay = true;
		PressButton(pAction->m_location);
	}
	TPuzzleWireSwapActionDelayOverMessage* pDelMsg = rtti_cast<TPuzzleWireSwapActionDelayOverMessage>(pMessage);
	if (pDelMsg)
		m_bMeshMovementPaused = false;
	TPuzzleWireSwapHighlightMessage* pHighlight = rtti_cast<TPuzzleWireSwapHighlightMessage>(pMessage);
	if (pHighlight)
		m_pHighlightedButton = GetPuzzleControllerData()->GetButton(pHighlight->m_location);
}










// Starts the puzzle, unless it is already solved.
void IInvestigationPuzzle_Keypad::Start() // FUNCTION: SHH 0x10e844c0
{
	if (m_bSolved)
		return;
	Parent::Start();
}

// Puts the buttons and sounds in place, activates the focus points unless solved and aligns the display text.
void IInvestigationPuzzle_Keypad::InitInLevel() // FUNCTION: SHH 0x10e844f0
{
	IInvestigationPuzzleController::InitInLevel();
	GetPuzzleControllerData()->m_successSound.Set3DPosition(Mtx_GetWorld());
	GetPuzzleControllerData()->m_failureSound.Set3DPosition(Mtx_GetWorld());
	TXMLFocusPointGrid& focusPointGrid = GetPuzzleControllerData()->GetFocusPointGrid();
	const TArray<TXMLFocusPointref>& focusRefs = focusPointGrid.GetFocusPointRefs();
	for (int i = focusRefs.Length() - 1; i >= 0; --i)
	{
		const TXMLFocusPointref& focusRef = focusRefs.At(i);
		IInvestigationFocusPoint* pFocus = focusRef.GetFocusPoint();
		TFocusPointGridLocationMessage message;
		message.m_location = focusRef.GetLocation();
		if (pFocus)
		{
			TXMLKeypadButton* pButton = GetPuzzleControllerData()->GetButton(message.m_location);
			if (pButton)
			{
				const TMatrix4& mtx = pFocus->Mtx_GetWorld();
				pButton->m_pMesh->Update_Base(mtx, 1.0f, 1.0f, TVector::ZERO);
				pButton->m_sound.Set3DPosition(mtx);
			}
		}
		if (pFocus)
		{
			pFocus->GetState()->PuzzleControllerMessage(&message);
			if (!m_bSolved)
				pFocus->Activate();
		}
	}
	m_textOffset.x -= GetTextWidth();
}












// Sets the solution to the two code variables, written one after the other. Leading zeros are lost. If one of
// the variables does not exist, the solution from the puzzle file stays.
void IInvestigationPuzzle_Keypad::SetSolutionFromVariables() // FUNCTION: SHH 0x10e846e0
{
	TVariableDefinition* pUpper = 0;
	TVariableDefinition* pLowerVar = 0;
	TVariableDefinition upperVariableDef;
	TVariableDefinition lowerVariableDef;
	if (!m_upperDigitsVarTID.IsEmpty() && TVariableSystem::GetInstance()->GetVariableDefinition(m_upperDigitsVarTID, upperVariableDef))
		pUpper = &upperVariableDef;
	if (!m_lowerDigitsVarTID.IsEmpty() && TVariableSystem::GetInstance()->GetVariableDefinition(m_lowerDigitsVarTID, lowerVariableDef))
		pLowerVar = &lowerVariableDef;
	if (pUpper && pLowerVar)
		GetPuzzleControllerData()->m_solution.Set("%d%d", pUpper->m_nValue, pLowerVar->m_nValue);
}











// Starts to push in the button at this location. The movement waits for the end of the action delay.
void IInvestigationPuzzle_Keypad::PressButton(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e84880
{
	m_pButton = GetPuzzleControllerData()->GetButton(location);
	ASSERT(m_pButton);
	TVector offset(0.0f, 0.0f, GetPuzzleControllerData()->m_offsetDistance * -1.0);
	TMatrix4 oldLocation = m_pButton->m_pMesh->m_pModel->GetWorldTransform();
	TMatrix4 newLocation = oldLocation;
	TVector worldOffset;
	Matrix3Transform(&worldOffset, oldLocation.Get_Matrix3(), &offset);
	newLocation.rl = newLocation.rl + worldOffset;
	MoveMesh(m_pButton->m_pMesh, oldLocation, newLocation, GetPuzzleControllerData()->m_buttonPressTime);
	m_bMeshMovementPaused = true;
	m_bInAction = true;
}
// Enters the button's digit (a negative value clears) and lets it back up. Also checks for cheat codes.
void IInvestigationPuzzle_Keypad::UnpressButton() // FUNCTION: SHH 0x10e84a60
{
	ASSERT(m_pButton);
	if (m_pButton->m_buttonValue >= 0)
	{
		bool bPlayError = true;
		if (m_secretCodeTracker.Length() < 10)
		{
			m_secretCodeTracker.Append(TString("%d", m_pButton->m_buttonValue));
			if (m_secretCodeTracker == TString("9496981548"))
			{
				SetSolutionFromVariables();
				m_solutionEntered.Set(GetPuzzleControllerData()->m_solution.GetBufPtr());
				m_bSolutionTimerStarted = true;
				m_timer = GetPuzzleControllerData()->m_successSoundDelay;
				bPlayError = false;
			}
			else if (m_secretCodeTracker == TString("9496981550"))
			{
				IObject* pPlayer = TGO::GetPlayer();
				pPlayer->m_health = TGHealth(0.0f);
				bPlayError = false;
			}
			else if (m_secretCodeTracker == TString("9496981537"))
			{
				IEngine()->pDynamicParams->armageddon = true;
				bPlayError = false;
			}
			else if (m_secretCodeTracker == TString("5646928766"))
			{
				ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
				pPlayer->m_health = TGHealth(65535.0f);
				SetSolutionFromVariables();
				m_solutionEntered.Set(GetPuzzleControllerData()->m_solution.GetBufPtr());
				m_bSolutionTimerStarted = true;
				m_timer = GetPuzzleControllerData()->m_successSoundDelay;
				bPlayError = false;
			}
			else if (m_secretCodeTracker == TString("9496981544"))
			{
				bPlayError = false;
			}
		}
		if (m_solutionEntered.Length() < GetPuzzleControllerData()->m_maxNumberOfEntries)
		{
			m_solutionEntered.Append(TString("%d", m_pButton->m_buttonValue));
			SetSolutionFromVariables();
			if (m_solutionEntered == GetPuzzleControllerData()->m_solution)
			{
				m_bSolutionTimerStarted = true;
				m_timer = GetPuzzleControllerData()->m_successSoundDelay;
			}
			else if (m_solutionEntered.Length() == GetPuzzleControllerData()->m_maxNumberOfEntries)
			{
				if (GetPuzzleControllerData()->m_failureSound.IsValid())
					GetPuzzleControllerData()->m_failureSound.Play();
				m_timer = GetPuzzleControllerData()->m_failureTextColorTimer;
				m_bColorTextForFailure = true;
			}
		}
		else if (bPlayError)
		{
			if (GetPuzzleControllerData()->m_failureSound.IsValid())
				GetPuzzleControllerData()->m_failureSound.Play();
			m_timer = GetPuzzleControllerData()->m_failureTextColorTimer;
			m_bColorTextForFailure = true;
		}
	}
	else
	{
		m_secretCodeTracker.Empty();
		m_solutionEntered.Empty();
	}
	TVector offset(0.0f, 0.0f, GetPuzzleControllerData()->m_offsetDistance * 1.0);
	TMatrix4 oldLocation = m_pButton->m_pMesh->m_pModel->GetWorldTransform();
	TMatrix4 newLocation = oldLocation;
	TVector worldOffset;
	Matrix3Transform(&worldOffset, oldLocation.Get_Matrix3(), &offset);
	newLocation.rl = newLocation.rl + worldOffset;
	MoveMesh(m_pButton->m_pMesh, oldLocation, newLocation, GetPuzzleControllerData()->m_buttonPressTime);
	m_bInAction = false;
}
// Also draws a box where the digits will appear and collects the variables to choose from in the editor.
void IInvestigationPuzzle_Keypad::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e85620
{
	IInvestigationPuzzleController::SlayEd_QueryDrawInfo(dList);
	if (TGO::RunningEngine())
		return;
	float textHeight = GetTextHeight();
	float textWidth = GetTextWidth();
	TInstRenderDataBox* pBox = new TInstRenderDataBox(
		TVector(textWidth, textHeight, 0.1f),
		TVector((float)(m_textOffset.x - textWidth * 0.5), (float)(m_textOffset.y - textHeight * 0.5), 0.1f),
		false);
	dList.Add(pBox);

	const TArray<TVariableDefinition>& dVarDefs = TVariableSystem::GetInstance()->GetDefinitionList();
	if (!dVarDefs.IsEmpty())
	{
		s_dVariableArray.Reset();
		s_dVariableArray.SetLength(dVarDefs.Length(), TString());
		for (int i = 0, n = dVarDefs.Length(); i < n; ++i)
		{
			const TVariableDefinition& varDef = dVarDefs[i];
			s_dVariableArray[i].Set("%s, %s", *varDef.m_name.ToString(), TVariableDefinition::VarTypeEnumToName(varDef.m_eType));
		}
	}
	if (s_dVariableArray.IsEmpty())
		s_dVariableArray.Add("none");
}




























































// Takes all stick and d-pad directions. Once the keypad is solved it takes only the back button, without acting
// on it.
bool IInvestigationPuzzle_Keypad::IsThisInputConsumed(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e859f0
{
	if (m_bSolved)
	{
		if (input == INPUT_BACK)
			return true;
		return false;
	}
	switch (input)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LSTICK_DN:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_UP:
	case INPUT_LDPAD_DN:
	case INPUT_LDPAD_LT:
	case INPUT_LDPAD_RT:
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		return true;
	}
	return false;
}
// Remembers a stick or d-pad direction for ActionStart. Returns false for other inputs and once solved.
bool IInvestigationPuzzle_Keypad::DoesThisInputCauseAction(TInvestigationInputEnum input) // FUNCTION: SHH 0x10e85a40
{
	if (m_bSolved)
		return false;
	switch (input)
	{
	case INPUT_LSTICK_UP:
	case INPUT_LSTICK_DN:
	case INPUT_LSTICK_LT:
	case INPUT_LSTICK_RT:
	case INPUT_LDPAD_UP:
	case INPUT_LDPAD_DN:
	case INPUT_LDPAD_LT:
	case INPUT_LDPAD_RT:
	case INPUT_RSTICK_UP:
	case INPUT_RSTICK_DN:
	case INPUT_RSTICK_LT:
	case INPUT_RSTICK_RT:
		m_LastInput = input;
		return true;
	}
	return false;
}
// Selects the next button in the pressed direction, skipping the gap at (1, 3), and pauses for 0.1 seconds.
void IInvestigationPuzzle_Keypad::ActionStart() // FUNCTION: SHH 0x10e85a90
{
	IInvestigationFocusPoint* pFP = m_pInvestigation->GetActiveFocusPoint();
	TXML2DGridLocation location(1, 1);
	if (pFP)
	{
		TXML2DGridLocation fpLoc = pFP->GetState()->GetLocation();
		if (fpLoc.IsValidLocation())
		{
			TXML2DGridLocation newLoc = fpLoc;
			switch (m_LastInput)
			{
			case INPUT_LSTICK_LT:
			case INPUT_LDPAD_LT:
			case INPUT_RSTICK_LT:
				newLoc.SetXCoord(newLoc.GetXCoord() - 1);
				if (newLoc == TXML2DGridLocation(1, 3))
					newLoc.SetXCoord(newLoc.GetXCoord() - 1);
				break;
			case INPUT_LSTICK_RT:
			case INPUT_LDPAD_RT:
			case INPUT_RSTICK_RT:
				newLoc.SetXCoord(newLoc.GetXCoord() + 1);
				if (newLoc == TXML2DGridLocation(1, 3))
					newLoc.SetXCoord(newLoc.GetXCoord() + 1);
				break;
			case INPUT_LSTICK_UP:
			case INPUT_LDPAD_UP:
			case INPUT_RSTICK_UP:
				if (newLoc == TXML2DGridLocation(2, 3))
					newLoc.SetXCoord(newLoc.GetXCoord() - 1);
				newLoc.SetYCoord(newLoc.GetYCoord() - 1);
				break;
			case INPUT_LSTICK_DN:
			case INPUT_LDPAD_DN:
			case INPUT_RSTICK_DN:
				newLoc.SetYCoord(newLoc.GetYCoord() + 1);
				if (newLoc == TXML2DGridLocation(1, 3))
					newLoc.SetXCoord(newLoc.GetXCoord() + 1);
				break;
			}
			location = newLoc;
		}
	}
	if (location.IsValidLocation())
	{
		m_pButton = GetPuzzleControllerData()->GetButton(location);
		m_ActionTimer = 0.0f;
		if (m_pButton)
		{
			IInvestigationFocusPoint* pNewFP = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(location)->GetFocusPoint();
			m_pInvestigation->SelectNewFocus(pNewFP);
			m_ActionTimer = 0.1f;
		}
	}
}



















// Returns true during the short pause after another button was selected.
bool IInvestigationPuzzle_Keypad::ActionTick(float elapsed) // FUNCTION: SHH 0x10e85df0
{
	if (m_ActionTimer > 0.0)
	{
		m_ActionTimer -= elapsed;
		return true;
	}
	return false;
}
// Returns the height of the display text in world units.
float IInvestigationPuzzle_Keypad::GetTextHeight() // FUNCTION: SHH 0x10e85e40
{
	return TGO::GetFontManager()->GetStringHeight(TIDString(GetPuzzleControllerData()->m_fontName)) * m_textHeightScale;
}
// Returns the width that six digits take on the display, measured with "888888".
float IInvestigationPuzzle_Keypad::GetTextWidth() // FUNCTION: SHH 0x10e85ee0
{
	TString TempSolution("888888");
	int charCount = TempSolution.Length() + 1;
	unsigned short* pBuf = new unsigned short[charCount];
	TempSolution.UnicodeString(pBuf, charCount);
	float fWidth = m_textWidthScale * TGO::GetFontManager()->GetStringWidth(TIDString(GetPuzzleControllerData()->m_fontName), pBuf);
	delete[] pBuf;
	return fWidth;
}
// Hides only the buttons; the keypad object itself is not ghosted.
void IInvestigationPuzzle_Keypad::Ghost() // FUNCTION: SHH 0x10e86010
{
	GhostButtons(true);
}
// Shows the buttons again.
void IInvestigationPuzzle_Keypad::UnGhost() // FUNCTION: SHH 0x10e86030
{
	GhostButtons(false);
}
// Takes the buttons out of the scene (true) or puts them back in (false).
void IInvestigationPuzzle_Keypad::GhostButtons(bool bHidden) // FUNCTION: SHH 0x10e86050
{
	TXMLFocusPointGrid& focusPointGrid = GetPuzzleControllerData()->GetFocusPointGrid();
	const TArray<TXMLFocusPointref>& focusRefs = focusPointGrid.GetFocusPointRefs();
	for (int i = focusRefs.Length() - 1; i >= 0; --i)
	{
		const TXMLFocusPointref& focusRef = focusRefs.At(i);
		IInvestigationFocusPoint* pFocus = focusRef.GetFocusPoint();
		TFocusPointGridLocationMessage message;
		message.m_location = focusRef.GetLocation();
		if (pFocus)
		{
			TXMLKeypadButton* pButton = GetPuzzleControllerData()->GetButton(message.m_location);
			if (pButton)
			{
				if (bHidden)
					pButton->m_pMesh->RemoveFromDefaultWorldRenderList();
				else
					pButton->m_pMesh->AddToDefaultWorldRenderList(0);
			}
		}
	}
}
// Returns true if the mouse is over the screen box of the button at this focus point.
bool IInvestigationPuzzle_Keypad::IsCursorInBounds(IInvestigationFocusPoint* pFocusPoint) // FUNCTION: SHH 0x10e86180
{
	TXMLKeypadButton* pButton = 0;
	TXMLFocusPointref* pFocusPointRef = GetPuzzleControllerData()->GetFocusPointGrid().GetFocusPointRef(pFocusPoint);
	if (pFocusPointRef)
		pButton = GetPuzzleControllerData()->GetButton(pFocusPointRef->GetLocation());

	if (pButton)
	{
		TBoundBox bounds;
		pButton->m_pMesh->GetLocalBounds(0, bounds);
		bounds.m_vMin = pButton->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMin);
		bounds.m_vMax = pButton->m_pMesh->m_pModel->GetWorldTransform() * TVector(bounds.m_vMax);
		TVector2 min;
		TVector2 max;
		ConvertToScreenBounds(bounds, min, max);
		float x, y;
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPosScreenSpace(x, y);
		if (x >= min.x && x < max.x && y >= min.y && y < max.y)
			return true;
	}
	return false;
}
// Reads the timing, fonts, solution, sounds, textures and buttons. Asserts unless there are 11 buttons.
void TXMLKeypadPuzzleControllerData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e86500
{
	TXMLPuzzleControllerData::XML_Serialize(f);
	f.XML_Attr("ButtonPressTime", m_buttonPressTime);
	f.XML_Attr("ButtonDepressedTime", m_buttonDepressedTime);
	f.XML_Attr("FontName", m_fontName);
	f.XML_Attr("FontAlphaPercentage", m_fFontAlpha);
	f.XML_Attr("Solution", m_solution);
	f.XML_Attr("OffsetDistance", m_offsetDistance);
	f.XML_Attr("SuccessSound", m_successSoundName);
	f.XML_Attr("FailureSound", m_failureSoundName);
	f.XML_Attr("SuccessSoundDelay", m_successSoundDelay);
	f.XML_Attr("MaxEntries", m_maxNumberOfEntries);
	f.XML_Attr("FailureTextColorTimer", m_failureTextColorTimer);
	f.XML_Attr("FailureFontName", m_failureFontName);
	f.XML_Attr("NormalTextureSpec", m_normalTextureSpec);
	f.XML_Attr("NormalTextureDiff", m_normalTextureDiff);
	f.XML_Attr("HighlightTextureSpec", m_hightlightTextureSpec);
	f.XML_Attr("HighlightTextureDiff", m_hightlightTextureDiff);
	f.XML_ElementList("Button", m_buttons, INT_MAX);
	ASSERTMSG(m_buttons.Length() == 11, TString("Keypad puzzle has %d buttons should be 11", m_buttons.Length()));
}


// Deletes the buttons along with the base data.
void TXMLKeypadPuzzleControllerData::Clear() // FUNCTION: SHH 0x10e86770
{
	TXMLPuzzleControllerData::Clear();
	m_buttons.Clear();
}
// Loads the success, failure and button sounds. Always returns true; a missing sound only gives a warning.
bool TXMLKeypadPuzzleControllerData::Init() // FUNCTION: SHH 0x10e867a0
{
	if (TGO::RunningEngine())
	{
		if (!m_successSoundName.IsEmpty() && !m_successSound.Init(m_successSoundName))
			Warning(WARNING_Programming, TString("Success Sound Failed Init"));
		if (!m_failureSoundName.IsEmpty() && !m_failureSound.Init(m_failureSoundName))
			Warning(WARNING_Programming, TString("Failure Sound Failed Init"));
	}
	for (int i = m_buttons.Length() - 1; i >= 0; --i)
		m_buttons.At(i).Init();
	return true;
}







// Preloads the button textures and models when the game itself runs.
void TXMLKeypadPuzzleControllerData::PreCacheDataFromXML() // FUNCTION: SHH 0x10e86a10
{
	if (TGO::RunningEngine())
	{
		IStandard->base.pIF->pRes->PreCache(m_normalTextureSpec, RESOURCETYPE_TEXTURE, 0);
		IStandard->base.pIF->pRes->PreCache(m_normalTextureDiff, RESOURCETYPE_TEXTURE, 0);
		IStandard->base.pIF->pRes->PreCache(m_hightlightTextureSpec, RESOURCETYPE_TEXTURE, 0);
		IStandard->base.pIF->pRes->PreCache(m_hightlightTextureDiff, RESOURCETYPE_TEXTURE, 0);
		for (int i = m_buttons.Length() - 1; i >= 0; --i)
			m_buttons.At(i).PreCacheDataFromXML();
	}
}





// Loads the display font, the buttons and the normal and highlighted textures in the running game, and a
// failure font that is never drawn with. The editor creates only the base data.
void TXMLKeypadPuzzleControllerData::CreateXMLAssets() // FUNCTION: SHH 0x10e86bb0
{
	if (TGO::RunningEngine())
	{
		TXMLPuzzleControllerData::CreateXMLAssets();

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(m_fontName, RESOURCETYPE_BINARY_XML))
			TGO::GetFontManager()->LoadFont(*m_fontName);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(m_fontName, RESOURCETYPE_XML))
			TGO::GetFontManager()->LoadFont(*m_fontName);

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(m_failureFontName, RESOURCETYPE_BINARY_XML))
			TGO::GetFontManager()->LoadFont(*m_failureFontName);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(m_failureFontName, RESOURCETYPE_XML))
			TGO::GetFontManager()->LoadFont(*m_failureFontName);

		for (int i = m_buttons.Length() - 1; i >= 0; --i)
			m_buttons.At(i).CreateXMLAssets();

		if (IStandard->base.pIF->pRes->QueryResourceExists(m_normalTextureSpec, RESOURCETYPE_TEXTURE))
		{
			m_textureNSpec = IStandard->base.pIF->pRes->FindResource(TIDString(m_normalTextureSpec), RESOURCETYPE_TEXTURE);
			IStandard->base.pIF->Res()->Lock(m_textureNSpec.m_pResBase, 0);
		}
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_normalTextureDiff, RESOURCETYPE_TEXTURE))
		{
			m_textureNDiff = IStandard->base.pIF->pRes->FindResource(TIDString(m_normalTextureDiff), RESOURCETYPE_TEXTURE);
			IStandard->base.pIF->Res()->Lock(m_textureNDiff.m_pResBase, 0);
		}
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_hightlightTextureSpec, RESOURCETYPE_TEXTURE))
		{
			m_textureHSpec = IStandard->base.pIF->pRes->FindResource(TIDString(m_hightlightTextureSpec), RESOURCETYPE_TEXTURE);
			IStandard->base.pIF->Res()->Lock(m_textureHSpec.m_pResBase, 0);
		}
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_hightlightTextureDiff, RESOURCETYPE_TEXTURE))
		{
			m_textureHDiff = IStandard->base.pIF->pRes->FindResource(TIDString(m_hightlightTextureDiff), RESOURCETYPE_TEXTURE);
			IStandard->base.pIF->Res()->Lock(m_textureHDiff.m_pResBase, 0);
		}
	}
	if (TGO::RunningEditor())
		TXMLPuzzleControllerData::CreateXMLAssets();
}

































// Returns true if every button lies on the keypad's grid and the base data is valid.
bool TXMLKeypadPuzzleControllerData::ValidatePuzzleData() // FUNCTION: SHH 0x10e87300
{
	for (int i = m_buttons.Length() - 1; i >= 0; --i)
	{
		if (!m_buttons[i].ValidateData())
			return false;
	}
	return TXMLPuzzleControllerData::ValidatePuzzleData();
}


// Gives the highlighted button its own textures, or a red tint if there are none, and all others the normal
// ones. Works only while this keypad's investigation waits for a choice or an action.
void TXMLKeypadPuzzleControllerData::HighlightButtons(TXMLKeypadButton* m_pHighlighted) // FUNCTION: SHH 0x10e87370
{
	if (!IInvestigation::AnInvestigationIsActive())
		return;
	if (!IInvestigation::GetActiveInvestigation()->IsOverInteractionTarget())
		return;
	if (IInvestigation::GetActiveInvestigation() != m_focusPointGrid.GetFocusPointRef(m_buttons[0].m_location)->GetFocusPoint()->GetInvestigationObject())
		return;

	for (int i = 0; i < m_buttons.Length(); ++i)
	{
		if (m_buttons[i].m_pMesh->m_pModel.IsResourceValid())
		{
			if (!m_pHighlighted || &m_buttons[i] != m_pHighlighted)
			{
				if (m_textureNSpec.IsPtrValid())
					m_buttons[i].m_pMesh->m_pModel->VisualHint_Texture(m_textureNSpec, TResource<TRndMaterial>(), 1, false);
				if (m_textureNDiff.IsPtrValid())
					m_buttons[i].m_pMesh->m_pModel->VisualHint_Texture(m_textureNDiff, TResource<TRndMaterial>(), 0, false);
			}
			else
			{
				if (m_textureHSpec.IsPtrValid())
					m_buttons[i].m_pMesh->m_pModel->VisualHint_Texture(m_textureHSpec, TResource<TRndMaterial>(), 1, false);
				if (m_textureHDiff.IsPtrValid())
					m_buttons[i].m_pMesh->m_pModel->VisualHint_Texture(m_textureHDiff, TResource<TRndMaterial>(), 0, false);
				if (!m_textureHSpec.IsPtrValid() && !m_textureHDiff.IsPtrValid())
					m_buttons[i].m_pMesh->m_pModel->VisualHint_Tint(1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
			}
		}
	}
}







// Returns the button at this grid location, or null if there is none.
TXMLKeypadButton* TXMLKeypadPuzzleControllerData::GetButton(const TXML2DGridLocation& location) // FUNCTION: SHH 0x10e87a40
{
	for (int i = m_buttons.Length() - 1; i >= 0; --i)
	{
		if (m_buttons.At(i).m_location == location)
			return &m_buttons.At(i);
	}
	return 0;
}








// Reads the mesh, the digit, the sound and the grid location of the button.
void TXMLKeypadButton::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e87ae0
{
	f.XML_Attr("MeshName", m_meshName);
	f.XML_Attr("ButtonValue", m_buttonValue);
	f.XML_Attr("SoundName", m_soundName);
	f.XML_Element("puzzles:Location", m_location, 0, "id");
}
// Loads the sound of the button when the game itself runs, and warns if that fails.
void TXMLKeypadButton::Init() // FUNCTION: SHH 0x10e87b50
{
	if (TGO::RunningEngine())
	{
		if (!m_soundName.IsEmpty() && !m_sound.Init(m_soundName))
			Warning(WARNING_Programming, TString("Button Press Sound Init Failed for locaiton %d %d", m_location.GetXCoord(), m_location.GetYCoord()));
	}
}


// Preloads the model of the button.
void TXMLKeypadButton::PreCacheDataFromXML() // FUNCTION: SHH 0x10e87ca0 // Open. Original-path relocation verification is pending.
{
	TFileName file(m_meshName, LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(file, RESOURCETYPE_MODEL, 0);
}



// Loads the mesh of the button and adds it to the scene.
void TXMLKeypadButton::CreateXMLAssets() // FUNCTION: SHH 0x10e87d10
{
	m_meshSpec.m_file.Set(m_meshName);
	m_pMesh = new TGMMesh;
	m_pMesh->Load(m_meshSpec);
	m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
}


// Returns true if the button lies within the 3 by 4 grid of a keypad.
bool TXMLKeypadButton::ValidateData() // FUNCTION: SHH 0x10e87de0
{
	if (!m_location.ValidateData(3, 4))
		return false;
	return true;
}





























































































// FUNCTION: SHH 0x10e87e30 static ValidateName














































































































#include "../../Slayer/StdGlobal/StdGlobalParams.h"

// FUNCTION: SHH 0x10e89b60 ??0?$TArray@UTXMLKeypadButton@@@@QAE@XZ
// FUNCTION: SHH 0x10e89be0 ??1?$TArray@UTXMLKeypadButton@@@@UAE@XZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
// FUNCTION: SHH 0x10e89ce0 ?Clear@?$TArray@UTXMLKeypadButton@@@@QAEXXZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
// FUNCTION: SHH 0x10e89d70 ?OnHeapSwitch@?$TArray@UTXMLKeypadButton@@@@UAEXXZ
// FUNCTION: SHH 0x10e89db0 ?OnHeapReset@?$TArray@UTXMLKeypadButton@@@@UAEXXZ // Open. The inline keypad-button destructor body is needed for the retail template expansion.
// FUNCTION: SHH 0x10e8a210 ?At@?$TArray@UTXMLKeypadButton@@@@QAEAAUTXMLKeypadButton@@H@Z
// FUNCTION: SHH 0x10e8a310 ??$Destroy@PAUTXMLKeypadButton@@@opt@@YAXPAUTXMLKeypadButton@@0@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e8a460 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
// FUNCTION: SHH 0x10e8a700 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z // Open. Retail and the reconstruction take different XML formatter inline paths or reserve different frame space.
// FUNCTION: SHH 0x10e8a860 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z
// FUNCTION: SHH 0x10e8aa30 ?SetLength@?$TArray@UTXMLKeypadButton@@@@QAEXHABUTXMLKeypadButton@@@Z
// FUNCTION: SHH 0x10e8ac80 ?Add@?$TArray@UTXMLKeypadButton@@@@QAEHABUTXMLKeypadButton@@@Z
// FUNCTION: SHH 0x10e8aef0 ?Erase@?$TArray@UTXMLKeypadButton@@@@QAEXPAUTXMLKeypadButton@@0@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e8aff0 ?SetAllocLength@?$TArray@UTXMLKeypadButton@@@@QAEXH@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e8b170 ?Expand@?$TArray@UTXMLKeypadButton@@@@AAEXH@Z
// FUNCTION: SHH 0x10e8b2f0 ?Allocate@?$TArray@UTXMLKeypadButton@@@@CAPAUTXMLKeypadButton@@H@Z
// FUNCTION: SHH 0x10e8b340 ?MoveToNewBuffer@?$TArray@UTXMLKeypadButton@@@@AAEXXZ
// FUNCTION: SHH 0x10e8a1d0 ??_G?$TArray@UTXMLKeypadButton@@@@UAEPAXI@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e8a370 ??1TXMLKeypadButton@@QAE@XZ // Open. The owning mesh pointer requires the full TGMMesh declaration for virtual deletion.
// FUNCTION: SHH 0x10e8a630 ??0TXMLKeypadButton@@QAE@XZ
// FUNCTION: SHH 0x10e8ab80 ??0TXMLKeypadButton@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10e8b210 ??4TXMLKeypadButton@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e89370 ??0TXMLKeypadPuzzleControllerData@@QAE@XZ // Requires a construction site in the script object.
// FUNCTION: SHH 0x10e89610 ??_ETXMLKeypadPuzzleControllerData@@UAEPAXI@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e89650 ??1TXMLKeypadPuzzleControllerData@@UAE@XZ // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e89920 ??_EIInvestigationPuzzle_Keypad@@UAEPAXI@Z
// FUNCTION: SHH 0x10e8b560 ?CreateInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e8b6e0 ?GetTypeInfo@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e8b710 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e8b8b0 ??_G?$TScriptDefTemplate@UIInvestigationPuzzle_Keypad@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e89fd0 ??$XML_ElementList@UTXMLKeypadButton@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLKeypadButton@@@@H@Z
// FUNCTION: SHH 0x10e8b3c0 ??$UninitializedCopy@PAUTXMLKeypadButton@@PAU1@@opt@@YAXPAUTXMLKeypadButton@@00@Z
// FUNCTION: SHH 0x10e8b490 ??$MoveOpt@PAUTXMLKeypadButton@@PAU1@@detail@opt@@YAXPAUTXMLKeypadButton@@00U?$IsPODTag@$0A@@01@@Z // Open. The keypad record cleanup or mesh-spec copy expansion differs from retail.
// FUNCTION: SHH 0x10e89e80 ??$rtti_cast@UTPuzzleWireSwapActionMessage@@@@YAPAUTPuzzleWireSwapActionMessage@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10e89ef0 ??$rtti_cast@UTPuzzleWireSwapActionDelayOverMessage@@@@YAPAUTPuzzleWireSwapActionDelayOverMessage@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10e89f60 ??$rtti_cast@UTPuzzleWireSwapHighlightMessage@@@@YAPAUTPuzzleWireSwapHighlightMessage@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10e89ac0 ??0TRndVisualHintT_Texture@@QAE@AAU?$TResource@UTRndTexture@@@@I_N@Z
// FUNCTION: SHH 0x10e89b10 ?Length@?$TSList@PAUIInvestigation@@@@QBEHXZ
// FUNCTION: SHH 0x10e89960 ?GetTypeInfo@TWireSwapMessageActionOver@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e89990 ?IsTypeOf@TWireSwapMessageActionOver@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e89a10 ?GetParentTypeInfo@TWireSwapMessageActionOver@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e89a40 ?GetTypeName@TWireSwapMessageActionOver@@UAEPBDXZ
// FUNCTION: SHH 0x10e89a60 ??1TWireSwapMessageActionOver@@UAE@XZ
// FUNCTION: SHH 0x10e89a80 ??_ETWireSwapMessageActionOver@@UAEPAXI@Z
