#include "RenderAPI.h"
#include "CharTickEventTypeNames.h"
#include "CharLoadEventTypeNames.h"
#include <ScriptSequenceEditor.h>
#include "TXMLPropertyFormatter.h"
#include "StdDynArray.hpp"
#include "GObjects/CharEvents.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "InteractiveConsoleDebugDisplay.hpp"
#include <dinput.h>
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
// include: c:\slayer\pc\srccore\gcore
#include "XMLDataLoader.hpp"
#include "ICharacter.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "Scene/RndScene.h"
#include "ScriptCharacter.h"
#include "GObjects/GO.h"
#include "GObjects/ICameraControl.h"
#include "../../Slayer/StdAudio/StdAudioHierarchy.h"
// GLOBAL: SHH 0x11aa3b84
TInGameSequenceEditor* TInGameSequenceEditor::ms_pInstance;
#include "GObjects/CameraTools.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
// Creates all editor windows and fills the sequence window with its playback and event options.
TInGameSequenceEditor::TInGameSequenceEditor() // FUNCTION: SHH 0x10853fc0
	: m_pSelectedCharacter(NULL)
	, m_eState(PREINIT_STATE)
	, m_pCreateEventGroup(NULL)
	, m_pCreateLoadEventGroup(NULL)
	, m_tickTime(0.0f)
	, m_bTickOnce(false), m_bStepFrame(false), m_bTickOnceBack(false), m_bStepFrameBack(false)
	, m_bTicking(true), m_tickTimeValue(1.0f)
	, m_bShowScrubber(true), m_bCharacterChanged(false), m_bCreateTickEvent(false), m_bCreateLoadEvent(false)
	, m_bPlayFromCursor(false), m_currentPlayFromCursorFrame(-1), m_bPlayToCursor(false), m_currentPlayToCursorFrame(-1)
	, m_bIgnoreEvents(false), m_ePositioningWindow(MAIN_WINDOW), m_bPositioningWindow(false)
{
	m_bUseControllerInput = true;

	m_bLockInput = true;

	IStandard->base.pIF->lpConsole->AddDebugDisplay("Select Character", this, 60, -1, false, false);
	AddSecondaryTitle(TString(" ||LT Select Sequence"), TColor(255, 255, 255, 255));




	m_pCharacterSelectedGroup = new TInGameCharacterSelectedGroup(this);
	GetCharacterSelectedGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Select Sequence", GetCharacterSelectedGroup(), 60, -1, false, false);

	GetCharacterSelectedGroup()->AddSecondaryTitle(TString("Select Character RT||LT Sequence Selected"), TColor(255, 255, 255, 255));
	ChangeWindowState(false, GetCharacterSelectedGroup(), false);




	m_pSequenceSelectedGroup = new TInGameSequenceSelectedGroup(this);
	GetSequenceSelectedGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Sequence Selected", GetSequenceSelectedGroup(), 60, -1, false, false);

	GetSequenceSelectedGroup()->AddSecondaryTitle(TString("Select Sequence RT||LT Selected Sequence Events"), TColor(255, 255, 255, 255));
	ChangeWindowState(false, GetSequenceSelectedGroup(), false);




	m_pSelectedEventsGroup = new TInGameEditEventsGroup(this);
	GetSelectedEventsGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Selected Sequence Events", GetSelectedEventsGroup(), 60, -1, false, false);

	GetSelectedEventsGroup()->AddSecondaryTitle(TString("Sequence Selected RT||LT All Sequence Event"), TColor(255, 255, 255, 255));
	GetSelectedEventsGroup()->SetFocus(false);




	m_pAllEventsGroup = new TInGameEditEventsGroup(this);
	GetAllEventsGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("All Sequence Event", GetAllEventsGroup(), 60, -1, false, false);

	GetAllEventsGroup()->AddSecondaryTitle(TString("Selected Sequence Events RT|| "), TColor(255, 255, 255, 255));




	ChangeWindowState(false, m_pAllEventsGroup, false);

	m_pSoundListGroup = new TInGameSoundListGroup(this);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Sound List", GetSoundListGroup(), 60, -1, false, false);




	m_pCreateEventGroup = new TInGameCreateTickEventGroup(this);

	GetCreateTickEventGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Create Tick Event", GetCreateTickEventGroup(), 60, -1, false, false);




	m_pCreateLoadEventGroup = new TInGameCreateLoadEventGroup(this);

	GetCreateLoadEventGroup()->CreateMainGroup(NULL);
	IStandard->base.pIF->lpConsole->AddDebugDisplay("Create Load Event", GetCreateLoadEventGroup(), 60, -1, false, false);
	GetSequenceSelectedGroup()->m_pCurrentFrameElement = new TI_C_D_D_Element(GetSequenceSelectedGroup());
	TI_C_D_D_Element::SetStandard(GetSequenceSelectedGroup()->m_pCurrentFrameElement, false);
	GetSequenceSelectedGroup()->m_pCurrentFrameElement->SetText(TString("Current Frame = %d", m_timeScrubber.GetCurrentFrame()));

	GetSequenceSelectedGroup()->m_pCurrentFrameElement->SetCanHaveFocus(false);
	GetSequenceSelectedGroup()->AddElementToMainGroup(GetSequenceSelectedGroup()->m_pCurrentFrameElement);
	TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), TString("Create New Tick Event"), m_bCreateTickEvent);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);


	pToggle = new TI_C_D_D_ElementToggle(m_pSequenceSelectedGroup, TString("Create New Load Event"), m_bCreateLoadEvent);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	m_pSequenceSelectedGroup->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), TString("Loop Sequence"), GetSequenceSelectedGroup()->m_bLoopAnim);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), TString("Show Time Scrubber"), m_bShowScrubber);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Play", m_bTicking);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Play From Cursor", m_bPlayFromCursor);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Play To Cursor", m_bPlayToCursor);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Step Time", m_bTickOnce);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Step Time Back", m_bTickOnceBack);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Step Frame", m_bStepFrame);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	pToggle = new TI_C_D_D_ElementToggle(GetSequenceSelectedGroup(), "Step Frame Back", m_bStepFrameBack);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->m_bDisplayFieldValue = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pToggle);

	TI_C_D_D_ElementEdit* pEdit = new TI_C_D_D_ElementEdit(GetSequenceSelectedGroup());
	TI_C_D_D_ElementEdit::SetStandard(pEdit, true);
	TI_C_D_D_FieldFloat* pFloatField = new TI_C_D_D_FieldFloat(GetSequenceSelectedGroup(), TString("Animation Speed"), m_tickTimeValue, 0.1f);
	pEdit->AddField(pFloatField);
	pFloatField = new TI_C_D_D_FieldFloat(GetSequenceSelectedGroup(), TString("Time Scrubber Size X"), m_timeScrubber.m_extents.x, 0.1f);
	pEdit->AddField(pFloatField);
	pFloatField = new TI_C_D_D_FieldFloat(GetSequenceSelectedGroup(), TString("Time Scrubber Size Y"), m_timeScrubber.m_extents.y, 0.1f);
	pEdit->AddField(pFloatField);







	TI_C_D_D_FieldSlong* pSlongField = new TI_C_D_D_FieldSlong(this, TString("Event Movement Throttle"), m_moveThrottle, 1);
	pEdit->AddField(pSlongField);
	pEdit->m_bDrawParent = false;
	GetSequenceSelectedGroup()->AddElementToMainGroup(pEdit);


}
// Removes the seven child windows from the console and frees them.
TInGameSequenceEditor::~TInGameSequenceEditor() // FUNCTION: SHH 0x10856a10 // Verify the console-owned window removals and member unwind sequence.
{
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pCharacterSelectedGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pSequenceSelectedGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pSelectedEventsGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pAllEventsGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pSoundListGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pCreateEventGroup);
	IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(m_pCreateLoadEventGroup);
}
// Binds the editor's keys, sets up three of the child windows and loads the user options.
bool TInGameSequenceEditor::Init() // FUNCTION: SHH 0x10856d00
{
	ASSERT(m_eState == PREINIT_STATE);
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;

	ChangeState(STARTUP_STATE);

	m_backCommand.SetMasterDisplay(this);
	m_backCommand.AddCommand(0x2a);
	m_backCommand.AddCommand(0x07);
	m_forwardCommand.SetMasterDisplay(this);
	m_forwardCommand.AddCommand(0x1d);
	m_forwardCommand.AddCommand(0x18);
	m_selectEventCommand.SetMasterDisplay(this);
	m_selectEventCommand.AddCommand(0xd2);
	m_selectEventCommand.AddCommand(0x09);
	m_deselectEventCommand.SetMasterDisplay(this);
	m_deselectEventCommand.AddCommand(0xc7);
	m_deselectEventCommand.AddCommand(0x04);
	m_startWindowPositionCommand.SetMasterDisplay(this);
	m_moveWindowUpCommand.SetMasterDisplay(this);
	m_moveWindowDownCommand.SetMasterDisplay(this);
	m_moveEventBackCommand.SetMasterDisplay(this);
	m_moveEventForwardtCommand.SetMasterDisplay(this);
	m_moveWindowUpCommand.AddCommand(0xc8);
	m_moveWindowUpCommand.AddCommand(0x28);
	m_moveWindowDownCommand.AddCommand(0xd0);
	m_moveWindowDownCommand.AddCommand(0x29);
	m_moveEventBackCommand.AddCommand(0x26);
	m_moveEventBackCommand.AddCommand(0xcb);
	m_moveEventBackCommand.AddCommand(0x2a);
	m_moveEventBackCommand.SetHoldThrottle(2);
	m_moveEventForwardtCommand.AddCommand(0x27);
	m_moveEventForwardtCommand.AddCommand(0x2b);
	m_moveEventForwardtCommand.AddCommand(0xcd);
	m_moveEventForwardtCommand.SetHoldThrottle(2);
	m_setCameraOffsetCommand.SetMasterDisplay(this);
	m_reloadSoundListCommand.SetMasterDisplay(this);
	m_lockCameraCommand.SetMasterDisplay(this);
	m_lockCameraCommand.AddCommand(0x43);
	m_lockCameraCommand.AddCommand(0x44);
	m_lockCameraCommand.SetAndCommands(true);
	m_lockCameraCommand.SetHoldThrottle(30);
	m_togglePlay.SetMasterDisplay(this);
	m_togglePlay.AddCommand(0x06);
	m_togglePlay.AddCommand(0xcf);
	m_togglePlayFromCursor.SetMasterDisplay(this);
	m_togglePlayFromCursor.AddCommand(0x35);
	m_togglePlayToCursor.SetMasterDisplay(this);
	m_togglePlayToCursor.AddCommand(0x34);
	m_toggleCommand.SetMasterDisplay(this);
	m_toggleCommand.AddCommand(0x05);
	m_exitCommand.SetMasterDisplay(this);
	m_exitCommand.AddCommand(0x01);
	m_deleteEventCommand.SetMasterDisplay(this);
	m_deleteEventCommand.AddCommand(0xd3);
	bool bRet = m_pCharacterSelectedGroup->Init() && m_pAllEventsGroup->Init() && m_pSequenceSelectedGroup->Init();
	ReadInUserOptions(false);
	return bRet;
}











// Runs the editor for one frame: draws its windows, reads the input that belongs to the current state, and
// works out how far the selected character's sequence moves on (m_tickTime), including loops between the two
// cursors. In window positioning mode the input only moves windows, but no key is bound that starts this mode.
// While the console is open, the editor is just drawn.
void TInGameSequenceEditor::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10857920
{

	m_bIgnoreEvents = false;
	m_tickTime = 0.0f;

	if (IStandard->base.pIF->lpConsole->GetActive())
	{
		SetInputHasBeenUsed(true);
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
		return;
	}

	if (m_bPositioningWindow)
	{
		if (m_startWindowPositionCommand.On(true))
		{
			m_bPositioningWindow = !m_bPositioningWindow;
			ChangeWindowState(true, GetCreateTickEventGroup(), false);
			ChangeWindowState(true, GetSoundListGroup(), false);
			AlterWindowVisibility(false, GetCreateTickEventGroup());
			AlterWindowVisibility(false, GetSoundListGroup());
			AlterWindowVisibility(false, GetCreateLoadEventGroup());
			ChangeWindowState(true, GetCreateLoadEventGroup(), false);
			ChangeWindowState(false, this, true);
			ChangeWindowState(false, GetSequenceSelectedGroup(), false);
			ChangeWindowState(false, GetCharacterSelectedGroup(), false);
			ChangeWindowState(false, GetAllEventsGroup(), false);

			switch (m_eState)
			{
			case CHARACTERSELECT_STATE:
			case ERROR_STATE:
				ChangeWindowState(true, this, false);
				break;
			case CHARACTERSELECTED_STATE:
				ChangeWindowState(true, GetCharacterSelectedGroup(), false);
				break;
			case SEQUENCESELECTED_STATE:
				ChangeWindowState(true, GetSequenceSelectedGroup(), false);
				break;
			case EDITALLSEUQENCESSTATE:
				ChangeWindowState(true, GetAllEventsGroup(), false);
				break;
			case EDITSELECTEDSEQUENCES:
				GetSelectedEventsGroup()->SetFocus(true);
				break;
			}
		}










		TVector2 delta(0.0f, 0.0f);

		if (m_moveWindowUpCommand.Held(true) || m_moveWindowUpCommand.On(true))
			delta.y -= 1.0;
		if (m_moveWindowDownCommand.Held(true) || m_moveWindowDownCommand.On(true))
			delta.y += 1.0;
		if (m_moveEventBackCommand.Held(true) || m_moveEventBackCommand.On(true))
			delta.x -= 1.0;
		if (m_moveEventForwardtCommand.Held(true) || m_moveEventForwardtCommand.On(true))
			delta.x += 1.0;
		PositionWindowByDelta(delta);




		if (m_forwardCommand.On(true))
		{
			int window = m_ePositioningWindow;
			window++;
			window = MClamp(window, MAIN_WINDOW, TIME_SCRUBBER);
			m_ePositioningWindow = static_cast<EInGameSequenceEditorWindows>(window);
		}
		if (m_backCommand.On(true))
		{
			int window = m_ePositioningWindow;
			window--;
			window = MClamp(window, MAIN_WINDOW, TIME_SCRUBBER);
			m_ePositioningWindow = static_cast<EInGameSequenceEditorWindows>(window);
		}




		m_bIgnoreInput = true;
		m_bInputUsed = true;
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
		m_bIgnoreInput = false;
		m_bInputUsed = false;
		m_timeScrubber.Tick();
		return;
	}




	m_moveThrottle = MMin(MMax(m_moveThrottle, 0), 0x7FFFFFFF);
	m_moveEventForwardtCommand.SetHoldThrottle(m_moveThrottle);
	m_moveEventBackCommand.SetHoldThrottle(m_moveThrottle);

	TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);

	if (m_togglePlay.On(true))
		m_bTicking = !m_bTicking;



	if (m_bShowScrubber)
		m_timeScrubber.Tick();



	if (m_eState != CHARACTERSELECT_STATE && CharacterSelected())
		m_timeScrubber.SetCurrentFrame(GetSelectedCharacter()->m_script->GetSequenceTick(0));




	switch (m_eState)
	{
	case PREINIT_STATE:
	case STARTUP_STATE:

		ASSERT(FALSE);
		break;


	case CHARACTERSELECT_STATE:
		GetListOfNearCharactersAndHighlightSelected();
		if (m_forwardCommand.On(true))
			ChangeState(CHARACTERSELECTED_STATE);
		break;




	case ERROR_STATE:
		if (!DisplayingError())
			ChangeState(CHARACTERSELECT_STATE);
		break;





	case CHARACTERSELECTED_STATE:
		GetSelectedCharacter()->m_script->Health_SetAmount(GetSelectedCharacter()->m_script->Health_GetMax());
		if (m_forwardCommand.On(true))
			ChangeState(SEQUENCESELECTED_STATE);
		if (m_backCommand.On(true))
			ChangeState(CHARACTERSELECT_STATE);
		if (m_lockCameraCommand.Held(true))
			TGO::Interface_MasterCamera()->Debug_SetCameraLocked(!TGO::Interface_MasterCamera()->Debug_IsCameraLocked());
		break;








	case SEQUENCESELECTED_STATE:
		if (m_lockCameraCommand.Held(true))
			TGO::Interface_MasterCamera()->Debug_SetCameraLocked(!TGO::Interface_MasterCamera()->Debug_IsCameraLocked());


		if (m_setCameraOffsetCommand.On(true))
		{
			IObject* pCamera = TGO::GetCamera();
			if (pCamera && CharacterSelected())
			{
				TMatrix4 charMat(GetSelectedCharacter()->Mtx_GetWorld());
				m_initialCameraOffset = pCamera->Mtx_GetWorld().rl - charMat.rl;
				charMat.rl = TVector::ZERO;
				TMatrix4 charMatInv;
				Matrix4Inverse(&charMatInv, &charMat);
				m_initialCameraOffset = charMatInv * m_initialCameraOffset;
			}
		}






		if (m_startWindowPositionCommand.On(true))
		{
			m_bPositioningWindow = m_eState != CREATING_TICK_EVENT && m_eState != DO_FINAL_OUTPUT;
			if (m_bPositioningWindow)
			{
				AlterWindowVisibility(true, GetCreateTickEventGroup());
				ChangeWindowState(false, GetCreateTickEventGroup(), true);
				AlterWindowVisibility(true, GetCreateLoadEventGroup());
				ChangeWindowState(false, GetCreateLoadEventGroup(), true);
				AlterWindowVisibility(true, GetSoundListGroup());
				ChangeWindowState(false, GetSoundListGroup(), true);
				ChangeWindowState(false, this, true);
				ChangeWindowState(false, GetSequenceSelectedGroup(), true);
				ChangeWindowState(false, GetCharacterSelectedGroup(), true);
				GetSelectedEventsGroup()->SetFocus(false);
				ChangeWindowState(false, GetAllEventsGroup(), true);
			}
		}




		if (m_reloadSoundListCommand.On(true))
			GetSoundListGroup()->LookUpSoundList();
		if (m_togglePlayFromCursor.On(true))
			m_bPlayFromCursor = !m_bPlayFromCursor;
		if (m_togglePlayToCursor.On(true))
			m_bPlayToCursor = !m_bPlayToCursor;




		if (m_bTickOnce)
		{
			m_bTickOnce = false;
			m_tickTime = m_tickTimeValue * TTickTime::TicksToTime(1);
		}



		if ((m_moveEventBackCommand.On(true) || m_moveEventBackCommand.Held(true)) && TGO::Interface_MasterCamera()->Debug_IsCameraLocked())
		{
			MoveSelectedEvents(-1);
			m_tickTime = TTickTime::TicksToTime(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks()) - TTickTime::TicksToTime(1);
			m_tickTime /= GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
			m_bIgnoreEvents = true;
		}
		if (m_bStepFrameBack)
		{
			m_bStepFrameBack = false;
			m_tickTime = TTickTime::TicksToTime(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks()) - TTickTime::TicksToTime(1);
			m_tickTime /= GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
			m_bIgnoreEvents = true;
		}












		if ((m_moveEventForwardtCommand.On(true) || m_moveEventForwardtCommand.Held(true)) && TGO::Interface_MasterCamera()->Debug_IsCameraLocked())
		{
			MoveSelectedEvents(1);
			m_tickTime = TTickTime::TicksToTime(1);
			m_tickTime /= GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
		}
		if (m_bStepFrame)
		{
			m_bStepFrame = false;
			m_tickTime = TTickTime::TicksToTime(1);
			m_tickTime /= GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
		}
		if (m_bTickOnceBack)
		{
			m_bTickOnceBack = false;
			GetSequenceSelectedGroup()->GetSequence()->SetLooping(true);
			m_tickTime = TTickTime::TicksToTime(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks()) - m_tickTimeValue * TTickTime::TicksToTime(1);
			m_bIgnoreEvents = true;
		}







		if (m_bPlayFromCursor && m_currentPlayFromCursorFrame == -1)
		{
			m_currentPlayFromCursorFrame = m_timeScrubber.GetCurrentFrame();
			m_timeScrubber.m_dMarkers.Add(m_currentPlayFromCursorFrame);
		}
		else if (!m_bPlayFromCursor && m_currentPlayFromCursorFrame != -1)
		{
			m_timeScrubber.m_dMarkers.RemoveItem(m_currentPlayFromCursorFrame);
			m_currentPlayFromCursorFrame = -1;
		}
		if (m_bPlayToCursor && m_currentPlayToCursorFrame == -1)
		{
			m_currentPlayToCursorFrame = m_timeScrubber.GetCurrentFrame();
			m_timeScrubber.m_dMarkers.Add(m_currentPlayToCursorFrame);
		}
		else if (!m_bPlayToCursor && m_currentPlayToCursorFrame != -1)
		{
			m_timeScrubber.m_dMarkers.RemoveItem(m_currentPlayToCursorFrame);
			m_currentPlayToCursorFrame = -1;
		}


		GetSelectedCharacter()->m_script->Health_SetAmount(GetSelectedCharacter()->m_script->Health_GetMax());
		if (m_bCreateTickEvent)
		{
			m_bCreateTickEvent = false;
			ChangeState(CREATING_TICK_EVENT);
		}
		if (m_bCreateLoadEvent)
		{
			m_bCreateLoadEvent = false;
			ChangeState(CREATING_LOAD_EVENT);
		}
		if (m_forwardCommand.On(true))
			ChangeState(EDITSELECTEDSEQUENCES);
		if (m_backCommand.On(true))
			ChangeState(CHARACTERSELECTED_STATE);
		if (m_selectEventCommand.On(true))
		{
			m_timeScrubber.SelectAllEventsAtCurrentFrame();
			GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
		}
		if (!m_bTicking && m_deselectEventCommand.On(true))
		{
			m_timeScrubber.DeSelectAllEvents();
			GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
		}
		if (m_bTicking)
		{
			m_timeScrubber.DeSelectAllEvents();
			GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
		}
		if (m_deleteEventCommand.On(true))
			DeleteSelectedEvents();
		break;






	case EDITALLSEUQENCESSTATE:
		GetSelectedCharacter()->m_script->Health_SetAmount(GetSelectedCharacter()->m_script->Health_GetMax());
		if (m_selectEventCommand.On(true))
		{
			TInGameSequenceEditorEventElement* pEvent = rtti_cast<TInGameSequenceEditorEventElement>(GetAllEventsGroup()->GetFocusElement());

			ASSERT(pEvent);
			if (!pEvent->m_pEvent->IsSelected())
				m_timeScrubber.SelectEvent(pEvent->m_pEvent);
			GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
		}
		if (m_deselectEventCommand.On(true))
		{
			TInGameSequenceEditorEventElement* pEvent = rtti_cast<TInGameSequenceEditorEventElement>(GetAllEventsGroup()->GetFocusElement());




			ASSERT(pEvent);
			if (pEvent->m_pEvent->IsSelected())
			{
				m_timeScrubber.DeSelectEvent(pEvent->m_pEvent);
				GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
			}
		}
		if (m_backCommand.On(true) && !GetAllEventsGroup()->Editing())
			ChangeState(EDITSELECTEDSEQUENCES);
		if (m_deleteEventCommand.On(true))
			DeleteSelectedEvents();
		break;









	case EDITSELECTEDSEQUENCES:
		ASSERT(m_pAllEventsGroup);
		GetSelectedCharacter()->m_script->Health_SetAmount(GetSelectedCharacter()->m_script->Health_GetMax());
		if (m_deselectEventCommand.On(true))
		{
			TInGameSequenceEditorEventElement* pEvent = rtti_cast<TInGameSequenceEditorEventElement>(GetSelectedEventsGroup()->GetFocusElement());
			if (pEvent)
			{
				m_timeScrubber.DeSelectEvent(pEvent->m_pEvent);
				GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
			}
		}
		if (m_forwardCommand.On(true) && !GetSelectedEventsGroup()->Editing())
			ChangeState(EDITALLSEUQENCESSTATE);
		if (m_backCommand.On(true) && !GetSelectedEventsGroup()->Editing())
			ChangeState(SEQUENCESELECTED_STATE);
		if (m_deleteEventCommand.On(true))
			DeleteSelectedEvents();
		break;

	case CREATING_TICK_EVENT:
		if (GetCreateTickEventGroup()->EventCreationDone())
			ChangeState(SEQUENCESELECTED_STATE);
		break;

	case CREATING_LOAD_EVENT:
		if (GetCreateLoadEventGroup()->EventCreationDone())
			ChangeState(SEQUENCESELECTED_STATE);
		break;

	case DO_FINAL_OUTPUT:
		if (m_toggleCommand.On(true))
		{
			TI_C_D_D_Element* pFocus;
			if (m_pMainGroup)
				pFocus = m_pMainGroup->GetFocusElement();
			else
				pFocus = NULL;
			if (pFocus)
			{
				if (!TCharEventTreeSerializer::SerializeTreeToXML(pFocus->GetText()))
				{
					ErrorMessage(TString("Cannot Write File %s", pFocus->GetText().GetBufPtr()), 180);
					ErrorMessage(TString("Is this file checked out from Perforce"), 180);
				}
				if (SetVariableStateFinalOutput())
					AlterWindowVisibility(false, this);
			}
		}
		if (m_bCreateTickEvent)
		{
			m_bCreateTickEvent = false;
			if (TCharEventTreeSerializer::SerializeTreesToXML())
				AlterWindowVisibility(false, this);
			else
			{
				ErrorMessage(TString("Remaining files could not be written"), 180);
				ErrorMessage(TString("Are these files checked out from perforce"), 180);
				SetVariableStateFinalOutput();
			}
		}
		if (m_bCreateLoadEvent)
		{
			m_bCreateLoadEvent = false;
			AlterWindowVisibility(false, this);
		}
		break;























	default:
		ASSERT(FALSE);
		break;
	}


	if (m_bTicking)
		m_tickTime = m_tickTimeValue * TTickTime::TicksToTime(1);



	if (m_bPlayFromCursor && m_bTicking)
	{
		float endFrame;
		if (m_bPlayToCursor)
			endFrame = static_cast<float>(m_currentPlayToCursorFrame);
		else
			endFrame = static_cast<float>(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks()) - 1.0;
		float currentFrame = GetSelectedCharacter()->m_script->GetSequenceTick(0) + TTickTime::TimeToTicks(m_tickTime) * GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
		if (endFrame <= currentFrame)
		{
			m_tickTime = TTickTime::TicksToTime(m_currentPlayFromCursorFrame);
			m_bIgnoreEvents = true;
		}
	}


	if (m_bPlayToCursor && m_bTicking)
	{
		float endFrame = static_cast<float>(m_currentPlayToCursorFrame);
		float currentFrame = GetSelectedCharacter()->m_script->GetSequenceTick(0) + TTickTime::TimeToTicks(m_tickTime) * GetSelectedCharacter()->m_script->GetSequenceSpeed(0);
		if (endFrame < currentFrame)
		{
			if (m_bPlayFromCursor)
			{
				int loopTicks = static_cast<int>(m_currentPlayFromCursorFrame + GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks() * GetSelectedCharacter()->m_script->GetSequenceSpeed(0) - m_currentPlayToCursorFrame);
				m_tickTime = TTickTime::TicksToTime(loopTicks);
			}
			else
			{
				int loopTicks = static_cast<int>(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks() * GetSelectedCharacter()->m_script->GetSequenceSpeed(0) - m_currentPlayToCursorFrame);
				m_tickTime = TTickTime::TicksToTime(loopTicks);
			}
			m_bIgnoreEvents = true;
		}
	}





}










// Goes back to choosing a character. A character that was selected gets its default sequence, normal ticking,
// collision and movement back, the character list gets the focus, and the camera is unlocked. Always returns
// true.
bool TInGameSequenceEditor::SetVariableStateCharacterSelect() // FUNCTION: SHH 0x1085aff0
{
	if (m_pSelectedCharacter)
	{
		GetSelectedCharacter()->m_script->SetEditorTick(false);
		GetSelectedCharacter()->m_script->ExecuteTransition(GetSelectedCharacter()->m_script->GetDefaultSequence(), 0, 0, 0, 6, 0.0f, false, true);
		GetSelectedCharacter()->Phys_RestoreCollisions();
		GetSelectedCharacter()->Phys_SetTranslationEnabled(true);
	}
	ChangeWindowState(true, this, false);
	ChangeWindowState(false, GetCharacterSelectedGroup(), false);
	ChangeWindowState(false, GetSequenceSelectedGroup(), false);
	ChangeWindowState(false, GetAllEventsGroup(), false);
	GetSelectedEventsGroup()->SetFocus(false);
	GetSequenceSelectedGroup()->m_sequence = NULL;
	m_pMainGroup->DeleteAllElements();
	TGO::Interface_MasterCamera()->Debug_SetCameraLocked(false);
	m_bTicking = false;
	return true;
}
// Puts the chosen character under editor control, points a locked camera at it and lists its sequences.
bool TInGameSequenceEditor::SetVariableStateCharacterSelected() // FUNCTION: SHH 0x1085b380
{
	GetSelectedCharacter()->m_script->ExecuteTransition(GetSelectedCharacter()->m_script->GetDefaultSequence(), 0, 0, 0, 6, 0.0f, false, true);
	GetSelectedCharacter()->m_script->SetEditorTick(true);
	GetSelectedCharacter()->Phys_SetTranslationEnabled(false);
	GetSelectedCharacter()->Phys_TurnOffAllCollisions();
	m_bTicking = false;
	ICameraControlManager* pCamera = TGO::Interface_MasterCamera();
	if (pCamera)
	{
		TMatrix4 charMtx = GetSelectedCharacter()->Mtx_GetWorld();
		TVector pos;
		pos.x = charMtx.rl.x;
		pos.y = charMtx.rl.y;
		pos.z = charMtx.rl.z;
		charMtx.rl = TVector::ZERO;
		TVector offset;
		Matrix4Transform(&offset, &charMtx, &m_initialCameraOffset);
		TVector camOffset;
		camOffset.x = offset.x;
		camOffset.y = offset.y;
		camOffset.z = offset.z;
		TVector camPos = pos + camOffset;
		pos = pos + TVector::UNITY * 0.5f * GetSelectedCharacter()->GetPrimaryBoundHeight();
		TMatrix4 camMtx = ConstructLookatMatrix(camPos, pos, charMtx, false);
		pCamera->Mtx_SetWorld(camMtx, true);
		TGO::Interface_MasterCamera()->Debug_SetCameraLocked(true);
	}
	if (m_bCharacterChanged)
	{
		m_bCharacterChanged = false;
		return GetCharacterSelectedGroup()->StartUp();
	}
	return true;
}
// Plays the chosen sequence and loads its events. Returns false if that fails, but true if none is chosen.
bool TInGameSequenceEditor::SetVariableStateSequenceSelected() // FUNCTION: SHH 0x1085b890
{
	const char* szSeqName = GetCharacterSelectedGroup()->GetSequenceName();
	if (!szSeqName)
		return true;
	scripting::TSequence* pSeq = GetSelectedCharacter()->m_script->FindSequence(szSeqName);
	if (!pSeq)
		return false;
	if (GetSelectedCharacter()->m_script->ExecuteTransition(pSeq, 0, 0, 0, 6, 0.0f, false, true))
	{
		m_bTicking = true;
		m_timeScrubber.ResetEvents();
		GetSequenceSelectedGroup()->SetSequence(pSeq);
		for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
		{
			TCharEvent_Sequence* pSeqEvent = GetSelectedCharacter()->m_eventManagers[i]->m_sequenceTable.GetHash().Find(pSeq->GetName());
			if (pSeqEvent)
			{
				for (int j = pSeqEvent->GetEvents().Length() - 1; j >= 0; --j)
					m_timeScrubber.AddSequenceEvent(pSeqEvent, pSeqEvent->GetEvents()[j]);
			}
		}
		m_timeScrubber.SetNumberOfFrames(pSeq->GetSequenceTicks());
		GetAllEventsGroup()->ExtractEvents(m_timeScrubber);
		GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
		GetSequenceSelectedGroup()->SetDisplayName(TString("Selected Sequence = %s", szSeqName));
		return GetSequenceSelectedGroup()->StartUp();
	}
	else
		return false;
}
// Puts the editor in the error state. Asserts on a fatal error, otherwise shows the message in the window.
void TInGameSequenceEditor::CreateError(const TString& errorString, bool fatalError) // FUNCTION: SHH 0x1085bd60
{
	ChangeState(ERROR_STATE);
	if (fatalError)
	{
		ASSERTMSG(FALSE, errorString);
	}
	else
	{
		ErrorMessage(errorString, 180);
	}
	SetInputHasBeenUsed(true);
}
// Opens the editor windows, turns AI off while they are open and switches to the SlayEd debug camera.
void TInGameSequenceEditor::Show() // FUNCTION: SHH 0x1085be40
{
	TInteractiveConsoleDebugDisplay::Show();
	AlterWindowVisibility(true, GetAllEventsGroup());
	AlterWindowVisibility(true, GetCharacterSelectedGroup());
	AlterWindowVisibility(true, GetSequenceSelectedGroup());
	AlterWindowVisibility(true, GetSelectedEventsGroup());
	ChangeState(CHARACTERSELECT_STATE);
	ICameraControlManager* pCameraManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	m_bSavedAIValue = IStandard->base.pIF->pDynamicParams->aiDisabled;
	IStandard->base.pIF->pDynamicParams->aiDisabled = true;
	m_bCreateTickEvent = false;
	m_bCreateLoadEvent = false;
	m_bCharacterChanged = true;


	if (pCameraManager)
		pCameraManager->Debug_SetCameraMode(1);
}
// Closes all editor windows, restores the AI setting and the normal camera, and saves the user options.
void TInGameSequenceEditor::Hide() // FUNCTION: SHH 0x1085c010
{
	TInteractiveConsoleDebugDisplay::Hide();
	ChangeState(STARTUP_STATE);
	ICameraControlManager* pCameraManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	if (pCameraManager)
		pCameraManager->Debug_SetCameraMode(0);
	IStandard->base.pIF->pDynamicParams->aiDisabled = m_bSavedAIValue;
	AlterWindowVisibility(false, GetAllEventsGroup());
	AlterWindowVisibility(false, GetCharacterSelectedGroup());
	AlterWindowVisibility(false, GetSequenceSelectedGroup());
	AlterWindowVisibility(false, GetSelectedEventsGroup());
	AlterWindowVisibility(false, GetCreateTickEventGroup());
	AlterWindowVisibility(false, GetSoundListGroup());
	AlterWindowVisibility(false, GetCreateLoadEventGroup());
	WriteOutUserOptions();
}

// Rebuilds the list of characters, leaving out disabled and ghosted ones. The character in focus becomes the
// selected one, and a red cylinder is drawn around it.
void TInGameSequenceEditor::GetListOfNearCharactersAndHighlightSelected() // FUNCTION: SHH 0x1085c2a0
{
	if (m_pMainGroup->GetNumberOfElements() > 0)
	{
		bool bCollapsable = m_pMainGroup->IsCollabsable();
		m_pMainGroup->SetCollapsable(false);
		TInGameSequenceEditorCharacterElement* pElement = rtti_cast<TInGameSequenceEditorCharacterElement>(m_pMainGroup->GetFocusElement());

		ASSERT(pElement);
		bool bWasChanged = m_bCharacterChanged;
		m_bCharacterChanged = m_pSelectedCharacter != pElement->m_pCharacter || m_bCharacterChanged;
		if (bWasChanged != m_bCharacterChanged)
			m_timeScrubber.ResetEvents();
		m_pSelectedCharacter = pElement->m_pCharacter;
		m_pMainGroup->SetCollapsable(bCollapsable);
	}
	m_pMainGroup->DeleteAllElements();
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;
	TArray<ICharacter*> dChars;
	TProximity prox;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChars), prox, ICharacter::GetClassScriptDef(), true, -1, true);
	TVector playerPos = pPlayer->Mtx_GetWorld().rl;



	for (int i = 0; i < dChars.Length(); ++i)
	{
		ICharacter* pChar = dChars[i];
		if (pChar->Disabled() || pChar->WaitingForDeletion())
			continue;
		if (pChar->Ghosted())
			continue;
		TInGameSequenceEditorCharacterElement* pElem = new TInGameSequenceEditorCharacterElement(this, pChar);
		TI_C_D_D_Element::SetStandard(pElem, true);
		pElem->SetText(TString("%s_%d", pChar->GetName(), pChar->GetID()));
		m_pMainGroup->AddElement(pElem);
		if (m_pSelectedCharacter == pChar)
			m_pMainGroup->SetFocusElement(pElem);
	}
	bool bCollapsable = m_pMainGroup->IsCollabsable();
	m_pMainGroup->SetCollapsable(false);
	TInGameSequenceEditorCharacterElement* pElement = rtti_cast<TInGameSequenceEditorCharacterElement>(m_pMainGroup->GetFocusElement());















	ASSERT(pElement);
	m_pSelectedCharacter = pElement->m_pCharacter;
	m_pMainGroup->SetCollapsable(bCollapsable);
	TRGBA color(0.5f, 1.0f, 0.0f, 0.0f);
	TRnd3DPrim::Cylinder(m_pSelectedCharacter->Mtx_GetWorld(), m_pSelectedCharacter->GetPrimaryBoundRadius(), m_pSelectedCharacter->GetPrimaryBoundHeight(), color, 6, 6, false, false, -1);
}
TInGameSequenceEditor* TInGameSequenceEditor::Instance() // FUNCTION: SHH 0x1085c890 // Verify the aligned allocation, constructor call and singleton assignment.
{
	if (!ms_pInstance)
		ms_pInstance = new TInGameSequenceEditor;

	return ms_pInstance;
}

// Removes the editor from the console and frees it. The next call to Instance() creates a new one.
void TInGameSequenceEditor::Cleanup() // FUNCTION: SHH 0x1085c920
{
	if (ms_pInstance)
	{
		IStandard->base.pIF->lpConsole->RemoveDebugDisplayAndFreeMemoryAndFreeMemory(ms_pInstance);
		ms_pInstance = 0;
	}
}
// Applies the options saved in SeqEdOpts.xml, or the defaults if asked to or if the file doesn't exist.
void TInGameSequenceEditor::ReadInUserOptions(bool bResetToDefaults) // FUNCTION: SHH 0x1085c960
{
	TInGameSequenceEditorXMLUserOptions options;
	TFileName fileName("SeqEdOpts.xml");
	if (StdGetInterface()->base.pIF->pRes->QueryResourceExists(fileName, 0x15) && !bResetToDefaults)
	{
		StdGetInterface()->base.pIF->pRes->BeginDebugLock();
		bool bLoaded = TXMLDataLoader::XML_Deserialize("UserOptions", options, fileName, true);
		StdGetInterface()->base.pIF->pRes->EndDebugLock();
	}
	SetWindowPosition(options.m_mainWindowPosition);
	GetCharacterSelectedGroup()->SetWindowPosition(options.m_characterSelectedWindowPosition);
	GetSequenceSelectedGroup()->SetWindowPosition(options.m_sequenceSelectedWindowPosition);
	GetAllEventsGroup()->SetWindowPosition(options.m_userInputWindowPosition);
	m_timeScrubber.SetExtents(options.m_timerScrubberExtent);
	m_timeScrubber.SetPosition(options.m_timerScrubberPosition);
	GetSelectedEventsGroup()->SetWindowPosition(options.m_selectedEventsWindowPosition);
	GetSoundListGroup()->SetWindowPosition(options.m_soundListWindowPosition);
	GetCreateTickEventGroup()->SetWindowPosition(options.m_createTickEventWindowPostition);
	m_moveEventBackCommand.SetHoldThrottle(options.m_eventMoveThrottle);
	m_moveEventForwardtCommand.SetHoldThrottle(options.m_eventMoveThrottle);
	m_moveThrottle = options.m_eventMoveThrottle;
	GetCreateLoadEventGroup()->SetWindowPosition(options.m_createLoadEventWindowPostition);
	m_initialCameraOffset = options.m_initialCameraOffset;
}
// Saves window positions, scrubber size, event move throttle and camera offset to SeqEdOpts.xml.
void TInGameSequenceEditor::WriteOutUserOptions() // FUNCTION: SHH 0x1085cd80
{
	TInGameSequenceEditorXMLUserOptions options;
	TFileName fileName("SeqEdOpts.xml");
	options.m_characterSelectedWindowPosition = GetCharacterSelectedGroup()->GetWindowPosition();
	options.m_mainWindowPosition = GetWindowPosition();
	options.m_sequenceSelectedWindowPosition = GetSequenceSelectedGroup()->GetWindowPosition();
	options.m_timerScrubberPosition = m_timeScrubber.GetPosition();
	options.m_timerScrubberExtent = m_timeScrubber.GetExtents();
	options.m_userInputWindowPosition = GetAllEventsGroup()->GetWindowPosition();
	options.m_createTickEventWindowPostition = GetCreateTickEventGroup()->GetWindowPosition();
	options.m_soundListWindowPosition = GetSoundListGroup()->GetWindowPosition();
	options.m_selectedEventsWindowPosition = GetSelectedEventsGroup()->GetWindowPosition();
	options.m_timeScrubberTickIncrement = m_timeScrubber.GetTickTime();
	options.m_createLoadEventWindowPostition = GetCreateLoadEventGroup()->GetWindowPosition();
	options.m_initialCameraOffset = m_initialCameraOffset;
	options.m_eventMoveThrottle = m_moveThrottle;
	TXMLDataLoader::XML_Serialize("UserOptions", options, fileName, NULL);
}





// Moves the editor to a new state and gives the focus to the matching window. Normally only neighboring states
// can follow each other: character, sequence, selected events, all events, and event creation. The error,
// startup and file output states can be entered from almost anywhere. If a state can't be set up, the error
// state follows.
void TInGameSequenceEditor::ChangeState(EInGameSequenceEditorStates eNewState) // FUNCTION: SHH 0x1085d160
{
	if ((m_eState != PREINIT_STATE && eNewState == STARTUP_STATE) || eNewState == ERROR_STATE)
	{
		m_eState = eNewState;
		SetVariableStateCharacterSelect();
		return;
	}

	if (eNewState == DO_FINAL_OUTPUT)
	{
		SetVariableStateFinalOutput();
		m_eState = eNewState;
		SetInputHasBeenUsed(true);
		return;
	}


	switch (m_eState)
	{

	case PREINIT_STATE:
		{
			ASSERT(eNewState == STARTUP_STATE);
			m_eState = eNewState;
		}
		break;
	case STARTUP_STATE:
		{
			ASSERT(eNewState == CHARACTERSELECT_STATE);
			ASSERT(m_pCharacterSelectedGroup);
			ASSERT(m_pSequenceSelectedGroup);
			ASSERT(m_pAllEventsGroup);
			if (!SetVariableStateCharacterSelect())
			{
				CreateError(TString("Cannot set to select character state this should never happen tell Neal"), false);
				return;
			}
			m_eState = eNewState;
		}
		break;
	case CHARACTERSELECT_STATE:
		{
			if (eNewState == CHARACTERSELECTED_STATE)
			{
				ASSERT(m_pSelectedCharacter);
				ASSERT(m_pSequenceSelectedGroup->m_sequence == NULL);
				m_eState = eNewState;
				ChangeWindowState(false, this, false);
				ChangeWindowState(false, GetSequenceSelectedGroup(), false);
				ChangeWindowState(false, GetAllEventsGroup(), false);
				ChangeWindowState(true, GetCharacterSelectedGroup(), false);
				if (!SetVariableStateCharacterSelected())
				{
					CreateError(TString("Cannot set to selected character state this should never happen tell Neal"), false);
					return;
				}
			}
			else
			{
				ASSERT(FALSE);
			}
		}
		break;
	case CHARACTERSELECTED_STATE:
		{
			if (eNewState == CHARACTERSELECT_STATE)
			{
				ChangeWindowState(true, this, false);
				ChangeWindowState(false, GetCharacterSelectedGroup(), false);
				if (!SetVariableStateCharacterSelect())
				{
					CreateError(TString("Cannot set to selected character state this should never happen tell Neal"), false);
					return;
				}
			}
			else if (eNewState == SEQUENCESELECTED_STATE)
			{
				if (!SetVariableStateSequenceSelected())
				{
					CreateError(TString("Cannot set to selected sequence state this should never happen tell Neal"), false);
					return;
				}
				ASSERT(m_pSequenceSelectedGroup->m_sequence);
				ChangeWindowState(false, GetCharacterSelectedGroup(), false);
				ChangeWindowState(true, GetSequenceSelectedGroup(), false);
			}
			else
			{
				ASSERT(FALSE);
			}
			m_eState = eNewState;
		}
		break;
	case SEQUENCESELECTED_STATE:
		{
			if (eNewState == CHARACTERSELECTED_STATE)
			{
				ASSERT(m_pSelectedCharacter);
				ChangeWindowState(true, GetCharacterSelectedGroup(), false);
				ChangeWindowState(false, GetSequenceSelectedGroup(), false);
				SetVariableStateCharacterSelected();
			}
			else if (eNewState == EDITSELECTEDSEQUENCES)
			{
				ChangeWindowState(false, GetSequenceSelectedGroup(), false);

				GetSelectedEventsGroup()->SetFocus(true);
			}
			else if (eNewState == CREATING_TICK_EVENT)
			{
				AlterWindowVisibility(true, GetCreateTickEventGroup());
				ChangeWindowState(false, GetSequenceSelectedGroup(), false);
				m_bTicking = false;
			}
			else if (eNewState == CREATING_LOAD_EVENT)
			{
				AlterWindowVisibility(true, GetCreateLoadEventGroup());
				ChangeWindowState(false, GetSequenceSelectedGroup(), false);
				m_bTicking = false;
			}
			else
			{
				ASSERT(FALSE);
			}
			m_eState = eNewState;
		}
		break;
	case EDITALLSEUQENCESSTATE:
		{
			if (eNewState == EDITSELECTEDSEQUENCES)
			{

				GetSelectedEventsGroup()->SetFocus(true);
				ChangeWindowState(false, GetAllEventsGroup(), false);
			}
			else
			{
				ASSERT(FALSE);
			}
			m_eState = eNewState;
		}
		break;
	case EDITSELECTEDSEQUENCES:
		{
			if (eNewState == SEQUENCESELECTED_STATE)
			{
				ASSERT(m_pSelectedCharacter);
				ASSERT(m_pSequenceSelectedGroup->m_sequence);
				ChangeWindowState(true, GetSequenceSelectedGroup(), false);
				GetSelectedEventsGroup()->SetFocus(false);
			}
			else if (eNewState == EDITALLSEUQENCESSTATE)
			{
				ASSERT(m_pSelectedCharacter);
				ASSERT(m_pSequenceSelectedGroup->m_sequence);

				GetSelectedEventsGroup()->SetFocus(false);
				ChangeWindowState(true, GetAllEventsGroup(), false);
			}
			else
			{
				ASSERT(FALSE);
			}
			m_eState = eNewState;
		}
		break;
	case ERROR_STATE:
		{
			ASSERT(eNewState == CHARACTERSELECT_STATE);
			m_eState = eNewState;
		}
		break;
	case CREATING_TICK_EVENT:
		{
			ASSERT(eNewState == SEQUENCESELECTED_STATE);
			ChangeWindowState(true, GetSequenceSelectedGroup(), false);
			AlterWindowVisibility(false, GetCreateTickEventGroup());
			SetVariableStateSequenceSelected();
			m_eState = eNewState;
		}
		break;
	case CREATING_LOAD_EVENT:
		{
			ASSERT(eNewState == SEQUENCESELECTED_STATE);
			ChangeWindowState(true, GetSequenceSelectedGroup(), false);
			AlterWindowVisibility(false, GetCreateLoadEventGroup());
			SetVariableStateSequenceSelected();
			m_eState = eNewState;
		}
		break;

	default:
		ASSERT(FALSE);
		break;
	}
}
void TInGameSequenceEditor::ChangeWindowState(bool bAvtive, TInteractiveConsoleDebugDisplay* pDisplay, bool bForWindowPositioning) // FUNCTION: SHH 0x1085e160
{
	pDisplay->SetFocus(bAvtive);
	if (bForWindowPositioning)
	{
		pDisplay->SetMainGroupCollapsable(!bAvtive);
		pDisplay->SetMainGroupCollapsed(!bAvtive);
		pDisplay->SetStyle(1);
		pDisplay->SetDrawText(true);
	}
	else
	{
		pDisplay->SetDrawSecondaryTitle(bAvtive);
		if (bAvtive)
		{
			pDisplay->SetStyle(1);
			pDisplay->SetDrawText(true);
		}
		else
		{
			pDisplay->SetStyle(4);
			pDisplay->SetDrawText(false);
		}
	}
}
// Shows or hides the console window of a display.
void TInGameSequenceEditor::AlterWindowVisibility(bool bVisible, TInteractiveConsoleDebugDisplay* pDisplay) // FUNCTION: SHH 0x1085e220
{
	static_cast<TConsoleWindow*>(pDisplay->m_hDbgWnd)->SetVisible(bVisible);
}



// Moves the window that is currently being positioned, which can also be the time scrubber, by delta.
void TInGameSequenceEditor::PositionWindowByDelta(const TVector2& delta) // FUNCTION: SHH 0x1085e240
{
	switch (m_ePositioningWindow)
	{
	case MAIN_WINDOW:
		{
			TVector2 newWindowPosition = GetWindowPosition() + delta;
			SetWindowPosition(newWindowPosition);
			break;
		}
	case CHARACTER_SELECTED_WINDOW:
		{
			TVector2 newWindowPosition = GetCharacterSelectedGroup()->GetWindowPosition() + delta;
			GetCharacterSelectedGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case SEQUENCE_SELECTED_WINDOW:
		{
			TVector2 newWindowPosition = GetSequenceSelectedGroup()->GetWindowPosition() + delta;
			GetSequenceSelectedGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case ALL_SEQUENCE_EVENTS_WINDOW:
		{
			TVector2 newWindowPosition = GetAllEventsGroup()->GetWindowPosition() + delta;
			GetAllEventsGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case SELECTED_SEQUENCE_EVENT_WINDOW:
		{
			TVector2 newWindowPosition = GetSelectedEventsGroup()->GetWindowPosition() + delta;
			GetSelectedEventsGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case SOUND_LIST_WINDOW:
		{
			TVector2 newWindowPosition = GetSoundListGroup()->GetWindowPosition() + delta;
			GetSoundListGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case CREATING_TICK_EVENT_WINDOW:
		{
			TVector2 newWindowPosition = GetCreateTickEventGroup()->GetWindowPosition() + delta;
			GetCreateTickEventGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case CREATING_LOAD_EVENT_WINDOW:
		{
			TVector2 newWindowPosition = GetCreateLoadEventGroup()->GetWindowPosition() + delta;
			GetCreateLoadEventGroup()->SetWindowPosition(newWindowPosition);
			break;
		}
	case TIME_SCRUBBER:
		{
			TVector2 newWindowPosition = m_timeScrubber.GetPosition() + delta;
			m_timeScrubber.SetPosition(newWindowPosition);
			break;
		}
	default:
		ASSERT(FALSE);
		break;
	}
}
// Moves the selected events by some frames. An event that leaves the sequence wraps to its other end.
void TInGameSequenceEditor::MoveSelectedEvents(int frameDelta) // FUNCTION: SHH 0x1085e9f0
{
	m_timeScrubber.MoveSelectedEvents(frameDelta);
}
// Opens the editor or, if it is already open, goes on to saving the changed files. Closes the console.
void TInGameSequenceEditor::ExecuteConsoleCommand() // FUNCTION: SHH 0x1085ea10
{
	if (!GetVisible())
		AlterWindowVisibility(true, this);
	else
		ChangeState(DO_FINAL_OUTPUT);

	IStandard->base.pIF->lpConsole->SetActive(false, false);
}
// Returns whether the editor's main window is open.
bool TInGameSequenceEditor::GetVisible() // FUNCTION: SHH 0x1085ea70
{
	return static_cast<TConsoleWindow*>(m_hDbgWnd)->GetVisible();
}
// Lists the changed event files, with options to write them all or to finish. Returns true if there are none.
bool TInGameSequenceEditor::SetVariableStateFinalOutput() // FUNCTION: SHH 0x1085ea90
{
	SetVariableStateCharacterSelect();
	TArray<TString> dFileNames;
	TCharEventTreeSerializer::GetFileNameList(dFileNames);
	TI_C_D_D_Element* pElement;
	for (int i = dFileNames.Length() - 1; i >= 0; --i)
	{
		pElement = new TI_C_D_D_Element(this);
		TI_C_D_D_Element::SetStandard(pElement, true);
		pElement->SetText(dFileNames[i]);
		AddElementToMainGroup(pElement);
	}
	TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(this, TString("Write Out All Files"), m_bCreateTickEvent);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pToggle);
	pToggle = new TI_C_D_D_ElementToggle(this, TString("Done Writing Files"), m_bCreateLoadEvent);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pToggle);
	m_bPositioningWindow = false;
	TGO::Interface_MasterCamera()->Debug_SetCameraLocked(false);
	return dFileNames.Length() == 0;
}

// Opens the list of the character's loaded sounds to pick one. SelectionDone() tells when that is done, and
// GetRefID() returns the choice: a cue name, not a reference ID. Always returns true.
bool TInGameSequenceEditor::SetSelectRefID() // FUNCTION: SHH 0x1085eda0 // Verify the inline group accessors and the editor state transition.
{
	AlterWindowVisibility(true, GetSoundListGroup());
	m_bReturnToEditAllSequences = m_eState == EDITALLSEUQENCESSTATE;
	ChangeWindowState(false, GetAllEventsGroup(), false);
	GetSoundListGroup()->m_bSelectLoadedSound = true;
	return true;
}
// Opens the sound list to pick a sound by name, which GetSoundName() returns later. Always returns true.
bool TInGameSequenceEditor::SetSelectSoundName() // FUNCTION: SHH 0x1085eec0 // Verify both expansions of the sound-list group accessor.
{
	AlterWindowVisibility(true, GetSoundListGroup());
	GetSoundListGroup()->m_bSelectSound = true;
	return true;
}
// Hides the sound list, gives the focus back to the event list if it came from there, and returns the cue name.
const TString& TInGameSequenceEditor::GetRefID() // FUNCTION: SHH 0x1085ef70 // Verify the group accessor expansions and return to the events window.
{
	AlterWindowVisibility(false, GetSoundListGroup());
	if (m_bReturnToEditAllSequences)
	{
		ChangeWindowState(true, GetAllEventsGroup(), false);
	}
	return GetSoundListGroup()->m_selectedRefID;
}
// Hides the sound list and returns the name of the sound picked there.
const TString& TInGameSequenceEditor::GetSoundName() // FUNCTION: SHH 0x1085f080 // Verify both expansions of the sound-list group accessor.
{
	AlterWindowVisibility(false, GetSoundListGroup());
	return GetSoundListGroup()->m_selectedSound;
}
// Returns true once a sound was picked in the sound list, or if Escape was just pressed.
bool TInGameSequenceEditor::SelectionDone() // FUNCTION: SHH 0x1085f130 // Verify the expanded sound selection predicate and exit command order.
{
	return GetSoundListGroup()->SelectionDone() || m_exitCommand.On(true);
}
// Returns the script of the selected character. A character must be selected.
const scripting::TScriptCharacter* TInGameSequenceEditor::GetSelectedCharacterScriptCharacter() // FUNCTION: SHH 0x1085f1e0
{
	return GetSelectedCharacter()->m_script;
}
// Deletes the selected events that belong to the last event manager with this sequence, and refills the lists.
void TInGameSequenceEditor::DeleteSelectedEvents() // FUNCTION: SHH 0x1085f240
{
	const char* szSeqName = GetSequenceSelectedGroup()->GetSequence()->GetName();
	for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
	{
		TCharEvent_Sequence* pSeqEvent = GetSelectedCharacter()->m_eventManagers[i]->m_sequenceTable.GetHash().Find(szSeqName);
		if (pSeqEvent)
		{
			for (int j = 0; j < m_timeScrubber.GetSelectedEvents().Length(); ++j)
			{
				pSeqEvent->InGameSequenceEditorDeleteEvent(m_timeScrubber.GetSelectedEvents()[j]->m_pEvent);
				m_timeScrubber.GetSelectedEvents()[j]->m_pEvent = NULL;
			}
		}
	}
	m_timeScrubber.ResetEvents();
	for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
	{
		TCharEvent_Sequence* pSeqEvent = GetSelectedCharacter()->m_eventManagers[i]->m_sequenceTable.GetHash().Find(szSeqName);
		if (pSeqEvent)
		{
			for (int j = pSeqEvent->GetEvents().Length() - 1; j >= 0; --j)
				m_timeScrubber.AddSequenceEvent(pSeqEvent, pSeqEvent->GetEvents()[j]);
		}
	}
	m_timeScrubber.SetNumberOfFrames(GetSequenceSelectedGroup()->GetSequence()->GetSequenceTicks());
	GetAllEventsGroup()->ExtractEvents(m_timeScrubber);
	GetSelectedEventsGroup()->ExtractSelectedEvents(m_timeScrubber);
}









// Creates a window that lists sequence events. Return and Enter on the number pad are its toggle keys.
TInGameEditEventsGroup::TInGameEditEventsGroup(TInGameSequenceEditor* pMasterDisplay) : TInGameSequenceEditorBaseGroup(pMasterDisplay) // FUNCTION: SHH 0x1085f6b0
{
	m_toggleCommand.SetMasterDisplay(this);
	m_toggleCommand.AddCommand(DIK_RETURN);
	m_toggleCommand.AddCommand(DIK_NUMPADENTER);
}
// Sets the list's filter to take a tick number and show only the events at that tick.
bool TInGameEditEventsGroup::Init() // FUNCTION: SHH 0x1085f7a0
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;
	m_pMainGroup->SetFilter(TInGameSequenceEditorEventElement::FilterByTick);
	return true;
}


// Does nothing and returns true. The Extract functions fill the list.
bool TInGameEditEventsGroup::StartUp() // FUNCTION: SHH 0x1085f7e0
{
	return true;
}
// Refills the list with the events that are selected on the scrubber, sorted by tick.
void TInGameEditEventsGroup::ExtractSelectedEvents(const TTimeScrubber& timeScrubber) // FUNCTION: SHH 0x1085f7f0
{
	m_pMainGroup->DeleteAllElements();
	for (int i = timeScrubber.m_dpSelectedSequenceEvents.Length() - 1; i >= 0; --i)
	{
		TInGameSequenceEditorEventElement* pEventElement = new TInGameSequenceEditorEventElement(this, timeScrubber.m_dpSelectedSequenceEvents[i]);
		TI_C_D_D_ElementGroup::SetStandard(pEventElement, true);
		timeScrubber.m_dpSelectedSequenceEvents[i]->CreateTI_C_D_D_Elements(pEventElement);
		m_pMainGroup->AddElement(pEventElement);
	}
	m_pMainGroup->SortElements(TInGameSequenceEditorEventElement::SortElementsByTick);
}
// Refills the list with all events on the scrubber, selected or not, sorted by tick.
void TInGameEditEventsGroup::ExtractEvents(const TTimeScrubber& timeScrubber) // FUNCTION: SHH 0x1085f920
{
	m_pMainGroup->DeleteAllElements();
	for (int i = timeScrubber.m_dpSequenceEvents.Length() - 1; i >= 0; --i)
	{
		TInGameSequenceEditorEventElement* pEventElement = new TInGameSequenceEditorEventElement(this, timeScrubber.m_dpSequenceEvents[i]);
		TI_C_D_D_ElementGroup::SetStandard(pEventElement, true);
		timeScrubber.m_dpSequenceEvents[i]->CreateTI_C_D_D_Elements(pEventElement);
		m_pMainGroup->AddElement(pEventElement);
	}
	m_pMainGroup->SortElements(TInGameSequenceEditorEventElement::SortElementsByTick);
}
// Draws the event list in the same way as the base class.
void TInGameEditEventsGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1085fa50
{
	TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
}





// Returns whether a value is being edited in this list. Follows the focus through nested groups to the
// innermost element.
bool TInGameEditEventsGroup::Editing() // FUNCTION: SHH 0x1085fa70
{
	TI_C_D_D_Element* pFocus = m_pMainGroup->GetFocusElement();
	if (pFocus)
	{
		TI_C_D_D_ElementGroup* pGroup = rtti_cast<TI_C_D_D_ElementGroup>(pFocus);
		while (pGroup)
		{
			pFocus = pGroup->GetFocusElement();
			pGroup = rtti_cast<TI_C_D_D_ElementGroup>(pFocus);
		}
		TI_C_D_D_ElementEdit* pEdit = rtti_cast<TI_C_D_D_ElementEdit>(pFocus);
		return pEdit && pEdit->Editing();
	}
	return false;
}

// Creates the window that lists the sequences of the selected character. StartUp() fills it.
TInGameCharacterSelectedGroup::TInGameCharacterSelectedGroup(TInGameSequenceEditor* pMasterDisplay) : TInGameSequenceEditorBaseGroup(pMasterDisplay) // FUNCTION: SHH 0x1085fb10
{
}

// Sets the list's filter to show only the sequences whose name contains the typed text.
bool TInGameCharacterSelectedGroup::Init() // FUNCTION: SHH 0x1085fb40
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;
	m_pMainGroup->SetFilter(TI_C_D_D_ElementGroup::FilterElementsByTextField);
	return true;
}

// Refills the list with the names of the selected character's valid sequences, sorted by name. Always returns
// true.
bool TInGameCharacterSelectedGroup::StartUp() // FUNCTION: SHH 0x1085fb80
{
	m_pMainGroup->DeleteAllElements();
	const TArray<scripting::TSequenceMapping>& dSequences = GetSelectedCharacterScriptCharacter()->GetMySequences();
	for (int i = 0; i < dSequences.Length(); ++i)
	{
		const scripting::TSequenceMapping& sequenceMapping = dSequences[i];
		if (sequenceMapping.IsValid())
		{
			TI_C_D_D_Element* pElement = new TI_C_D_D_Element(this);
			pElement->SetText(sequenceMapping.GetSequence()->GetName());
			pElement->SetCanHaveFocus(true);
			pElement->SetFocusPrefix(TString("->"));
			AddElementToMainGroup(pElement);
		}
	}
	m_pMainGroup->SortElements(TI_C_D_D_ElementGroup::SortElementsByTextField);
	return true;
}
// Returns the name of the sequence in focus, even while the list is collapsed, or NULL if it is empty.
const char* TInGameCharacterSelectedGroup::GetSequenceName() // FUNCTION: SHH 0x1085fd00
{
	if (!m_pMainGroup->GetNumberOfElements())
	{
		return NULL;
	}
	if (m_pMainGroup->IsCollabsable())
	{
		m_pMainGroup->SetCollapsable(false);
		const char* szName = GetFocusElement()->GetText().GetBufPtr();
		m_pMainGroup->SetCollapsable(true);
		return szName;
	}
	else
	{
		return GetFocusElement()->GetText().GetBufPtr();
	}
}
// Draws the sequence list, unless the window's text is switched off.
void TInGameCharacterSelectedGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1085fdf0 // Verify the draw-text guard.
{
	if (GetDrawText())
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
}



// Creates the window with the playback options, with looping on and no sequence set.
TInGameSequenceSelectedGroup::TInGameSequenceSelectedGroup(TInGameSequenceEditor* pMasterDisplay) : TInGameSequenceEditorBaseGroup(pMasterDisplay), m_sequence(0), m_bLoopAnim(true) // FUNCTION: SHH 0x1085fe30
{
}

// Nothing to release: the window does not own the sequence.
TInGameSequenceSelectedGroup::~TInGameSequenceSelectedGroup() // FUNCTION: SHH 0x1085fe70
{
}

// Needs no setup of its own beyond the base class.
bool TInGameSequenceSelectedGroup::Init() // FUNCTION: SHH 0x1085fed0
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;


	return true;
}

// Checks that a sequence was set, and returns true.
bool TInGameSequenceSelectedGroup::StartUp() // FUNCTION: SHH 0x1085fef0
{
	GetDataFromSequence();
	return true;
}
// Draws the playback options with the current frame number, and applies the loop option to the sequence.
void TInGameSequenceSelectedGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x1085ff10
{
	if (!GetDrawText())
		return;


	m_pCurrentFrameElement->SetText(TString("Current Frame = %d", TInGameSequenceEditor::Instance()->GetCurrentTick()));


	TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);

	if (!m_sequence)
		return;

	m_sequence->SetLooping(m_bLoopAnim);
}
// Only asserts that a sequence is set. Nothing is read from it.
void TInGameSequenceSelectedGroup::GetDataFromSequence() // FUNCTION: SHH 0x10860000
{
	ASSERT(m_sequence);
}


// Lets go of the sequence when the window closes. The caller, TConsoleWindow::SetVisible(), hides the window.
void TInGameSequenceSelectedGroup::Hide() // FUNCTION: SHH 0x10860040
{
	TInteractiveConsoleDebugDisplay::Hide();
	m_sequence = 0;
}

// Starts with no events or frames and with a size of zero. The editor sets size and position from the user
// options.
TTimeScrubber::TTimeScrubber() : m_extents(0.0f, 0.0f), m_numberOfFrames(0), m_startFrame(0), m_endFrame(0), m_currentFrame(0), m_currentStartOfRender(0), m_bEventSorted(false), m_bFocus(false), m_tickIncrement(10.0f), m_position(0.0f, 0.0f), m_backgroundColor(255, 255, 255, 255), m_cursorColor(125, 0, 0, 255), m_tickMarkColor(255, 255, 0, 0), m_markerColor(125, 255, 0, 255) // FUNCTION: SHH 0x10860060
{
}

// Takes over the other scrubber's events, then resets it, which deletes those events: the copies dangle.
TTimeScrubber::TTimeScrubber(TTimeScrubber& otr) // FUNCTION: SHH 0x10860210
{

	for (int i = otr.m_dpSequenceEvents.Length() - 1; i >= 0; --i)
	{
		m_dpSequenceEvents.Add(otr.m_dpSequenceEvents[i]);
	}
	m_dpSequenceEvents.Sort(TTimeScrubberSequenceEventBase::TickSort);

	for (int i = m_dMarkers.Length() - 1; i >= 0; --i)
	{
	}

	m_extents = otr.m_extents;
	m_numberOfFrames = otr.m_numberOfFrames;
	m_startFrame = otr.m_startFrame;
	m_endFrame = otr.m_endFrame;
	m_currentFrame = otr.m_currentFrame;
	m_bEventSorted = true;
	m_bFocus = otr.m_bFocus;
	m_position = otr.m_position;
	m_currentStartOfRender = otr.m_currentStartOfRender;
	m_tickMarkColor = otr.m_tickMarkColor;
	m_backgroundColor = otr.m_backgroundColor;
	m_cursorColor = otr.m_cursorColor;
	m_tickIncrement = otr.m_tickIncrement;
	m_markerColor = otr.m_markerColor;
	otr.Reset();
}
// Deletes the events.
TTimeScrubber::~TTimeScrubber() // FUNCTION: SHH 0x108603e0
{
	Reset();
}
// Deletes all events, clears the selection and sets the frame count and the current frame to 0.
void TTimeScrubber::ResetEvents() // FUNCTION: SHH 0x10860460 // Verify event ownership, array reset order, and frame defaults.
{
	for (int i = m_dpSequenceEvents.Length() - 1; i >= 0; --i)
		delete m_dpSequenceEvents[i];

	m_dpSelectedSequenceEvents.Reset();
	m_dpSequenceEvents.Reset();
	m_numberOfFrames = 0;
	m_startFrame = 0;
	m_endFrame = 0;
	m_currentFrame = 0;
	m_bEventSorted = false;
	m_currentStartOfRender = 0;
}

// Deletes all events and sets the size, position and colors to defaults, which are not the constructor's
// colors. Frame markers stay.
void TTimeScrubber::Reset() // FUNCTION: SHH 0x10860520
{
	ResetEvents();
	m_extents.Set(0.0f, 0.0f);
	m_position.Set(0.0f, 0.0f);
	m_backgroundColor = TColor(255, 255, 255, 255);
	m_cursorColor = TColor(255, 255, 0, 0);
	m_tickMarkColor = TColor(255, 255, 0, 255);
	m_tickIncrement = 10.0f;
}
// Wraps a sound or footstep event for the scrubber. Returns NULL for any other kind of event.
TTimeScrubberSequenceEventBase* TTimeScrubber::CreateTimeScrubberEventFromCharEventNode(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent) // FUNCTION: SHH 0x108605f0
{
	TCharEvent_PlaySound* pPlaySoundEvent = rtti_cast<TCharEvent_PlaySound>(pEvent);
	if (pPlaySoundEvent)
	{
		return new TTimeScrubberSoundEvent(pParent, pPlaySoundEvent);
	}
	TCharEvent_Footstep* pFootstepEvent = rtti_cast<TCharEvent_Footstep>(pEvent);
	if (pFootstepEvent)
	{
		return new TTimeScrubberFootstepEvent(pParent, pFootstepEvent);
	}
	return 0;
}
// Adds a tick event to the scrubber. Only sound and footstep events are accepted; others are ignored.
void TTimeScrubber::AddSequenceEvent(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent) // FUNCTION: SHH 0x108606f0
{
	TTimeScrubberSequenceEventBase* pNewEvent = CreateTimeScrubberEventFromCharEventNode(pParent, pEvent);
	if (pNewEvent)
	{
		m_dpSequenceEvents.Add(pNewEvent);
		m_bEventSorted = false;
	}
}

// Sorts the events if needed, then draws the scrubber, its events and the cursor.
void TTimeScrubber::Tick() // FUNCTION: SHH 0x10860740
{
	SortEvents();

	UpdateSizeVars();

	RenderScrubber();
	RenderEvents();
	RenderCursor();
}
// Draws the bar: the background, one tick mark per frame, longer at every tenth, and the marked frames.
void TTimeScrubber::RenderScrubber() // FUNCTION: SHH 0x108607a0
{
	TRectangle rect(m_position.x, m_position.y, m_extents.x, m_extents.y);
	TRnd2DPrim::Rectangle(rect, true, m_backgroundColor, true, 10.0f, false, TRndScene::GetDefaultScreenFXListID());
	float fTickHeight = m_extents.y * 0.75;
	float tickSize = m_extents.x / m_numberOfFrames;
	for (int i = 0; i < m_numberOfFrames; ++i)
	{
		TVector2 top;
		top.x = m_position.x + i * m_tickIncrement;
		if (i % 10 == 0)
			top.y = m_position.y;
		else
			top.y = m_position.y + m_extents.y - fTickHeight;
		TVector2 bottom;
		bottom.x = m_position.x + i * m_tickIncrement;
		bottom.y = m_position.y + fTickHeight + m_extents.y - fTickHeight;
		TRnd2DPrim::Line(top, bottom, m_tickIncrement * 0.25, m_tickMarkColor, 9.0f, false, TRndScene::GetDefaultScreenFXListID(), RND2DCOORD_VIRTUAL);
		if (m_dMarkers.Contains(i))
		{
			TRectangle markerRect(m_position.x + m_tickIncrement * i, m_position.y, m_tickIncrement, m_extents.y);
			TRnd2DPrim::Rectangle(markerRect, true, m_markerColor, true, 4.0f, false, TRndScene::GetDefaultScreenFXListID());
		}
	}
}
// Draws the events in view. Those on the same frame are stacked, but the later ones also cover the first.
void TTimeScrubber::RenderEvents() // FUNCTION: SHH 0x10860b50
{
	int endFrame = Ceil((float)((double)m_extents.x / (double)m_tickIncrement)) + m_currentStartOfRender;
	int i;
	for (i = 0; i < m_dpSequenceEvents.Length() && m_dpSequenceEvents[i]->GetTick() < m_currentStartOfRender; ++i);
	for (; i < m_dpSequenceEvents.Length() && m_dpSequenceEvents[i]->GetTick() < endFrame; ++i)
	{
		int currentTick = m_dpSequenceEvents[i]->GetTick();
		int j;
		for (j = i; j < m_dpSequenceEvents.Length() && m_dpSequenceEvents[j]->GetTick() == currentTick; ++j);
		float height;
		if (i != j)
			height = m_extents.y / (j - i);
		else
			height = m_extents.y;
		for (j = i; j < m_dpSequenceEvents.Length() && m_dpSequenceEvents[j]->GetTick() == currentTick; ++j)
		{
			float scale = height / m_dpSequenceEvents[j]->GetExtents().y;
			scale = MMin(scale, m_tickIncrement / m_dpSequenceEvents[j]->GetExtents().y);
			m_dpSequenceEvents[j]->SetScale(scale);
			m_dpSequenceEvents[j]->SetPosition(m_position + TVector2((currentTick - m_currentStartOfRender) * m_tickIncrement, (j - i) * height));
			m_dpSequenceEvents[j]->Render();
		}
	}
}















// Draws the cursor over the current frame, or nothing if the current frame is -1.
void TTimeScrubber::RenderCursor() // FUNCTION: SHH 0x10860fc0
{
	if (m_currentFrame < 0)
		return;

	TRectangle rect(m_position.x + m_tickIncrement * (m_currentFrame - m_startFrame), m_position.y, m_tickIncrement, m_extents.y);

	TRnd2DPrim::Rectangle(rect, true, m_cursorColor, true, 4.0f, false, TRndScene::GetDefaultScreenFXListID());
}
// Sets the width of one frame so that the whole sequence fits the bar, or to 1 if there are no frames.
void TTimeScrubber::UpdateSizeVars() // FUNCTION: SHH 0x108610b0
{
	if (m_numberOfFrames)
		m_tickIncrement = m_extents.x / m_numberOfFrames;
	else
		m_tickIncrement = 1.0f;
}































// Moves the cursor to a frame and passes the frame on to every event. From the last frame of the bar on, the
// cursor is hidden and the events get -1.
void TTimeScrubber::SetCurrentFrame(unsigned int currentFrame) // FUNCTION: SHH 0x10861100
{

	m_currentFrame = currentFrame;

	if (m_currentFrame >= m_startFrame + Ceil((float)((double)m_extents.x / (double)m_tickIncrement)) - 1)
		m_currentFrame = -1;

	for (int i = 0, len = m_dpSequenceEvents.Length(); i < len; ++i)
	{
		m_dpSequenceEvents[i]->SetCurrentFrame(m_currentFrame);
	}
}
void TTimeScrubber::SelectAllEventsAtCurrentFrame() // FUNCTION: SHH 0x108611e0
{
	int i;
	for (i = 0; i < m_dpSequenceEvents.Length() && m_dpSequenceEvents[i]->GetTick() < m_currentFrame; ++i);
	for (; i < m_dpSequenceEvents.Length() && m_dpSequenceEvents[i]->GetTick() == m_currentFrame; ++i)
	{
		if (!m_dpSequenceEvents[i]->IsSelected())
		{
			m_dpSelectedSequenceEvents.Add(m_dpSequenceEvents[i]);
			m_dpSequenceEvents[i]->Select();
		}
	}
}
// Takes the events on the current frame out of the selection.
void TTimeScrubber::DeSelectAllEventsAtCurrentFrame() // FUNCTION: SHH 0x108612f0
{
	for (int i = m_dpSelectedSequenceEvents.Length() - 1; i >= 0; --i)
	{
		if (m_dpSelectedSequenceEvents[i]->GetTick() == m_currentFrame)
		{
			ASSERT(m_dpSelectedSequenceEvents[i]->IsSelected());
			m_dpSelectedSequenceEvents[i]->Deselect();
			m_dpSelectedSequenceEvents.Remove(i);
		}
	}
}
// Clears the selection.
void TTimeScrubber::DeSelectAllEvents() // FUNCTION: SHH 0x108613d0 // Verify the reverse selection scan and selected-list clear.
{
	for (int i = m_dpSequenceEvents.Length() - 1; i >= 0; --i)
	{
		if (m_dpSequenceEvents[i]->IsSelected())
			m_dpSequenceEvents[i]->Deselect();
	}

	m_dpSelectedSequenceEvents.Clear();
}

// Adds every event that is not selected yet to the selection.
void TTimeScrubber::SelectAllEvents() // FUNCTION: SHH 0x10861460 // Verify reverse insertion order and inline selection helpers.
{
	for (int i = m_dpSequenceEvents.Length() - 1; i >= 0; --i)
	{
		if (!m_dpSequenceEvents[i]->IsSelected())
		{
			m_dpSequenceEvents[i]->Select();
			m_dpSelectedSequenceEvents.Add(m_dpSequenceEvents[i]);
		}
	}
}
// Adds an event to the selection. It must not be selected already.
void TTimeScrubber::SelectEvent(TTimeScrubberSequenceEventBase* pEvent) // FUNCTION: SHH 0x10861500 // Verify the assertion and selection order.
{
	ASSERT(!pEvent->IsSelected());
	m_dpSelectedSequenceEvents.Add(pEvent);
	pEvent->Select();
}
// Takes an event out of the selection. It must be selected.
void TTimeScrubber::DeSelectEvent(TTimeScrubberSequenceEventBase* pEvent) // FUNCTION: SHH 0x10861570 // Verify removal by index and the selection assertion.
{
	ASSERT(pEvent->IsSelected());
	m_dpSelectedSequenceEvents.RemoveItem(pEvent);
	pEvent->Deselect();
}
// Moves the selected events by some frames, with a wrap at both ends, and marks their file as changed.
void TTimeScrubber::MoveSelectedEvents(int frameDelta) // FUNCTION: SHH 0x108615f0
{
	for (int i = m_dpSelectedSequenceEvents.Length() - 1; i >= 0; --i)
	{
		int newTick = m_dpSelectedSequenceEvents[i]->GetTick() + frameDelta;

		if (newTick < 0)
		{
			newTick = GetNumberOfFrames() - 1;
		}

		if (newTick >= GetNumberOfFrames())
		{
			newTick = 0;
		}

		m_dpSelectedSequenceEvents[i]->SetTick(newTick);
		m_dpSelectedSequenceEvents[i]->SetUpdated();
		m_dpSelectedSequenceEvents[i]->RequestReSort();
	}
	m_bEventSorted = false;
}
// Sort callback that puts events in the order of their frames.
int TTimeScrubberSequenceEventBase::TickSort(TTimeScrubberSequenceEventBase* const* p1, TTimeScrubberSequenceEventBase* const* p2) // FUNCTION: SHH 0x108616e0
{
	if ((*p1)->GetTick() < (*p2)->GetTick())
		return -1;
	if ((*p1)->GetTick() > (*p2)->GetTick())
		return 1;
	return 0;
}

// Wraps an event of a sequence for the scrubber, not selected and at its normal size.
TTimeScrubberSequenceEventBase::TTimeScrubberSequenceEventBase(TCharEvent_Sequence* pParent, TCharEvent_TickEvent* pEvent) : m_pParent(pParent), m_pEvent(pEvent), m_position(0.0f, 0.0f), m_bSelected(false), m_scale(1.0f) // FUNCTION: SHH 0x10861740
{
}

// Adds input fields for this event's data to a group.
void TTimeScrubberSequenceEventBase::CreateTI_C_D_D_Elements(TInGameSequenceEditorEventElement* pParentGroup) // FUNCTION: SHH 0x108617b0 // Verify the event-creator call and base conversion.
{
	TI_C_D_D_Creator::CreateTI_C_D_D_Elements(pParentGroup, m_pEvent);
}
// Returns the frame on which the event fires.
unsigned short TTimeScrubberSequenceEventBase::GetTick() const // FUNCTION: SHH 0x108617d0
{
	return m_pEvent->GetTick();
}
// Marks the event file as changed, so that the editor offers to save it.
void TTimeScrubberSequenceEventBase::SetUpdated() // FUNCTION: SHH 0x108617f0
{
	m_pParent->SetUpdated();
}
// Sets the frame on which the event fires. The sequence then has to be sorted again: see RequestReSort().
void TTimeScrubberSequenceEventBase::SetTick(unsigned short frame) // FUNCTION: SHH 0x10861820
{
	m_pEvent->SetTick(frame);
}
// Sorts the events in the character's data by frame again.
void TTimeScrubberSequenceEventBase::RequestReSort() // FUNCTION: SHH 0x10861850
{
	m_pParent->InGameSequenceEditorRequestReSort();
}
// Draws the sound event as a magenta rectangle.
void TTimeScrubberSoundEvent::Render() // FUNCTION: SHH 0x10861870
{
	TRectangle rect(m_position.x, m_position.y, m_extents.x * m_scale, m_extents.y * m_scale);
	TRnd2DPrim::Rectangle(rect, true, TColor(255, 255, 0, 255), true, 5.0f, false, TRndScene::GetDefaultScreenFXListID());
}
// Returns the size of the sound's rectangle before scaling.
TVector2 TTimeScrubberSoundEvent::GetExtents() const // FUNCTION: SHH 0x10861950
{
	return m_extents;
}

// Wraps a sound event for the scrubber, with a rectangle of 10 by 10 units.
TTimeScrubberSoundEvent::TTimeScrubberSoundEvent(TCharEvent_Sequence* pParent, TCharEvent_PlaySound* pSoundEvent) : TTimeScrubberSequenceEventBase(pParent, pSoundEvent), m_extents(10.0f, 10.0f) // FUNCTION: SHH 0x10861990
{
}

// Draws the footstep event as a yellow rectangle.
void TTimeScrubberFootstepEvent::Render() // FUNCTION: SHH 0x108619f0
{
	TRectangle rect(m_position.x, m_position.y, m_extents.x * m_scale, m_extents.y * m_scale);
	TRnd2DPrim::Rectangle(rect, true, TColor(255, 255, 255, 0), true, 5.0f, false, TRndScene::GetDefaultScreenFXListID());
}
// Returns the size of the footstep's rectangle before scaling.
TVector2 TTimeScrubberFootstepEvent::GetExtents() const // FUNCTION: SHH 0x10861ad0
{
	return m_extents;
}

// Wraps a footstep event for the scrubber, with the same 10 by 10 rectangle as a sound.
TTimeScrubberFootstepEvent::TTimeScrubberFootstepEvent(TCharEvent_Sequence* pParent, TCharEvent_Footstep* pFootstepEvent) : TTimeScrubberSequenceEventBase(pParent, pFootstepEvent), m_extents(10.0f, 10.0f) // FUNCTION: SHH 0x10861b10
{
}

// One frame after the event, sets the selected character's footstep state to the type of this footstep.
void TTimeScrubberFootstepEvent::SetCurrentFrame(int currentFrame) // FUNCTION: SHH 0x10861b70
{
	if (m_pEvent->GetTick() == currentFrame - 1)
	{
		TInGameSequenceEditor::Instance()->GetSelectedCharacter()->m_footstepState.Set(GetEvent()->GetType());
	}
}

// A line in the character list that stands for one character.
TInGameSequenceEditorCharacterElement::TInGameSequenceEditorCharacterElement(TInGameSequenceEditor* pMaster, ICharacter* pCharacter) : TI_C_D_D_Element(pMaster), m_pCharacter(pCharacter) // FUNCTION: SHH 0x10861c10
{
}

// TInGameSequenceEditorXMLUserOptions::XML_Serialize
void TInGameSequenceEditorXMLUserOptions::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10861c40
{
	f.XML_Attr("timeposx", m_timerScrubberPosition.x);
	f.XML_Attr("timeposy", m_timerScrubberPosition.y);
	f.XML_Attr("timesizex", m_timerScrubberExtent.x);
	f.XML_Attr("timesizey", m_timerScrubberExtent.y);
	f.XML_Attr("seqposx", m_sequenceSelectedWindowPosition.x);
	f.XML_Attr("seqposy", m_sequenceSelectedWindowPosition.y);
	f.XML_Attr("charposx", m_characterSelectedWindowPosition.x);
	f.XML_Attr("charposy", m_characterSelectedWindowPosition.y);
	f.XML_Attr("userinposx", m_userInputWindowPosition.x);
	f.XML_Attr("userinposy", m_userInputWindowPosition.y);
	f.XML_Attr("mainx", m_mainWindowPosition.x);
	f.XML_Attr("mainy", m_mainWindowPosition.y);
	f.XML_Attr("selevntx", m_selectedEventsWindowPosition.x);
	f.XML_Attr("selevnty", m_selectedEventsWindowPosition.y);
	f.XML_Attr("createx", m_createTickEventWindowPostition.x);
	f.XML_Attr("createy", m_createTickEventWindowPostition.y);
	f.XML_Attr("userOptx", m_userOptionsWindowPosition.x);
	f.XML_Attr("userOpty", m_userOptionsWindowPosition.y);
	f.XML_Attr("soundLstx", m_soundListWindowPosition.x);
	f.XML_Attr("soundLsty", m_soundListWindowPosition.y);
	f.XML_Attr("MoveThtl", m_eventMoveThrottle);
	f.XML_Attr("LdEventWinX", m_createLoadEventWindowPostition.x);
	f.XML_Attr("LdEventWinY", m_createLoadEventWindowPostition.y);
	f.XML_Attr("InitCamX", m_initialCameraOffset.x);
	f.XML_Attr("InitCamY", m_initialCameraOffset.y);
	f.XML_Attr("InitCamZ", m_initialCameraOffset.z);
}




// The default window layout, event move throttle and camera offset, for when there is no options file. The
// position of the load event window is not set.
TInGameSequenceEditorXMLUserOptions::TInGameSequenceEditorXMLUserOptions() : m_timerScrubberPosition(256.0f, 576.0f), m_timerScrubberExtent(1024.0f, 144.0f), m_sequenceSelectedWindowPosition(400.0f, 0.0f), m_characterSelectedWindowPosition(200.0f, 0.0f), m_userInputWindowPosition(600.0f, 0.0f), m_mainWindowPosition(0.0f, 0.0f), m_selectedEventsWindowPosition(800.0f, 0.0f), m_timeScrubberTickIncrement(10.0f), m_userOptionsWindowPosition(200.0f, 300.0f), m_soundListWindowPosition(0.0f, 300.0f), m_createTickEventWindowPostition(400.0f, 300.0f), m_eventMoveThrottle(10), m_initialCameraOffset(50.0f, 50.0f, 50.0f) // FUNCTION: SHH 0x10861e60
{
}




// Creates the list entry for one sequence event. pEvent is NULL in the windows that create a new event.
TInGameSequenceEditorEventElement::TInGameSequenceEditorEventElement(TInteractiveConsoleDebugDisplay* pMaster, TTimeScrubberSequenceEventBase* pEvent) : TI_C_D_D_ElementGroup(pMaster, TString("")), m_pEvent(pEvent) // FUNCTION: SHH 0x10862050
{
}

// Lets the user edit the event, marks its file as changed, and blocks other input while a sound is picked.
void TInGameSequenceEditorEventElement::Tick() // FUNCTION: SHH 0x108620e0
{
	bool bEditingBefore = false;
	TInGameSequenceEditorBaseGroup* pMaster = rtti_cast<TInGameSequenceEditorBaseGroup>(m_pMaster);
	ASSERT(pMaster);
	TInGameSequenceEditorEventEditElement* pEditElement = rtti_cast<TInGameSequenceEditorEventEditElement>(GetFocusElement());

	if (pEditElement)
		bEditingBefore = pEditElement->Editing();

	if (m_pEvent && m_bFocus && pMaster->Toggled())
		m_pEvent->SetUpdated();

	TI_C_D_D_ElementGroup::Tick();

	if (pEditElement && pEditElement->Editing() && !bEditingBefore && pEditElement->IsGettingString())
		pMaster->SetEditing(true);

	if (bEditingBefore && !pEditElement->Editing())
	{
		if (m_pEvent)
			m_pEvent->SetUpdated();
		pMaster->SetEditing(false);
	}
}






// List filter: accepts the events on the frame number that was typed.
bool TInGameSequenceEditorEventElement::FilterByTick(TI_C_D_D_Element* pElement, const TString& tickString) // FUNCTION: SHH 0x10862210
{
	TInGameSequenceEditorEventElement* pEventElement = rtti_cast<TInGameSequenceEditorEventElement>(pElement);
	ASSERT(pEventElement);
	return pEventElement->m_pEvent->GetTick() == tickString.ToInt();
}
// Sort callback for the event lists, lowest frame first.
int TInGameSequenceEditorEventElement::SortElementsByTick(TI_C_D_D_Element* const* e1, TI_C_D_D_Element* const* e2) // FUNCTION: SHH 0x10862280
{
	TInGameSequenceEditorEventElement* pElem1 = rtti_cast<TInGameSequenceEditorEventElement>(*e1);
	ASSERT(pElem1);
	TInGameSequenceEditorEventElement* pElem2 = rtti_cast<TInGameSequenceEditorEventElement>(*e2);
	ASSERT(pElem2);
	if (pElem1->m_pEvent->GetTick() < pElem2->m_pEvent->GetTick())
	{
		return -1;
	}

	if (pElem1->m_pEvent->GetTick() > pElem2->m_pEvent->GetTick())
	{
		return 1;
	}

	return 0;
}
// Creates the list of loaded sounds, the list of all sounds, the window's two options and the pick keys.
TInGameSoundListGroup::TInGameSoundListGroup(TInGameSequenceEditor* pMasterDisplay) // FUNCTION: SHH 0x10862370
	: TInGameSequenceEditorBaseGroup(pMasterDisplay), m_selectSoundCommand(0), m_bCreateNewLoadedSound(false), m_bSelectLoadedSound(false), m_bSelectSound(false), m_bLoad(true)
{
	m_pLoadedSoundList = new TI_C_D_D_ElementGroup(this, TString("Loaded Sounds"));
	TI_C_D_D_ElementGroup::SetStandard(m_pLoadedSoundList, true);
	m_pLoadedSoundList->SetFocus(true);
	m_pSoundList = new TI_C_D_D_ElementGroup(this, TString("Sound List"));
	TI_C_D_D_ElementGroup::SetStandard(m_pSoundList, true);
	m_pSoundList->SetFocus(true);
	TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(this, TString("Create Loaded Sound"), m_bCreateNewLoadedSound);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pToggle);
	pToggle = new TI_C_D_D_ElementToggle(this, TString("Select Loaded Sound"), m_bSelectLoadedSound);
	TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
	pToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pToggle);
	m_selectSoundCommand.SetMasterDisplay(this);
	m_selectSoundCommand.AddCommand(DIK_RETURN);
	m_selectSoundCommand.AddCommand(DIK_NUMPADENTER);
	m_selectSoundCommand.AddCommand(DIK_4);
}
TInGameSoundListGroup::~TInGameSoundListGroup() // FUNCTION: SHH 0x108628b0
{
	delete m_pLoadedSoundList;
	delete m_pSoundList;
}
// Sets the text filters of the two sound lists and fills the list of all sounds.
bool TInGameSoundListGroup::Init() // FUNCTION: SHH 0x108629d0
{
	if (!TInteractiveConsoleDebugDisplay::Init())
		return false;

	m_pLoadedSoundList->SetFilter(TInGameSequenceEditorSoundListElement::FilterBySoundName);
	m_pSoundList->SetFilter(TI_C_D_D_ElementGroup::FilterElementsByTextField);
	LookUpSoundList();
	return true;
}



// Does nothing and returns true. DrawDebugInfo() fills the list of loaded sounds when it is needed.
bool TInGameSoundListGroup::StartUp() // FUNCTION: SHH 0x10862a30
{
	return true;
}
// Adds the sounds below a node to a list, with a subgroup per group. Unknown cues are drawn nearly black.
void TInGameSoundListGroup::GetChildNames(const StdAudio::StdAudioHierarchy& audioHierarchy, TI_C_D_D_ElementGroup* pGroup) // FUNCTION: SHH 0x10862a40
{
	for (int i = audioHierarchy.m_Children.Length() - 1; i >= 0; --i)
	{
		if (audioHierarchy.m_Children[i].m_bIsGroup)
		{
			TI_C_D_D_ElementGroup* pNewGroup = new TI_C_D_D_ElementGroup(pGroup->GetMasterDisplay(), audioHierarchy.m_Children[i].m_Name);
			TI_C_D_D_ElementGroup::SetStandard(pNewGroup, true);
			pNewGroup->SetCollapsable(true);
			pNewGroup->SetFilter(TI_C_D_D_ElementGroup::FilterElementsByTextField);
			GetChildNames(audioHierarchy.m_Children[i], pNewGroup);
			pGroup->AddElement(pNewGroup);
		}
		else
		{
			TI_C_D_D_Element* pNewElement = new TI_C_D_D_Element(pGroup->GetMasterDisplay());
			TI_C_D_D_Element::SetStandard(pNewElement, true);
			pNewElement->SetText(audioHierarchy.m_Children[i].m_Name);
			if (!TSoundAPI::GetSingleton()->IsValidCueName(audioHierarchy.m_Children[i].m_Name))
				pNewElement->SetColor(TColor(255, 1, 0, 0));
			pNewElement->SetCanHaveFocus(true);
			pGroup->AddElement(pNewElement);
		}
	}
	pGroup->SortElements(TI_C_D_D_ElementGroup::SortElementsByTextField);
}

// Fills the list of all sounds from the global sound hierarchy. The list is not cleared first, so a second call
// lists every sound twice.
void TInGameSoundListGroup::LookUpSoundList() // FUNCTION: SHH 0x10862c80 // Verify the expanded sound hierarchy accessor.
{
	GetChildNames(TSoundAPI::GetSingleton()->GetGlobalHierarchy(), m_pSoundList);
}
// Refills the list of loaded sounds from the selected character's event managers, sorted by name.
void TInGameSoundListGroup::GetLoadedSounds() // FUNCTION: SHH 0x10862cc0
{
	m_pLoadedSoundList->DeleteAllElements();
	for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
	{
		TArray<TLoadedSoundInfo> dSounds;
		GetSelectedCharacter()->m_eventManagers[i]->GetLoadedSoundInfo(dSounds);
		for (int j = dSounds.Length() - 1; j >= 0; --j)
		{
			if (!dSounds[j].m_soundName.IsEmpty())
			{
				TInGameSequenceEditorSoundListElement* pElement = new TInGameSequenceEditorSoundListElement(this, dSounds[j].m_refID, dSounds[j].m_soundName);
				TI_C_D_D_Element::SetStandard(pElement, true);
				pElement->SetText(TString("CueName = %s", dSounds[j].m_soundName.GetBufPtr()));
				pElement->SetCanHaveFocus(true);
				m_pLoadedSoundList->AddElement(pElement);
			}
		}
	}
	m_pLoadedSoundList->SortElements(TInGameSequenceEditorSoundListElement::SortBySoundName);
}
// Shows the sound list to pick from, or the options. The picked "reference ID" is really the sound name.
void TInGameSoundListGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10862f40
{
	if (!GetDrawText())
		return;
	if (m_bSelectLoadedSound)
	{
		if (m_bLoad)
		{
			GetLoadedSounds();
			m_bLoad = false;
		}
		DrawDebugInfoResizeThis(rectangle, textExtent);
		DrawDebugInfoResetParams();
		m_pLoadedSoundList->Tick();
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
		if (m_selectSoundCommand.On(true))
		{
			TInGameSequenceEditorSoundListElement* pElement = rtti_cast<TInGameSequenceEditorSoundListElement>(m_pLoadedSoundList->GetFocusElement());
			if (pElement)
				m_selectedRefID = pElement->m_soundName;
			m_bSelectLoadedSound = false;
			m_bLoad = true;
		}
	}
	else if (m_bSelectSound)
	{
		if (m_bLoad)
			m_bLoad = false;
		DrawDebugInfoResizeThis(rectangle, textExtent);
		DrawDebugInfoResetParams();
		m_pSoundList->Tick();
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
		if (m_selectSoundCommand.On(true))
		{
			TI_C_D_D_ElementGroup* pGroup = rtti_cast<TI_C_D_D_ElementGroup>(m_pSoundList->GetFocusElement());
			TI_C_D_D_ElementGroup* pLastGroup = m_pSoundList;
			while (pGroup)
			{
				pLastGroup = pGroup;
				pGroup = rtti_cast<TI_C_D_D_ElementGroup>(pLastGroup->GetFocusElement());
			}
			TI_C_D_D_Element* pElement = rtti_cast<TI_C_D_D_Element>(pLastGroup->GetFocusElement());
			if (pElement)
				m_selectedSound = pElement->GetText();
			else
				m_selectedSound.Empty();
			m_bSelectSound = false;
			m_bLoad = true;
		}
	}
	else
	{
		m_bLoad = true;
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
	}
}

















// Creates the window for adding a sound or footstep event to the current sequence. Escape cancels it.
TInGameCreateTickEventGroup::TInGameCreateTickEventGroup(TInGameSequenceEditor* pMasterDisplay) : TInGameSequenceEditorBaseGroup(pMasterDisplay), m_pEventData(0), m_bDoneCreatingEvent(false), m_eCreateEventType(PLAYSOUNDEVENT), m_bCreateEvent(false), m_bEventCreated(false), m_pLastCreatedEvent(0), m_pLastEventManager(0), m_pLastCharEventSequence(0), m_exitCommand(0) // FUNCTION: SHH 0x108631f0 // Verify the member initialization and command-list expansion.
{
	m_exitCommand.SetMasterDisplay(this);
	m_exitCommand.AddCommand(DIK_ESCAPE);
}
// Deletes all events created in this window, even though those that were accepted belong to a sequence.
TInGameCreateTickEventGroup::~TInGameCreateTickEventGroup() // FUNCTION: SHH 0x10863330 // Verify the deletion loop and expanded base destructor.
{
	delete m_pEventData;

	for (unsigned int i = 0; i < m_dCreatedEvents.Length(); ++i)
	{
		delete m_dCreatedEvents[i];
	}
	m_dCreatedEvents.Clear();
	m_pLastCreatedEvent = 0;
}
// Adds the choice of event type, the create button and an empty group for the new event's fields.
bool TInGameCreateTickEventGroup::Init() // FUNCTION: SHH 0x10863480
{
	if (!TInteractiveConsoleDebugDisplay::Init())
	{
		return false;
	}

	TI_C_D_D_ElementToggleEnum* pEventType = new TI_C_D_D_ElementToggleEnum(this, TString("Event Types"), reinterpret_cast<unsigned int&>(m_eCreateEventType), s_ppCharTickEventTypeNames, 0);
	TI_C_D_D_ElementToggleEnum::SetStandard(pEventType, true);
	AddElementToMainGroup(pEventType);

	TI_C_D_D_ElementToggle* pCreateToggle = new TI_C_D_D_ElementToggle(this, TString("Create Event"), m_bCreateEvent);
	TI_C_D_D_ElementToggle::SetStandard(pCreateToggle, true);
	pCreateToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pCreateToggle);

	m_pEventData = new TInGameSequenceEditorEventElement(this, 0);
	TI_C_D_D_ElementGroup::SetStandard(m_pEventData, true);
	m_pEventData->SetFocus(true);

	return true;
}
// Has nothing to prepare, and returns true.
bool TInGameCreateTickEventGroup::StartUp() // FUNCTION: SHH 0x108636f0
{
	return true;
}
// Returns true once the user is done or has cancelled. Adds the new event to its sequence if it is valid.
bool TInGameCreateTickEventGroup::EventCreationDone() // FUNCTION: SHH 0x10863700 // Verify the virtual validation slot and event ownership transfer.
{
	if (m_bDoneCreatingEvent)
	{
		if (!m_pLastCreatedEvent)
		{
			m_bDoneCreatingEvent = false;
			m_bEventCreated = false;
			m_pLastCreatedEvent = 0;
			m_pLastEventManager = 0;
			m_pLastCharEventSequence = 0;
			return true;
		}

		if (!m_pLastCreatedEvent->InGameSequenceEditorValidateEventData(this))
		{
			m_bDoneCreatingEvent = false;
			return false;
		}

		m_pLastCharEventSequence->InGameSequenceEditorAddEvent(m_pLastCreatedEvent);
		m_bDoneCreatingEvent = false;
		m_bEventCreated = false;
		m_pLastCreatedEvent = 0;
		m_pLastEventManager = 0;
		m_pLastCharEventSequence = 0;
		return true;
	}

	return false;
}
// Draws the window. On request creates an event at the current frame and shows its fields; Escape drops it.
void TInGameCreateTickEventGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10863800
{
	if (!GetDrawText())
		return;
	if (m_exitCommand.On(true))
	{
		m_bDoneCreatingEvent = true;
		if (m_pLastCreatedEvent)
		{
			m_dCreatedEvents.RemoveItem(m_pLastCreatedEvent);
			delete m_pLastCreatedEvent;
			m_pLastCreatedEvent = NULL;
		}
		return;
	}
	if (m_bCreateEvent)
	{
		m_bCreateEvent = false;
		TCharEvent_TickEvent* pEvent = CreateTickEventFromEnum(m_eCreateEventType);
		if (!pEvent)
		{
			CreateError(TString("Invalid Event Type Creation Not Possible"), false);
		}
		else
		{
			bool bWasLocked = StdGetInterface()->base.pIF->pRes->IsDebugLockEnabled();
			if (!bWasLocked)
				StdGetInterface()->base.pIF->pRes->BeginDebugLock();
			bool bFound = false;
			pEvent->SetTick(GetMasterDisplay()->GetCurrentTick());
			for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
			{
				m_pLastCharEventSequence = GetSelectedCharacter()->m_eventManagers[i]->m_sequenceTable.GetHash().Find(GetCharacterSelectedGroup()->GetSequenceName());
				if (m_pLastCharEventSequence)
				{
					bFound = true;
					m_bEventCreated = true;
					m_pLastEventManager = GetSelectedCharacter()->m_eventManagers[i];
				}
			}
			if (!bFound)
			{
				if (GetSelectedCharacter()->m_eventManagers.Length() == 0)
				{
					CreateError(TString("This character has no event managers cannot create a sequence event"), false);
					delete pEvent;
					pEvent = NULL;
				}
				else
				{
					m_pLastCharEventSequence = new TCharEvent_Sequence;
					m_pLastCharEventSequence->SetParent(GetSelectedCharacter()->m_eventManagers[0]->m_pEventTree);
					m_pLastCharEventSequence->m_seqName = GetCharacterSelectedGroup()->GetSequenceName();
					GetSelectedCharacter()->m_eventManagers[0]->AddEventToEventTree(m_pLastCharEventSequence);
					GetSelectedCharacter()->m_eventManagers[0]->ReCreateSequenceHashTable();
					m_bEventCreated = true;
					m_pLastEventManager = GetSelectedCharacter()->m_eventManagers[0];
				}
			}
			if (!bWasLocked)
				StdGetInterface()->base.pIF->pRes->EndDebugLock();
			if (pEvent)
			{
				m_pEventData->DeleteAllElements();
				TI_C_D_D_Creator::CreateTI_C_D_D_Elements(m_pEventData, pEvent);
				TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(this, TString("Event Creation Over"), m_bDoneCreatingEvent);
				TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
				pToggle->SetDisplayFieldValue(false);
				m_pEventData->AddElement(pToggle);
				m_dCreatedEvents.Add(pEvent);
				m_pLastCreatedEvent = pEvent;
			}
			else
			{
				m_bDoneCreatingEvent = true;
			}
		}
	}
	if (m_bEventCreated)
	{
		DrawDebugInfoResizeThis(rectangle, textExtent);
		DrawDebugInfoResetParams();
		m_pEventData->Tick();
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
	}
	else
	{
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
	}
}









// Creates an empty sound or footstep event, which the caller owns. Returns NULL for any other type.
TCharEvent_TickEvent* TInGameCreateTickEventGroup::CreateTickEventFromEnum(const ECharTickEventTypes& eEventType) // FUNCTION: SHH 0x10863f70
{
	switch (eEventType)
	{
	case PLAYSOUNDEVENT:

		return new TCharEvent_PlaySound;

	case FOOTSTEPEVENT:

		return new TCharEvent_Footstep;
	}

	return 0;
}



// Creates the window for adding an event that loads a sound for the character. Escape cancels it.
TInGameCreateLoadEventGroup::TInGameCreateLoadEventGroup(TInGameSequenceEditor* pMasterDisplay) : TInGameSequenceEditorBaseGroup(pMasterDisplay), m_pEventData(0), m_bDoneCreatingEvent(false), m_eCreateEventType(LOADSOUNDEVENT), m_bCreateEvent(false), m_bEventCreated(false), m_pLastEventManager(0), m_pLastCreatedEvent(0), m_exitCommand(0) // FUNCTION: SHH 0x10864050 // Verify the member initialization and command-list expansion.
{
	m_exitCommand.SetMasterDisplay(this);
	m_exitCommand.AddCommand(DIK_ESCAPE);
}
// Deletes all load events created here, even though those that were accepted belong to an event file.
TInGameCreateLoadEventGroup::~TInGameCreateLoadEventGroup() // FUNCTION: SHH 0x10864180 // Verify the deletion loop and expanded base destructor.
{
	delete m_pEventData;

	for (unsigned int i = 0; i < m_dCreatedEvents.Length(); ++i)
	{
		delete m_dCreatedEvents[i];
	}
	m_dCreatedEvents.Clear();
	m_pLastCreatedEvent = 0;
}
// Adds the choice of load event type, the create button and an empty group for the event's fields.
bool TInGameCreateLoadEventGroup::Init() // FUNCTION: SHH 0x108642d0
{
	if (!TInteractiveConsoleDebugDisplay::Init())
	{
		return false;
	}

	TI_C_D_D_ElementToggleEnum* pEventType = new TI_C_D_D_ElementToggleEnum(this, TString("Event Types"), reinterpret_cast<unsigned int&>(m_eCreateEventType), s_ppCharLoadEventTypeNames, 0);
	TI_C_D_D_ElementToggleEnum::SetStandard(pEventType, true);
	AddElementToMainGroup(pEventType);

	TI_C_D_D_ElementToggle* pCreateToggle = new TI_C_D_D_ElementToggle(this, TString("Create Event"), m_bCreateEvent);
	TI_C_D_D_ElementToggle::SetStandard(pCreateToggle, true);
	pCreateToggle->SetDisplayFieldValue(false);
	AddElementToMainGroup(pCreateToggle);

	m_pEventData = new TInGameSequenceEditorEventElement(this, 0);
	TI_C_D_D_ElementGroup::SetStandard(m_pEventData, true);
	m_pEventData->SetFocus(true);

	return true;
}
// Needs no preparation, and returns true.
bool TInGameCreateLoadEventGroup::StartUp() // FUNCTION: SHH 0x10864540
{
	return true;
}
// Returns true once the user is done or has cancelled. Sets up a valid event and adds it to the event file.
bool TInGameCreateLoadEventGroup::EventCreationDone() // FUNCTION: SHH 0x10864550
{
	if (m_bDoneCreatingEvent)
	{
		if (!m_pLastCreatedEvent)
		{
			m_bDoneCreatingEvent = false;
			m_bEventCreated = false;
			m_pLastCreatedEvent = 0;
			m_pLastEventManager = 0;
			return true;
		}

		if (!m_pLastCreatedEvent->InGameSequenceEditorValidateEventData(this))
		{
			m_bDoneCreatingEvent = false;
			return false;
		}

		m_pLastCreatedEvent->Init(m_pLastEventManager);
		m_pLastCreatedEvent->InitInLevel(m_pLastEventManager);
		m_pLastEventManager->AddEventToEventTree(m_pLastCreatedEvent);
		m_pLastEventManager->ReCreateSoundHashTable();
		m_bDoneCreatingEvent = false;
		m_bEventCreated = false;
		m_pLastCreatedEvent = 0;
		m_pLastEventManager = 0;
		return true;
	}
	return false;
}
// Draws the window. On request creates a load event and shows its fields; Escape drops the event.
void TInGameCreateLoadEventGroup::DrawDebugInfo(const TRectangle& rectangle, const TVector2& textExtent) // FUNCTION: SHH 0x10864690
{
	if (!GetDrawText())
		return;
	if (m_exitCommand.On(true))
	{
		m_bDoneCreatingEvent = true;
		if (m_pLastCreatedEvent)
		{
			m_dCreatedEvents.RemoveItem(m_pLastCreatedEvent);
			delete m_pLastCreatedEvent;
			m_pLastCreatedEvent = NULL;
		}
		return;
	}
	if (m_bCreateEvent)
	{
		m_bCreateEvent = false;
		m_pLastCreatedEvent = CreateLoadEventFromEnum(m_eCreateEventType);
		m_dCreatedEvents.Add(m_pLastCreatedEvent);
		if (!m_pLastCreatedEvent)
		{
			CreateError(TString("Invalid Event Type Creation Not Possible"), false);
		}
		else
		{
			bool bWasLocked = StdGetInterface()->base.pIF->pRes->IsDebugLockEnabled();
			if (!bWasLocked)
				StdGetInterface()->base.pIF->pRes->BeginDebugLock();
			bool bFound = false;
			for (int i = GetSelectedCharacter()->m_eventManagers.Length() - 1; i >= 0; --i)
			{
				TCharEvent_Sequence* pSeq = GetSelectedCharacter()->m_eventManagers[i]->m_sequenceTable.GetHash().Find(GetCharacterSelectedGroup()->GetSequenceName());
				if (pSeq)
				{
					m_pLastEventManager = GetSelectedCharacter()->m_eventManagers[i];
					bFound = true;
					m_bEventCreated = true;
				}
			}
			if (!bFound)
			{
				if (GetSelectedCharacter()->m_eventManagers.Length() == 0)
				{
					CreateError(TString("This character has no event managers cannot create a load event"), false);
					delete m_pLastCreatedEvent;
					m_pLastCreatedEvent = NULL;
				}
				else
				{
					m_pLastEventManager = GetSelectedCharacter()->m_eventManagers[0];
					bFound = true;
					m_bEventCreated = true;
				}
			}
			if (!bWasLocked)
				StdGetInterface()->base.pIF->pRes->EndDebugLock();
			if (m_pLastCreatedEvent)
			{
				m_pEventData->DeleteAllElements();
				TI_C_D_D_Creator::CreateTI_C_D_D_Elements(m_pEventData, m_pLastCreatedEvent);
				TI_C_D_D_ElementToggle* pToggle = new TI_C_D_D_ElementToggle(this, TString("Event Creation Over"), m_bDoneCreatingEvent);
				TI_C_D_D_ElementToggle::SetStandard(pToggle, true);
				pToggle->SetDisplayFieldValue(false);
				m_pEventData->AddElement(pToggle);
			}
			else
			{
				m_bDoneCreatingEvent = true;
			}
		}
	}
	if (m_bEventCreated)
	{
		DrawDebugInfoResizeThis(rectangle, textExtent);
		DrawDebugInfoResetParams();
		m_pEventData->Tick();
		DrawDebugInfoLines(rectangle, textExtent);
		DrawDebugInfoErrorMessages(rectangle, textExtent);
	}
	else
	{
		TInteractiveConsoleDebugDisplay::DrawDebugInfo(rectangle, textExtent);
	}
}











// Creates an empty event that loads a sound, the only type there is. Returns NULL for any other value.
TCharEventNode* TInGameCreateLoadEventGroup::CreateLoadEventFromEnum(const ECharLoadEventTypes& eEventType) // FUNCTION: SHH 0x10864c90
{
	switch (eEventType)
	{
	case LOADSOUNDEVENT:

		return new TCharEvent_LoadSound;

	}

	return 0;
}

// A text field for a sound name. SetRefID() or SetSoundName() makes it open the sound list instead of taking
// typed text.
TInGameSequenceEditorSoundNameField::TInGameSequenceEditorSoundNameField(TInteractiveConsoleDebugDisplay* pMaster, const TString& fieldName, TString& field) : TI_C_D_D_FieldTString(pMaster, fieldName, field), m_bRefID(false), m_bSoundName(false) // FUNCTION: SHH 0x10864d50
{
}

// Creates a field that edits the same string as the other one.
TInGameSequenceEditorSoundNameField::TInGameSequenceEditorSoundNameField(TInGameSequenceEditorSoundNameField& other) : TI_C_D_D_FieldTString(other.m_pMaster, other.m_fieldName, other.m_field) // FUNCTION: SHH 0x10864d90 // Verify the base initializer and cleanup.
{
	CopyThis(&other);
}
// Copies the other field, including the text it edits.
TInGameSequenceEditorSoundNameField& TInGameSequenceEditorSoundNameField::operator=(TInGameSequenceEditorSoundNameField& other) // FUNCTION: SHH 0x10864e00
{
	CopyThis(&other);
	return *this;
}
// Copies name, text, owner and the two sound list flags. The other field must be a sound name field too.
void TInGameSequenceEditorSoundNameField::CopyThis(TI_C_D_D_Base* other) // FUNCTION: SHH 0x10864e30 // Verify the typed copy and RTTI referent.
{
	TInGameSequenceEditorSoundNameField* source = rtti_cast<TInGameSequenceEditorSoundNameField>(other);
	m_fieldName = source->m_fieldName;
	m_field = source->m_field;
	m_pMaster = source->m_pMaster;
	m_bRefID = source->m_bRefID;
	m_bSoundName = source->m_bSoundName;
}

// A line in the list of loaded sounds, with the reference ID and the cue name of the sound.
TInGameSequenceEditorSoundListElement::TInGameSequenceEditorSoundListElement(TInGameSoundListGroup* pMaster, const TString& refID, const TString& cueName) : TI_C_D_D_Element(pMaster), m_refID(refID), m_soundName(cueName) // FUNCTION: SHH 0x10864ea0
{
}

// List filter: accepts sounds whose reference ID contains the typed text. A sound without an ID never matches.
bool TInGameSequenceEditorSoundListElement::FilterByRefID(TI_C_D_D_Element* pElement, const TString& partialRefID) // FUNCTION: SHH 0x10864f20
{
	TInGameSequenceEditorSoundListElement* pSoundElement = rtti_cast<TInGameSequenceEditorSoundListElement>(pElement);
	ASSERT(pSoundElement);
	if (!pSoundElement->m_refID.IsEmpty())
	{
		TString refID(pSoundElement->m_refID);
		return refID.FindNext(partialRefID, 0, false) >= 0;
	}
	return false;
}
// List filter: accepts sounds whose cue name contains the typed text. A sound without a name never matches.
bool TInGameSequenceEditorSoundListElement::FilterBySoundName(TI_C_D_D_Element* pElement, const TString& partialSoundName) // FUNCTION: SHH 0x10865010
{
	TInGameSequenceEditorSoundListElement* pSoundElement = rtti_cast<TInGameSequenceEditorSoundListElement>(pElement);
	ASSERT(pSoundElement);
	if (!pSoundElement->m_soundName.IsEmpty())
	{
		TString soundName(pSoundElement->m_soundName);
		return soundName.FindNext(partialSoundName, 0, false) >= 0;
	}
	return false;
}
// Sort callback: by reference ID, ignoring case. Sounds without an ID come last.
int TInGameSequenceEditorSoundListElement::SortByRefID(TI_C_D_D_Element* const* p1, TI_C_D_D_Element* const* p2) // FUNCTION: SHH 0x10865100
{
	TInGameSequenceEditorSoundListElement* pSound1 = rtti_cast<TInGameSequenceEditorSoundListElement>(*p1);
	ASSERT(pSound1);
	TInGameSequenceEditorSoundListElement* pSound2 = rtti_cast<TInGameSequenceEditorSoundListElement>(*p2);
	ASSERT(pSound2);
	if (pSound1->m_refID.IsEmpty() && !pSound2->m_refID.IsEmpty())
	{
		return 1;
	}
	else if (!pSound1->m_refID.IsEmpty() && pSound2->m_refID.IsEmpty())
	{
		return -1;
	}
	else if (pSound1->m_refID.IsEmpty() && pSound2->m_refID.IsEmpty())
	{
		return 0;
	}
	return StrICmp(pSound1->m_refID.GetBufPtr(), pSound2->m_refID.GetBufPtr());
}
// Sort callback: by cue name, ignoring case. Sounds without a name come last.
int TInGameSequenceEditorSoundListElement::SortBySoundName(TI_C_D_D_Element* const* p1, TI_C_D_D_Element* const* p2) // FUNCTION: SHH 0x10865330
{
	TInGameSequenceEditorSoundListElement* pSound1 = rtti_cast<TInGameSequenceEditorSoundListElement>(*p1);
	ASSERT(pSound1);
	TInGameSequenceEditorSoundListElement* pSound2 = rtti_cast<TInGameSequenceEditorSoundListElement>(*p2);
	ASSERT(pSound2);
	if (pSound1->m_soundName.IsEmpty() && !pSound2->m_soundName.IsEmpty())
	{
		return 1;
	}
	else if (!pSound1->m_soundName.IsEmpty() && pSound2->m_soundName.IsEmpty())
	{
		return -1;
	}
	else if (pSound1->m_soundName.IsEmpty() && pSound2->m_soundName.IsEmpty())
	{
		return 0;
	}
	return StrICmp(pSound1->m_soundName.GetBufPtr(), pSound2->m_soundName.GetBufPtr());
}
// Edits the event's fields. For a cue name it opens the sound list and waits for a pick instead of typing.
void TInGameSequenceEditorEventEditElement::Tick() // FUNCTION: SHH 0x10865560
{
	bool bWasGettingString = m_bGettingString;
	if (m_dUserFields.Length() > 0)
	{
		TInGameSequenceEditorSoundNameField* pField = rtti_cast<TInGameSequenceEditorSoundNameField>(m_dUserFields[m_focus]);
		if (Editing() && pField && !m_bGettingString)
		{
			if (pField->IsRefID())
			{
				TInGameSequenceEditor::Instance()->SetSelectRefID();
				m_bGettingString = true;
			}
			else if (pField->IsSoundName())
			{
				TInGameSequenceEditor::Instance()->SetSelectSoundName();
				m_bGettingString = true;
			}
		}
		if (m_bGettingString && TInGameSequenceEditor::Instance()->SelectionDone())
		{

			ASSERT(pField);
			if (pField->IsRefID())
			{
				if (!TInGameSequenceEditor::Instance()->GetRefID().IsEmpty())
					pField->SetField(TString(TInGameSequenceEditor::Instance()->GetRefID()));
			}
			else
			{
				pField->SetField(TInGameSequenceEditor::Instance()->GetSoundName());
			}
			m_bEditing = false;
			SetIgnoreInput(false);
			m_bGettingString = false;
		}
	}
	if (m_bGettingString || bWasGettingString)
	{
		TickDrawFields();
	}
	else
	{
		TI_C_D_D_ElementEdit::Tick();
	}
}




// An edit element for the data of one event. The 4 key starts editing too.
TInGameSequenceEditorEventEditElement::TInGameSequenceEditorEventEditElement(TInteractiveConsoleDebugDisplay* pMaster) : TI_C_D_D_ElementEdit(pMaster), m_bGettingString(false) // FUNCTION: SHH 0x108657b0
{
	AddStartCommand(DIK_4);
}
// Adds input fields for a sound, footstep or sound load event to a group. Returns false for other events.
bool TI_C_D_D_Creator::CreateTI_C_D_D_Elements(TInGameSequenceEditorEventElement* pParentGroup, TCharEventNode* pEventNode) // FUNCTION: SHH 0x10865820
{
	TCharEvent_TickEvent* pTickEvent = rtti_cast<TCharEvent_TickEvent>(pEventNode);
	if (pTickEvent)
	{
		TInGameSequenceEditorEventEditElement* pEditElement = new TInGameSequenceEditorEventEditElement(pParentGroup->GetMasterDisplay());
		TI_C_D_D_ElementEdit::SetStandard(pEditElement, true);
		TI_C_D_D_FieldUshort* pFrame = new TI_C_D_D_FieldUshort(pParentGroup->GetMasterDisplay(), TString("Frame"), pTickEvent->m_tick, 1);
		pEditElement->AddField(pFrame);
		pParentGroup->AddElement(pEditElement);
		pEditElement->DrawTitle(false);

		TI_C_D_D_ElementToggleFlagsByte* pEventFlags = new TI_C_D_D_ElementToggleFlagsByte(pParentGroup->GetMasterDisplay(), TString("Event Flags"), pTickEvent->m_flags);
		TI_C_D_D_ElementToggleFlagsByte::SetStandard(pEventFlags, true);
		pEventFlags->AddFlag("Enter");
		pEventFlags->AddFlag("Exit");
		pEventFlags->AddFlag("Always");
		pParentGroup->AddElement(pEventFlags);

		TCharEvent_PlaySound* pSound = rtti_cast<TCharEvent_PlaySound>(pEventNode);
		if (pSound)
		{
			TInGameSequenceEditorSoundNameField* pEventCue = NULL;
			pEventCue = new TInGameSequenceEditorSoundNameField(pParentGroup->GetMasterDisplay(), TString("CueName"), pSound->m_cueName);
			pEventCue->SetRefID(true);
			pEditElement->AddField(pEventCue);
			TI_C_D_D_FieldSlong* pLoopCount = new TI_C_D_D_FieldSlong(pParentGroup->GetMasterDisplay(), TString("LoopCount"), pSound->m_loopCount, 1);
			pEditElement->AddField(pLoopCount);
			TI_C_D_D_FieldFloat* pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("PitchVariation"), pSound->m_pitchVariation, 0.1f);
			pEditElement->AddField(pFloatField);
			pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("Volume"), pSound->m_volume, 0.1f);
			pEditElement->AddField(pFloatField);
			pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("Range"), pSound->m_range, 0.1f);
			pEditElement->AddField(pFloatField);
			return true;
		}
		TCharEvent_Footstep* pFootstep = rtti_cast<TCharEvent_Footstep>(pEventNode);
		if (pFootstep)
		{
			TI_C_D_D_FieldFloat* pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("Volume"), pFootstep->m_volume, 0.1f);
			pEditElement->AddField(pFloatField);
			pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("Pitch Variation"), pFootstep->m_pitchVariation, 0.1f);
			pEditElement->AddField(pFloatField);
			pFloatField = new TI_C_D_D_FieldFloat(pParentGroup->GetMasterDisplay(), TString("Range"), pFootstep->m_range, 0.1f);
			pEditElement->AddField(pFloatField);
			TInGameSequenceEditorSoundNameField* pEventField = new TInGameSequenceEditorSoundNameField(pParentGroup->GetMasterDisplay(), TString("Type"), pFootstep->m_type);
			pEditElement->AddField(pEventField);
			pEventField = new TInGameSequenceEditorSoundNameField(pParentGroup->GetMasterDisplay(), TString("Option"), pFootstep->m_option);
			pEditElement->AddField(pEventField);
			pEventField = new TInGameSequenceEditorSoundNameField(pParentGroup->GetMasterDisplay(), TString("Loop ID"), pFootstep->m_loopID);
			pEditElement->AddField(pEventField);
			TI_C_D_D_FieldTIDString* pBoneName = new TI_C_D_D_FieldTIDString(pParentGroup->GetMasterDisplay(), TString("Bone Name"), pFootstep->m_boneName);
			pEditElement->AddField(pBoneName);
			return true;
		}
	}
	TCharEvent_LoadSound* pLoadSound = rtti_cast<TCharEvent_LoadSound>(pEventNode);
	if (pLoadSound)
	{
		TInGameSequenceEditorEventEditElement* pEditElement = new TInGameSequenceEditorEventEditElement(pParentGroup->GetMasterDisplay());
		TI_C_D_D_ElementEdit::SetStandard(pEditElement, true);

		TInGameSequenceEditorSoundNameField* pSoundName = NULL;
		pSoundName = new TInGameSequenceEditorSoundNameField(pParentGroup->GetMasterDisplay(), TString("Sound Cue Name"), pLoadSound->m_soundCueName);
		pSoundName->SetSoundName(true);
		pEditElement->AddField(pSoundName);
		pParentGroup->AddElement(pEditElement);
		return true;
	}

	return false;
}
// Returns whether a toggle key was just pressed. Always false while the console is open.
bool TInGameSequenceEditorBaseGroup::Toggled() // FUNCTION: SHH 0x108668a0 // Verify the command and console gates.
{
	return m_toggleCommand.On(false) && !IStandard->base.pIF->lpConsole->GetActive();
}
// Makes the main window ignore input while a value is edited here, or accept it again.
void TInGameSequenceEditorBaseGroup::SetEditing(bool bEditing) // FUNCTION: SHH 0x10866900 // Verify the input flags written for editing.
{
	m_pMaster->SetIgnoreInput(bEditing);

}
// Sets whether this frame's input is used up. It stays used up if the main window has used it.
void TInGameSequenceEditorBaseGroup::SetInputHasBeenUsed(const bool bInputUsed) // FUNCTION: SHH 0x10866940
{
	m_bInputUsed = bInputUsed || m_pMaster->HasInputBeenUsed();
}
// Returns whether this window or the main window has used up this frame's input.
bool TInGameSequenceEditorBaseGroup::HasInputBeenUsed() const // FUNCTION: SHH 0x108669a0
{
	return m_bInputUsed || m_pMaster->HasInputBeenUsed();
}
// Returns the sequence editor that this window belongs to.
TInGameSequenceEditor* TInGameSequenceEditorBaseGroup::GetMasterDisplay() // FUNCTION: SHH 0x108669f0
{
	return m_pMaster;
}
// Passes an error on to the sequence editor, which goes to its error state.
void TInGameSequenceEditorBaseGroup::CreateError(const TString& errorString, bool bFatalError) // FUNCTION: SHH 0x10866a10
{
	m_pMaster->CreateError(errorString, bFatalError);
}
// Creates a child window of the sequence editor. m_bUseControllerInput only adds the keyboard keys ' ` ; and L.
TInGameSequenceEditorBaseGroup::TInGameSequenceEditorBaseGroup(TInGameSequenceEditor* pMasterDisplay) : m_toggleCommand(0), m_pMaster(pMasterDisplay) // FUNCTION: SHH 0x10866a40
{
	m_toggleCommand.SetMasterDisplay(this);
	m_bUseControllerInput = true;
}
ICharacter* TInGameSequenceEditorBaseGroup::GetSelectedCharacter() // FUNCTION: SHH 0x10866ae0
{
	return GetMasterDisplay()->GetSelectedCharacter();
}
// Returns the script of the character that is selected in the editor.
const scripting::TScriptCharacter* TInGameSequenceEditorBaseGroup::GetSelectedCharacterScriptCharacter() // FUNCTION: SHH 0x10866b40 // Verify forwarding to the master editor.
{
	return GetMasterDisplay()->GetSelectedCharacterScriptCharacter();
}
// Returns the window that lists the selected character's sequences.
TInGameCharacterSelectedGroup* TInGameSequenceEditorBaseGroup::GetCharacterSelectedGroup() // FUNCTION: SHH 0x10866b60
{
	return GetMasterDisplay()->GetCharacterSelectedGroup();
}
// Gives the window the focus or takes it away. The second title line only shows while it has the focus.
void TInGameSequenceEditorBaseGroup::SetFocus(bool bFocus) // FUNCTION: SHH 0x10866bc0
{
	TInteractiveConsoleDebugDisplay::SetFocus(bFocus);
	m_bDrawSecondaryTitle = bFocus;
}
// Also blocks the command while the camera is unlocked, in the editor states that expect it to be locked.
bool TInGameSequenceEditorCommand::HasInputBeenUsed() const // FUNCTION: SHH 0x10866bf0
{
	return TI_C_D_D_Base::HasInputBeenUsed() || (!TGO::Interface_MasterCamera()->Debug_IsCameraLocked() && TInGameSequenceEditor::Instance()->InCameraInputLockedState());
}




// FUNCTION: SHH 0x1086b930 ?GetTypeInfo@TInGameSequenceEditor@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086b960 ?IsTypeOf@TInGameSequenceEditor@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086b9e0 ?GetParentTypeInfo@TInGameSequenceEditor@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ba10 ?GetTypeName@TInGameSequenceEditor@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ba30 ??_GTInGameSequenceEditor@@MAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ba70 ??1TInGameSequenceEditorCommand@@UAE@XZ
// FUNCTION: SHH 0x1086ba90 ??_GTInGameSequenceEditorCommand@@UAEPAXI@Z
// FUNCTION: SHH 0x1086bb50 ?GetCreateLoadEventGroup@TInGameSequenceEditor@@IAEPAUTInGameCreateLoadEventGroup@@XZ
// FUNCTION: SHH 0x1086bbb0 ??1TInGameSequenceEditorBaseGroup@@UAE@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bc20 ?GetTypeInfo@TInGameSequenceEditorBaseGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bc50 ?IsTypeOf@TInGameSequenceEditorBaseGroup@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bcd0 ?GetParentTypeInfo@TInGameSequenceEditorBaseGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bd00 ?GetTypeName@TInGameSequenceEditorBaseGroup@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bd20 ??_GTInGameSequenceEditorBaseGroup@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bdb0 ?GetTypeInfo@TInGameEditEventsGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bde0 ?IsTypeOf@TInGameEditEventsGroup@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086be60 ?GetParentTypeInfo@TInGameEditEventsGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086be90 ?GetTypeName@TInGameEditEventsGroup@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086beb0 ??_GTInGameEditEventsGroup@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bf50 ?GetTypeInfo@TInGameCharacterSelectedGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086bf80 ?IsTypeOf@TInGameCharacterSelectedGroup@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c000 ?GetParentTypeInfo@TInGameCharacterSelectedGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c030 ?GetTypeName@TInGameCharacterSelectedGroup@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c050 ??_GTInGameCharacterSelectedGroup@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c0f0 ?GetTypeInfo@TInGameSequenceSelectedGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c120 ?IsTypeOf@TInGameSequenceSelectedGroup@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c1a0 ?GetParentTypeInfo@TInGameSequenceSelectedGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c1d0 ?GetTypeName@TInGameSequenceSelectedGroup@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c1f0 ??_GTInGameSequenceSelectedGroup@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c230 ??_GTTimeScrubber@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c270 ?SetCurrentFrame@TTimeScrubberSequenceEventBase@@UAEXH@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c280 ??_GTTimeScrubberSequenceEventBase@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c2c0 ??_GTTimeScrubberSoundEvent@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c310 ??_GTTimeScrubberFootstepEvent@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c360 ?GetTypeInfo@TInGameSequenceEditorCharacterElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c390 ?IsTypeOf@TInGameSequenceEditorCharacterElement@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c410 ?GetParentTypeInfo@TInGameSequenceEditorCharacterElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c440 ?GetTypeName@TInGameSequenceEditorCharacterElement@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c460 ??_GTInGameSequenceEditorCharacterElement@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c4b0 ?GetTypeInfo@TInGameSequenceEditorEventElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c4e0 ?IsTypeOf@TInGameSequenceEditorEventElement@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c560 ?GetParentTypeInfo@TInGameSequenceEditorEventElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c590 ?GetTypeName@TInGameSequenceEditorEventElement@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c5b0 ??_GTInGameSequenceEditorEventElement@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c600 ?GetTypeInfo@TInGameSoundListGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c630 ?IsTypeOf@TInGameSoundListGroup@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c6b0 ?GetParentTypeInfo@TInGameSoundListGroup@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c6e0 ?GetTypeName@TInGameSoundListGroup@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c700 ?HasInputBeenUsed@TInGameSoundListGroup@@MBE_NXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c720 ??_GTInGameSoundListGroup@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086c860 ??_ETInGameCreateTickEventGroup@@UAEPAXI@Z // Verify the tick-event vtable and deleting destructor.
// FUNCTION: SHH 0x1086c9a0 ??_GTInGameCreateLoadEventGroup@@UAEPAXI@Z // Verify the load-event vtable and deleting destructor.
// FUNCTION: SHH 0x1086c9e0 ?GetTypeInfo@TInGameSequenceEditorSoundNameField@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ca10 ?IsTypeOf@TInGameSequenceEditorSoundNameField@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ca90 ?GetParentTypeInfo@TInGameSequenceEditorSoundNameField@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cac0 ?GetTypeName@TInGameSequenceEditorSoundNameField@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cae0 ??_GTInGameSequenceEditorSoundNameField@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cb60 ?GetTypeInfo@TInGameSequenceEditorSoundListElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cb90 ?IsTypeOf@TInGameSequenceEditorSoundListElement@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cc10 ?GetParentTypeInfo@TInGameSequenceEditorSoundListElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cc40 ?GetTypeName@TInGameSequenceEditorSoundListElement@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cc60 ??_GTInGameSequenceEditorSoundListElement@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cd00 ?GetTypeInfo@TInGameSequenceEditorEventEditElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cd30 ?IsTypeOf@TInGameSequenceEditorEventEditElement@@UBE_NUTTypeInfoPrim@@@Z // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cdb0 ?GetParentTypeInfo@TInGameSequenceEditorEventEditElement@@UBE?AUTTypeInfoPrim@@XZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086cde0 ?GetTypeName@TInGameSequenceEditorEventEditElement@@UAEPBDXZ // Verify the emitted inline body and its retail vtable.
// FUNCTION: SHH 0x1086ce00 ??_GTInGameSequenceEditorEventEditElement@@UAEPAXI@Z // Verify the emitted inline body and its retail vtable.

// FUNCTION: SHH 0x1086cf60 ??0?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAE@XZ
// FUNCTION: SHH 0x1086cfe0 ??1?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAE@XZ
// FUNCTION: SHH 0x1086d0d0 ?Clear@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXXZ
// FUNCTION: SHH 0x1086d150 ?Reset@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXXZ
// FUNCTION: SHH 0x1086d200 ?OnHeapSwitch@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEXXZ
// FUNCTION: SHH 0x1086d240 ?OnHeapReset@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEXXZ
// FUNCTION: SHH 0x1086d300 ?Add@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEHABQAUTTimeScrubberSequenceEventBase@@@Z
// FUNCTION: SHH 0x1086d460 ?Remove@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x1086d4d0 ?Sort@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXP6AHPBQAUTTimeScrubberSequenceEventBase@@0@Z@Z
// FUNCTION: SHH 0x1086e9d0 ??_E?$TArray@PAUTTimeScrubberSequenceEventBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1086ea50 ?Idx@?$TArray@I@@QBEHABI@Z
// FUNCTION: SHH 0x1086eab0 ?At@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEAAPAUTTimeScrubberSequenceEventBase@@H@Z
// FUNCTION: SHH 0x1086eba0 ?At@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QBEABQAUTTimeScrubberSequenceEventBase@@H@Z
// FUNCTION: SHH 0x1086ec90 ?Erase@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXPAPAUTTimeScrubberSequenceEventBase@@0@Z
// FUNCTION: SHH 0x1086ed70 ?Idx@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QBEHABQAUTTimeScrubberSequenceEventBase@@@Z
// FUNCTION: SHH 0x1086edd0 ?Sort@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXHHP6AHPBQAUTTimeScrubberSequenceEventBase@@0@Z@Z
// FUNCTION: SHH 0x1086eee0 ?Expand@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@AAEXH@Z
// FUNCTION: SHH 0x1086ef80 ?MoveToNewBuffer@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@AAEXXZ
// FUNCTION: SHH 0x1086f030 ?At@?$TArray@PAUTCharEvent_TickEvent@@@@QBEABQAUTCharEvent_TickEvent@@H@Z
// FUNCTION: SHH 0x1086f120 ?Remove@?$TArray@PAUTCharEventNode@@@@QAE_NH@Z
// FUNCTION: SHH 0x1086f190 ?Idx@?$TArray@PAUTCharEventNode@@@@QBEHABQAUTCharEventNode@@@Z
// FUNCTION: SHH 0x108701a0 ?SetAllocLength@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10870350 ?Allocate@?$TArray@PAUTTimeScrubberSequenceEventBase@@@@CAPAPAUTTimeScrubberSequenceEventBase@@H@Z
























// FUNCTION: SHH 0x1086e5f0 ??0?$TArray@UTLoadedSoundInfo@@@@QAE@XZ

// FUNCTION: SHH 0x1086e670 ??1?$TArray@UTLoadedSoundInfo@@@@UAE@XZ

// FUNCTION: SHH 0x1086e770 ?OnHeapSwitch@?$TArray@UTLoadedSoundInfo@@@@UAEXXZ

// FUNCTION: SHH 0x1086e7b0 ?OnHeapReset@?$TArray@UTLoadedSoundInfo@@@@UAEXXZ

// FUNCTION: SHH 0x1086ea10 ??_G?$TArray@UTLoadedSoundInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108700b0 ?At@?$TArray@UTLoadedSoundInfo@@@@QAEAAUTLoadedSoundInfo@@H@Z


// FUNCTION: SHH 0x1086d500 ??$rtti_cast@UTInGameSequenceEditorEventElement@@@@YAPAUTInGameSequenceEditorEventElement@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086d570 ??$rtti_cast@UTInGameSequenceEditorCharacterElement@@@@YAPAUTInGameSequenceEditorCharacterElement@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e430 ??$rtti_cast@UTCharEvent_PlaySound@@@@YAPAUTCharEvent_PlaySound@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e4a0 ??$rtti_cast@UTCharEvent_Footstep@@@@YAPAUTCharEvent_Footstep@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e510 ??$rtti_cast@UTInGameSequenceEditorBaseGroup@@@@YAPAUTInGameSequenceEditorBaseGroup@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e580 ??$rtti_cast@UTInGameSequenceEditorEventEditElement@@@@YAPAUTInGameSequenceEditorEventEditElement@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e880 ??$rtti_cast@UTInGameSequenceEditorSoundListElement@@@@YAPAUTInGameSequenceEditorSoundListElement@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e8f0 ??$rtti_cast@UTInGameSequenceEditorSoundNameField@@@@YAPAUTInGameSequenceEditorSoundNameField@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1086e960 ??$rtti_cast@UTCharEvent_TickEvent@@@@YAPAUTCharEvent_TickEvent@@PAUTRTTI@@@Z


// XML serialization template instances owned by ScriptSequenceEditor.obj:
// FUNCTION: SHH 0x1086e3a0 ??$XML_Serialize@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SA_NPBDAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1086f1f0 ??$Res_DeserializeBinary@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1086fc40 ??$XML_SerializeBinary@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SA_NAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@@Z
// FUNCTION: SHH 0x1086fe30 ??$XML_SerializeText@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SA_NPBDAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@PAX@Z
// FUNCTION: SHH 0x108703a0 ??$XML_DeserializeBinary@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInGameSequenceEditorXMLUserOptions@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10870720 ??$XML_SerializeBinary@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyArchiveHandler@@QAE_NAAUTInGameSequenceEditorXMLUserOptions@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10870820 ??$Serialize@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyFormatter@@AAEXPBDAAUTInGameSequenceEditorXMLUserOptions@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10870930 ??$XML_DeserializeText@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInGameSequenceEditorXMLUserOptions@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x10870a20 ??$SerializeMain@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTInGameSequenceEditorXMLUserOptions@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10870c20 ??$Serialize@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTInGameSequenceEditorXMLUserOptions@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10870d80 ??$Deserialize@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyFormatter@@AAEXPBDAAUTInGameSequenceEditorXMLUserOptions@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1086cb30 ??1TI_C_D_D_FieldTString@@UAE@XZ
// FUNCTION: SHH 0x1086f710 ??$Res_DeserializeText@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x108705f0 ??$XML_DeserializeText@UTInGameSequenceEditorXMLUserOptions@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTInGameSequenceEditorXMLUserOptions@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1086bad0 ??HTVector2@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x1086d5e0 ??$XML_Deserialize@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SA_NPBDAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1086f390 ??$XML_DeserializeDelegate@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SA_NPBDAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1086f8d0 ??$XML_SerializeBinaryOnlyIfNeeded@UTInGameSequenceEditorXMLUserOptions@@@TXMLDataLoader@@SAXAAUTInGameSequenceEditorXMLUserOptions@@ABUTFileName@@I@Z
