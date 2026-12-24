#include "RenderAPI.h"
#include "SHV_SHELL_SaveGame.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "StdGlobalSessionStorage.h"
#include "SHV_Main.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_AchievementSystem.h"
namespace
{
	const float POPUP_MESSAGE_DURATION = 3.5f;
	const float ATTRACT_MODE_COUNTDOWN = 30.0f;
	const float TIME_UNTIL_CAN_END_ATTRACT = 2.0f;
}
// include: c:\slayer\PC\Slayer\StdOs
























































































































































































#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_SHELL_GameScript.h"
#define QUEUE_POPUP_MESSAGE(textTagName, time, type, startState, scriptOnConfirmed, scriptOnDenied, messageOnConfirmed, messageOnDenied) { TPopupMessageData popupMessage; popupMessage.textTag = TIDStringLiteral(textTagName); popupMessage.activeTime = time; popupMessage.eType = type; popupMessage.eState = startState; popupMessage.triggerScriptOnConfirmed = TIDStringLiteral(scriptOnConfirmed); popupMessage.triggerScriptOnDenied = TIDStringLiteral(scriptOnDenied); popupMessage.triggerScriptMessageOnConfirmed = TIDStringLiteral(messageOnConfirmed); popupMessage.triggerScriptMessageOnDenied = TIDStringLiteral(messageOnDenied); GetSilentHillScriptInterface()->PopupMessage_Queue(popupMessage, false); ResetPopupTimer(); }

#include "CommandManager.h"
namespace
{
	const unsigned char COMMAND_UI_LEFT = 38;
	const unsigned char COMMAND_UI_RIGHT = 39;
	const unsigned char COMMAND_UI_UP = 40;
	const unsigned char COMMAND_UI_DOWN = 41;
	const unsigned char COMMAND_UI_SELECT = 46;
	const unsigned char COMMAND_UI_BACK = 49;
	const unsigned char COMMAND_UI_X = 54;
	const unsigned char COMMAND_UI_Y = 55;
}





























// Gives the text tag of the mission title for a level, as shown in the list of save slots. An empty name gives
// the tag for an empty slot, and a name that is not listed the tag for an unknown mission.
void GetTextTagNameFromLevelName(TIDString& textTag, const TString& levelName) // FUNCTION: SHH 0x10dc1920
{
	if (StrICmp(levelName.GetBufPtr(), "M01_Nightmare") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ONE");
	else if (StrICmp(levelName.GetBufPtr(), "M02_SGTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWO");
	else if (StrICmp(levelName.GetBufPtr(), "M03_Alex1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THREE");
	else if (StrICmp(levelName.GetBufPtr(), "M04_SGTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOUR");
	else if (StrICmp(levelName.GetBufPtr(), "M05_Hotel") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FIVE");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3b") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_B");
	else if (StrICmp(levelName.GetBufPtr(), "M07_Descent") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SEVEN");
	else if (StrICmp(levelName.GetBufPtr(), "M08_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT");
	else if (StrICmp(levelName.GetBufPtr(), "M08B_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_B");
	else if (StrICmp(levelName.GetBufPtr(), "M09_Alex2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_NINE");
	else if (StrICmp(levelName.GetBufPtr(), "M10A_SHTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN");
	else if (StrICmp(levelName.GetBufPtr(), "M10B_SHTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN");
	else if (StrICmp(levelName.GetBufPtr(), "M11_Prison") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ELEVEN");
	else if (StrICmp(levelName.GetBufPtr(), "M12_SHTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWELVE");
	else if (StrICmp(levelName.GetBufPtr(), "M13_Church") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THIRTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "M14_Lair") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_010_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_020") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_030_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_040") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_045_010") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (StrICmp(levelName.GetBufPtr(), "m15_060") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN");
	else if (levelName.IsEmpty())
		textTag = TIDStringLiteral("IDS_SHELL_EMPTY_MISSION");
	else
		textTag = TIDStringLiteral("IDS_SHELL_UNKNOWN_MISSION");
}
// Gives the text tag of the mission description for a level. The M15 levels count as unknown here.
void GetDescTagNameFromLevelName(TIDString& textTag, const TString& levelName) // FUNCTION: SHH 0x10dc2490
{
	if (StrICmp(levelName.GetBufPtr(), "M01_Nightmare") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ONE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M02_SGTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWO_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M03_Alex1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THREE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M04_SGTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOUR_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M05_Hotel") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FIVE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M06_SGTown3b") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SIX_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M07_Descent") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_SEVEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M08_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M08B_SGTown4") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_EIGHT_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M09_Alex2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_NINE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M10A_SHTown1") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M10B_SHTown2") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TEN_B_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M11_Prison") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_ELEVEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M12_SHTown3") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_TWELVE_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M13_Church") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_THIRTEEN_DESC");
	else if (StrICmp(levelName.GetBufPtr(), "M14_Lair") == 0)
		textTag = TIDStringLiteral("IDS_SHELL_MISSION_FOURTEEN_DESC");
	else if (levelName.IsEmpty())
		textTag = TIDStringLiteral("IDS_SHELL_EMPTY_MISSION");
	else
		textTag = TIDStringLiteral("IDS_SHELL_UNKNOWN_MISSION_DESC");
}
// Writes a date and a 12-hour time as text, month first. Leaves the text alone if the year is 0.
void ConvertDateTimeToString(const Sessions::TSessionDateTime& dateTime, TString& dateTimeString) // FUNCTION: SHH 0x10dc2d40
{
	if (dateTime.year == 0)
		return;

	const char* pszAMPM;
	if (dateTime.hour < 12)
		pszAMPM = "a.m.";
	else
		pszAMPM = "p.m.";

	unsigned char hour;
	if (dateTime.hour == 0)
		hour = 12;
	else if (dateTime.hour > 12)
		hour = dateTime.hour - 12;
	else
		hour = dateTime.hour;

	if (dateTime.minute < 10)
		dateTimeString = TString("%d/%d/%d  %d:0%d %s", dateTime.month, dateTime.day, dateTime.year, hour, dateTime.minute, pszAMPM);
	else
		dateTimeString = TString("%d/%d/%d  %d:%d %s", dateTime.month, dateTime.day, dateTime.year, hour, dateTime.minute, pszAMPM);
}
// Starts without a button sequence. Init has to set one before the first Update.
_UI::TCheatCodeChecker::TCheatCodeChecker() // FUNCTION: SHH 0x10dc2ea0
{
	m_bFailed = false;
}
// Checks the next button of the sequence. Any other menu button marks the attempt as failed.
void _UI::TCheatCodeChecker::Update() // FUNCTION: SHH 0x10dc2f00
{
	if (IsEntered())
		return;

	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(static_cast<unsigned char>(m_inputStream)))
		return;

	if (TGO::GetButton(static_cast<unsigned char>(m_dCheatStack[0]), static_cast<unsigned char>(m_inputStream), true))
	{
		m_dCheatStack.Remove(0);
	}
	else if (TGO::GetButton(COMMAND_UI_DOWN, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_UP, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_LEFT, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_RIGHT, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_SELECT, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_BACK, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_X, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
	else if (TGO::GetButton(COMMAND_UI_Y, static_cast<unsigned char>(m_inputStream), true))
	{
		m_bFailed = true;
	}
}
// Sets the input stream to watch and the sequence of menu commands to enter.
void _UI::TCheatCodeChecker::Init(int inputStream, const TArray<int> cheatStack) // FUNCTION: SHH 0x10dc30b0
{
	m_inputStream = inputStream;
	m_dCheatStack = cheatStack;
	m_dOriginalCheatStack = m_dCheatStack;
}
// Starts the sequence again from the first button.
void _UI::TCheatCodeChecker::Reset() // FUNCTION: SHH 0x10dc3120
{
	m_dCheatStack = m_dOriginalCheatStack;
	m_bFailed = false;
}
// Returns true once the whole sequence has been entered.
bool _UI::TCheatCodeChecker::IsEntered() // FUNCTION: SHH 0x10dc3150
{
	return m_dCheatStack.IsEmpty();
}
// Returns true if a wrong button was pressed since the last reset.
bool _UI::TCheatCodeChecker::IsFailed() // FUNCTION: SHH 0x10dc3170
{
	return m_bFailed;
}
// Starts with no storage device removed or selected and no new game chosen.
_UI::TUISaveGameScript::TUISaveGameScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dc3190
	: TUISilentHillScript(pMasterScript), m_bDeviceWasRemoved(false), m_bDeviceWasSelected(false), m_bSelectedNewGame(false)
{
}
// Nothing to release beyond the members.
_UI::TUISaveGameScript::~TUISaveGameScript() // FUNCTION: SHH 0x10dc31d0
{
}
// Starts with no loading or saving in progress.
void _UI::TUISaveGameScript::Init() // FUNCTION: SHH 0x10dc3200
{
	ClearSaveGameState();
}
// Passes a message of the menus or of a popup on to ParseScriptMessage. Always returns true.
bool _UI::TUISaveGameScript::Call(TIDString message) // FUNCTION: SHH 0x10dc3220
{
	ParseScriptMessage(message);
	return true;
}
// Counts down the time for which the current "loading" or "saving" popup must still stay on screen.
void _UI::TUISaveGameScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc3290
{
	DecrementPopupTimer(elapsed);
}
// Restarts the 3.5 seconds for which a loading or saving popup stays on screen at least.
void _UI::TUISaveGameScript::ResetPopupTimer() // FUNCTION: SHH 0x10dc32b0
{
	m_popupMessageTimer = POPUP_MESSAGE_DURATION;
}
// Counts the popup time down but keeps it above 0, because a popup with a time of 0 would stay open.
void _UI::TUISaveGameScript::DecrementPopupTimer(float elapsed) // FUNCTION: SHH 0x10dc32d0
{
	if (m_popupMessageTimer - elapsed > 0.0)
	{
		m_popupMessageTimer -= elapsed;
	}
}
// Marks loading or saving as finished, and ignores menu input for half a second.
void _UI::TUISaveGameScript::ClearSaveGameState() // FUNCTION: SHH 0x10dc3320
{
	m_eSaveGameState = SaveGameState_None;
	m_bDeviceWasRemoved = false;
	m_bDeviceWasSelected = false;

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);
}
// Returns true in the main menu, and false during the game.
bool _UI::TUISaveGameScript::IsShellVersion() const // FUNCTION: SHH 0x10dc3360
{
	return TManager_SilentHill::GameMode() == GAMEMODE_Shell;
}
// Starts loading again if the player has just signed in while loading was waiting for it.
void _UI::TUISaveGameScript::OnUserSignedIn() // FUNCTION: SHH 0x10dc3380
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		StartLoadGame();
	}
}
// Starts loading again if the player has just picked a storage device while loading was waiting for it.
void _UI::TUISaveGameScript::OnDeviceSelected() // FUNCTION: SHH 0x10dc33b0
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		m_bDeviceWasSelected = true;
		StartLoadGame();
	}
}
// Meant to note a storage device pulled out while loading or saving. On PC a device is never missing.
void _UI::TUISaveGameScript::OnDeviceChanged() // FUNCTION: SHH 0x10dc33e0
{
	if (m_eSaveGameState == SaveGameState_Saving)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
			m_bDeviceWasRemoved = true;
	}
	else if (m_eSaveGameState == SaveGameState_Loading)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
			m_bDeviceWasRemoved = true;
	}
}
// Offers to go on without saving if a sign-in or a device is missing while loading. On PC neither ever is.
void _UI::TUISaveGameScript::OnGuideDeactivated() // FUNCTION: SHH 0x10dc3470
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsUserSignedIn(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentUserId()))
		{
			if (IsShellVersion())
			{
				if (m_bSelectedNewGame)
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_START", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}
			else
			{
				QUEUE_POPUP_MESSAGE("IDS_SHELL_NOT_SIGNED_IN_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
			}

			ClearSaveGameState();
		}
		else if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
		{
			if (m_bDeviceWasSelected)
			{
				if (IsShellVersion())
				{
					if (m_bSelectedNewGame)
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
					else
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}
			else
			{
				if (IsShellVersion())
				{
					if (m_bSelectedNewGame)
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
					else
					{
						QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
					}
				}
				else
				{
					QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
				}
			}

			ClearSaveGameState();
		}
	}
}
// Goes on without a save file: to the difficulty screen for a new game, or else out of the save screen.
void _UI::TUISaveGameScript::OnContinueWithoutSaving() // FUNCTION: SHH 0x10dc46f0
{
	if (m_bSelectedNewGame)
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DifficultyScreen"));
		ClearSaveGameState();
	}
	else
	{
		ForceExitSaveGameScreen();
	}
}
// Starts loading again after the player has chosen to retry.
void _UI::TUISaveGameScript::OnTryToLoadAgain() // FUNCTION: SHH 0x10dc47b0
{
	ClearSaveGameState();
	StartLoadGame();
}
// Starts reading the save file and shows a popup meanwhile. The check for a removed device never fails on PC.
void _UI::TUISaveGameScript::StartLoadGame() // FUNCTION: SHH 0x10dc47d0
{
	if (m_eSaveGameState == SaveGameState_Loading)
		return;

	int currentDeviceId = Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId();

	if (currentDeviceId != -1 && !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(currentDeviceId))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();

		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_GENERIC", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "RetryLoadGame", "");
		return;
	}

	m_eSaveGameState = SaveGameState_Loading;

	if (Sessions::TSilentHillLoadSaveInterface::Instance()->LoadCurrentGame(IsShellVersion() && !m_bSelectedNewGame) != Sessions::SRC_Pending)
		return;

	if (m_eSaveGameState == SaveGameState_Loading)
		QUEUE_POPUP_MESSAGE("IDS_SHELL_ACCESSING_SAVE_GAME", -1.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "FinishLoadGame", "");
}
// Shows the "saving" popup and starts writing the save file.
void _UI::TUISaveGameScript::StartSaveGame() // FUNCTION: SHH 0x10dc4c90
{
	m_eSaveGameState = SaveGameState_Saving;

	QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVING", -1.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");

	Sessions::TSilentHillLoadSaveInterface::Instance()->SaveCurrentGame();
}
// Tells the player why loading failed, mostly with a choice. Ignores a missing file for a new game or a save.
void _UI::TUISaveGameScript::OnLoadGameFailed(int returnCode) // FUNCTION: SHH 0x10dc4ea0
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_ACCESSING_SAVE_GAME"), m_popupMessageTimer);

	if (m_bDeviceWasRemoved == true)
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (m_bDeviceWasSelected && !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (returnCode == Sessions::SRC_DeviceNotAttached || !Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}
	else if (returnCode == Sessions::SRC_ContentNotFound || returnCode == Sessions::SRC_CreateFileFailed)
	{
		if (IsShellVersion() && !m_bSelectedNewGame)
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_SAVED_GAMES_FOUND", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
		else
		{
			return;
		}
	}
	else if (returnCode == Sessions::SRC_CorruptData)
	{
		if (m_bSelectedNewGame)
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
			ClearSaveGameState();
			return;
		}
		else if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
			return;
		}
	}
	else if (returnCode == Sessions::SRC_DataSizeMismatch)
	{
		if (m_bSelectedNewGame)
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
			ClearSaveGameState();
			return;
		}
		else if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
			return;
		}
	}
	else if (returnCode == Sessions::SRC_UserNotSignedIn)
	{
		if (IsShellVersion())
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_LOADING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_NO_DEVICE_SELECTED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		}

		ClearSaveGameState();
		return;
	}

	ForceExitSaveGameScreen();
}

#include "SHV_IPersistentData.h"








































#include "SHV_ControllerRemap.h"

















































































































// Lets the loading popup close, and checks the save file for damage. For a new game or a save it then asks what
// to do, and in the main menu it only reports the damage.
void _UI::TUISaveGameScript::OnLoadGameSuccess() // FUNCTION: SHH 0x10dc6e30
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_ACCESSING_SAVE_GAME"), m_popupMessageTimer);


	if (!Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->VerifyHash())
	{
		if (m_bSelectedNewGame)
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_NEW_GAME", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "ConfirmCorruptLoad");
			ClearSaveGameState();
			return;
		}
		else if (IsShellVersion()) { QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", ""); }
		else
		{
			QUEUE_POPUP_MESSAGE("IDS_SHELL_CORRUPT_LOAD_OVERWRITE", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ConfirmCorruptLoadOverwrite", "ContinueWithoutSaving");
			ClearSaveGameState();
		}
	}
}
// Opens the difficulty screen for a new game, or the list of save slots, once the save file has been read.
void _UI::TUISaveGameScript::FinishLoadGame() // FUNCTION: SHH 0x10dc74f0
{
	if (m_eSaveGameState != SaveGameState_Loading)
		return;

	if (m_bSelectedNewGame)
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("DifficultyScreen"));
		ClearSaveGameState();


		if (TUIStartScreenScript::m_bYoungAlexUnlocked)
			Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->SetCostume(0, true); Sessions::TSilentHillLoadSaveInterface::Instance()->CopyGameDataToCostumeData();
	}
	else
	{
		GetScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("SaveGameScreen"));
		PopulateSaveGameList();
		ActivateSaveGameList();
		ActivateCorrectInputListener();
		ClearSaveGameState();
	}
}
// Tells the player that saving failed. The retry offered for a missing storage device never comes up on PC.
void _UI::TUISaveGameScript::OnSaveGameFailed(int returnCode) // FUNCTION: SHH 0x10dc7680
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_SAVING"), m_popupMessageTimer);

	if (returnCode == Sessions::SRC_DeviceNotAttached)
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else if (m_bDeviceWasRemoved == true)
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsDeviceConnected(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentDeviceId()))
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_DEVICE_REMOVED_SAVING", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "ContinueWithoutSaving", "TryToSaveAgain");
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		ClearSaveGameState();
		return;
	}
	else
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVING_FAILED", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
	}

	ForceExitSaveGameScreen();
}
// Confirms the save with a popup and refreshes the list of save slots.
void _UI::TUISaveGameScript::OnSaveGameSuccess() // FUNCTION: SHH 0x10dc7f70
{
	GetSilentHillScriptInterface()->PopupMessage_AdjustTime(TIDStringLiteral("IDS_SHELL_SAVING"), m_popupMessageTimer);

	QUEUE_POPUP_MESSAGE("IDS_SHELL_SAVE_SUCCESSFUL", 2.0f, PopupType_Automatic, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");

	PopulateSaveGameList();
	ActivateSaveGameList();
	ActivateCorrectInputListener();
	ClearSaveGameState();
}
// Gives the name of the level stored in a save slot.
void _UI::TUISaveGameScript::GetMapNameToLaunch(int slotIndex, TString& mapToLaunch) // FUNCTION: SHH 0x10dc8210
{
	TArray<TString> dSlotLevelNameList;
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotLevelNameList(dSlotLevelNameList);

	if (slotIndex < dSlotLevelNameList.Length())
		mapToLaunch = dSlotLevelNameList[slotIndex];
}
// Leaves the main menu and starts the level stored in the slot. An empty slot only shows a message.
void _UI::TUISaveGameScript::LaunchGame(int slotIndex) // FUNCTION: SHH 0x10dc82a0
{
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
	{
		QUEUE_POPUP_MESSAGE("IDS_SHELL_LOADING_EMPTY", -1.0f, PopupType_Confirmation, PopupState_Confirmed, "SaveGameScript", "SaveGameScript", "", "");
		return;
	}

	TParamsMapSet mapParams;
	TString mapToLaunch;

	GetMapNameToLaunch(slotIndex, mapToLaunch);


	GetSilentHillScriptInterface()->CallScript(TIDStringLiteral("ExitShell"), TIDStringLiteral(""));

	mapParams.pNewName = mapToLaunch.GetBufPtr();
	mapParams.nextInSequence = false;

	TGO::Map_Set(mapParams);
}
// Copies the player's progress into a slot. Returns false if it first has to ask about overwriting the slot.
bool _UI::TUISaveGameScript::CopyCurrentDataToSlot(int slotIndex, bool bVerifiedOverwrite) // FUNCTION: SHH 0x10dc8610
{
	if (!bVerifiedOverwrite && !Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
	{
		m_currentSlotIndex = slotIndex;

		QUEUE_POPUP_MESSAGE("IDS_SHELL_OVERWRITE_SESSION", -1.0f, PopupType_Decision, PopupState_Denied, "SaveGameScript", "SaveGameScript", "OverwriteConfirmed", "");
		return false;
	}

	const unsigned char* pPersistentData = TSilentHillPersistentDataManager::GetInstance()->GetPersistentData();

	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->CopyPersistentDataIntoSlotData(slotIndex, pPersistentData);

	Sessions::TSilentHillLoadSaveInterface::Instance()->CopyCostumeDataToGameData();

	return true;
}
// Makes the progress stored in a slot the current one, with its button settings. Returns false if it is empty.
bool _UI::TUISaveGameScript::CopySlotToCurrentData(int slotIndex) // FUNCTION: SHH 0x10dc88b0
{
	if (Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->IsSlotEmpty(slotIndex))
		return false;

	const unsigned char* pSlotData = Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotData(slotIndex);

	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->ResetAllCommandsToDefault();

	TSilentHillPersistentDataManager::GetInstance()->CopySaveGameDataIntoPersistentData(pSlotData);
	TSilentHillPersistentDataManager::GetInstance()->DistributePersistentData();

	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->UpdateManager();

	return true;
}
// Collects the text items for the mission names in the list of save slots.
void _UI::TUISaveGameScript::GetSaveGameScreenItemList(TArray<TUITextScreenItem*>& dSaveGameScreenItemList) // FUNCTION: SHH 0x10dc8940
{
	TUIScreenItem* pList = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetScreenItem("SaveSlotList"));
	if (pList)
	{
		TArray<TUIScreenItem*> dChildren;
		pList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUITextScreenItem* pTextItem = rtti_cast<TUITextScreenItem>(dChildren[i]);
			if (pTextItem)
				dSaveGameScreenItemList.Add(pTextItem);
		}
	}
}
// Collects the text items for the dates and times in the list of save slots.
void _UI::TUISaveGameScript::GetDateAndTimeScreenItemList(TArray<TUINonLocalizedTextScreenItem*>& dDateAndTimeScreenItemList) // FUNCTION: SHH 0x10dc8a80
{
	TUIScreenItem* pList = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetScreenItem("DateAndTimeList"));
	if (pList)
	{
		TArray<TUIScreenItem*> dChildren;
		pList->GetChildren(dChildren, false);
		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TUINonLocalizedTextScreenItem* pTextItem = rtti_cast<TUINonLocalizedTextScreenItem>(dChildren[i]);
			if (pTextItem)
				dDateAndTimeScreenItemList.Add(pTextItem);
		}
	}
}
// Writes the mission name and the time of saving of each slot into the list.
void _UI::TUISaveGameScript::PopulateSaveGameList() // FUNCTION: SHH 0x10dc8bc0
{
	TIDString textTag;
	TArray<TString> dSlotLevelNameList;
	TArray<TUITextScreenItem *> dSaveGameScreenItemList;
	TArray<TUINonLocalizedTextScreenItem *> dDateAndTimeScreenItemList;

	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotLevelNameList(dSlotLevelNameList);
	GetSaveGameScreenItemList(dSaveGameScreenItemList);
	GetDateAndTimeScreenItemList(dDateAndTimeScreenItemList);

	for (int i = 0; i < dSaveGameScreenItemList.Length(); ++i)
	{
		if (dSlotLevelNameList.Length() <= i)
			continue;

		GetTextTagNameFromLevelName(textTag, dSlotLevelNameList[i]);
		dSaveGameScreenItemList[i]->SetText(textTag);

		Sessions::TSessionDateTime lastSaveTime;
		TString lastSaveTimeString;
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotSaveTime(i, lastSaveTime);
		ConvertDateTimeToString(lastSaveTime, lastSaveTimeString);

		if (dDateAndTimeScreenItemList.Length() <= i)
			continue;

		dDateAndTimeScreenItemList[i]->SetNonLocalizedText(lastSaveTimeString);
	}
}
// Plays the controller that shows the list of save slots.
void _UI::TUISaveGameScript::ActivateSaveGameList() // FUNCTION: SHH 0x10dc8ea0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController("ActivateSaveSlotList"));
	if (pController)
		pController->Trigger(0);
}
// Puts the menu selection on the slot that was saved last.
void _UI::TUISaveGameScript::ActivateCorrectInputListener() // FUNCTION: SHH 0x10dc8f60
{
	int currentSlotIndex = Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetCurrentSlotIndex();
	TIDString inputListenerName;

	switch (currentSlotIndex)
	{
	case 0: inputListenerName = TIDStringLiteral("FirstSlotListenerOn"); break;
	case 1: inputListenerName = TIDStringLiteral("SecondSlotListenerOn"); break;
	case 2: inputListenerName = TIDStringLiteral("ThirdSlotListenerOn"); break;
	case 3: inputListenerName = TIDStringLiteral("FourthSlotListenerOn"); break;
	case 4: inputListenerName = TIDStringLiteral("FifthSlotListenerOn");
	}

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController(inputListenerName));

	if (pController)
		pController->Trigger(NULL);
}
// Leaves the save screen. If it is not open, unfreezes the game and ends the save prompt instead.
void _UI::TUISaveGameScript::ForceExitSaveGameScreen() // FUNCTION: SHH 0x10dc91f0
{
	if (GetSilentHillScriptInterface()->IsScreenActive(TIDStringLiteral("SaveGameScreen")))
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController(TIDStringLiteral("LeaveSaveGameScreen")));
		if (pController)
			pController->Trigger(0);
	}
	else
	{
		if (!IsShellVersion())
			TGO::ResumeFreezeState();
		ParseScriptMessage(TIDStringLiteral("LeaveSaveGameScreen"));
	}
	ClearSaveGameState();
}
// Runs a message of the save menus or of a popup answer, such as saving to a slot or starting a slot.
void _UI::TUISaveGameScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10dc93a0
{
	if (scriptMessage == TIDStringLiteral("StartLoadGame"))
	{
		m_bSelectedNewGame = false;
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("StartNewGame"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->ResetCurrentDeviceId();
		m_bSelectedNewGame = true;
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("SaveLoadEnterOSUI"))
	{
	}
	else if (scriptMessage == TIDStringLiteral("SaveLoadExitOSUI"))
	{
	}
	else if (scriptMessage == TIDStringLiteral("StartScreenSignInAgain"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->StartScreenSignIn();
		Sessions::TSilentHillLoadSaveInterface::Instance()->ForceUserSignIn();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerSignedOut"))
	{
		TParamsMapSet params;
		params.pNewName = "shell";
		params.nextInSequence = false;
		TGO::ResumeFreezeState();
		TGO::Map_Set(params);
	}
	else if (scriptMessage == TIDStringLiteral("RetryLoadGame"))
	{
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("ConfirmCorruptLoad"))
	{
		ForceExitSaveGameScreen();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("ConfirmCorruptLoadOverwrite"))
	{
		Sessions::TSilentHillLoadSaveInterface::Instance()->DestroyCurrentGame();
		m_eSaveGameState = SaveGameState_Loading;
		FinishLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerWantedToSave"))
	{
		StartLoadGame();
		return;
	}
	else if (scriptMessage == TIDStringLiteral("PlayerDidntWantToSave"))
	{
		TGO::ResumeFreezeState();
		ParseScriptMessage(TIDStringLiteral("LeaveSaveGameScreen"));
		return;
	}
	else if (scriptMessage == TIDStringLiteral("LeaveSaveGameScreen"))
	{
		if (ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt)
		{
			ISilentHillTriggerSavePrompt::m_sCurrentTriggerSavePrompt->FinishSavePrompt();
		}
	}

	if (scriptMessage == TIDStringLiteral("SaveFirstSlot"))
	{
		if (CopyCurrentDataToSlot(0, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveSecondSlot"))
	{
		if (CopyCurrentDataToSlot(1, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveThirdSlot"))
	{
		if (CopyCurrentDataToSlot(2, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveFourthSlot"))
	{
		if (CopyCurrentDataToSlot(3, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("SaveFifthSlot"))
	{
		if (CopyCurrentDataToSlot(4, false))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFirstSlot"))
	{
		CopySlotToCurrentData(0);
		LaunchGame(0);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchSecondSlot"))
	{
		CopySlotToCurrentData(1);
		LaunchGame(1);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchThirdSlot"))
	{
		CopySlotToCurrentData(2);
		LaunchGame(2);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFourthSlot"))
	{
		CopySlotToCurrentData(3);
		LaunchGame(3);
	}
	else if (scriptMessage == TIDStringLiteral("LaunchFifthSlot"))
	{
		CopySlotToCurrentData(4);
		LaunchGame(4);
	}
	else if (scriptMessage == TIDStringLiteral("OverwriteConfirmed"))
	{
		if (CopyCurrentDataToSlot(m_currentSlotIndex, true))
		{
			StartSaveGame();
		}
	}
	else if (scriptMessage == TIDStringLiteral("FinishLoadGame"))
	{
		FinishLoadGame();
	}
	else if (scriptMessage == TIDStringLiteral("ContinueWithoutSaving"))
	{
		OnContinueWithoutSaving();
	}
	else if (scriptMessage == TIDStringLiteral("TryToSaveAgain"))
	{
		OnTryToLoadAgain();
	}
}
// Starts enabled and with attract mode off.
_UI::TUIStartScreenScript::TUIStartScreenScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dcac10
	: TUISilentHillScript(pMasterScript), m_bDisabled(false), m_bAttractActive(false)
{
}
// Nothing to release beyond the members.
_UI::TUIStartScreenScript::~TUIStartScreenScript() // FUNCTION: SHH 0x10dcac90
{
}
// Sets the 30 seconds until attract mode and the cheat code for all four input streams.
void _UI::TUIStartScreenScript::Init() // FUNCTION: SHH 0x10dcad10
{
	m_attractCountdown = ATTRACT_MODE_COUNTDOWN;

	TArray<int> dCheatCode;
	dCheatCode.Add(40);
	dCheatCode.Add(40);
	dCheatCode.Add(41);
	dCheatCode.Add(41);
	dCheatCode.Add(38);
	dCheatCode.Add(39);
	dCheatCode.Add(38);
	dCheatCode.Add(39);

	for (int i = 0; i < 4; ++i)
		m_cheatCodeChecker[i].Init(i, dCheatCode);
}
// Makes the splash screen react to buttons again, or notes that attract mode is over. Always returns true.
bool _UI::TUIStartScreenScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10dcae50
{
	if (scriptMessage == TIDStringLiteral("ResetSplashScreen"))
	{
		m_bDisabled = false;
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("EndAttractMode"))
	{
		m_bAttractActive = false;
		m_attractCountdown = ATTRACT_MODE_COUNTDOWN;
		return true;
	}
	return true;
}
// Starts attract mode, which cannot be ended in the first two seconds.
void _UI::TUIStartScreenScript::StartAttractMode() // FUNCTION: SHH 0x10dcb030
{
	m_bAttractActive = true;
	m_timeUntilCanEndAttract = TIME_UNTIL_CAN_END_ATTRACT;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("StartAttractMode"));
	if (pController)
		pController->Trigger(0);
}
// Ends attract mode and restarts the 30 seconds until the next one.
void _UI::TUIStartScreenScript::EndAttractMode() // FUNCTION: SHH 0x10dcb100
{
	m_bAttractActive = false;
	m_attractCountdown = ATTRACT_MODE_COUNTDOWN;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("EndAttractMode"));
	if (pController)
		pController->Trigger(0);
}
// Runs the splash screen: key press, cheat code and timed attract mode. A click or pad button hangs the game.
void _UI::TUIStartScreenScript::Tick(float elapsed) // FUNCTION: SHH 0x10dcb1d0
{
	if (!GetSilentHillScriptInterface()->IsScreenActive(TIDStringLiteral("SplashScreen")))
		return;
	if (m_bDisabled)
		return;

	if (m_bAttractActive)
	{
		m_timeUntilCanEndAttract -= elapsed;
		if (m_timeUntilCanEndAttract < 0.0)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyKeyboardKeyDown() ||
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyMouseButtonDown() ||
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerButtonDown())
			{
				EndAttractMode();
				return;
			}
		}
		return;
	}

	m_attractCountdown -= elapsed;
	if (m_attractCountdown < 0.0)
	{
		StartAttractMode();
		return;
	}

	for (int i = 0; i < 4; ++i)
	{
		if (!m_bYoungAlexUnlocked)
		{
			m_cheatCodeChecker[i].Update();
			if (m_cheatCodeChecker[i].IsFailed())
			{
				m_cheatCodeChecker[i].Reset();
			}
			else if (m_cheatCodeChecker[i].IsEntered())
			{
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"))->GetController("Select_Sound"));
				if (pController)
					pController->Trigger(0);
				m_bYoungAlexUnlocked = true;
			}
		}
	}

	for (int i = 0; i < 4; ++i)
	{
		if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive(i))
			continue;

		if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyKeyboardKeyDown() ||
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyMouseButtonDown() ||
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerButtonDown())
		{
			unsigned char devIdx = 0;
			unsigned char binding = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetKeyboardKeyDown(devIdx);
			if (binding == 0xcb || binding == 0xcd || binding == 0xc8 || binding == 0xd0)
				continue;

			if (IStandard->base.pIF->pStaticParams->SpecialDemoMode != 0)
			{
				if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 1 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 2)
				{
					TGO::Map_Set(TParamsMapSet("M01_Nightmare", -1));
					return;
				}
				else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 5)
				{
					TGO::Map_Set(TParamsMapSet("M05_Hotel", -1));
					return;
				}
			}

			if (!Sessions::TSilentHillLoadSaveInterface::Instance()->IsUserSignedIn(i))
			{
				Sessions::TSilentHillLoadSaveInterface::Instance()->StartScreenSignIn();
				Sessions::TSilentHillLoadSaveInterface::Instance()->ForceUserSignIn();
			}

			Sessions::TSilentHillLoadSaveInterface::Instance()->SetUserAsCurrent(i);

			TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("SwitchToStartScreen"));
			if (pController)
				pController->Trigger(0);

			m_bDisabled = true;
			break;
		}
	}
}

#include "StdDynArray.hpp"

namespace _UI { struct TUINonLocalizedTextScreenItem; }















// FUNCTION: SHH 0x10dce250 ??1?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10dce340 ?OnHeapSwitch@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce380 ?OnHeapReset@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce440 ?Add@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEHABQAUTUINonLocalizedTextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10dce5e0 ?At@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEAAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dce6d0 ?Expand@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10dce770 ?MoveToNewBuffer@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10dce820 ?SetAllocLength@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dce9d0 ?Allocate@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@CAPAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dcea20 ?Erase@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXPAPAUTUINonLocalizedTextScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x10dce5a0 ??_G?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce030 ??_GTUISaveGameScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce1b0 ??_GTUIStartScreenScript@_UI@@UAEPAXI@Z
// GLOBAL: SHH 0x11deb89f
bool _UI::TUIStartScreenScript::m_bYoungAlexUnlocked = false;
// FUNCTION: SHH 0x10dce1f0 ??1TCheatCodeChecker@_UI@@QAE@XZ