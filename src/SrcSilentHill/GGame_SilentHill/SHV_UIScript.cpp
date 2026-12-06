// SHV_UIScript.cpp -- Silent Hill UI script interfaces
// include: c:\slayer\PC\Slayer\StdOs
#include "SHV_UIScript.h"
#include "SHV_SHELL_PopupMessage.h"
#include "SHV_SHELL_LoadingScreen.h"
#include "SHV_SHELL_SaveGame.h"
#include "SHV_SHELL_HealthBar.h"
#include "SHV_SHELL_CombatWheel.h"
#include "SHV_SHELL_QuickInventory.h"
#include "SHV_SHELL_Reticule.h"
#include "SHV_SHELL_Map.h"
#include "SHV_SHELL_Journal.h"
#include "SHV_SHELL_OnScreenText.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "StdMem_Track.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../../SrcCore/GCore/UIControllers.h"
// Repeated single-line dispatch in the Xbox 360 line table. The macro name is inferred.
#define CALL_UI_SCRIPT(Type, Tag, Call) \
	if (Type* pScript = rtti_cast<Type>(GetScript(TIDStringLiteral(Tag)))) \
	{ \
		pScript->Call; \
	}

#include "../../SrcCore/GCore/GObjects/CommandManager.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "SHV_Main.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "SHV_SHELL_Options.h"
#include "SHV_SHELL_CostumeScript.h"
#include "SHV_SHELL_Credits.h"
#include "SHV_ICharacterSilentHill.h"
#include "SHV_JournalSystem.h"
#include "SHV_MapSystem.h"
#include "SHV_ObjectiveSystem.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_IPersistentData.h"
#include "SHV_IInvestigation.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "../../SrcCore/GCore/GObjects/ICinematicsManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"





















_UI::TUISilentHillScript::TUISilentHillScript(_UI::TUISilentHillScriptInterface* pScriptInterface) : TUIScript(pScriptInterface) // FUNCTION: SHH 0x10dceb00
{

}

_UI::TUISilentHillScriptInterface* _UI::TUISilentHillScript::GetSilentHillScriptInterface() const // FUNCTION: SHH 0x10dceb30
{
	return rtti_cast<_UI::TUISilentHillScriptInterface>(GetScriptInterface());
}





_UI::TUISilentHillScriptInterface::TUISilentHillScriptInterface(_UI::IUIManager* pManager) : TUIScriptInterface(pManager), m_bControllerRemovalFrozeGame(false) // FUNCTION: SHH 0x10dceb60
{

}

_UI::TUISilentHillScriptInterface::~TUISilentHillScriptInterface() // FUNCTION: SHH 0x10dceb90
{

}

void _UI::TUISilentHillScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10dcebb0
{
	TUIScriptInterface::ReceiveEvent(eEventType);
}

bool _UI::TUISilentHillScriptInterface::CallScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x10dcebd0
{
	if (scriptName == TIDStringLiteral("SetDifficultyNormal"))
	{
		ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
		if (pCharacter)
		{
			pCharacter->Health_InitialSetup(100.0f, 100.0f);
		}
		IStandard->base.pIF->pDynamicParams->nDifficultyLevel = 0;
		return true;
	}
	else if (scriptName == TIDStringLiteral("SetDifficultyHard"))
	{
		ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
		if (pCharacter)
		{
			pCharacter->Health_InitialSetup(50.0f, 50.0f);
		}
		IStandard->base.pIF->pDynamicParams->nDifficultyLevel = 1;
		return true;
	}
	else if (scriptName == TIDStringLiteral("EnterDifficultyScreen"))
	{
		static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->ResetDatabase();
		static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->ResetDatabase();
		static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->ResetDatabase();

		Sessions::TSilentHillLoadSaveInterface* pLoadSaveInterfaceInstance = Sessions::TSilentHillLoadSaveInterface::Instance();
		pLoadSaveInterfaceInstance->ResetCurrentDeviceId();
		Sessions::TSilentHillSaveGameData* pSaveGameData = pLoadSaveInterfaceInstance->GetGameData();

		if (pLoadSaveInterfaceInstance->HasGameBeenBeaten() || (pSaveGameData && pSaveGameData->HasGameBeenBeaten()))
		{
			TVariableDefinition variableDef;
			variableDef.m_name = TIDStringLiteral("Completed_Game");
			variableDef.m_bValue = true;
			variableDef.m_eType = VARTYPE_Bool;
			TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);
		}

		if (pLoadSaveInterfaceInstance->HasSeenUFOEnding() || (pSaveGameData && pSaveGameData->HasSeenUFOEnding()))
		{
			TVariableDefinition variableDef;
			variableDef.m_name = TIDStringLiteral("Got_UFO");
			variableDef.m_bValue = true;
			variableDef.m_eType = VARTYPE_Bool;
			TVariableSystem::GetInstance()->UpdateGlobalVariable(variableDef);
		}

		if (IStandard->base.pIF->pDynamicParams->nDifficultyLevel == 0)
		{
			_UI::TUIController* pController = GetManager()->GetScreenList()->GetCurrentScreen()->GetController("NormalListenerOn");
			if (pController)
			{
				pController->Trigger(NULL);
			}
		}
		else
		{
			_UI::TUIController* pController = GetManager()->GetScreenList()->GetCurrentScreen()->GetController("HardListenerOn");
			if (pController)
			{
				pController->Trigger(NULL);
			}
		}
	}
	else if (scriptName == TIDStringLiteral("SaveCheckpoint"))
	{
		if (TSilentHillPersistentDataManager::GetInstance())
		{
			TSilentHillPersistentDataManager::GetInstance()->SaveCheckpoint();
		}
		return true;
	}
	else if (scriptName == TIDStringLiteral("UpdateFocusAnimationTarget"))
	{
		UpdateFocusAnimationTarget(scriptMessage);
		return true;
	}
	else if (scriptName == TIDStringLiteral("QuitGame"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->DestroyCurrentGame();
		return true;
	}
	else if (scriptName == TIDStringLiteral("CanPauseGame"))
	{
		if (TGO::Cine_IsCutsceneRunning())
		{
			return false;
		}
		if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		{
			return false;
		}
		if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFadedOut())
		{
			return false;
		}
		if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::IsCurrentInvestigationInviting())
		{
			return false;
		}
		if (PopupMessage_IsActive())
		{
			return false;
		}
		if (Inspection_IsActive())
		{
			return false;
		}
		TString mapName;
		TGO::Map_QueryName(mapName);
		if (StrICmp(mapName.GetBufPtr(), "m15_010_010") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "M15_020") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "m15_030_010") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "M15_040") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "m15_045_010") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "M15_060") == 0) return false;
		if (StrICmp(mapName.GetBufPtr(), "m09_050B_Lake") == 0) return false;
		return true;
	}

	return TUIScriptInterface::CallScript(scriptName, scriptMessage);
}
bool _UI::TUISilentHillScriptInterface::IsHUDActive() const // FUNCTION: SHH 0x10dcfba0
{
	return IsScreenActive(TIDStringLiteral("HUD"));
}

_UI::TUISilentHillScript* _UI::TUISilentHillScriptInterface::GetSilentHillScript(TIDString scriptName) const // FUNCTION: SHH 0x10dcfc30
{
	return rtti_cast<_UI::TUISilentHillScript>(GetScript(scriptName));
}

void _UI::TUISilentHillScriptInterface::CleanupLevelData() // FUNCTION: SHH 0x10dcfcb0
{
	TUIScriptInterface::CleanupLevelData();
}

void _UI::TUISilentHillScriptInterface::CreateScripts() // FUNCTION: SHH 0x10dcfcd0
{
	if (!IsScriptListEmpty())
	{
		return;
	}

	if (!GetManager()->IsShell())
	{
		AddScript(new TUIMapScript(this));
		AddScript(new TUIPopupMessageScript(this));
		AddScript(new TUIObjectiveScript(this));
		AddScript(new TUIJournalScript(this));
		AddScript(new TUISelectionAnimationScript(this));
		AddScript(new TUISelectionHighlightScript(this));
		AddScript(new TUIBurnInTextScript(this));
		AddScript(new TUISaveGameScript(this));
		AddScript(new TUIOptionToggleScript(this));
		AddScript(new TUIOptionSliderScript(this));
		AddScript(new TUIHelpButtonScript(this));
		AddScript(new TUIVideoScript(this));
		AddScript(new TUICursorScript(this));
		AddScript(new TUIControlsScript(this));
		AddScript(new TUICombatWheelScript(this));
		AddScript(new TUIInventoryWheelScript(this));
		AddScript(new TUISubtitleScript(this));
		AddScript(new TUITextMessageScript(this));
		AddScript(new TUIStrugglePromptScript(this));
		AddScript(new TUIDialogueTreeScript(this));
		AddScript(new TUIAmmoCountScript(this));
		AddScript(new TUIHealthBarScript(this));
		AddScript(new TUIInspectionScript(this));
		AddScript(new TUIReticuleScript(this));
		AddScript(new TUICreditsScript(this));
	}
	else
	{
		AddScript(new TUIPopupMessageScript(this));
		AddScript(new TUISelectionAnimationScript(this));
		AddScript(new TUISelectionHighlightScript(this));
		AddScript(new TUIBurnInTextScript(this));
		AddScript(new TUICreditsScript(this));
		AddScript(new TUISaveGameScript(this));
		AddScript(new TUIOptionToggleScript(this));
		AddScript(new TUIOptionSliderScript(this));
		AddScript(new TUIStartScreenScript(this));
		AddScript(new TUICostumeScript(this));
		AddScript(new TUIVideoScript(this));
		AddScript(new TUICursorScript(this));
		AddScript(new TUIControlsScript(this));
		AddScript(new TUIStartScript(this));
	}
}
void _UI::TUISilentHillScriptInterface::PreCacheEvent() // FUNCTION: SHH 0x10dd0e00
{
	TUIScriptInterface::PreCacheEvent();
}

void _UI::TUISilentHillScriptInterface::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10dd0e20
{
	TUIScriptInterface::SerializePersistentData(archive);
}

void _UI::TUISilentHillScriptInterface::InitEvent() // FUNCTION: SHH 0x10dd0e40
{
	TUIScriptInterface::InitEvent();
}

void _UI::TUISilentHillScriptInterface::InitInLevelEvent() // FUNCTION: SHH 0x10dd0e60
{
	TUIScriptInterface::InitInLevelEvent();
}

bool _UI::TUISilentHillScriptInterface::IsControllerRemovedPopupActive() // FUNCTION: SHH 0x10dd0e80
{
	return PopupMessage_IsCurrent(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"))
		|| PopupMessage_IsInQueue(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"));
}
bool _UI::TUISilentHillScriptInterface::IsControllerInserted(int inputStream) // FUNCTION: SHH 0x10dd0fb0
{
	// The PC release treats the controller as inserted before querying devices.
	bool bAlwaysInserted = false;

	bAlwaysInserted = true;

	if (bAlwaysInserted)
	{
		return true;
	}
	TEInterface* pInterface = IStandard->base.pIF;
	TInputDevice* device = pInterface->Input()->GetDevice(INPUT_DEVICE_CONTROLLER, static_cast<unsigned char>(inputStream));
	if (device && device->IsEnabled())
	{
		return true;
	}
	return false;
}
void _UI::TUISilentHillScriptInterface::PollForController() // FUNCTION: SHH 0x10dd1020
{
	if (TGO::GetTotalElapsedGameTimeWithPause() < 1.0f)
		return;

	if (TManager_SilentHill::GameMode() == 0)
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetPlayerInputStream());
	if (IsControllerInserted(inputStream))
	{
		if (IsControllerRemovedPopupActive())
		{
			PopupMessage_Remove(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"));
			TRndPlaybackInterface::SetEnabledPlaybackForAllMovies(true);
		}
		if (m_bControllerRemovalFrozeGame)
		{
			TGO::ResumeFreezeState();
			m_bControllerRemovalFrozeGame = false;
		}
	}
	else if (!IsControllerInserted(inputStream) && !TGO::Cine_IsCutsceneRunning())
	{
		if (!IsControllerRemovedPopupActive())
		{
			TPopupMessageData messageData;
			messageData.activeTime = -1.0f;
			messageData.textTag = TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED");
			messageData.eType = (EPopupType)0;
			PopupMessage_Queue(messageData, true);
			TRndPlaybackInterface::SetEnabledPlaybackForAllMovies(false);
		}
		if (!TGO::IsGameFrozen())
		{
			TGO::OverrideFreezeState(true, true, true, false);
			m_bControllerRemovalFrozeGame = true;
		}
	}
}





void _UI::TUISilentHillScriptInterface::TickEvent() // FUNCTION: SHH 0x10dd1240
{
	PollForController();



	TUIScriptInterface::TickEvent();

	// The PC release reads the stream after ticking and leaves it unused.
	unsigned char inputStream = GetPlayerInputStream();










































}

void _UI::TUISilentHillScriptInterface::RenderEvent() // FUNCTION: SHH 0x10dd1270
{
	TUIScriptInterface::RenderEvent();
}




void _UI::TUISilentHillScriptInterface::Death_TriggerScreen() // FUNCTION: SHH 0x10dd1290
{
	if (GetManager()->GetScreenList()->GetCurrentScreen() == GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DeathScreen")))
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetPlayerInputStream());
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, true, true);
	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);
	GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DeathScreen"));
}




void _UI::TUISilentHillScriptInterface::Death_UnTriggerScreen() // FUNCTION: SHH 0x10dd13e0
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ClearLockedInputStream();
	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);
	TGO::FreezeGame(false, false, false, false);
	GetManager()->GetScreenList()->Reset();
}







void _UI::TUISilentHillScriptInterface::PopupMessage_Queue(const TPopupMessageData& popupData, bool bForceAsCurrent) // FUNCTION: SHH 0x10dd1440
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", QueueMessage(popupData, bForceAsCurrent))
}

void _UI::TUISilentHillScriptInterface::PopupMessage_Remove(TIDString textTag) // FUNCTION: SHH 0x10dd14e0
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", RemoveMessage(textTag))
}

void _UI::TUISilentHillScriptInterface::PopupMessage_AdjustTime(TIDString textTag, float newTime) // FUNCTION: SHH 0x10dd15a0
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", AdjustMessageTime(textTag, newTime))
}

void _UI::TUISilentHillScriptInterface::PopupMessage_ClearAll() // FUNCTION: SHH 0x10dd1670
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", ClearOutAllPopups())
}

bool _UI::TUISilentHillScriptInterface::PopupMessage_IsActive() // FUNCTION: SHH 0x10dd1710
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::PopupMessage_IsCurrent(TIDString textTag) // FUNCTION: SHH 0x10dd17b0
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsCurrent(textTag);
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::PopupMessage_IsInQueue(TIDString textTag) // FUNCTION: SHH 0x10dd1890
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsInQueue(textTag);
	}
	return false;
}
void _UI::TUISilentHillScriptInterface::PopupMessage_ForceRender() // FUNCTION: SHH 0x10dd1970
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", ForceRender())
}




void _UI::TUISilentHillScriptInterface::DialogueTree_Activate() // FUNCTION: SHH 0x10dd1a10
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", Activate())
}

void _UI::TUISilentHillScriptInterface::DialogueTree_Deactivate() // FUNCTION: SHH 0x10dd1ab0
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", Deactivate())
}

void _UI::TUISilentHillScriptInterface::DialogueTree_ActivateResponseList(const TArray<TDialogueTreeUIData>& dResponeList) // FUNCTION: SHH 0x10dd1b50
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", ActivateResponseList(dResponeList))
}

void _UI::TUISilentHillScriptInterface::DialogueTree_DeactivateResponseList() // FUNCTION: SHH 0x10dd1bf0
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", DeactivateResponseList())
}

void _UI::TUISilentHillScriptInterface::DialogueTree_AnimateResponse(int eCommand) // FUNCTION: SHH 0x10dd1c90
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", AnimateResponse(eCommand))
}




void _UI::TUISilentHillScriptInterface::HealthBar_Activate(float activeTime) // FUNCTION: SHH 0x10dd1d30
{
	CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", Activate(activeTime))
}

void _UI::TUISilentHillScriptInterface::HealthBar_Deactivate() // FUNCTION: SHH 0x10dd1dd0
{
	CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", Deactivate())
}

void _UI::TUISilentHillScriptInterface::HealthBar_IncreaseMax() // FUNCTION: SHH 0x10dd1e70
{
	if (IsScreenActive(TIDStringLiteral("HUD")))
	{
		CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", IncreaseMax())
	}
}




void _UI::TUISilentHillScriptInterface::CombatWheel_DisableWheel(bool bDisabled) // FUNCTION: SHH 0x10dd1f70
{
	CALL_UI_SCRIPT(_UI::TUICombatWheelScript, "CombatWheelScript", DisableWheel(bDisabled))
}

void _UI::TUISilentHillScriptInterface::CombatWheel_Activate() // FUNCTION: SHH 0x10dd2010
{
	CALL_UI_SCRIPT(_UI::TUICombatWheelScript, "CombatWheelScript", Activate())
}

bool _UI::TUISilentHillScriptInterface::CombatWheel_IsActive() // FUNCTION: SHH 0x10dd20b0
{
	_UI::TUICombatWheelScript* pScript = rtti_cast<_UI::TUICombatWheelScript>(GetScript(TIDStringLiteral("CombatWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelActive();
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::CombatWheel_IsDisabled() // FUNCTION: SHH 0x10dd2160
{
	_UI::TUICombatWheelScript* pScript = rtti_cast<_UI::TUICombatWheelScript>(GetScript(TIDStringLiteral("CombatWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelDisabled();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::QuickInventory_DisableWheel(bool bDisabled) // FUNCTION: SHH 0x10dd2200
{
	CALL_UI_SCRIPT(_UI::TUIInventoryWheelScript, "InventoryWheelScript", DisableWheel(bDisabled))
}

void _UI::TUISilentHillScriptInterface::QuickInventory_Activate() // FUNCTION: SHH 0x10dd22a0
{
	CALL_UI_SCRIPT(_UI::TUIInventoryWheelScript, "InventoryWheelScript", Activate())
}

bool _UI::TUISilentHillScriptInterface::QuickInventory_IsActive() // FUNCTION: SHH 0x10dd2340
{
	_UI::TUIInventoryWheelScript* pScript = rtti_cast<_UI::TUIInventoryWheelScript>(GetScript(TIDStringLiteral("InventoryWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelActive();
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::QuickInventory_IsDisabled() // FUNCTION: SHH 0x10dd23f0
{
	_UI::TUIInventoryWheelScript* pScript = rtti_cast<_UI::TUIInventoryWheelScript>(GetScript(TIDStringLiteral("InventoryWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelDisabled();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::Subtitle_Queue(localization::TText speakerTag, localization::TText dialogueTag, int mSoundHandle, float overrideTime) // FUNCTION: SHH 0x10dd2530
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", QueueSubtitle(speakerTag, dialogueTag, mSoundHandle, overrideTime))
}

void _UI::TUISilentHillScriptInterface::Subtitle_ForceTick(float elapsed) // FUNCTION: SHH 0x10dd2690
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", ForceTick(elapsed))
}

void _UI::TUISilentHillScriptInterface::Subtitle_ForceRender() // FUNCTION: SHH 0x10dd2730
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", ForceRender())
}

bool _UI::TUISilentHillScriptInterface::Subtitle_IsActive() // FUNCTION: SHH 0x10dd27d0
{
	_UI::TUISubtitleScript* pScript = rtti_cast<_UI::TUISubtitleScript>(GetScript(TIDStringLiteral("SubtitleScript")));

	if (pScript)
	{
		return pScript->IsSubtitleActive();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::TextMessage_Queue(TIDString textTag, TIDString colorName, float timeToDisplay, unsigned int location, unsigned int justification, bool bForceToTop) // FUNCTION: SHH 0x10dd2870
{
	CALL_UI_SCRIPT(_UI::TUITextMessageScript, "TextMessageScript", QueueTextMessage(textTag, colorName, timeToDisplay, static_cast<TextMessageLocation>(location), static_cast<_UI::UIJustification>(justification), bForceToTop))
}

void _UI::TUISilentHillScriptInterface::TextMessage_Remove(TIDString textTag) // FUNCTION: SHH 0x10dd2970
{
	CALL_UI_SCRIPT(_UI::TUITextMessageScript, "TextMessageScript", RemoveTextMessage(textTag))
}

bool _UI::TUISilentHillScriptInterface::TextMessage_IsActive() // FUNCTION: SHH 0x10dd2a30
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessgeActive();
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::TextMessage_IsCurrent(TIDString textTag) // FUNCTION: SHH 0x10dd2ad0
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessageCurrent(textTag);
	}
	return false;
}
bool _UI::TUISilentHillScriptInterface::TextMessage_IsInQueue(TIDString textTag) // FUNCTION: SHH 0x10dd2bb0
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessageInQueue(textTag);
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::StrugglePrompt_Activate(int struggleType) // FUNCTION: SHH 0x10dd2c90
{
	CALL_UI_SCRIPT(_UI::TUIStrugglePromptScript, "StrugglePromptScript", ActivateStrugglePrompt(struggleType))
}

void _UI::TUISilentHillScriptInterface::StrugglePrompt_Deactivate() // FUNCTION: SHH 0x10dd2d30
{
	CALL_UI_SCRIPT(_UI::TUIStrugglePromptScript, "StrugglePromptScript", DeactivateStrugglePrompt())
}

bool _UI::TUISilentHillScriptInterface::StrugglePrompt_IsActive() // FUNCTION: SHH 0x10dd2dd0
{
	_UI::TUIStrugglePromptScript* pScript = rtti_cast<_UI::TUIStrugglePromptScript>(GetScript(TIDStringLiteral("StrugglePromptScript")));

	if (pScript)
	{
		return pScript->IsStrugglePromptActive();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::Inspection_Activate(int entityID, bool bPauseGame) // FUNCTION: SHH 0x10dd2e70
{
	CALL_UI_SCRIPT(_UI::TUIInspectionScript, "InspectionScript", Activate(entityID, bPauseGame))
}

void _UI::TUISilentHillScriptInterface::Inspection_Deactivate() // FUNCTION: SHH 0x10dd2f10
{
	CALL_UI_SCRIPT(_UI::TUIInspectionScript, "InspectionScript", Deactivate())
}

bool _UI::TUISilentHillScriptInterface::Inspection_IsActive() // FUNCTION: SHH 0x10dd2fb0
{
	_UI::TUIInspectionScript* pScript = rtti_cast<_UI::TUIInspectionScript>(GetScript(TIDStringLiteral("InspectionScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::Reticule_SetColor(const TRGBA& color) // FUNCTION: SHH 0x10dd3050
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", SetColor(color))
}

bool _UI::TUISilentHillScriptInterface::Reticule_IsActive() // FUNCTION: SHH 0x10dd30f0
{
	_UI::TUIReticuleScript* pScript = rtti_cast<_UI::TUIReticuleScript>(GetScript(TIDStringLiteral("ReticuleScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
void _UI::TUISilentHillScriptInterface::Reticule_Disable() // FUNCTION: SHH 0x10dd31a0
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", Disable())
}

void _UI::TUISilentHillScriptInterface::Reticule_Enable() // FUNCTION: SHH 0x10dd3240
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", Enable())
}




void _UI::TUISilentHillScriptInterface::MapScreen_Activate() // FUNCTION: SHH 0x10dd32e0
{
	CALL_UI_SCRIPT(_UI::TUIMapScript, "MapScript", Activate())
}




void _UI::TUISilentHillScriptInterface::JournalIcon_Activate() // FUNCTION: SHH 0x10dd3380
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("JournalPromptActivate");

	if (pController)
		pController->Trigger(0);
}

void _UI::TUISilentHillScriptInterface::JournalScreen_Activate() // FUNCTION: SHH 0x10dd3430
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("SwitchToJournalScreen");

	if (pController)
		pController->Trigger(0);
}




void _UI::TUISilentHillScriptInterface::ObjectiveIcon_Activate() // FUNCTION: SHH 0x10dd34e0
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("JournalPromptActivate");

	if (pController)
		pController->Trigger(0);
}

void _UI::TUISilentHillScriptInterface::ObjectiveList_Activate() // FUNCTION: SHH 0x10dd3590
{
	CALL_UI_SCRIPT(_UI::TUIObjectiveScript, "ObjectiveScript", Activate())
}

void _UI::TUISilentHillScriptInterface::ObjectiveList_Deactivate() // FUNCTION: SHH 0x10dd3630
{
	CALL_UI_SCRIPT(_UI::TUIObjectiveScript, "ObjectiveScript", Deactivate())
}

bool _UI::TUISilentHillScriptInterface::ObjectiveList_IsActive() // FUNCTION: SHH 0x10dd36d0
{
	_UI::TUIObjectiveScript* pScript = rtti_cast<_UI::TUIObjectiveScript>(GetScript(TIDStringLiteral("ObjectiveScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}



void _UI::TUISilentHillScriptInterface::HelpButton_Activate(TArray<TUIHelpButtonData>& dButtonList) // FUNCTION: SHH 0x10dd3770
{
	CALL_UI_SCRIPT(_UI::TUIHelpButtonScript, "HelpButtonScript", Activate(dButtonList))
}

void _UI::TUISilentHillScriptInterface::HelpButton_Deactivate(int numberOfButtons) // FUNCTION: SHH 0x10dd3810
{
	CALL_UI_SCRIPT(_UI::TUIHelpButtonScript, "HelpButtonScript", Deactivate(numberOfButtons))
}




void _UI::TUISilentHillScriptInterface::SaveGame_StartLoadGame() // FUNCTION: SHH 0x10dd38b0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", StartLoadGame())
}

void _UI::TUISilentHillScriptInterface::SaveGame_OnUserSignedIn() // FUNCTION: SHH 0x10dd3950
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnUserSignedIn())
}

void _UI::TUISilentHillScriptInterface::SaveGame_OnDeviceSelected() // FUNCTION: SHH 0x10dd39f0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnDeviceSelected())
}

void _UI::TUISilentHillScriptInterface::SaveGame_OnDeviceChanged() // FUNCTION: SHH 0x10dd3a90
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnDeviceChanged())
}

void _UI::TUISilentHillScriptInterface::SaveGame_OnGuideDeactivated() // FUNCTION: SHH 0x10dd3b30
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnGuideDeactivated())
}

void _UI::TUISilentHillScriptInterface::SaveGame_LoadGameFailed(int returnCode) // FUNCTION: SHH 0x10dd3bd0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnLoadGameFailed(returnCode))
}

void _UI::TUISilentHillScriptInterface::SaveGame_LoadGameSuccess() // FUNCTION: SHH 0x10dd3c70
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnLoadGameSuccess())
}

void _UI::TUISilentHillScriptInterface::SaveGame_SaveGameFailed(int returnCode) // FUNCTION: SHH 0x10dd3d10
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnSaveGameFailed(returnCode))
}

void _UI::TUISilentHillScriptInterface::SaveGame_SaveGameSuccess() // FUNCTION: SHH 0x10dd3db0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnSaveGameSuccess())
}




void _UI::TUISilentHillScriptInterface::SelectionAnimation_Disable(bool bDisable) // FUNCTION: SHH 0x10dd3e50
{
	CALL_UI_SCRIPT(_UI::TUISelectionAnimationScript, "SelectionAnimationScript", Disable(bDisable))
}

void _UI::TUISilentHillScriptInterface::PauseIndicator_Enable() // FUNCTION: SHH 0x10dd3ef0
{
	TUIScreenItem* pItem = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("GamePaused_Title");

	if (pItem)
		pItem->SetVisible(true);
}

void _UI::TUISilentHillScriptInterface::PauseIndicator_Disable() // FUNCTION: SHH 0x10dd3f90
{
	TUIScreenItem* pItem = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("GamePaused_Title");

	if (pItem)
		pItem->SetVisible(false);
}




void _UI::TUISilentHillScriptInterface::UpdateFocusAnimationTarget(TIDString newTarget) // FUNCTION: SHH 0x10dd40d0
{
	TUIController* pBlurList = GetManager()->GetScreenList()->GetCurrentScreen()->GetController("RandomBlurList");
	TUIController* pFlickerList = GetManager()->GetScreenList()->GetCurrentScreen()->GetController("RandomFlickerList");

	if (pBlurList)
	{
		TArray<TUIController*> dChildren;
		pBlurList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUIControllerScreenItemModifier* pModifier = rtti_cast<TUIControllerScreenItemModifier>(dChildren[i]);
			if (pModifier)
				pModifier->SetTargetScreenItemName(newTarget);
		}
	}

	if (pFlickerList)
	{
		TArray<TUIController*> dChildren;
		pFlickerList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUIControllerScreenItemModifier* pModifier = rtti_cast<TUIControllerScreenItemModifier>(dChildren[i]);
			if (pModifier)
				pModifier->SetTargetScreenItemName(newTarget);
		}
	}
}







_UI::TUISilentHillLoadingScreenScriptInterface::TUISilentHillLoadingScreenScriptInterface(_UI::IUIManager* pManager) : TUIScriptInterface(pManager) // FUNCTION: SHH 0x10dd4310
{

}

_UI::TUISilentHillLoadingScreenScriptInterface::~TUISilentHillLoadingScreenScriptInterface() // FUNCTION: SHH 0x10dd4340
{

}

void _UI::TUISilentHillLoadingScreenScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10dd4360
{
	TUIScriptInterface::ReceiveEvent(eEventType);
}

bool _UI::TUISilentHillLoadingScreenScriptInterface::CallScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x10dd4380
{
	return TUIScriptInterface::CallScript(scriptName, scriptMessage);
}

void _UI::TUISilentHillLoadingScreenScriptInterface::CreateScripts() // FUNCTION: SHH 0x10dd4410
{
	if (!IsScriptListEmpty())
	{
		return;
	}
	AddScript(new TUISelectionAnimationScript(this));
	AddScript(new TUILoadingScreenScript(this));
}
bool _UI::TUISilentHillLoadingScreenScriptInterface::LoadingScreen_IsTitleScreenLoading() // FUNCTION: SHH 0x10dd4510
{
	_UI::TUILoadingScreenScript* pScript = rtti_cast<_UI::TUILoadingScreenScript>(GetScript(TIDStringLiteral("LoadingScreenScript")));

	if (pScript)
	{
		return pScript->IsTitleScreenActive();
	}
	return false;
}




// FUNCTION: SHH 0x10dd6600 ??$rtti_cast@UTUIAmmoCountScript@_UI@@@@YAPAUTUIAmmoCountScript@_UI@@PAUTRTTI@@@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd5d60 ??_GTUISilentHillScriptInterface@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dd5ec0 ??_GTUISilentHillLoadingScreenScriptInterface@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x10dd5f00 ??$rtti_cast@UTUISilentHillScript@_UI@@@@YAPAUTUISilentHillScript@_UI@@PAUTRTTI@@@Z
template _UI::TUISilentHillScript* rtti_cast<_UI::TUISilentHillScript>(TRTTI*);
void _UI::TUISilentHillScriptInterface::Subtitle_ClearAll() // FUNCTION: SHH 0x10dd2490
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", CleanupLevelData())
}


// FUNCTION: SHH 0x10dd5f70 ??$rtti_cast@UTUIPopupMessageScript@_UI@@@@YAPAUTUIPopupMessageScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIPopupMessageScript* rtti_cast<_UI::TUIPopupMessageScript>(TRTTI*);
// FUNCTION: SHH 0x10dd5fe0 ??$rtti_cast@UTUIDialogueTreeScript@_UI@@@@YAPAUTUIDialogueTreeScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIDialogueTreeScript* rtti_cast<_UI::TUIDialogueTreeScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6050 ??$rtti_cast@UTUIHealthBarScript@_UI@@@@YAPAUTUIHealthBarScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIHealthBarScript* rtti_cast<_UI::TUIHealthBarScript>(TRTTI*);
// FUNCTION: SHH 0x10dd60c0 ??$rtti_cast@UTUICombatWheelScript@_UI@@@@YAPAUTUICombatWheelScript@_UI@@PAUTRTTI@@@Z
template _UI::TUICombatWheelScript* rtti_cast<_UI::TUICombatWheelScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6130 ??$rtti_cast@UTUIInventoryWheelScript@_UI@@@@YAPAUTUIInventoryWheelScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIInventoryWheelScript* rtti_cast<_UI::TUIInventoryWheelScript>(TRTTI*);
// FUNCTION: SHH 0x10dd61a0 ??$rtti_cast@UTUISubtitleScript@_UI@@@@YAPAUTUISubtitleScript@_UI@@PAUTRTTI@@@Z
template _UI::TUISubtitleScript* rtti_cast<_UI::TUISubtitleScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6210 ??$rtti_cast@UTUITextMessageScript@_UI@@@@YAPAUTUITextMessageScript@_UI@@PAUTRTTI@@@Z
template _UI::TUITextMessageScript* rtti_cast<_UI::TUITextMessageScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6280 ??$rtti_cast@UTUIStrugglePromptScript@_UI@@@@YAPAUTUIStrugglePromptScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIStrugglePromptScript* rtti_cast<_UI::TUIStrugglePromptScript>(TRTTI*);
// FUNCTION: SHH 0x10dd62f0 ??$rtti_cast@UTUIInspectionScript@_UI@@@@YAPAUTUIInspectionScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIInspectionScript* rtti_cast<_UI::TUIInspectionScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6360 ??$rtti_cast@UTUIReticuleScript@_UI@@@@YAPAUTUIReticuleScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIReticuleScript* rtti_cast<_UI::TUIReticuleScript>(TRTTI*);
// FUNCTION: SHH 0x10dd63d0 ??$rtti_cast@UTUIMapScript@_UI@@@@YAPAUTUIMapScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIMapScript* rtti_cast<_UI::TUIMapScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6440 ??$rtti_cast@UTUIObjectiveScript@_UI@@@@YAPAUTUIObjectiveScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIObjectiveScript* rtti_cast<_UI::TUIObjectiveScript>(TRTTI*);
// FUNCTION: SHH 0x10dd64b0 ??$rtti_cast@UTUIHelpButtonScript@_UI@@@@YAPAUTUIHelpButtonScript@_UI@@PAUTRTTI@@@Z
template _UI::TUIHelpButtonScript* rtti_cast<_UI::TUIHelpButtonScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6520 ??$rtti_cast@UTUISaveGameScript@_UI@@@@YAPAUTUISaveGameScript@_UI@@PAUTRTTI@@@Z
template _UI::TUISaveGameScript* rtti_cast<_UI::TUISaveGameScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6590 ??$rtti_cast@UTUISelectionAnimationScript@_UI@@@@YAPAUTUISelectionAnimationScript@_UI@@PAUTRTTI@@@Z
template _UI::TUISelectionAnimationScript* rtti_cast<_UI::TUISelectionAnimationScript>(TRTTI*);
// FUNCTION: SHH 0x10dd6670 ??$rtti_cast@UTUILoadingScreenScript@_UI@@@@YAPAUTUILoadingScreenScript@_UI@@PAUTRTTI@@@Z
template _UI::TUILoadingScreenScript* rtti_cast<_UI::TUILoadingScreenScript>(TRTTI*);

void _UI::TUISilentHillScriptInterface::AmmoCount_TurnOffInstantly() // FUNCTION: SHH 0x10dd4030
{
	CALL_UI_SCRIPT(_UI::TUIAmmoCountScript, "AmmoCountScript", TurnOffInstantly())
}

#undef CALL_UI_SCRIPT
