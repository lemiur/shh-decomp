// include: c:\slayer\PC
#include "RenderAPI.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_SHELL_PopupMessage.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_GameScript.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GO.h"
// GLOBAL: SHH 0x118f9344
const char* UI_POPUP_MESSAGE_STATES[] = { "Confirmed", "Denied", NULL };
// GLOBAL: SHH 0x118f93bc
const char* UI_POPUP_MESSAGE_TYPES[] = { "Automatic", "Confirmation", "Decision", NULL };
#include "SHV_SHELL_GameScript.h"
// FUNCTION: SHH 0x10db8d30 ??$ClearAndDelete@U?$TArray@PAUTPopupMessageData@@@@@@YAXAAU?$TArray@PAUTPopupMessageData@@@@@Z

// Returns the name under which this controller type appears in the UI screen files.
inline const char* _UI::TUIControllerPopupMessageTrigger::XML_GetInstName() const // FUNCTION: SHH 0x10db8690
{
	return "PopupMessageTrigger";
}

// FUNCTION: SHH 0x10db87b0 ??_ETUIControllerPopupMessageTrigger@_UI@@UAEPAXI@Z






#include "SHV_Main.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_UIScript.h"
#include <TXMLPropertyFormatter.h>
#include "TXMLPropertyFormatter.hpp"

namespace
{
	const unsigned char COMMAND_UI_UP = 40;
	const unsigned char COMMAND_UI_DOWN = 41;
	const unsigned char COMMAND_UI_STICK_UP = 44;
	const unsigned char COMMAND_UI_STICK_DOWN = 45;
	const unsigned char COMMAND_UI_SELECT = 46;
	const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79;
}
// Starts with no popup on screen and none waiting.
_UI::TUIPopupMessageScript::TUIPopupMessageScript(_UI::TUIScriptInterface* pScriptInterface) // FUNCTION: SHH 0x10db5880
	: TUIScript(pScriptInterface), m_pCurrentMessageData(0), m_cooldownBetweenMessages(0.0f)
{
}
// Releases only the list. Popups that are still current or waiting are not deleted.
_UI::TUIPopupMessageScript::~TUIPopupMessageScript() // FUNCTION: SHH 0x10db5900
{

}
// Returns true if a popup is on screen or waiting in the queue.
bool _UI::TUIPopupMessageScript::IsActive() const // FUNCTION: SHH 0x10db5960
{
	if (GetCurrentPopupMessage())
		return true;

	return m_dPopupMessageDataList.Length() > 0;
}
// Returns true if the popup on screen has this text tag. Queued popups do not count.
bool _UI::TUIPopupMessageScript::IsCurrent(TIDString textTag) const // FUNCTION: SHH 0x10db59a0
{
	if (!GetCurrentPopupMessage())
		return false;

	return GetCurrentPopupMessage()->textTag == textTag;
}
// Returns true if a popup with this text tag is waiting. The one on screen does not count.
bool _UI::TUIPopupMessageScript::IsInQueue(TIDString textTag) const // FUNCTION: SHH 0x10db5a90
{
	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
			return true;
	}

	return false;
}
// Finds the popup with this text tag, on screen or waiting. Returns NULL if there is none.
TPopupMessageData* _UI::TUIPopupMessageScript::GetPopupMessage(TIDString textTag) const // FUNCTION: SHH 0x10db5bb0
{
	if (GetCurrentPopupMessage())
	{
		if (GetCurrentPopupMessage()->textTag == textTag)
			return GetCurrentPopupMessage();
	}

	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
			return m_dPopupMessageDataList[i];
	}

	return NULL;
}
// Counts down a popup's time and closes it at zero. One without a time stays until it is answered or removed.
void _UI::TUIPopupMessageScript::TickCurrentPopupMessage(float elapsed) // FUNCTION: SHH 0x10db5da0
{
	TPopupMessageData* pPopupMessage = GetCurrentPopupMessage();

	if (!pPopupMessage)
		return;

	if (pPopupMessage->activeTime > 0.0)
	{
		pPopupMessage->activeTime -= elapsed;

		if (pPopupMessage->activeTime <= 0.0)
			EndCurrentPopupMessage(false);
	}
}
// Lets the player close a popup, unless it is an automatic one, and choose yes or no if it is a decision.
void _UI::TUIPopupMessageScript::CheckCurrentPopupInput() // FUNCTION: SHH 0x10db5e10
{
	TPopupMessageData* pCurrentPopupMessage = GetCurrentPopupMessage();
	if (!pCurrentPopupMessage)
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetScriptInterface()->GetPlayerInputStream());
	TUICursorHoverController* pHoverYes = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageHover_Yes"));
	TUICursorHoverController* pHoverNo = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageHover_No"));
	if (pCurrentPopupMessage->eType != PopupType_Automatic)
	{
		if (TGO::GetButton(COMMAND_UI_SELECT, inputStream, true) || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && TGO::GetButton(COMMAND_MOUSE_LEFT_CLICK, inputStream, false) && (pCurrentPopupMessage->eType == PopupType_Confirmation || (pHoverNo && pHoverNo->IsHovering()) || (pHoverYes && pHoverYes->IsHovering()))))
			EndCurrentPopupMessage(false);
	}
	if (pCurrentPopupMessage->eType == PopupType_Decision)
	{
		if (pCurrentPopupMessage->eState == PopupState_Confirmed)
		{
			if (TGO::GetButton(COMMAND_UI_DOWN, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_DOWN, inputStream, true))
			{
				pCurrentPopupMessage->eState = PopupState_Denied; TurnYesOff(); TurnNoOn();
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
				if (pController) pController->Trigger(0);
			}
			else if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pHoverNo && pHoverNo->IsHovering()) { pCurrentPopupMessage->eState = PopupState_Denied; TurnYesOff(); TurnNoOn(); }
		}
		else if (pCurrentPopupMessage->eState == PopupState_Denied)
		{
			if (TGO::GetButton(COMMAND_UI_UP, inputStream, true) || TGO::GetButton(COMMAND_UI_STICK_UP, inputStream, true))
			{
				pCurrentPopupMessage->eState = PopupState_Confirmed; TurnYesOn(); TurnNoOff();
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Vertical_Sound"));
				if (pController) pController->Trigger(0);
			}
			else if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pHoverYes && pHoverYes->IsHovering()) { pCurrentPopupMessage->eState = PopupState_Confirmed; TurnYesOn(); TurnNoOff(); }
		}
	}
}
// Updates the popup on screen, or shows the next one from the queue after a short pause.
void _UI::TUIPopupMessageScript::Tick(float elapsed) // FUNCTION: SHH 0x10db6350
{
	if (GetCurrentPopupMessage())
	{
		TickCurrentPopupMessage(elapsed);
		CheckCurrentPopupInput();
	}
	else
	{
		if (m_dPopupMessageDataList.Length() > 0)
		{
			m_cooldownBetweenMessages -= elapsed;
			if (m_cooldownBetweenMessages > 0.0)
				return;

			StartPopupMessage();
		}
	}
}
// Draws only the popup, which lets it appear while the HUD is switched off.
void _UI::TUIPopupMessageScript::ForceRender() // FUNCTION: SHH 0x10db63d0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessageContainer"));

	if (pScreenItem)
	{
		pScreenItem->Render();
		pScreenItem->RenderChildren();
	}
}
// Queues a copy of a popup. If forced, it replaces the popup on screen, which is queued again right after it.
void _UI::TUIPopupMessageScript::QueueMessage(const TPopupMessageData& popupData, bool bForceAsCurrent) // FUNCTION: SHH 0x10db6490
{
	if (GetCurrentPopupMessage() && bForceAsCurrent)
	{
		TurnOffPopupUI();

		if (m_pCurrentMessageData->bDisableInput)
			GetScriptInterface()->GetManager()->SetInputEnabled(true);

		m_dPopupMessageDataList.InsertAtIndex(0, m_pCurrentMessageData);
		m_dPopupMessageDataList.InsertAtIndex(0, new TPopupMessageData(popupData));

		m_pCurrentMessageData = NULL;
		return;
	}


	m_dPopupMessageDataList.Add(new TPopupMessageData(popupData));
}
// Shows the first queued popup, and turns off UI input or pauses the game if the popup asks for it.
void _UI::TUIPopupMessageScript::StartPopupMessage() // FUNCTION: SHH 0x10db65b0
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;


	if (pPopupData) return;
	m_pCurrentMessageData = m_dPopupMessageDataList[0];

	m_dPopupMessageDataList.Remove(0);

	TurnOnPopupUI();
	if (m_pCurrentMessageData->bDisableInput)
	{
		GetScriptInterface()->GetManager()->SetInputEnabled(false);
	}
	if (m_pCurrentMessageData->bPauseGame)
		if (!TGO::IsGameFrozen())
			TGO::OverrideFreezeState(true, true, true, false);
		else
			m_pCurrentMessageData->bPauseGame = false;
}
// Closes the popup with this text tag, or drops it from the queue. A dropped one is not deleted.
void _UI::TUIPopupMessageScript::RemoveMessage(TIDString textTag) // FUNCTION: SHH 0x10db6660
{
	if (GetCurrentPopupMessage())
	{
		if (GetCurrentPopupMessage()->textTag == textTag)
		{
			EndCurrentPopupMessage(false);
			return;
		}
	}

	for (int i = 0; i < m_dPopupMessageDataList.Length(); ++i)
	{
		if (m_dPopupMessageDataList[i]->textTag == textTag)
		{
			m_dPopupMessageDataList.Remove(i);
			return;
		}
	}
}
// Deletes the queued popups and closes the one on screen without running its yes or no reaction.
void _UI::TUIPopupMessageScript::ClearOutAllPopups() // FUNCTION: SHH 0x10db6830
{
	ClearAndDelete(m_dPopupMessageDataList);

	EndCurrentPopupMessage(true);
}
// Removes all popups when the map is unloaded, without running their yes or no reactions.
void _UI::TUIPopupMessageScript::OnMapUnload() // FUNCTION: SHH 0x10db6860
{
	ClearOutAllPopups();
}
// Shows the popup with its text and an OK prompt, a yes/no choice or neither, plus the mouse cursor if used.
void _UI::TUIPopupMessageScript::TurnOnPopupUI() // FUNCTION: SHH 0x10db6880
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;

	if (!pPopupData)
		return;

	TUIController* pController = GetPopupActivateController();

	if (pController)
		pController->Trigger(0);

	TUIWordWrappedTextScreenItem* pTextScreenItem = GetTextScreenItem();

	if (pTextScreenItem)
		pTextScreenItem->SetText(pPopupData->textTag);

	TUITextScreenItem* pButtonTextScreenItem = GetButtonTextScreenItem();

	if (pPopupData->eType == PopupType_Automatic)
	{
		DeactivateDecisionContainer();
		DeactivateButtonPrompt();
	}
	else if (pPopupData->eType == PopupType_Confirmation)
	{
		DeactivateDecisionContainer();
		ActivateButtonPrompt();

		if (pButtonTextScreenItem)
			pButtonTextScreenItem->SetText(TIDStringLiteral("IDS_SHELL_OK"));
	}
	else if (pPopupData->eType == PopupType_Decision)
	{
		ActivateDecisionContainer();
		DeactivateButtonPrompt();

		if (pPopupData->eState == PopupState_Confirmed)
			TurnYesOn();
		else if (pPopupData->eState == PopupState_Denied)
			TurnNoOn();
	}


	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pPopupData->eType != PopupType_Automatic)
	{
		unk030 = static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled();
		IUIManager::Instance()->EnableCursor();
	}
}
// Hides the popup, turns the mouse cursor back off if it was off before, and delays the next popup a little.
void _UI::TUIPopupMessageScript::TurnOffPopupUI() // FUNCTION: SHH 0x10db6a60
{
	TPopupMessageData* pPopupData = m_pCurrentMessageData;

	if (!pPopupData)
		return;
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && pPopupData->eType != PopupType_Automatic && !unk030) IUIManager::Instance()->DisableCursor();
	TUIController* pController = GetPopupDeactivateController();

	if (pController)
		pController->Trigger(0);

	if (pPopupData->eState == PopupState_Confirmed)
	{
		TurnYesOff();
	}
	else if (pPopupData->eState == PopupState_Denied)
	{
		TurnNoOff();
	}

	m_cooldownBetweenMessages = 0.35f;
}
// Runs the controller and the UI script that the popup names for the player's answer, yes or no.
void _UI::TUIPopupMessageScript::SendTriggers() // FUNCTION: SHH 0x10db6b30
{
	TPopupMessageData* pPopupData = GetCurrentPopupMessage();

	if (!pPopupData)
		return;

	TUIController* pController = NULL;

	if (pPopupData->eState == PopupState_Confirmed)
	{
		pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetController(pPopupData->triggerOnConfirmed));

		if (!pPopupData->triggerScriptOnConfirmed.IsEmpty())
			GetScriptInterface()->CallScript(pPopupData->triggerScriptOnConfirmed, pPopupData->triggerScriptMessageOnConfirmed);
	}
	else
	{
		pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetController(pPopupData->triggerOnDenied));

		if (!pPopupData->triggerScriptOnDenied.IsEmpty())
			GetScriptInterface()->CallScript(pPopupData->triggerScriptOnDenied, pPopupData->triggerScriptMessageOnDenied);
	}

	if (pController)
		pController->Trigger(NULL);
}
// Closes the popup on screen, gives input and game time back, and runs its reaction unless told not to.
void _UI::TUIPopupMessageScript::EndCurrentPopupMessage(bool bIgnoreTriggers) // FUNCTION: SHH 0x10db6e40
{


	TPopupMessageData* pPopupData = m_pCurrentMessageData;


	if (!pPopupData)
		return;
	TurnOffPopupUI();
	if (m_pCurrentMessageData->bDisableInput)
		GetScriptInterface()->GetManager()->SetInputEnabled(true);

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);

	if (m_pCurrentMessageData->bPauseGame)
		TGO::ResumeFreezeState();

	if (!bIgnoreTriggers)
		SendTriggers();

	delete m_pCurrentMessageData;
	m_pCurrentMessageData = 0;
}
// Changes the remaining display time of the popup with this text tag, on screen or waiting.
void _UI::TUIPopupMessageScript::AdjustMessageTime(TIDString textTag, float newTime) // FUNCTION: SHH 0x10db6f20
{
	TPopupMessageData* pPopupData = GetPopupMessage(textTag);

	if (pPopupData)
		pPopupData->activeTime = newTime;
}
// Shows the yes/no choice of the popup.
void _UI::TUIPopupMessageScript::ActivateDecisionContainer() // FUNCTION: SHH 0x10db6fa0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_DecisionContainer"));
	if (pScreenItem)
		pScreenItem->SetVisible(true);
}
// Hides the yes/no choice of the popup.
void _UI::TUIPopupMessageScript::DeactivateDecisionContainer() // FUNCTION: SHH 0x10db7050
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_DecisionContainer"));
	if (pScreenItem)
		pScreenItem->SetVisible(false);
}
// Shows the button prompt of the popup.
void _UI::TUIPopupMessageScript::ActivateButtonPrompt() // FUNCTION: SHH 0x10db7100
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_ButtonPrompt"));
	if (pScreenItem)
		pScreenItem->SetVisible(true);
}
// Hides the button prompt of the popup.
void _UI::TUIPopupMessageScript::DeactivateButtonPrompt() // FUNCTION: SHH 0x10db71b0
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_ButtonPrompt"));
	if (pScreenItem)
		pScreenItem->SetVisible(false);
}
// Plays the controller that marks "yes" as selected.
void _UI::TUIPopupMessageScript::TurnYesOn() // FUNCTION: SHH 0x10db7260
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_YesOn"));
	if (pController)
		pController->Trigger(0);
}
// Plays the controller that removes the selection from "yes".
void _UI::TUIPopupMessageScript::TurnYesOff() // FUNCTION: SHH 0x10db7320
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_YesOff"));
	if (pController)
		pController->Trigger(0);
}
// Plays the controller that marks "no" as selected.
void _UI::TUIPopupMessageScript::TurnNoOn() // FUNCTION: SHH 0x10db73e0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_NoOn"));
	if (pController)
		pController->Trigger(0);
}
// Plays the controller that removes the selection from "no".
void _UI::TUIPopupMessageScript::TurnNoOff() // FUNCTION: SHH 0x10db74a0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessage_NoOff"));
	if (pController)
		pController->Trigger(0);
}
// Returns the text item for the message of the popup.
_UI::TUIWordWrappedTextScreenItem* _UI::TUIPopupMessageScript::GetTextScreenItem() const // FUNCTION: SHH 0x10db7560
{
	return rtti_cast<TUIWordWrappedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessageText"));
}
// Returns the text item next to the popup's button prompt.
_UI::TUITextScreenItem* _UI::TUIPopupMessageScript::GetButtonTextScreenItem() const // FUNCTION: SHH 0x10db7610
{
	return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("PopupMessage_Button_Text"));
}
// Returns the controller that shows the popup.
_UI::TUIController* _UI::TUIPopupMessageScript::GetPopupActivateController() const // FUNCTION: SHH 0x10db76c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageActivate"));
}
// Returns the controller that hides the popup.
_UI::TUIController* _UI::TUIPopupMessageScript::GetPopupDeactivateController() const // FUNCTION: SHH 0x10db7770
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("PopupMessageDeactivate"));
}
// Starts as a yes/no question with "no" selected and no time limit.
_UI::TUIControllerPopupMessageTrigger::TUIControllerPopupMessageTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x10db7820
	: TUIController(pParent, pScreen), m_eStartState(PopupState_Denied), m_ePopupType(PopupType_Decision), m_activeTime(-1.0f)
{
}
// Nothing to release beyond the members.
_UI::TUIControllerPopupMessageTrigger::~TUIControllerPopupMessageTrigger() // FUNCTION: SHH 0x10db78d0
{

}
// Reads the popup's text tag, its type, the preselected answer, the time and the controllers for yes and no.
void _UI::TUIControllerPopupMessageTrigger::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10db7950
{
	TUIController::XML_Serialize(f);
	f.XML_Attr("TextTag", m_messageTextTag);
	f.XML_Attr("TriggerOnConfirmed", m_triggerOnConfirmed);
	f.XML_Attr("TriggerOnDenied", m_triggerOnDenied);
	f.XML_Attr("ActiveTime", m_activeTime);
	f.XML_EnumAttr("PopupType", reinterpret_cast<int&>(m_ePopupType), UI_POPUP_MESSAGE_TYPES);
	f.XML_EnumAttr("StartState", reinterpret_cast<int&>(m_eStartState), UI_POPUP_MESSAGE_STATES);
}
// Queues the popup that is set up in the screen file, in the shell's UI or the in-game UI.
void _UI::TUIControllerPopupMessageTrigger::Trigger(_UI::TUIElement* pCaller) // FUNCTION: SHH 0x10db7a00
{
	TUIController::Trigger(pCaller);

	TPopupMessageData popupData;
	popupData.textTag = m_messageTextTag;
	popupData.triggerOnConfirmed = m_triggerOnConfirmed;
	popupData.triggerOnDenied = m_triggerOnDenied;
	popupData.activeTime = m_activeTime;
	popupData.eState = m_eStartState;
	popupData.eType = m_ePopupType;
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell) { if (ISilentHillShellManager::GetSingleton()) static_cast<ISilentHillShellManager*>(ISilentHillShellManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupData, false); }
	else if (ISilentHillUIManager::GetSingleton()) static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript()->PopupMessage_Queue(popupData, false);
}





















// FUNCTION: SHH 0x10db8650 ??_GTUIPopupMessageScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db90b0 ?Insert@?$TArray@PAUTPopupMessageData@@@@QAEPAPAUTPopupMessageData@@PAPAU2@ABQAU2@@Z

// FUNCTION: SHH 0x10db87f0 ??0?$TArray@PAUTPopupMessageData@@@@QAE@XZ
// FUNCTION: SHH 0x10db8870 ??1?$TArray@PAUTPopupMessageData@@@@UAE@XZ
// FUNCTION: SHH 0x10db8960 ?OnHeapSwitch@?$TArray@PAUTPopupMessageData@@@@UAEXXZ
// FUNCTION: SHH 0x10db89a0 ?OnHeapReset@?$TArray@PAUTPopupMessageData@@@@UAEXXZ
// FUNCTION: SHH 0x10db8a60 ?Add@?$TArray@PAUTPopupMessageData@@@@QAEHABQAUTPopupMessageData@@@Z
// FUNCTION: SHH 0x10db8bc0 ?InsertAtIndex@?$TArray@PAUTPopupMessageData@@@@QAEXHABQAUTPopupMessageData@@@Z
// FUNCTION: SHH 0x10db8cc0 ?Remove@?$TArray@PAUTPopupMessageData@@@@QAE_NH@Z
// FUNCTION: SHH 0x10db8e10 ??_G?$TArray@PAUTPopupMessageData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10db8e50 ?Clear@?$TArray@PAUTPopupMessageData@@@@QAEXXZ
// FUNCTION: SHH 0x10db8ed0 ?At@?$TArray@PAUTPopupMessageData@@@@QAEAAPAUTPopupMessageData@@H@Z
// FUNCTION: SHH 0x10db8fc0 ?At@?$TArray@PAUTPopupMessageData@@@@QBEABQAUTPopupMessageData@@H@Z
// FUNCTION: SHH 0x10db9370 ?Erase@?$TArray@PAUTPopupMessageData@@@@QAEXPAPAUTPopupMessageData@@0@Z
// FUNCTION: SHH 0x10db9450 ?Expand@?$TArray@PAUTPopupMessageData@@@@AAEXH@Z
// FUNCTION: SHH 0x10db94f0 ?MoveToNewBuffer@?$TArray@PAUTPopupMessageData@@@@AAEXXZ
// FUNCTION: SHH 0x10db95a0 ?SetAllocLength@?$TArray@PAUTPopupMessageData@@@@QAEXH@Z
// FUNCTION: SHH 0x10db9750 ?Allocate@?$TArray@PAUTPopupMessageData@@@@CAPAPAUTPopupMessageData@@H@Z
// FUNCTION: SHH 0x10db7b00 static ValidateName
















