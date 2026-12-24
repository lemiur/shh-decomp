// SHV_UIScript.cpp -- Silent Hill UI script interfaces
// include: c:\slayer\PC\Slayer\StdOs
#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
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
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "input.h"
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
// Attaches the script to the interface that owns the game's UI scripts.
_UI::TUISilentHillScript::TUISilentHillScript(_UI::TUISilentHillScriptInterface* pScriptInterface) : TUIScript(pScriptInterface) // FUNCTION: SHH 0x10dceb00
{

}
// Returns the owning script interface as the Silent Hill type.
_UI::TUISilentHillScriptInterface* _UI::TUISilentHillScript::GetSilentHillScriptInterface() const // FUNCTION: SHH 0x10dceb30
{
	return rtti_cast<_UI::TUISilentHillScriptInterface>(GetScriptInterface());
}
// Starts without scripts. They are created when the UI is precached.
_UI::TUISilentHillScriptInterface::TUISilentHillScriptInterface(_UI::IUIManager* pManager) : TUIScriptInterface(pManager), m_bControllerRemovalFrozeGame(false) // FUNCTION: SHH 0x10dceb60
{

}
// Nothing to release beyond the base class.
_UI::TUISilentHillScriptInterface::~TUISilentHillScriptInterface() // FUNCTION: SHH 0x10dceb90
{

}
// Passes the UI event on to the core, which calls the matching function below.
void _UI::TUISilentHillScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10dcebb0
{
	TUIScriptInterface::ReceiveEvent(eEventType);
}
// Runs a UI command by name: difficulty, checkpoint, quit or the pause check. Others go to their script.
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
// Returns true while the in-game HUD is the current screen.
bool _UI::TUISilentHillScriptInterface::IsHUDActive() const // FUNCTION: SHH 0x10dcfba0
{
	return IsScreenActive(TIDStringLiteral("HUD"));
}
// Finds a UI script by name. Returns null if it is missing or not a Silent Hill script.
_UI::TUISilentHillScript* _UI::TUISilentHillScriptInterface::GetSilentHillScript(TIDString scriptName) const // FUNCTION: SHH 0x10dcfc30
{
	return rtti_cast<_UI::TUISilentHillScript>(GetScript(scriptName));
}
// Drops the scripts that belong to the level being unloaded.
void _UI::TUISilentHillScriptInterface::CleanupLevelData() // FUNCTION: SHH 0x10dcfcb0
{
	TUIScriptInterface::CleanupLevelData();
}
// Creates the scripts behind the screens once: the full in-game set, or a smaller one for the main menu.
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
// Creates the UI scripts and loads what they need.
void _UI::TUISilentHillScriptInterface::PreCacheEvent() // FUNCTION: SHH 0x10dd0e00
{
	TUIScriptInterface::PreCacheEvent();
}
// Saves or loads the lasting state of every UI script.
void _UI::TUISilentHillScriptInterface::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x10dd0e20
{
	TUIScriptInterface::SerializePersistentData(archive);
}
// Initializes every UI script.
void _UI::TUISilentHillScriptInterface::InitEvent() // FUNCTION: SHH 0x10dd0e40
{
	TUIScriptInterface::InitEvent();
}
// Tells every UI script that a level has started.
void _UI::TUISilentHillScriptInterface::InitInLevelEvent() // FUNCTION: SHH 0x10dd0e60
{
	TUIScriptInterface::InitInLevelEvent();
}
// Returns true if the "controller removed" notice is on screen or waiting.
bool _UI::TUISilentHillScriptInterface::IsControllerRemovedPopupActive() // FUNCTION: SHH 0x10dd0e80
{
	return PopupMessage_IsCurrent(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"))
		|| PopupMessage_IsInQueue(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"));
}
// Returns true if the player has a controller. The PC version always says yes and never checks the device.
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
// Freezes the game and shows a notice while the controller is unplugged, except in cutscenes. Never on PC.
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
// Checks for an unplugged controller, then updates every UI script.
void _UI::TUISilentHillScriptInterface::TickEvent() // FUNCTION: SHH 0x10dd1240
{
	PollForController();



	TUIScriptInterface::TickEvent();

	// The PC release reads the stream after ticking and leaves it unused.
	unsigned char inputStream = GetPlayerInputStream();










































}
// Draws every UI script.
void _UI::TUISilentHillScriptInterface::RenderEvent() // FUNCTION: SHH 0x10dd1270
{
	TUIScriptInterface::RenderEvent();
}
// Switches to the death screen and locks player and camera input. Does nothing if it is already up.
void _UI::TUISilentHillScriptInterface::Death_TriggerScreen() // FUNCTION: SHH 0x10dd1290
{
	if (GetManager()->GetScreenList()->GetCurrentScreen() == GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DeathScreen")))
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetPlayerInputStream());
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(inputStream, true, true);
	TGO::Interface_MasterCamera()->SetCameraInputLocked(true);
	GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DeathScreen"));
}
// Leaves the death screen: gives input back to player and camera, unfreezes the game and resets the UI.
void _UI::TUISilentHillScriptInterface::Death_UnTriggerScreen() // FUNCTION: SHH 0x10dd13e0
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ClearLockedInputStream();
	TGO::Interface_MasterCamera()->SetCameraInputLocked(false);
	TGO::FreezeGame(false, false, false, false);
	GetManager()->GetScreenList()->Reset();
}
// Queues a popup window. With bForceAsCurrent it goes ahead of the one now on screen, which returns later.
void _UI::TUISilentHillScriptInterface::PopupMessage_Queue(const TPopupMessageData& popupData, bool bForceAsCurrent) // FUNCTION: SHH 0x10dd1440
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", QueueMessage(popupData, bForceAsCurrent))
}
// Closes the popup with this text if it is on screen, or takes it out of the queue.
void _UI::TUISilentHillScriptInterface::PopupMessage_Remove(TIDString textTag) // FUNCTION: SHH 0x10dd14e0
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", RemoveMessage(textTag))
}
// Changes how long the popup with this text stays up, whether it is showing or still waiting.
void _UI::TUISilentHillScriptInterface::PopupMessage_AdjustTime(TIDString textTag, float newTime) // FUNCTION: SHH 0x10dd15a0
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", AdjustMessageTime(textTag, newTime))
}
// Closes the current popup and throws away all waiting ones.
void _UI::TUISilentHillScriptInterface::PopupMessage_ClearAll() // FUNCTION: SHH 0x10dd1670
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", ClearOutAllPopups())
}
// Returns true if a popup is on screen or waiting.
bool _UI::TUISilentHillScriptInterface::PopupMessage_IsActive() // FUNCTION: SHH 0x10dd1710
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
// Returns true if the popup with this text is the one on screen.
bool _UI::TUISilentHillScriptInterface::PopupMessage_IsCurrent(TIDString textTag) // FUNCTION: SHH 0x10dd17b0
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsCurrent(textTag);
	}
	return false;
}
// Returns true if the popup with this text is waiting for its turn.
bool _UI::TUISilentHillScriptInterface::PopupMessage_IsInQueue(TIDString textTag) // FUNCTION: SHH 0x10dd1890
{
	_UI::TUIPopupMessageScript* pScript = rtti_cast<_UI::TUIPopupMessageScript>(GetScript(TIDStringLiteral("PopupMessageScript")));

	if (pScript)
	{
		return pScript->IsInQueue(textTag);
	}
	return false;
}
// Draws the popup directly. Used when the HUD is switched off, so popups stay visible.
void _UI::TUISilentHillScriptInterface::PopupMessage_ForceRender() // FUNCTION: SHH 0x10dd1970
{
	CALL_UI_SCRIPT(_UI::TUIPopupMessageScript, "PopupMessageScript", ForceRender())
}
// Marks the dialogue choices as in use; nothing reads this. DialogueTree_ActivateResponseList shows them.
void _UI::TUISilentHillScriptInterface::DialogueTree_Activate() // FUNCTION: SHH 0x10dd1a10
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", Activate())
}
// Marks the dialogue choices as no longer in use, but nothing reads the mark.
void _UI::TUISilentHillScriptInterface::DialogueTree_Deactivate() // FUNCTION: SHH 0x10dd1ab0
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", Deactivate())
}
// Shows the answers the player can choose from, each at the place of its button.
void _UI::TUISilentHillScriptInterface::DialogueTree_ActivateResponseList(const TArray<TDialogueTreeUIData>& dResponeList) // FUNCTION: SHH 0x10dd1b50
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", ActivateResponseList(dResponeList))
}
// Hides the dialogue answers. The one just chosen is left to finish its own animation.
void _UI::TUISilentHillScriptInterface::DialogueTree_DeactivateResponseList() // FUNCTION: SHH 0x10dd1bf0
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", DeactivateResponseList())
}
// Plays the "chosen" animation on the answer that belongs to this button command.
void _UI::TUISilentHillScriptInterface::DialogueTree_AnimateResponse(int eCommand) // FUNCTION: SHH 0x10dd1c90
{
	CALL_UI_SCRIPT(_UI::TUIDialogueTreeScript, "DialogueTreeScript", AnimateResponse(eCommand))
}
// Shows the health bar for at least this many seconds.
void _UI::TUISilentHillScriptInterface::HealthBar_Activate(float activeTime) // FUNCTION: SHH 0x10dd1d30
{
	CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", Activate(activeTime))
}
// Hides the health bar, unless the weapon wheel or the inventory wheel is open.
void _UI::TUISilentHillScriptInterface::HealthBar_Deactivate() // FUNCTION: SHH 0x10dd1dd0
{
	CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", Deactivate())
}
// Swaps in the longer health bar and plays its growth. Does nothing while the HUD is not on screen.
void _UI::TUISilentHillScriptInterface::HealthBar_IncreaseMax() // FUNCTION: SHH 0x10dd1e70
{
	if (IsScreenActive(TIDStringLiteral("HUD")))
	{
		CALL_UI_SCRIPT(_UI::TUIHealthBarScript, "HealthBarScript", IncreaseMax())
	}
}
// Blocks or allows the weapon wheel. Calls are counted, so each block needs its own release.
void _UI::TUISilentHillScriptInterface::CombatWheel_DisableWheel(bool bDisabled) // FUNCTION: SHH 0x10dd1f70
{
	CALL_UI_SCRIPT(_UI::TUICombatWheelScript, "CombatWheelScript", DisableWheel(bDisabled))
}
// Opens the weapon wheel.
void _UI::TUISilentHillScriptInterface::CombatWheel_Activate() // FUNCTION: SHH 0x10dd2010
{
	CALL_UI_SCRIPT(_UI::TUICombatWheelScript, "CombatWheelScript", Activate())
}
// Returns true while the weapon wheel is open.
bool _UI::TUISilentHillScriptInterface::CombatWheel_IsActive() // FUNCTION: SHH 0x10dd20b0
{
	_UI::TUICombatWheelScript* pScript = rtti_cast<_UI::TUICombatWheelScript>(GetScript(TIDStringLiteral("CombatWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelActive();
	}
	return false;
}
// Returns true while at least one block on the weapon wheel has not been released.
bool _UI::TUISilentHillScriptInterface::CombatWheel_IsDisabled() // FUNCTION: SHH 0x10dd2160
{
	_UI::TUICombatWheelScript* pScript = rtti_cast<_UI::TUICombatWheelScript>(GetScript(TIDStringLiteral("CombatWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelDisabled();
	}
	return false;
}
// Blocks or allows the inventory wheel. Calls are counted, so each block needs its own release.
void _UI::TUISilentHillScriptInterface::QuickInventory_DisableWheel(bool bDisabled) // FUNCTION: SHH 0x10dd2200
{
	CALL_UI_SCRIPT(_UI::TUIInventoryWheelScript, "InventoryWheelScript", DisableWheel(bDisabled))
}
// Opens the inventory wheel.
void _UI::TUISilentHillScriptInterface::QuickInventory_Activate() // FUNCTION: SHH 0x10dd22a0
{
	CALL_UI_SCRIPT(_UI::TUIInventoryWheelScript, "InventoryWheelScript", Activate())
}
// Returns true while the inventory wheel is open.
bool _UI::TUISilentHillScriptInterface::QuickInventory_IsActive() // FUNCTION: SHH 0x10dd2340
{
	_UI::TUIInventoryWheelScript* pScript = rtti_cast<_UI::TUIInventoryWheelScript>(GetScript(TIDStringLiteral("InventoryWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelActive();
	}
	return false;
}
// Returns true while at least one block on the inventory wheel has not been released.
bool _UI::TUISilentHillScriptInterface::QuickInventory_IsDisabled() // FUNCTION: SHH 0x10dd23f0
{
	_UI::TUIInventoryWheelScript* pScript = rtti_cast<_UI::TUIInventoryWheelScript>(GetScript(TIDStringLiteral("InventoryWheelScript")));

	if (pScript)
	{
		return pScript->IsWheelDisabled();
	}
	return false;
}
// Ends the current subtitle and throws away all waiting ones.
void _UI::TUISilentHillScriptInterface::Subtitle_ClearAll() // FUNCTION: SHH 0x10dd2490
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", CleanupLevelData())
}
// Queues a subtitle if subtitles are turned on. A time below half a second becomes 2 seconds.
void _UI::TUISilentHillScriptInterface::Subtitle_Queue(localization::TText speakerTag, localization::TText dialogueTag, int mSoundHandle, float overrideTime) // FUNCTION: SHH 0x10dd2530
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", QueueSubtitle(speakerTag, dialogueTag, mSoundHandle, overrideTime))
}
// Advances the subtitles directly, outside the normal UI update.
void _UI::TUISilentHillScriptInterface::Subtitle_ForceTick(float elapsed) // FUNCTION: SHH 0x10dd2690
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", ForceTick(elapsed))
}
// Draws the subtitle directly. Used when the HUD is switched off, so subtitles stay visible.
void _UI::TUISilentHillScriptInterface::Subtitle_ForceRender() // FUNCTION: SHH 0x10dd2730
{
	CALL_UI_SCRIPT(_UI::TUISubtitleScript, "SubtitleScript", ForceRender())
}
// Returns true while a subtitle is current, even if an open weapon or inventory wheel hides it for now.
bool _UI::TUISilentHillScriptInterface::Subtitle_IsActive() // FUNCTION: SHH 0x10dd27d0
{
	_UI::TUISubtitleScript* pScript = rtti_cast<_UI::TUISubtitleScript>(GetScript(TIDStringLiteral("SubtitleScript")));

	if (pScript)
	{
		return pScript->IsSubtitleActive();
	}
	return false;
}
// Queues a line of on-screen text. A time of 0 or less keeps it up until it is removed.
void _UI::TUISilentHillScriptInterface::TextMessage_Queue(TIDString textTag, TIDString colorName, float timeToDisplay, unsigned int location, unsigned int justification, bool bForceToTop) // FUNCTION: SHH 0x10dd2870
{
	CALL_UI_SCRIPT(_UI::TUITextMessageScript, "TextMessageScript", QueueTextMessage(textTag, colorName, timeToDisplay, static_cast<TextMessageLocation>(location), static_cast<_UI::UIJustification>(justification), bForceToTop))
}
// Removes the text message with this tag, both from the screen and from the queue.
void _UI::TUISilentHillScriptInterface::TextMessage_Remove(TIDString textTag) // FUNCTION: SHH 0x10dd2970
{
	CALL_UI_SCRIPT(_UI::TUITextMessageScript, "TextMessageScript", RemoveTextMessage(textTag))
}
// Returns true if a text message is on screen or waiting.
bool _UI::TUISilentHillScriptInterface::TextMessage_IsActive() // FUNCTION: SHH 0x10dd2a30
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessgeActive();
	}
	return false;
}
// Returns true if the text message with this tag is the one now showing.
bool _UI::TUISilentHillScriptInterface::TextMessage_IsCurrent(TIDString textTag) // FUNCTION: SHH 0x10dd2ad0
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessageCurrent(textTag);
	}
	return false;
}
// Returns true if the text message with this tag is waiting for its turn.
bool _UI::TUISilentHillScriptInterface::TextMessage_IsInQueue(TIDString textTag) // FUNCTION: SHH 0x10dd2bb0
{
	_UI::TUITextMessageScript* pScript = rtti_cast<_UI::TUITextMessageScript>(GetScript(TIDStringLiteral("TextMessageScript")));

	if (pScript)
	{
		return pScript->IsTextMessageInQueue(textTag);
	}
	return false;
}
// Shows the button the player must press to break free. struggleType is the command of that button.
void _UI::TUISilentHillScriptInterface::StrugglePrompt_Activate(int struggleType) // FUNCTION: SHH 0x10dd2c90
{
	CALL_UI_SCRIPT(_UI::TUIStrugglePromptScript, "StrugglePromptScript", ActivateStrugglePrompt(struggleType))
}
// Hides the struggle button prompt.
void _UI::TUISilentHillScriptInterface::StrugglePrompt_Deactivate() // FUNCTION: SHH 0x10dd2d30
{
	CALL_UI_SCRIPT(_UI::TUIStrugglePromptScript, "StrugglePromptScript", DeactivateStrugglePrompt())
}
// Returns true while the struggle button prompt is on screen.
bool _UI::TUISilentHillScriptInterface::StrugglePrompt_IsActive() // FUNCTION: SHH 0x10dd2dd0
{
	_UI::TUIStrugglePromptScript* pScript = rtti_cast<_UI::TUIStrugglePromptScript>(GetScript(TIDStringLiteral("StrugglePromptScript")));

	if (pScript)
	{
		return pScript->IsStrugglePromptActive();
	}
	return false;
}
// Shows the item with this entity ID in close-up, optionally freezing the game.
void _UI::TUISilentHillScriptInterface::Inspection_Activate(int entityID, bool bPauseGame) // FUNCTION: SHH 0x10dd2e70
{
	CALL_UI_SCRIPT(_UI::TUIInspectionScript, "InspectionScript", Activate(entityID, bPauseGame))
}
// Closes the item close-up, and unfreezes the game if opening it had frozen it.
void _UI::TUISilentHillScriptInterface::Inspection_Deactivate() // FUNCTION: SHH 0x10dd2f10
{
	CALL_UI_SCRIPT(_UI::TUIInspectionScript, "InspectionScript", Deactivate())
}
// Returns true while an item is shown in close-up.
bool _UI::TUISilentHillScriptInterface::Inspection_IsActive() // FUNCTION: SHH 0x10dd2fb0
{
	_UI::TUIInspectionScript* pScript = rtti_cast<_UI::TUIInspectionScript>(GetScript(TIDStringLiteral("InspectionScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
// Sets the color of every part of the aiming reticle.
void _UI::TUISilentHillScriptInterface::Reticule_SetColor(const TRGBA& color) // FUNCTION: SHH 0x10dd3050
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", SetColor(color))
}
// Returns true while the aiming reticle is on screen.
bool _UI::TUISilentHillScriptInterface::Reticule_IsActive() // FUNCTION: SHH 0x10dd30f0
{
	_UI::TUIReticuleScript* pScript = rtti_cast<_UI::TUIReticuleScript>(GetScript(TIDStringLiteral("ReticuleScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
// Keeps the aiming reticle hidden until Reticule_Enable is called.
void _UI::TUISilentHillScriptInterface::Reticule_Disable() // FUNCTION: SHH 0x10dd31a0
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", Disable())
}
// Lets the aiming reticle appear again after Reticule_Disable.
void _UI::TUISilentHillScriptInterface::Reticule_Enable() // FUNCTION: SHH 0x10dd3240
{
	CALL_UI_SCRIPT(_UI::TUIReticuleScript, "ReticuleScript", Enable())
}
// Switches from the HUD to the map screen, opened on the player's current map if there is one.
void _UI::TUISilentHillScriptInterface::MapScreen_Activate() // FUNCTION: SHH 0x10dd32e0
{
	CALL_UI_SCRIPT(_UI::TUIMapScript, "MapScript", Activate())
}
// Plays the HUD animation that tells the player the journal has been updated.
void _UI::TUISilentHillScriptInterface::JournalIcon_Activate() // FUNCTION: SHH 0x10dd3380
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("JournalPromptActivate");

	if (pController)
		pController->Trigger(0);
}
// Switches from the HUD to the journal screen.
void _UI::TUISilentHillScriptInterface::JournalScreen_Activate() // FUNCTION: SHH 0x10dd3430
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("SwitchToJournalScreen");

	if (pController)
		pController->Trigger(0);
}
// Tells the player the objectives have changed. Plays the same HUD animation as JournalIcon_Activate.
void _UI::TUISilentHillScriptInterface::ObjectiveIcon_Activate() // FUNCTION: SHH 0x10dd34e0
{
	TUIController* pController = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("JournalPromptActivate");

	if (pController)
		pController->Trigger(0);
}
// Fills in the current objectives and shows them on the map screen.
void _UI::TUISilentHillScriptInterface::ObjectiveList_Activate() // FUNCTION: SHH 0x10dd3590
{
	CALL_UI_SCRIPT(_UI::TUIObjectiveScript, "ObjectiveScript", Activate())
}
// Hides the objective list on the map screen.
void _UI::TUISilentHillScriptInterface::ObjectiveList_Deactivate() // FUNCTION: SHH 0x10dd3630
{
	CALL_UI_SCRIPT(_UI::TUIObjectiveScript, "ObjectiveScript", Deactivate())
}
// Returns true while the objective list is open.
bool _UI::TUISilentHillScriptInterface::ObjectiveList_IsActive() // FUNCTION: SHH 0x10dd36d0
{
	_UI::TUIObjectiveScript* pScript = rtti_cast<_UI::TUIObjectiveScript>(GetScript(TIDStringLiteral("ObjectiveScript")));

	if (pScript)
	{
		return pScript->IsActive();
	}
	return false;
}
// Shows up to four button hints, each with the icon for its command and a line of text.
void _UI::TUISilentHillScriptInterface::HelpButton_Activate(TArray<TUIHelpButtonData>& dButtonList) // FUNCTION: SHH 0x10dd3770
{
	CALL_UI_SCRIPT(_UI::TUIHelpButtonScript, "HelpButtonScript", Activate(dButtonList))
}
// Hides this many button hints.
void _UI::TUISilentHillScriptInterface::HelpButton_Deactivate(int numberOfButtons) // FUNCTION: SHH 0x10dd3810
{
	CALL_UI_SCRIPT(_UI::TUIHelpButtonScript, "HelpButtonScript", Deactivate(numberOfButtons))
}
// Starts loading the save file, or warns the player if the chosen storage device was removed.
void _UI::TUISilentHillScriptInterface::SaveGame_StartLoadGame() // FUNCTION: SHH 0x10dd38b0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", StartLoadGame())
}
// Restarts a load that was waiting for the user to sign in.
void _UI::TUISilentHillScriptInterface::SaveGame_OnUserSignedIn() // FUNCTION: SHH 0x10dd3950
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnUserSignedIn())
}
// Restarts a load that was waiting for the user to choose a storage device.
void _UI::TUISilentHillScriptInterface::SaveGame_OnDeviceSelected() // FUNCTION: SHH 0x10dd39f0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnDeviceSelected())
}
// Notes that the storage device was removed, if that happened during a load or a save.
void _UI::TUISilentHillScriptInterface::SaveGame_OnDeviceChanged() // FUNCTION: SHH 0x10dd3a90
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnDeviceChanged())
}
// If a load is waiting and the user or device is still missing, asks whether to go on without saving.
void _UI::TUISilentHillScriptInterface::SaveGame_OnGuideDeactivated() // FUNCTION: SHH 0x10dd3b30
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnGuideDeactivated())
}
// Shows the popup that fits the reason the load failed. No popup if a new game or a save finds no file yet.
void _UI::TUISilentHillScriptInterface::SaveGame_LoadGameFailed(int returnCode) // FUNCTION: SHH 0x10dd3bd0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnLoadGameFailed(returnCode))
}
// Checks the loaded save file and warns the player if it is damaged.
void _UI::TUISilentHillScriptInterface::SaveGame_LoadGameSuccess() // FUNCTION: SHH 0x10dd3c70
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnLoadGameSuccess())
}
// Shows the player the popup that fits the reason the save failed.
void _UI::TUISilentHillScriptInterface::SaveGame_SaveGameFailed(int returnCode) // FUNCTION: SHH 0x10dd3d10
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnSaveGameFailed(returnCode))
}
// Tells the player the game was saved and refreshes the list of save slots.
void _UI::TUISilentHillScriptInterface::SaveGame_SaveGameSuccess() // FUNCTION: SHH 0x10dd3db0
{
	CALL_UI_SCRIPT(_UI::TUISaveGameScript, "SaveGameScript", OnSaveGameSuccess())
}
// Turns the flicker and blur animation of the selected menu item off, or back on.
void _UI::TUISilentHillScriptInterface::SelectionAnimation_Disable(bool bDisable) // FUNCTION: SHH 0x10dd3e50
{
	CALL_UI_SCRIPT(_UI::TUISelectionAnimationScript, "SelectionAnimationScript", Disable(bDisable))
}
// Shows the "paused" sign over the current screen.
void _UI::TUISilentHillScriptInterface::PauseIndicator_Enable() // FUNCTION: SHH 0x10dd3ef0
{
	TUIScreenItem* pItem = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("GamePaused_Title");

	if (pItem)
		pItem->SetVisible(true);
}
// Hides the "paused" sign.
void _UI::TUISilentHillScriptInterface::PauseIndicator_Disable() // FUNCTION: SHH 0x10dd3f90
{
	TUIScreenItem* pItem = GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetScreenItem("GamePaused_Title");

	if (pItem)
		pItem->SetVisible(false);
}
// Hides the ammo counter and forgets which weapon the player held last.
void _UI::TUISilentHillScriptInterface::AmmoCount_TurnOffInstantly() // FUNCTION: SHH 0x10dd4030
{
	CALL_UI_SCRIPT(_UI::TUIAmmoCountScript, "AmmoCountScript", TurnOffInstantly())
}
// Moves the random blur and flicker effects of the current screen to another screen item.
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
// Starts without scripts. They are created when the loading screen UI is precached.
_UI::TUISilentHillLoadingScreenScriptInterface::TUISilentHillLoadingScreenScriptInterface(_UI::IUIManager* pManager) : TUIScriptInterface(pManager) // FUNCTION: SHH 0x10dd4310
{

}
// Nothing to release beyond the base class.
_UI::TUISilentHillLoadingScreenScriptInterface::~TUISilentHillLoadingScreenScriptInterface() // FUNCTION: SHH 0x10dd4340
{

}
// Passes the UI event on to the core unchanged.
void _UI::TUISilentHillLoadingScreenScriptInterface::ReceiveEvent(int eEventType) // FUNCTION: SHH 0x10dd4360
{
	TUIScriptInterface::ReceiveEvent(eEventType);
}
// Runs the loading screen script with this name. No commands are handled here.
bool _UI::TUISilentHillLoadingScreenScriptInterface::CallScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x10dd4380
{
	return TUIScriptInterface::CallScript(scriptName, scriptMessage);
}
// Creates the two scripts of the loading screen once: the text animation and the tips.
void _UI::TUISilentHillLoadingScreenScriptInterface::CreateScripts() // FUNCTION: SHH 0x10dd4410
{
	if (!IsScriptListEmpty())
	{
		return;
	}
	AddScript(new TUISelectionAnimationScript(this));
	AddScript(new TUILoadingScreenScript(this));
}
// Returns true from the start of the title screen until it reports that it has finished.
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







// FUNCTION: SHH 0x10dd5f70 ??$rtti_cast@UTUIPopupMessageScript@_UI@@@@YAPAUTUIPopupMessageScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd5fe0 ??$rtti_cast@UTUIDialogueTreeScript@_UI@@@@YAPAUTUIDialogueTreeScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6050 ??$rtti_cast@UTUIHealthBarScript@_UI@@@@YAPAUTUIHealthBarScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd60c0 ??$rtti_cast@UTUICombatWheelScript@_UI@@@@YAPAUTUICombatWheelScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6130 ??$rtti_cast@UTUIInventoryWheelScript@_UI@@@@YAPAUTUIInventoryWheelScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd61a0 ??$rtti_cast@UTUISubtitleScript@_UI@@@@YAPAUTUISubtitleScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6210 ??$rtti_cast@UTUITextMessageScript@_UI@@@@YAPAUTUITextMessageScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6280 ??$rtti_cast@UTUIStrugglePromptScript@_UI@@@@YAPAUTUIStrugglePromptScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd62f0 ??$rtti_cast@UTUIInspectionScript@_UI@@@@YAPAUTUIInspectionScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6360 ??$rtti_cast@UTUIReticuleScript@_UI@@@@YAPAUTUIReticuleScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd63d0 ??$rtti_cast@UTUIMapScript@_UI@@@@YAPAUTUIMapScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6440 ??$rtti_cast@UTUIObjectiveScript@_UI@@@@YAPAUTUIObjectiveScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd64b0 ??$rtti_cast@UTUIHelpButtonScript@_UI@@@@YAPAUTUIHelpButtonScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6520 ??$rtti_cast@UTUISaveGameScript@_UI@@@@YAPAUTUISaveGameScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6590 ??$rtti_cast@UTUISelectionAnimationScript@_UI@@@@YAPAUTUISelectionAnimationScript@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10dd6670 ??$rtti_cast@UTUILoadingScreenScript@_UI@@@@YAPAUTUILoadingScreenScript@_UI@@PAUTRTTI@@@Z







#undef CALL_UI_SCRIPT
