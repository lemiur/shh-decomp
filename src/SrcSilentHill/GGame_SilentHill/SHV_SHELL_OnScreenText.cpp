#include "RenderAPI.h"
#include "SHV_SHELL_OnScreenText.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRtti.h"
#include "SHV_SHELL_GameScript.h"
#include "StdDynArray.hpp"
#include "SHV_DialogueTreeSystem.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include "GO.h"
#include "SHV_ISilentHillGuiManager.h"
#include "SHV_ICharacterSilentHill.h"
#include "CharacterInventory.h"
#include "IWeapon.h"
#include "SHV_TInspectItem.h"
#include "SHV_ControllerRemap.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "WpnComAmmo.h"
#include "SHV_WpncomSHVInfo.h"
#include "CommandManager.h"
#undef GetObject






















// Starts with no subtitle on screen and none waiting.
_UI::TUISubtitleScript::TUISubtitleScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d9e1c0
	: TUISilentHillScript(pMasterScript), m_pCurrentSubtitle(0), m_cooldownBetweenSubtitles(0.0f), m_bSubtitleScreenItemActive(false)
{
}
// Deletes the current subtitle and those still waiting.
_UI::TUISubtitleScript::~TUISubtitleScript() // FUNCTION: SHH 0x10d9e240
{
	delete m_pCurrentSubtitle;
	ClearAndDelete(m_dSubtitleDataList);
}
// Runs one normal Tick on request, outside the regular update of the UI scripts.
void _UI::TUISubtitleScript::ForceTick(float elapsed) // FUNCTION: SHH 0x10d9e330
{
	Tick(elapsed);
}
// Draws only the subtitle, which lets it appear while the HUD is switched off.
void _UI::TUISubtitleScript::ForceRender() // FUNCTION: SHH 0x10d9e360
{
	TUIScreenItem* pScreenItem = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("SubtitleContainer"));
	if (pScreenItem)
	{
		pScreenItem->Render();
		pScreenItem->RenderChildren();
	}
}

// Shows queued subtitles one by one, each until its time is up and its sound ends. Drops them if turned off.
void _UI::TUISubtitleScript::Tick(float elapsed) // FUNCTION: SHH 0x10d9e420
{
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return;

	if (!IStandard->base.pIF->pDynamicParams->subTitles)
	{
		if (GetCurrentSubtitle())
			EndSubtitle();

		if (m_dSubtitleDataList.Length() != 0)
		{
			ClearAndDelete(m_dSubtitleDataList);
		}

		return;
	}

	if (GetSilentHillScriptInterface()->CombatWheel_IsActive() || GetSilentHillScriptInterface()->QuickInventory_IsActive())
	{
		if (m_bSubtitleScreenItemActive)
			DeactivateSubtitleScreenItem();
		return;
	}


	TSubtitleData* pSubtitle = GetCurrentSubtitle();


	if (pSubtitle && !m_bSubtitleScreenItemActive)
		ActivateSubtitleScreenItem();



	if (pSubtitle)
	{
		pSubtitle->elapsedDisplay += elapsed;

		if (pSubtitle->elapsedDisplay > pSubtitle->timeToDisplay && !TSoundAPI::GetSingleton()->IsSoundPlaying(pSubtitle->soundHandle))
		{
			EndSubtitle();
		}

	}
	else
	{
		if (m_dSubtitleDataList.Length() != 0)
		{
			m_cooldownBetweenSubtitles -= elapsed;

			if (m_cooldownBetweenSubtitles <= 0.0f)
			{
				StartSubtitle();
			}
		}
	}
}
// Returns the subtitle being shown, or NULL between subtitles.
_UI::TSubtitleData* _UI::TUISubtitleScript::GetCurrentSubtitle() const // FUNCTION: SHH 0x10d9e5b0
{
	return m_pCurrentSubtitle;
}
// Returns true while a subtitle is current, even if an open weapon or inventory wheel hides it.
bool _UI::TUISubtitleScript::IsSubtitleActive() const // FUNCTION: SHH 0x10d9e5d0
{
	return m_pCurrentSubtitle != 0;
}
// Deletes the waiting subtitles and ends the current one when the level is cleaned up.
void _UI::TUISubtitleScript::CleanupLevelData() // FUNCTION: SHH 0x10d9e5f0
{
	ClearAndDelete(m_dSubtitleDataList);
	if (m_pCurrentSubtitle)
		EndSubtitle();
}
// Adds a line of dialogue to the queue if subtitles are on. Times under half a second become two seconds.
void _UI::TUISubtitleScript::QueueSubtitle(localization::TText speakerTag, localization::TText dialogueTag, int mSoundHandle, float overrideTime) // FUNCTION: SHH 0x10d9e620
{
	if (!IStandard->base.pIF->pDynamicParams->subTitles)
		return;

	TSubtitleData* pSubtitleData = new TSubtitleData;

	pSubtitleData->speakerTag = speakerTag;
	pSubtitleData->dialogueTag = dialogueTag;
	pSubtitleData->timeToDisplay = overrideTime;
	pSubtitleData->soundHandle = mSoundHandle;
	if (pSubtitleData->timeToDisplay < 0.5f)
		pSubtitleData->timeToDisplay = 2.0f;

	m_dSubtitleDataList.Add(pSubtitleData);
}
// Takes the first subtitle from the queue, places it and the speaker's name by text size, and shows it.
void _UI::TUISubtitleScript::StartSubtitle() // FUNCTION: SHH 0x10d9e7a0
{
	TUITextScreenItem* pSpeakerText = GetSpeakerTextScreenItem();
	TUIWordWrappedTextScreenItem* pDialogueText = GetDialogueTextScreenItem();
	TUIScreenItem* pSubContainer = GetSubtitleContainer();
	TUIScreenItem* pSpeakerContainer = GetSpeakerContainer();
	m_pCurrentSubtitle = m_dSubtitleDataList[0];
	m_dSubtitleDataList.Remove(0);
	if (pSpeakerText)
		pSpeakerText->SetText(m_pCurrentSubtitle->speakerTag.UnicodeString());
	if (pDialogueText)
		pDialogueText->SetText(m_pCurrentSubtitle->dialogueTag);
	int totalWidth = pDialogueText->GetWidth() + 15;
	if (pSubContainer)
		pSubContainer->SetBaseXCoordinate((float)(640 - totalWidth / 2));
	if (pSpeakerContainer && pDialogueText)
	{
		int height = (pDialogueText->GetNumberLines() - 1) * pDialogueText->GetLineSpacing();
		pSpeakerContainer->SetBaseYCoordinate((float)(-height));
	}
	ActivateSubtitleScreenItem();
}









// Deletes the current subtitle, hides the text and holds back the next one for half a second.
void _UI::TUISubtitleScript::EndSubtitle() // FUNCTION: SHH 0x10d9e930
{
	delete m_pCurrentSubtitle;
	m_pCurrentSubtitle = 0;

	m_cooldownBetweenSubtitles = 0.5f;

	DeactivateSubtitleScreenItem();
}
// Plays the controller that shows the subtitle text, unless it is showing already.
void _UI::TUISubtitleScript::ActivateSubtitleScreenItem() // FUNCTION: SHH 0x10d9ea00
{
	if (m_bSubtitleScreenItemActive)
		return;

	m_bSubtitleScreenItemActive = true;
	TUIController* pController = GetSubtitleTurnOnController();
	if (pController)
		pController->Trigger(0);
}

// Plays the controller that hides the subtitle text, unless it is hidden already. The subtitle itself stays
// current.
void _UI::TUISubtitleScript::DeactivateSubtitleScreenItem() // FUNCTION: SHH 0x10d9ea50
{
	if (!m_bSubtitleScreenItemActive)
		return;

	m_bSubtitleScreenItemActive = false;
	TUIController* pController = GetSubtitleTurnOffController();
	if (pController)
		pController->Trigger(0);
}


// Returns the HUD item that holds the whole subtitle.
_UI::TUIScreenItem* _UI::TUISubtitleScript::GetSubtitleContainer() const // FUNCTION: SHH 0x10d9eaa0
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("SubtitleContainer"));
}
// Returns the HUD text item for the name of the speaker.
_UI::TUITextScreenItem* _UI::TUISubtitleScript::GetSpeakerTextScreenItem() const // FUNCTION: SHH 0x10d9eb50
{
	return rtti_cast<TUITextScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("SubtitleSpeaker")));
}
// Returns the HUD item that holds the speaker's name, which moves up when the dialogue has more lines.
_UI::TUIScreenItem* _UI::TUISubtitleScript::GetSpeakerContainer() const // FUNCTION: SHH 0x10d9ec20
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("SubtitleSpeakerContainer"));
}
// Returns the word-wrapped HUD text item for the spoken line.
_UI::TUIWordWrappedTextScreenItem* _UI::TUISubtitleScript::GetDialogueTextScreenItem() const // FUNCTION: SHH 0x10d9ecd0
{
	return rtti_cast<TUIWordWrappedTextScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("SubtitleText")));
}
// Returns the HUD controller that shows the subtitle.
_UI::TUIController* _UI::TUISubtitleScript::GetSubtitleTurnOnController() const // FUNCTION: SHH 0x10d9eda0
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("SubtitleOnController")));
}
// Returns the HUD controller that hides the subtitle.
_UI::TUIController* _UI::TUISubtitleScript::GetSubtitleTurnOffController() const // FUNCTION: SHH 0x10d9ee70
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("SubtitleOffController")));
}






// Starts with no text message on screen and none waiting.
_UI::TUITextMessageScript::TUITextMessageScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d9ef40
	: TUISilentHillScript(pMasterScript), m_pCurrentTextMessage(0), m_cooldownBetweenTextMessages(0.0f), m_bTextMessageScreenItemActive(false)
{
}
// Deletes the current text message and those still waiting.
_UI::TUITextMessageScript::~TUITextMessageScript() // FUNCTION: SHH 0x10d9efc0
{
	delete m_pCurrentTextMessage;
	ClearAndDelete(m_dTextMessageDataList);
}
// Shows queued messages one by one, hiding them during subtitles and while a weapon or inventory wheel is open.
void _UI::TUITextMessageScript::Tick(float elapsed) // FUNCTION: SHH 0x10d9f0a0
{
	if (m_pCurrentTextMessage == NULL && m_dTextMessageDataList.Length() == 0)
		return;

	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return;



	TTextMessageData* pTextMessage = GetCurrentTextMessage();
	if (GetSilentHillScriptInterface()->CombatWheel_IsActive() || GetSilentHillScriptInterface()->QuickInventory_IsActive())
	{	if (m_bTextMessageScreenItemActive)
			DeactivateTextMessageScreenItem();
		return;
	}


	if (GetSilentHillScriptInterface()->Subtitle_IsActive())
	{



		if (m_bTextMessageScreenItemActive)
			DeactivateTextMessageScreenItem();

		return;
	}








	if (pTextMessage && !m_bTextMessageScreenItemActive)
		ActivateTextMessageScreenItem();
	if (pTextMessage)
	{

		pTextMessage->elapsedDisplay += elapsed;

		if (pTextMessage->timeToDisplay > 0.0f && pTextMessage->elapsedDisplay > pTextMessage->timeToDisplay)

			EndTextMessage();
	}
	else if (m_dTextMessageDataList.Length() != 0)
	{
		m_cooldownBetweenTextMessages -= elapsed;
		if (m_cooldownBetweenTextMessages <= 0.0f)
			StartTextMessage();
	}
}
// Returns the text message being shown, or NULL if there is none.
_UI::TTextMessageData* _UI::TUITextMessageScript::GetCurrentTextMessage() const // FUNCTION: SHH 0x10d9f220
{
	return m_pCurrentTextMessage;
}
// Returns true if a text message is current or waiting in the queue.
bool _UI::TUITextMessageScript::IsTextMessgeActive() const // FUNCTION: SHH 0x10d9f240
{
	if (GetCurrentTextMessage())
		return true;

	if (m_dTextMessageDataList.Length())
		return true;

	return false;
}
// Returns true if the current message has this text tag. Queued messages do not count.
bool _UI::TUITextMessageScript::IsTextMessageCurrent(TIDString textTag) const // FUNCTION: SHH 0x10d9f280
{
	if (!m_pCurrentTextMessage)
		return false;

	return textTag == m_pCurrentTextMessage->textTag;
}
// Returns true if a message with this text tag is waiting. The one being shown does not count.
bool _UI::TUITextMessageScript::IsTextMessageInQueue(TIDString textTag) const // FUNCTION: SHH 0x10d9f370
{
	int i = 0;
	for (const int count = m_dTextMessageDataList.Length(); i < count; ++i)
	{
		if (m_dTextMessageDataList[i]->textTag == textTag)
			return true;
	}

	return false;
}

// Ends the current message and deletes the queued ones that were not allocated from the global heap.
void _UI::TUITextMessageScript::CleanupLevelData() // FUNCTION: SHH 0x10d9f490
{
	EndTextMessage();

	for (int i = m_dTextMessageDataList.Length() - 1; i >= 0; --i)
	{
		TTextMessageData* pTextMessage = m_dTextMessageDataList[i];
		if (!Mem_DataIsInGlobalHeap(pTextMessage))
		{
			delete pTextMessage;
			m_dTextMessageDataList.Remove(i);
		}
	}
}
// Queues a message. If forced to the top it shows next, and an interrupted one starts again after it.
void _UI::TUITextMessageScript::QueueTextMessage(TIDString textTag, TIDString colorName, float timeToDisplay, TextMessageLocation eLocation, UIJustification eJustification, bool bForceToTop) // FUNCTION: SHH 0x10d9f580
{
	if (textTag.IsEmpty())
	{
		Warning(WARNING_LevelDesign, TString("Text Message with blank textTag is being Queued."));
		return;
	}

	TTextMessageData* pTextMessage = new TTextMessageData;
	pTextMessage->textTag = textTag;
	pTextMessage->colorName = colorName;
	pTextMessage->eLocation = eLocation;
	pTextMessage->eJustification = eJustification;
	pTextMessage->timeToDisplay = timeToDisplay;

	if (bForceToTop == true)
	{
		if (m_pCurrentTextMessage)
		{
			TTextMessageData* pOldTextMessage = new TTextMessageData;
			pOldTextMessage->textTag = m_pCurrentTextMessage->textTag;
			pOldTextMessage->colorName = m_pCurrentTextMessage->colorName;
			pOldTextMessage->eLocation = m_pCurrentTextMessage->eLocation;
			pOldTextMessage->eJustification = m_pCurrentTextMessage->eJustification;
			pOldTextMessage->timeToDisplay = m_pCurrentTextMessage->timeToDisplay;
			m_dTextMessageDataList.InsertAtIndex(0, pOldTextMessage);
			EndTextMessage();
		}
		m_dTextMessageDataList.InsertAtIndex(0, pTextMessage);
	}
	else
	{
		m_dTextMessageDataList.Add(pTextMessage);
	}
}



// Ends the current message if it has this text tag, and removes the first queued message with the same tag.
void _UI::TUITextMessageScript::RemoveTextMessage(TIDString textTag) // FUNCTION: SHH 0x10d9f810
{
	if (m_pCurrentTextMessage)
	{
		if (m_pCurrentTextMessage->textTag == textTag)
			EndTextMessage();
	}

	for (int i = 0, numMessages = m_dTextMessageDataList.Length(); i < numMessages; ++i)
	{
		if (m_dTextMessageDataList[i]->textTag == textTag)
		{
			delete m_dTextMessageDataList[i];
			m_dTextMessageDataList.Remove(i);
			break;
		}
	}
}
// Takes the first message from the queue and shows it in the middle or at the bottom of the screen.
void _UI::TUITextMessageScript::StartTextMessage() // FUNCTION: SHH 0x10d9fa20
{
	TUITextScreenItem* pScreenItem = GetTextMessageScreenItem();

	m_pCurrentTextMessage = m_dTextMessageDataList[0];
	m_dTextMessageDataList.Remove(0);



	if (pScreenItem)
	{
		pScreenItem->SetText(m_pCurrentTextMessage->textTag);

		switch (m_pCurrentTextMessage->eLocation)
		{
		case TML_Bottom:	pScreenItem->SetBaseYCoordinate(610.0f); pScreenItem->SetVerticalJustification(Justify_Right); break;
		case TML_Middle:	pScreenItem->SetBaseYCoordinate(360.0f); pScreenItem->SetVerticalJustification(Justify_Center); break;
		default:			pScreenItem->SetBaseYCoordinate(610.0f); break;
		}

		pScreenItem->SetHorizontalJustification(m_pCurrentTextMessage->eJustification);
	}

	ActivateTextMessageScreenItem();
}
// Deletes the current message and hides its text. If more are waiting, the next one comes half a second later.
void _UI::TUITextMessageScript::EndTextMessage() // FUNCTION: SHH 0x10d9fb10
{
	if (!m_pCurrentTextMessage)
		return;

	delete m_pCurrentTextMessage;
	m_pCurrentTextMessage = 0;

	if (m_dTextMessageDataList.Length())
		m_cooldownBetweenTextMessages = 0.5f;

	DeactivateTextMessageScreenItem();
}
// Plays the controller that shows the text message, unless it is showing already.
void _UI::TUITextMessageScript::ActivateTextMessageScreenItem() // FUNCTION: SHH 0x10d9fbe0
{
	if (m_bTextMessageScreenItemActive)
		return;

	m_bTextMessageScreenItemActive = true;
	TUIController* pController = GetTextMessageActivateController();
	if (pController)
		pController->Trigger(0);
}

// Plays the controller that hides the text message, unless it is hidden already. The message itself stays
// current.
void _UI::TUITextMessageScript::DeactivateTextMessageScreenItem() // FUNCTION: SHH 0x10d9fc30
{
	if (!m_bTextMessageScreenItemActive)
		return;

	m_bTextMessageScreenItemActive = false;
	TUIController* pController = GetTextMessageDeactivateController();
	if (pController)
		pController->Trigger(0);
}

// Moves a message at the bottom of the screen up by 100 pixels if subtitles are switched on, to leave room for
// them. Nothing calls it.
void _UI::TUITextMessageScript::AdjustForSubtitles() // FUNCTION: SHH 0x10d9fc80
{
	TUIScreenItem* pScreenItem = GetTextMessageContainerScreenItem();

	if (!pScreenItem)
		return;

	if (!m_pCurrentTextMessage)
		return;

	if (IStandard->base.pIF->pDynamicParams->subTitles && m_pCurrentTextMessage->eLocation == TML_Bottom)
		pScreenItem->SetBaseYCoordinate(-100.0f);
	else
		pScreenItem->SetBaseYCoordinate(0.0f);
}
// Returns the HUD item that holds the text message.
_UI::TUIScreenItem* _UI::TUITextMessageScript::GetTextMessageContainerScreenItem() const // FUNCTION: SHH 0x10d9fcf0
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("TextMessageContainer"));
}
// Returns the HUD text item in which the messages are written.
_UI::TUITextScreenItem* _UI::TUITextMessageScript::GetTextMessageScreenItem() const // FUNCTION: SHH 0x10d9fda0
{
	return rtti_cast<TUITextScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("TextMessage")));
}
// Returns the HUD controller that shows the text message.
_UI::TUIController* _UI::TUITextMessageScript::GetTextMessageActivateController() const // FUNCTION: SHH 0x10d9fe70
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("TextMessageActivate")));
}
// Returns the HUD controller that hides the text message.
_UI::TUIController* _UI::TUITextMessageScript::GetTextMessageDeactivateController() const // FUNCTION: SHH 0x10d9ff40
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("TextMessageDeactivate")));
}




// Starts with the button prompt for struggles hidden.
_UI::TUIStrugglePromptScript::TUIStrugglePromptScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da0010
	: TUISilentHillScript(pMasterScript), m_bActive(false)
{
}
// Nothing to release beyond the members.
_UI::TUIStrugglePromptScript::~TUIStrugglePromptScript() // FUNCTION: SHH 0x10da0040
{
}

// Shows the struggle prompt with the icon of this command's button. Does nothing if it is already showing.
void _UI::TUIStrugglePromptScript::ActivateStrugglePrompt(int eCommand) // FUNCTION: SHH 0x10da0070
{
	if (IsStrugglePromptActive())
		return;

	TUIController* pController = GetStrugglePromptActivateController();
	TUIControllerTextureSwitcher* pTextureSwitcher = GetTextureSwitcherByCommand(eCommand);

	if (pController)
		pController->Trigger(0);

	if (pTextureSwitcher)
		pTextureSwitcher->Trigger(0);

	m_bActive = true;
}
// Hides the struggle prompt if it is showing.
void _UI::TUIStrugglePromptScript::DeactivateStrugglePrompt() // FUNCTION: SHH 0x10da00e0
{
	if (!IsStrugglePromptActive())
		return;

	TUIController* pController = GetStrugglePromptDeactivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = false;
}

// Returns the HUD texture item that shows the button icon of the struggle prompt.
_UI::TUITextureScreenItem* _UI::TUIStrugglePromptScript::GetStrugglePromptTexture() const // FUNCTION: SHH 0x10da0130
{
	return rtti_cast<TUITextureScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("StrugglePrompt")));
}
// Returns the HUD controller that shows the struggle prompt.
_UI::TUIController* _UI::TUIStrugglePromptScript::GetStrugglePromptActivateController() const // FUNCTION: SHH 0x10da0200
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("StrugglePromptActivate")));
}
// Returns the HUD controller that hides the struggle prompt.
_UI::TUIController* _UI::TUIStrugglePromptScript::GetStrugglePromptDeactivateController() const // FUNCTION: SHH 0x10da02d0
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("StrugglePromptDeactivate")));
}
// Returns the HUD controller whose children are the button icons the struggle prompt can switch to.
_UI::TUIController* _UI::TUIStrugglePromptScript::GetStrugglePromptAnimationListController() const // FUNCTION: SHH 0x10da03a0
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("StrugglePromptAnimationList")));
}
// Finds the controller that sets the button icon for this command, or returns NULL if no icon matches.
_UI::TUIControllerTextureSwitcher* _UI::TUIStrugglePromptScript::GetTextureSwitcherByCommand(int eCommand) const // FUNCTION: SHH 0x10da0470
{
	TUIController* pList = GetStrugglePromptAnimationListController();
	if (pList)
	{
		TArray<TUIController*> dChildren;
		pList->GetChildren(dChildren, false);
		const char* pIconName = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)eCommand, true);
		if (!pIconName)
			return 0;
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUIControllerTextureSwitcher* pSwitcher = rtti_cast<TUIControllerTextureSwitcher>(dChildren[i]);
			if (pSwitcher && !StrICmp(pIconName, pSwitcher->GetNewTextureFilename()))
				return pSwitcher;
		}
	}
	return 0;
}














// Looks up the HUD items and controllers for one of the dialogue answers, and the command that chooses it.
_UI::TResponseData::TResponseData(_UI::TUISilentHillScriptInterface* pScriptInterface, TIDString containerName, TIDString activateControllerName, TIDString deactivateControllerName, TIDString animateControllerName, int eCommand) // FUNCTION: SHH 0x10da05b0
	: m_pScriptInterface(0), m_pContainer(0), m_pActivateController(0), m_pDeactivateController(0), m_pAnimateController(0), m_bActive(false), m_eCommand(0)
{
	m_pScriptInterface = pScriptInterface;
	m_eCommand = eCommand;
	m_pContainer = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(containerName));
	m_pActivateController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(activateControllerName));
	m_pDeactivateController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(deactivateControllerName));
	m_pAnimateController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(animateControllerName));
}
// Returns the interface to the Silent Hill UI scripts that was given to the constructor.
_UI::TUISilentHillScriptInterface* _UI::TResponseData::GetScriptInterface() // FUNCTION: SHH 0x10da08a0
{
	return m_pScriptInterface;
}
// Returns the text item of this answer, the second of all items below its container, or NULL.
_UI::TUITextScreenItem* _UI::TResponseData::GetResponseText() // FUNCTION: SHH 0x10da08b0
{
	if (!m_pContainer)
		return 0;

	TArray<TUIScreenItem*> dChildren;
	m_pContainer->GetChildren(dChildren, false);

	if (dChildren.Length() < 2)
		return 0;

	return rtti_cast<TUITextScreenItem>(dChildren[1]);
}





namespace _UI { struct TSubtitleData; }
namespace _UI { struct TTextMessageData; }
// Starts with no list of answers on screen and none selected.
_UI::TUIDialogueTreeScript::TUIDialogueTreeScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da0960
	: TUISilentHillScript(pMasterScript), m_bActive(false), m_bResponseListActive(false), m_lastSelectedResponse(-1)
{
}
// Nothing to release beyond the members.
_UI::TUIDialogueTreeScript::~TUIDialogueTreeScript() // FUNCTION: SHH 0x10da09e0
{
}
// Sets up the four answers of a dialogue choice, each bound to its own button command.
void _UI::TUIDialogueTreeScript::Init() // FUNCTION: SHH 0x10da0a50
{
	m_dResponseDataList.Add(TResponseData(GetSilentHillScriptInterface(), TIDStringLiteral("FirstResponse_Container"), TIDStringLiteral("FirstResponse_Activate"), TIDStringLiteral("FirstResponse_Deactivate"), TIDStringLiteral("FirstResponse_Animate"), 0x37));
	m_dResponseDataList.Add(TResponseData(GetSilentHillScriptInterface(), TIDStringLiteral("SecondResponse_Container"), TIDStringLiteral("SecondResponse_Activate"), TIDStringLiteral("SecondResponse_Deactivate"), TIDStringLiteral("SecondResponse_Animate"), 0x36));
	m_dResponseDataList.Add(TResponseData(GetSilentHillScriptInterface(), TIDStringLiteral("ThirdResponse_Container"), TIDStringLiteral("ThirdResponse_Activate"), TIDStringLiteral("ThirdResponse_Deactivate"), TIDStringLiteral("ThirdResponse_Animate"), 0x2e));
	m_dResponseDataList.Add(TResponseData(GetSilentHillScriptInterface(), TIDStringLiteral("FourthResponse_Container"), TIDStringLiteral("FourthResponse_Activate"), TIDStringLiteral("FourthResponse_Deactivate"), TIDStringLiteral("FourthResponse_Animate"), 0x31));
}
// Takes the list of answers off the screen when the map is unloaded.
void _UI::TUIDialogueTreeScript::OnMapUnload() // FUNCTION: SHH 0x10da1060
{
	if (m_bResponseListActive)
	{
		DeactivateResponseList();
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("DialogueTreeOff"));
		if (pController)
			pController->Trigger(0);
	}
}
// Only marks the dialogue tree as active. Nothing reads the mark.
void _UI::TUIDialogueTreeScript::Activate() // FUNCTION: SHH 0x10da1130
{
	m_bActive = true;
}
// Only marks the dialogue tree as inactive. Nothing reads the mark.
void _UI::TUIDialogueTreeScript::Deactivate() // FUNCTION: SHH 0x10da1150
{
	m_bActive = false;
}
// Shows the answers the player can choose from, each in the slot of its button. Skips those without text.
void _UI::TUIDialogueTreeScript::ActivateResponseList(const TArray<TDialogueTreeUIData>& dResponseList) // FUNCTION: SHH 0x10da1170
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("DialogueTreeActivate"));
	if (pController) pController->Trigger(0);
	m_bResponseListActive = true;

	for (int i = 0; i < dResponseList.Length(); ++i)
	{
		if (dResponseList[i].textTag.IsEmpty())
			continue;

		for (int j = 0; j < m_dResponseDataList.Length(); ++j)
		{
			if (dResponseList[i].eCommand != m_dResponseDataList[j].m_eCommand)
				continue;

			m_dResponseDataList[j].m_bActive = true;

			TUITextScreenItem* pResponseText = m_dResponseDataList[j].GetResponseText();

			if (pResponseText)
				pResponseText->SetText(dResponseList[i].textTag);

			TUIController* pActivateController = m_dResponseDataList[j].m_pActivateController;

			if (pActivateController)
				pActivateController->Trigger(0);
		}
	}
}
// Hides the list of answers. The chosen one is skipped: it is not hidden here and stays marked as active.
void _UI::TUIDialogueTreeScript::DeactivateResponseList() // FUNCTION: SHH 0x10da13a0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("DialogueTreeDeactivate"));



	if (pController) pController->Trigger(0);

	m_bResponseListActive = false;


	for (int i = 0; i < m_dResponseDataList.Length(); ++i)
	{
		if (!m_dResponseDataList[i].m_bActive)
			continue;


		if (i == m_lastSelectedResponse)
		{
			m_lastSelectedResponse = -1; continue;
		}
		m_dResponseDataList[i].m_bActive = false;
		TUIController* pDeactivateController = m_dResponseDataList[i].m_pDeactivateController; if (pDeactivateController) pDeactivateController->Trigger(0);
	}
}
// Plays the "chosen" animation on the answer with this command and remembers it for hiding the list.
void _UI::TUIDialogueTreeScript::AnimateResponse(int eCommand) // FUNCTION: SHH 0x10da1500
{
	for (int i = 0; i < m_dResponseDataList.Length(); ++i)
	{
		if (eCommand == m_dResponseDataList[i].m_eCommand)
		{
			TUIController* pAnimateController = m_dResponseDataList[i].m_pAnimateController;
			if (pAnimateController)
			{
				pAnimateController->Trigger(0);
				m_lastSelectedResponse = i;
			}
		}
	}
}








// Starts hidden, and set to appear and disappear with the player's weapon.
_UI::TUIAmmoCountScript::TUIAmmoCountScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da1590
	: TUISilentHillScript(pMasterScript),
	  m_pCurrentAmmoScreenItem(0), m_pTotalAmmoScreenItem(0), m_pOldAmmoScreenItem(0), m_pAmmoSlashScreenItem(0),
	  m_bActive(false), m_bAutoControl(true), m_lastKnownAmmoInClip(0), m_lastKnownWeaponID(0)
{
	for (unsigned int i = 0; i < 4; ++i)
		m_dAmmoDataListScreenItem[i] = 0;
}
// Nothing to release beyond the members.
_UI::TUIAmmoCountScript::~TUIAmmoCountScript() // FUNCTION: SHH 0x10da1670
{
}
// Looks up the ammo numbers on the HUD, and the icons for pistol, rifle, shotgun and laser.
void _UI::TUIAmmoCountScript::Init() // FUNCTION: SHH 0x10da16f0
{
	m_dAmmoDataList[0].weaponName = "pistol";
	m_dAmmoDataList[0].screenItemName = TIDStringLiteral("PistolAmmoIcon");
	m_dAmmoDataList[1].weaponName = "rifle";
	m_dAmmoDataList[1].screenItemName = TIDStringLiteral("RifleAmmoIcon");
	m_dAmmoDataList[2].weaponName = "shotgun";
	m_dAmmoDataList[2].screenItemName = TIDStringLiteral("ShotgunAmmoIcon");
	m_dAmmoDataList[3].weaponName = "laser";
	m_dAmmoDataList[3].screenItemName = TIDStringLiteral("RaygunAmmoIcon");
	m_pCurrentAmmoScreenItem = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("CurrentAmmoCount")));
	m_pTotalAmmoScreenItem = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("TotalAmmoCount")));
	m_pOldAmmoScreenItem = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(TIDStringLiteral("OldAmmoCount")));
	m_pAmmoSlashScreenItem = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem("AmmoSlash"));
	for (int i = 0; i < 4; ++i)
		m_dAmmoDataListScreenItem[i] = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dAmmoDataList[i].screenItemName));
}



// Shows the ammo count while the player holds a ranged weapon, and hides it in cutscenes and full-screen
// movies.
void _UI::TUIAmmoCountScript::Tick(float elapsed) // FUNCTION: SHH 0x10da1c70
{
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return;
	if (TGO::Cine_IsCutsceneRunning())
	{
		if (IsActive())
			DeactivateAmmoCount();
		return;
	}
	if (TRndPlaybackInterface::GetFullscreenPlaybackInterface())
	{
		if (IsActive())
			DeactivateAmmoCount();
		return;
	}
	if (m_bAutoControl)
	{
		IWeapon* pWeapon = GetPlayerHeldWeapon();
		if (IsActive())
		{
			if (!pWeapon || !pWeapon->Weapon_HasRangedComponent())
				DeactivateAmmoCount();
		}
		else
		{
			if (pWeapon && pWeapon->Weapon_HasRangedComponent())
				ActivateAmmoCount();
		}
	}
	if (IsActive())
		UpdateAmmoCount();
}





// Returns the weapon in the player's hands, or NULL if there is no player or the held item is no weapon.
IWeapon* _UI::TUIAmmoCountScript::GetPlayerHeldWeapon() const // FUNCTION: SHH 0x10da1d80
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (!pPlayer)
		return 0;

	return rtti_cast<IWeapon>(pPlayer->Inventory()->HeldItem());
}

// Writes the loaded and spare rounds and picks the weapon's icon. The laser shows its icon without numbers.
void _UI::TUIAmmoCountScript::UpdateAmmoCount() // FUNCTION: SHH 0x10da1dd0
{
	IWeapon* pWeapon = GetPlayerHeldWeapon();
	if (!pWeapon)
		return;
	if (!pWeapon->Weapon_HasRangedComponent())
		return;
	TArray<TWeaponComponentBase*> dComponentList;
	pWeapon->GetComponents("Ammo", dComponentList);
	if (dComponentList.Length() < 1)
		return;
	TWeaponComponentAmmo* pAmmo = (TWeaponComponentAmmo*)dComponentList[0];
	if (!pAmmo)
		return;
	TUINonLocalizedTextScreenItem* pCurrentAmmo = GetCurrentAmmoScreenItem();
	TUINonLocalizedTextScreenItem* pTotalAmmo = GetTotalAmmoScreenItem();
	TUINonLocalizedTextScreenItem* pOldAmmo = GetOldAmmoScreenItem();
	TUINonLocalizedTextScreenItem* pAmmoSlash = m_pAmmoSlashScreenItem;
	TString wpnName(pWeapon->GetName());
	bool bWpnIsLaser = (wpnName == "laser");
	if (bWpnIsLaser)
	{
		pCurrentAmmo->SetVisible(false);
		pTotalAmmo->SetVisible(false);
		pAmmoSlash->SetVisible(false);
	}
	else
	{
		pCurrentAmmo->SetVisible(true);
		pTotalAmmo->SetVisible(true);
		pAmmoSlash->SetVisible(true);
	}
	if (pOldAmmo && !pOldAmmo->IsVisible())
	{
		if (m_lastKnownAmmoInClip - 1 == pAmmo->GetCurrentAmmoInClip() && m_lastKnownWeaponID == pWeapon->GetID())
		{
			TString oldAmmo("%d", m_lastKnownAmmoInClip);
			pOldAmmo->SetNonLocalizedText(oldAmmo);
			TurnOnFireAnimation();
		}
		m_lastKnownAmmoInClip = pAmmo->GetCurrentAmmoInClip();
		m_lastKnownWeaponID = pWeapon->GetID();
	}
	if (pCurrentAmmo)
	{
		TString ammoClip("%d", pAmmo->GetCurrentAmmoInClip());
		pCurrentAmmo->SetNonLocalizedText(ammoClip);
	}
	if (pTotalAmmo)
	{
		TString ammoMax("%d", pAmmo->GetUnloadedAmmo());
		pTotalAmmo->SetNonLocalizedText(ammoMax);
	}
	for (int i = 0; i < 4; ++i)
	{
		if (!m_dAmmoDataListScreenItem[i])
			continue;
		if (!StrICmp(pWeapon->GetName(), m_dAmmoDataList[i].weaponName))
			m_dAmmoDataListScreenItem[i]->SetVisible(true);
		else
			m_dAmmoDataListScreenItem[i]->SetVisible(false);
	}
}


























// Plays the controller that shows the ammo count, and marks it as active.
void _UI::TUIAmmoCountScript::ActivateAmmoCount() // FUNCTION: SHH 0x10da2190
{
	TUIController* pController = GetAmmoCountActivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = true;
}

// Plays the controller that hides the ammo count, and marks it as inactive.
void _UI::TUIAmmoCountScript::DeactivateAmmoCount() // FUNCTION: SHH 0x10da21d0
{
	TUIController* pController = GetAmmoCountDeactivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = false;
}
// Hides the ammo count through its usual controller, and makes the player forget the weapon held last.
void _UI::TUIAmmoCountScript::TurnOffInstantly() // FUNCTION: SHH 0x10da2210
{
	DeactivateAmmoCount();

	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pPlayer)
		pPlayer->Inventory()->SetLastHeld(0);
}
// Animates the old number of rounds after a shot.
void _UI::TUIAmmoCountScript::TurnOnFireAnimation() // FUNCTION: SHH 0x10da2260
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("OldAmmoCountAnimation_On"));

	if (pController)
		pController->Trigger(0);
}
// Returns the text item for the rounds in the clip.
_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetCurrentAmmoScreenItem() const // FUNCTION: SHH 0x10da2320
{
	return m_pCurrentAmmoScreenItem;
}
// Returns the text item for the spare rounds.
_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetTotalAmmoScreenItem() const // FUNCTION: SHH 0x10da2340
{
	return m_pTotalAmmoScreenItem;
}
// Returns the text item for the number of rounds before the last shot, which is animated after firing.
_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetOldAmmoScreenItem() const // FUNCTION: SHH 0x10da2360
{
	return m_pOldAmmoScreenItem;
}
// Returns the HUD controller that shows the ammo count.
_UI::TUIController* _UI::TUIAmmoCountScript::GetAmmoCountActivateController() const // FUNCTION: SHH 0x10da2380
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("AmmoCountActivate")));
}
// Returns the HUD controller that hides the ammo count.
_UI::TUIController* _UI::TUIAmmoCountScript::GetAmmoCountDeactivateController() const // FUNCTION: SHH 0x10da2450
{
	return rtti_cast<TUIController>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(TIDStringLiteral("AmmoCountDeactivate")));
}
// Starts with no item being inspected.
_UI::TUIInspectionScript::TUIInspectionScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da2520
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_timeUntilCanInteract(0.0f), m_bGamePaused(false)
{
}
// Deletes the item being inspected, if any.
_UI::TUIInspectionScript::~TUIInspectionScript() // FUNCTION: SHH 0x10da25a0
{
	delete m_pInspectItem;
	m_pInspectItem = 0;
}
// Ends an inspection when the map is unloaded, and hides the inspected mesh.
void _UI::TUIInspectionScript::OnMapUnload() // FUNCTION: SHH 0x10da2670
{
	if (!IsActive())
		return;

	static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->UntriggerInspectionMesh();
	Deactivate();
}
// Updates the inspected item, unfreezes the game on the player's button press, and closes when it is done.
void _UI::TUIInspectionScript::Tick(float elapsed) // FUNCTION: SHH 0x10da26a0
{
	if (!IsActive())
		return;
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return;
	if (m_timeUntilCanInteract >= 0.0)
		m_timeUntilCanInteract -= elapsed;

	if (m_timeUntilCanInteract < 0.0 && m_pInspectItem->IsInspecting() && TGO::GetButton(0x22, GetSilentHillScriptInterface()->GetPlayerInputStream(), true) == true)
	{
		m_timeUntilCanInteract = 1.0f;
		m_pInspectItem->PlayerInput_Action();
		if (m_bGamePaused == true)
		{
			TGO::FreezeGame(false, false, false, false);
			m_bGamePaused = false;
		}
	}
	else if (m_timeUntilCanInteract < 0.0 && m_pInspectItem->IsInspecting() && TGO::GetButton(6, GetSilentHillScriptInterface()->GetPlayerInputStream(), true) == true)
	{
		m_timeUntilCanInteract = 1.0f;
		m_pInspectItem->PlayerInput_Action();
		if (m_bGamePaused == true)
		{
			TGO::FreezeGame(false, false, false, false);
			m_bGamePaused = false;
		}
	}

	bool bStateChanged = true;
	int eState = m_pInspectItem->GetState();
	float fElapsed = TGO::Time_GetTrueElapsed();
	while (m_pInspectItem->Tick(fElapsed))
	{
		int eNewState = m_pInspectItem->GetState();
		bool bStateChanged = eNewState != eState;
		if (!bStateChanged)
			return;
		eState = eNewState;
	}

	if (m_pInspectItem->IsDone())
		Deactivate();
}










// Shows a close-up of a picked-up object, with its text and sound if it is a weapon. Can freeze the game
// meanwhile. Other UI input is off until Deactivate.
void _UI::TUIInspectionScript::Activate(int entityID, bool bPauseGame) // FUNCTION: SHH 0x10da28d0
{
	if (IsActive())
		return;
	m_pInspectItem = new TInspectItem;
	m_timeUntilCanInteract = 0.5f;
	IObject* pPickup = TGO::GetObject(entityID, false);
	IInstancePtr<IObject> instancePtr(pPickup);
	float inspectionDepth = 20.0f;
	float inspectionXRotation = 0.0f;
	float inspectionYRotation = 0.0f;
	float inspectionZRotation = 0.0f;
	IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
	if (pWeapon)
	{
		TArray<TWeaponComponentBase*> dComponents;
		pWeapon->GetComponents("SHVInfo", dComponents);
		if (dComponents.Length())
		{
			TWeaponComponentSHVInfo* pWeaponInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);
			if (pWeaponInfo)
			{
				inspectionDepth = pWeaponInfo->GetInspectionDepth();
				inspectionXRotation = pWeaponInfo->GetInspectionXRotation();
				inspectionYRotation = pWeaponInfo->GetInspectionYRotation();
				inspectionZRotation = pWeaponInfo->GetInspectionZRotation();
				m_pickupTextTag = pWeaponInfo->GetPickupTextTag();
				GetSilentHillScriptInterface()->TextMessage_Remove(TIDStringLiteral("IDS_PICKUP_TAKE"));
				GetSilentHillScriptInterface()->TextMessage_Queue(m_pickupTextTag, TIDStringLiteral("White"), -1.0f, 1, 3, false);
			}
		}
		pWeapon->PlayPickupSound();
	}
	m_pInspectItem->Init(instancePtr, inspectionDepth, inspectionXRotation, inspectionYRotation, inspectionZRotation, false);
	m_pInspectItem->StartInspect();
	m_bGamePaused = bPauseGame;
	if (m_bGamePaused)
		TGO::FreezeGame(true, false, true, false);
	EnableHelpButtons();
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(GetSilentHillScriptInterface()->GetPlayerInputStream(), 0x22, true);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(false);
}




















// Ends the inspection: unfreezes the game if it is still frozen, turns UI input back on and removes the pickup
// text.
void _UI::TUIInspectionScript::Deactivate() // FUNCTION: SHH 0x10da2d00
{
	if (!IsActive())
		return;

	if (m_bGamePaused == true)
	{
		TGO::FreezeGame(false, false, false, false);
	}




	DisableHelpButtons();
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(true);
	GetSilentHillScriptInterface()->TextMessage_Remove(m_pickupTextTag);

	delete m_pInspectItem;
	m_pInspectItem = 0;
}
// Does nothing. The inspection view has no button hints.
void _UI::TUIInspectionScript::EnableHelpButtons() // FUNCTION: SHH 0x10da2e10
{
}







// Does nothing, as there are no button hints to hide.
void _UI::TUIInspectionScript::DisableHelpButtons() // FUNCTION: SHH 0x10da2e20
{
}



// Returns true while an object is being inspected.
bool _UI::TUIInspectionScript::IsActive() const // FUNCTION: SHH 0x10da2e30
{
	return m_pInspectItem != 0;
}












// Starts with no menu text animated. The text copies and timers it needs are looked up in Init.
_UI::TUISelectionAnimationScript::TUISelectionAnimationScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da2e50
	: TUIScript(pMasterScript), m_pCurrentScreenItem(0), m_pBackupTextScreenItem(0), m_pBackupTextScreenItem_2(0), m_pMovementTimer_Main(0), m_pMovementTimer_Backup(0), m_pMovementTimer_Backup_2(0), m_eSelectionAnimationState(SelectionAnimation_Flicker), m_cooldownUntilNextAnimation(0.0f), m_numberOfSteps(0), m_bDisabled(false)
{
}
// Nothing to release beyond the members.
_UI::TUISelectionAnimationScript::~TUISelectionAnimationScript() // FUNCTION: SHH 0x10da2f20
{
}

// Looks up the two text copies and the three movement timers used for the flicker of the selected text.
void _UI::TUISelectionAnimationScript::Init() // FUNCTION: SHH 0x10da2f80
{
	m_pBackupTextScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("SelectionAnimationText"));
	m_pBackupTextScreenItem_2 = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("SelectionAnimationText_2"));
	m_pMovementTimer_Backup = rtti_cast<TUIControllerMovementTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("SelectionAnimationMovementTimer_Backup"));
	m_pMovementTimer_Backup_2 = rtti_cast<TUIControllerMovementTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("SelectionAnimationMovementTimer_Backup_2"));
	m_pMovementTimer_Main = rtti_cast<TUIControllerMovementTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("SelectionAnimationMovementTimer_Main"));
}

// Stops the animation on the message "Deactivate". Any other message names the text item to animate.
bool _UI::TUISelectionAnimationScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10da3280
{
	if (scriptMessage == TIDStringLiteral("Deactivate"))
	{
		Deactivate();
	}
	else
	{
		Activate(scriptMessage);
	}

	return true;
}
// Returns true while the selected text or its first copy is still moving. The second copy is not checked.
bool _UI::TUISelectionAnimationScript::IsAnimationPlaying() const // FUNCTION: SHH 0x10da3390
{
	if (m_pMovementTimer_Main && m_pMovementTimer_Main->IsTriggered())
		return true;

	if (m_pMovementTimer_Backup && m_pMovementTimer_Backup->IsTriggered())
		return true;

	return false;
}
// Plays one step of the flicker: jolts the selected text and two copies of it a few pixels at random.
void _UI::TUISelectionAnimationScript::PlayAnimation() // FUNCTION: SHH 0x10da33f0
{
	if (m_bDisabled)
		return;

	m_numberOfSteps--;

	switch (m_eSelectionAnimationState)
	{
	case SelectionAnimation_Flicker:
	case SelectionAnimation_Blur:
		if (m_pMovementTimer_Main && m_pMovementTimer_Backup && m_pBackupTextScreenItem && m_pMovementTimer_Backup_2 && m_pBackupTextScreenItem_2)
		{
			m_pMovementTimer_Main->SetTargetScreenItemName(m_pCurrentScreenItem->GetName());
			m_pMovementTimer_Main->SetOriginalTime(TGO::Rand(0.04f) + 0.04f);
			m_pMovementTimer_Main->SetStartOffset(TVector(0.0f, 0.0f, 0.0f));

			switch (TGO::RandInt(4))
			{
			case 0: m_pMovementTimer_Main->SetEndOffset(TVector((float)(TGO::RandInt(4) + 4), 0.0f, 0.0f)); break;
			case 1: m_pMovementTimer_Main->SetEndOffset(TVector((float)(-4 - TGO::RandInt(4)), 0.0f, 0.0f)); break;
			case 2: m_pMovementTimer_Main->SetEndOffset(TVector(0.0f, (float)(TGO::RandInt(2) + 1), 0.0f)); break;
			case 3: m_pMovementTimer_Main->SetEndOffset(TVector(0.0f, (float)(-1 - TGO::RandInt(2)), 0.0f)); break;
			}

			m_pMovementTimer_Main->Trigger(NULL);

			if (GetCurrentScreenItem())
			{
				TVector basePosition;
				m_pCurrentScreenItem->GetBasePosition(basePosition);

				m_pBackupTextScreenItem->SetVisible(true);
				m_pBackupTextScreenItem->SetBasePosition(basePosition);
				m_pBackupTextScreenItem->SetText(GetCurrentScreenItem()->GetTextTag());
				m_pBackupTextScreenItem->SetTextColorName(GetCurrentScreenItem()->GetColorName());
				m_pBackupTextScreenItem->SetVerticalJustification(GetCurrentScreenItem()->GetVerticalJustification());
				m_pBackupTextScreenItem->SetHorizontalJustification(GetCurrentScreenItem()->GetHorizontalJustification());
				m_pBackupTextScreenItem->SetHeightScale(GetCurrentScreenItem()->GetHeightScale());
				m_pBackupTextScreenItem->SetWidthScale(GetCurrentScreenItem()->GetWidthScale());

				m_pMovementTimer_Backup->SetOriginalTime(TGO::Rand(0.03f) + 0.03f);
				m_pMovementTimer_Backup->SetStartOffset(TVector(0.0f, 0.0f, 0.0f));

				switch (TGO::RandInt(4))
				{
				case 0: m_pMovementTimer_Backup->SetEndOffset(TVector(0.0f, (float)(TGO::RandInt(2) + 1), 0.0f)); break;
				case 1: m_pMovementTimer_Backup->SetEndOffset(TVector((float)(TGO::RandInt(3) + 3), 0.0f, 0.0f)); break;
				case 2: m_pMovementTimer_Backup->SetEndOffset(TVector((float)(-3 - TGO::RandInt(3)), 0.0f, 0.0f)); break;
				case 3: m_pMovementTimer_Backup->SetEndOffset(TVector(0.0f, (float)(-1 - TGO::RandInt(2)), 0.0f)); break;
				}

				m_pMovementTimer_Backup->Trigger(NULL);

				m_pBackupTextScreenItem_2->SetVisible(true);
				m_pBackupTextScreenItem_2->SetBasePosition(basePosition);
				m_pBackupTextScreenItem_2->SetText(GetCurrentScreenItem()->GetTextTag());
				m_pBackupTextScreenItem_2->SetTextColorName(GetCurrentScreenItem()->GetColorName());
				m_pBackupTextScreenItem_2->SetVerticalJustification(GetCurrentScreenItem()->GetVerticalJustification());
				m_pBackupTextScreenItem_2->SetHorizontalJustification(GetCurrentScreenItem()->GetHorizontalJustification());
				m_pBackupTextScreenItem_2->SetHeightScale(GetCurrentScreenItem()->GetHeightScale());
				m_pBackupTextScreenItem_2->SetWidthScale(GetCurrentScreenItem()->GetWidthScale());

				m_pMovementTimer_Backup_2->SetOriginalTime(TGO::Rand(0.03f) + 0.03f);
				m_pMovementTimer_Backup_2->SetStartOffset(TVector(0.0f, 0.0f, 0.0f));

				switch (TGO::RandInt(4))
				{
				case 0: m_pMovementTimer_Backup_2->SetEndOffset(TVector(0.0f, (float)(TGO::RandInt(2) + 1), 0.0f)); break;
				case 1: m_pMovementTimer_Backup_2->SetEndOffset(TVector((float)(TGO::RandInt(2) + 2), 0.0f, 0.0f)); break;
				case 2: m_pMovementTimer_Backup_2->SetEndOffset(TVector((float)(-2 - TGO::RandInt(2)), 0.0f, 0.0f)); break;
				case 3: m_pMovementTimer_Backup_2->SetEndOffset(TVector(0.0f, (float)(-1 - TGO::RandInt(2)), 0.0f)); break;
				}

				m_pMovementTimer_Backup_2->Trigger(NULL);
			}
		}
		break;
	}
}
// Plays bursts of flicker steps on the selected text, with a random pause of two to four seconds between.
void _UI::TUISelectionAnimationScript::Tick(float elapsed) // FUNCTION: SHH 0x10da4520
{
	if (!IsActive())
		return;
// FUNCTION: SHH 0x10daa020 ??_E?$TArray@PAUTTextMessageData@_UI@@@@UAEPAXI@Z
	if (IsAnimationPlaying())
		return;
// FUNCTION: SHH 0x10da9910 ??0?$TArray@UTResponseData@_UI@@@@QAE@XZ
	if (m_cooldownUntilNextAnimation > 0.0f)
	{
		m_cooldownUntilNextAnimation -= elapsed;
// FUNCTION: SHH 0x10da9990 ??1?$TArray@UTResponseData@_UI@@@@UAE@XZ
		if (m_cooldownUntilNextAnimation < 0.0f)
		{
			ChangeState();
		}
// FUNCTION: SHH 0x10da9aa0 ?OnHeapSwitch@?$TArray@UTResponseData@_UI@@@@UAEXXZ
		return;
	}
// FUNCTION: SHH 0x10da9ae0 ?OnHeapReset@?$TArray@UTResponseData@_UI@@@@UAEXXZ
	if (m_numberOfSteps <= 0)
	{
		m_cooldownUntilNextAnimation = TGO::Rand(2.0f) + 2.0f;
		return;
	}
// FUNCTION: SHH 0x10da9bc0 ?Add@?$TArray@UTResponseData@_UI@@@@QAEHABUTResponseData@_UI@@@Z
	PlayAnimation();
}
// Prepares the next burst of the flicker, with a random number of steps from 10 to 24.
void _UI::TUISelectionAnimationScript::ChangeState() // FUNCTION: SHH 0x10da45e0
{
	m_eSelectionAnimationState = SelectionAnimation_Blur;
// FUNCTION: SHH 0x10da9e50 ??$ClearAndDelete@U?$TArray@PAUTTextMessageData@_UI@@@@@@YAXAAU?$TArray@PAUTTextMessageData@_UI@@@@@Z
	m_numberOfSteps = TGO::RandInt(15) + 10;
}
// Starts animating the named item of the current screen, after a first pause of one to two seconds.
void _UI::TUISelectionAnimationScript::Activate(TIDString screenItemName) // FUNCTION: SHH 0x10da4610
{
	if (IsActive())
	{
		Deactivate();
	}
// FUNCTION: SHH 0x10daab90 ?At@?$TArray@UTResponseData@_UI@@@@QAEAAUTResponseData@_UI@@H@Z
	m_pCurrentScreenItem = GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetScreenItem(screenItemName);
// FUNCTION: SHH 0x10daac80 ?Expand@?$TArray@UTResponseData@_UI@@@@AAEXH@Z
	if (!m_pCurrentScreenItem)
		return;
// FUNCTION: SHH 0x10daad20 ?MoveToNewBuffer@?$TArray@UTResponseData@_UI@@@@AAEXXZ
	m_cooldownUntilNextAnimation = (TGO::Rand(2.0f) + 2.0f) / 2.0f;
}
// Stops the movement, hides the two text copies and forgets the selected item.
void _UI::TUISelectionAnimationScript::Deactivate() // FUNCTION: SHH 0x10da46f0
{
	if (m_pMovementTimer_Main && m_pMovementTimer_Main->IsTriggered())
		m_pMovementTimer_Main->Untrigger();
// FUNCTION: SHH 0x10dab3e0 ?SetAllocLength@?$TArray@UTResponseData@_UI@@@@QAEXH@Z
	if (m_pMovementTimer_Backup && m_pMovementTimer_Backup->IsTriggered())
		m_pMovementTimer_Backup->Untrigger();
// FUNCTION: SHH 0x10dab610 ?Allocate@?$TArray@UTResponseData@_UI@@@@CAPAUTResponseData@_UI@@H@Z
	if (m_pMovementTimer_Backup_2 && m_pMovementTimer_Backup_2->IsTriggered())
		m_pMovementTimer_Backup_2->Untrigger();
// FUNCTION: SHH 0x10dab660 ?Erase@?$TArray@UTResponseData@_UI@@@@QAEXPAUTResponseData@_UI@@0@Z
	if (m_pBackupTextScreenItem)
		m_pBackupTextScreenItem->SetVisible(false);
// FUNCTION: SHH 0x10daa060 ??_G?$TArray@UTResponseData@_UI@@@@UAEPAXI@Z
	if (m_pBackupTextScreenItem_2)
		m_pBackupTextScreenItem_2->SetVisible(false);
// FUNCTION: SHH 0x10da7fa0 ??_GTUISubtitleScript@_UI@@UAEPAXI@Z
	m_pCurrentScreenItem = 0;
}
// Returns true if an item is selected for the animation and is visible.
bool _UI::TUISelectionAnimationScript::IsActive() const // FUNCTION: SHH 0x10da47e0
{
	return m_pCurrentScreenItem && m_pCurrentScreenItem->IsVisible();
}
// Returns the selected item as a text item, or NULL if it is of another kind or nothing is selected.
_UI::TUITextScreenItem* _UI::TUISelectionAnimationScript::GetCurrentScreenItem() const // FUNCTION: SHH 0x10da4820
{
	return rtti_cast<TUITextScreenItem>(m_pCurrentScreenItem);
}




// Starts with no item highlighted.
_UI::TUISelectionHighlightScript::TUISelectionHighlightScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da4840
	: TUISilentHillScript(pMasterScript), m_pCurrentScreenItem(0), m_pSelectionHighlightOn(0), m_pSelectionHighlightOff(0)
{
}
// Nothing to release beyond the members.
_UI::TUISelectionHighlightScript::~TUISelectionHighlightScript() // FUNCTION: SHH 0x10da4890
{
}

// Looks up the controllers that turn the highlight of a selected item on and off.
void _UI::TUISelectionHighlightScript::Init() // FUNCTION: SHH 0x10da48c0
{
	m_pSelectionHighlightOn = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("SelectionHighlightOn"));
	m_pSelectionHighlightOff = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("SelectionHighlightOff"));
}
// Removes the highlight on the message "Deactivate". Any other message names the item to highlight.
bool _UI::TUISelectionHighlightScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10da49e0
{
	if (scriptMessage == TIDStringLiteral("Deactivate"))
	{
		Deactivate();
	}
	else
	{
		Activate(scriptMessage);
	}
// FUNCTION: SHH 0x10da8f50 ??_GTUIHelpButtonScript@_UI@@UAEPAXI@Z
	return true;
}
// Moves the highlight to the named item of the current screen.
void _UI::TUISelectionHighlightScript::Activate(TIDString screenItemName) // FUNCTION: SHH 0x10da4af0
{
	if (IsActive())
	{
		Deactivate();
	}
// FUNCTION: SHH 0x10da87a0 ??1TUIAmmoCountData@_UI@@QAE@XZ
	m_pCurrentScreenItem = GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetScreenItem(screenItemName);
// FUNCTION: SHH 0x10da8c50 ??_GTUISelectionHighlightScript@_UI@@UAEPAXI@Z
	SetTargetScreenItem(m_pSelectionHighlightOn);
// FUNCTION: SHH 0x10da8dd0 ??_GTUIBurnInTextScript@_UI@@UAEPAXI@Z
	if (m_pSelectionHighlightOn)
		m_pSelectionHighlightOn->Trigger(0);
}
// Plays the controller that removes the highlight, and forgets the highlighted item.
void _UI::TUISelectionHighlightScript::Deactivate() // FUNCTION: SHH 0x10da4bc0
{
	SetTargetScreenItem(m_pSelectionHighlightOff);
	if (m_pSelectionHighlightOff)
		m_pSelectionHighlightOff->Trigger(0);
	m_pCurrentScreenItem = 0;
}

// Points all modifiers below a controller, at any depth, at the highlighted item, so that they act on it when
// triggered.
void _UI::TUISelectionHighlightScript::SetTargetScreenItem(_UI::TUIController* pController) // FUNCTION: SHH 0x10da4c10
{
	if (!m_pCurrentScreenItem)
		return;
// FUNCTION: SHH 0x10da9100 ?OnHeapSwitch@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
	if (!pController)
		return;
// FUNCTION: SHH 0x10da9140 ?OnHeapReset@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
	TArray<TUIController*> dChildren;
	pController->GetChildren(dChildren, false);
// FUNCTION: SHH 0x10da9200 ?Add@?$TArray@PAUTSubtitleData@_UI@@@@QAEHABQAUTSubtitleData@_UI@@@Z
	for (int i = 0; i < dChildren.Length(); i++)
	{
		TUIControllerScreenItemModifier* pModifier = rtti_cast<TUIControllerScreenItemModifier>(dChildren[i]);
// FUNCTION: SHH 0x10da9360 ?Remove@?$TArray@PAUTSubtitleData@_UI@@@@QAE_NH@Z
		if (pModifier)
		{
			pModifier->SetTargetScreenItemName(m_pCurrentScreenItem->GetName());
		}
	}
}
// Returns true while an item is highlighted.
bool _UI::TUISelectionHighlightScript::IsActive() const // FUNCTION: SHH 0x10da4d30
{
	return m_pCurrentScreenItem != 0;
}
// Returns the highlighted item as a text item, or NULL if it is of another kind or there is none.
_UI::TUITextScreenItem* _UI::TUISelectionHighlightScript::GetCurrentScreenItem() const // FUNCTION: SHH 0x10da4d50
{
	return rtti_cast<TUITextScreenItem>(m_pCurrentScreenItem);
}



// Starts without its text copies and their timer. Init looks them up.
_UI::TUIBurnInTextScript::TUIBurnInTextScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da4d70
	: TUISilentHillScript(pMasterScript), m_pBurnInText_Container(0), m_pBurnInText_AlphaTimer(0)
{
}
// Nothing to release beyond the members.
_UI::TUIBurnInTextScript::~TUIBurnInTextScript() // FUNCTION: SHH 0x10da4db0
{
}

// Looks up the container with the text copies for the burn-in effect, and the timer for their alpha.
void _UI::TUIBurnInTextScript::Init() // FUNCTION: SHH 0x10da4de0
{
// FUNCTION: SHH 0x10da97a0 ?InsertAtIndex@?$TArray@PAUTTextMessageData@_UI@@@@QAEXHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10da98a0 ?Remove@?$TArray@PAUTTextMessageData@_UI@@@@QAE_NH@Z
	m_pBurnInText_Container = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("BurnInText_Container"));
	m_pBurnInText_AlphaTimer = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("BurnInText_AlphaTimer"));
}
// Plays the burn-in effect on the text item named by the message. Always returns true.
bool _UI::TUIBurnInTextScript::Call(TIDString message) // FUNCTION: SHH 0x10da4f00
{
	Activate(message);
	return true;
}

// Puts white, see-through copies of a visible text 5 pixels to each side of it, and starts their alpha timer.
void _UI::TUIBurnInTextScript::Activate(TIDString screenItemName) // FUNCTION: SHH 0x10da4f70
{
	TUIScreenItem* pItem = GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetScreenItem(screenItemName);
	if (!pItem)
		return;
	if (!m_pBurnInText_Container)
		return;
	if (!pItem->IsVisible())
		return;
	TArray<TUIScreenItem*> dTextList;
	m_pBurnInText_Container->GetChildren(dTextList, false);
	for (int i = 0; i < dTextList.Length(); ++i)
	{
		TUITextScreenItem* pText = rtti_cast<TUITextScreenItem>(dTextList[i]);
		if (pText)
		{
			pText->Clone(rtti_cast<TUITextScreenItem>(pItem));
			pText->SetBaseAlpha(0.65f);
			pText->SetTextColorName(TIDStringLiteral("PureWhite"));
			switch (i)
			{
			case 0:
				pText->SetBaseYCoordinate((float)(pText->GetBaseYCoordinate() - 5.0));
				break;
			case 1:
				pText->SetBaseYCoordinate((float)(pText->GetBaseYCoordinate() + 5.0));
				break;
			case 2:
				pText->SetBaseXCoordinate((float)(pText->GetBaseXCoordinate() - 5.0));
				break;
			case 3:
				pText->SetBaseXCoordinate((float)(pText->GetBaseXCoordinate() + 5.0));
				break;
			}
		}
	}
	if (m_pBurnInText_AlphaTimer)
		m_pBurnInText_AlphaTimer->Trigger(0);
}



// Nothing to set up. The button hints are looked up each time they are used.
_UI::TUIHelpButtonScript::TUIHelpButtonScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da5290
	: TUIScript(pMasterScript)
{
}
// Nothing to release beyond the members.
_UI::TUIHelpButtonScript::~TUIHelpButtonScript() // FUNCTION: SHH 0x10da52c0
{
}

// Hides all four button hints when the map is unloaded.
void _UI::TUIHelpButtonScript::OnMapUnload() // FUNCTION: SHH 0x10da52f0
{
	Deactivate(4);
}
// Shows up to four button hints, each with the text and the button icon of its command.
void _UI::TUIHelpButtonScript::Activate(TArray<TUIHelpButtonData>& dButtonList) // FUNCTION: SHH 0x10da5310
{
	for (int i = 0; i < dButtonList.Length(); ++i)
	{
		TUITextScreenItem* pButtonText = GetButtonTextScreenItem(i);
		TUITextureScreenItem* pButtonIcon = GetButtonIconScreenItem(i);
		if (pButtonText)
			pButtonText->SetText(dButtonList[i].m_textTag);
		if (pButtonIcon)
			pButtonIcon->SetTexture(static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetIconFileNameFromCommand((unsigned char)dButtonList[i].m_eCommand, false));
	}
	TurnOnButtons(dButtonList.Length());
}




// Hides the button hints. The number must be that of the hints on screen, as each number has its own
// controller.
void _UI::TUIHelpButtonScript::Deactivate(int numberOfButtons) // FUNCTION: SHH 0x10da5430
{
	TurnOffButtons(numberOfButtons);
}
// Returns the text item of a button hint, with an index from 0 to 3, or NULL for any other index.
_UI::TUITextScreenItem* _UI::TUIHelpButtonScript::GetButtonTextScreenItem(int buttonIndex) const // FUNCTION: SHH 0x10da5450
{
	switch (buttonIndex)
	{
	case 0: return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_FirstButton_Text"));
	case 1: return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_SecondButton_Text"));
	case 2: return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_ThirdButton_Text"));
	case 3: return rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_FourthButton_Text"));
	}
	return 0;
}

// Returns the icon item of a button hint, with an index from 0 to 3, or NULL for any other index.
_UI::TUITextureScreenItem* _UI::TUIHelpButtonScript::GetButtonIconScreenItem(int buttonIndex) const // FUNCTION: SHH 0x10da56f0
{
	switch (buttonIndex)
	{
	case 0: return rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_FirstButton_Icon"));
	case 1: return rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_SecondButton_Icon"));
	case 2: return rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_ThirdButton_Icon"));
	case 3: return rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("Foreground_FourthButton_Icon"));
	}
	return 0;
}

// Plays the controller that shows this many button hints. Does nothing unless the number is 1 to 4.
void _UI::TUIHelpButtonScript::TurnOnButtons(int numberOfButtons) // FUNCTION: SHH 0x10da5990
{
	TUIController* pController = 0;
	switch (numberOfButtons)
	{
	case 1: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_EnableOneButton")); break;
	case 2: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_EnableTwoButtons")); break;
	case 3: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_EnableThreeButtons")); break;
	case 4: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_EnableFourButtons")); break;
	}
	if (pController)
		pController->Trigger(0);
}


// Plays the controller that hides this many button hints. Does nothing unless the number is 1 to 4.
void _UI::TUIHelpButtonScript::TurnOffButtons(int numberOfButtons) // FUNCTION: SHH 0x10da5c50
{
	TUIController* pController = 0;
	switch (numberOfButtons)
	{
	case 1: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_DisableOneButton")); break;
	case 2: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_DisableTwoButtons")); break;
	case 3: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_DisableThreeButtons")); break;
	case 4: pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Foreground_DisableFourButtons")); break;
	}
	if (pController)
		pController->Trigger(0);
}

// Explicit instantiations emitted by this unit.






















































































// Compiler-generated in this object:

// FUNCTION: SHH 0x10da9fe0 ??_E?$TArray@PAUTSubtitleData@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10da9d10 ??$ClearAndDelete@U?$TArray@PAUTSubtitleData@_UI@@@@@@YAXAAU?$TArray@PAUTSubtitleData@_UI@@@@@Z
// FUNCTION: SHH 0x10da9f70 ??$rtti_cast@UTUIControllerScreenItemModifier@_UI@@@@YAPAUTUIControllerScreenItemModifier@_UI@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10daaef0 ?At@?$TArray@UTUIHelpButtonData@@@@QAEAAUTUIHelpButtonData@@H@Z
// FUNCTION: SHH 0x10da8210 ??_GTUITextMessageScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8430 ??_ETUIStrugglePromptScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da85b0 ??_ETUIDialogueTreeScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8760 ??_ETUIAmmoCountScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8900 ??_ETUIInspectionScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8ad0 ??_ETUISelectionAnimationScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10daae00 ?At@?$TArray@UTDialogueTreeUIData@@@@QBEABUTDialogueTreeUIData@@H@Z
// FUNCTION: SHH 0x10da8f90 ??0?$TArray@PAUTSubtitleData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9010 ??1?$TArray@PAUTSubtitleData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da93d0 ??0?$TArray@PAUTTextMessageData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9450 ??1?$TArray@PAUTTextMessageData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da9540 ?OnHeapSwitch@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9580 ?OnHeapReset@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9640 ?Add@?$TArray@PAUTTextMessageData@_UI@@@@QAEHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10daa0a0 ?Clear@?$TArray@PAUTSubtitleData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa120 ?At@?$TArray@PAUTSubtitleData@_UI@@@@QAEAAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10daa210 ?Erase@?$TArray@PAUTSubtitleData@_UI@@@@QAEXPAPAUTSubtitleData@_UI@@0@Z
// FUNCTION: SHH 0x10daa2f0 ?Expand@?$TArray@PAUTSubtitleData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daa390 ?MoveToNewBuffer@?$TArray@PAUTSubtitleData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daa440 ?Clear@?$TArray@PAUTTextMessageData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa4c0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QAEAAPAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa5b0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QBEABQAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa960 ?Erase@?$TArray@PAUTTextMessageData@_UI@@@@QAEXPAPAUTTextMessageData@_UI@@0@Z
// FUNCTION: SHH 0x10daaa40 ?Expand@?$TArray@PAUTTextMessageData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daaae0 ?MoveToNewBuffer@?$TArray@PAUTTextMessageData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daafe0 ?SetAllocLength@?$TArray@PAUTSubtitleData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab190 ?Allocate@?$TArray@PAUTSubtitleData@_UI@@@@CAPAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10dab1e0 ?SetAllocLength@?$TArray@PAUTTextMessageData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab390 ?Allocate@?$TArray@PAUTTextMessageData@_UI@@@@CAPAPAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa6a0 ?Insert@?$TArray@PAUTTextMessageData@_UI@@@@QAEPAPAUTTextMessageData@_UI@@PAPAU23@ABQAU23@@Z
