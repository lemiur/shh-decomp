#include "SHV_SHELL_SaveGame.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../Slayer/StdOS/StdGlobalSessionStorage.h"
#include "SHV_Main.h"
namespace
{
	const float POPUP_MESSAGE_DURATION = 3.5f;
	const float ATTRACT_MODE_COUNTDOWN = 30.0f;
	const float TIME_UNTIL_CAN_END_ATTRACT = 2.0f;
}
// include: c:\slayer\PC\Slayer\StdOs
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

















































































void _UI::TCheatCodeChecker::Update() // STUB: SHH 0x10dc2f00
{
	// statement


	// statement


	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

}












































































_UI::TCheatCodeChecker::TCheatCodeChecker() // FUNCTION: SHH 0x10dc2ea0
{
	m_bFailed = false;
}








bool _UI::TUISaveGameScript::IsShellVersion() const // FUNCTION: SHH 0x10dc3360
{
	return TManager_SilentHill::GameMode() == GAMEMODE_Shell;
}



































void _UI::TCheatCodeChecker::Init(int inputStream, const TArray<int> cheatStack) // FUNCTION: SHH 0x10dc30b0
{
	m_inputStream = inputStream;
	m_dCheatStack = cheatStack;
	m_dOriginalCheatStack = m_dCheatStack;
}

void _UI::TCheatCodeChecker::Reset() // FUNCTION: SHH 0x10dc3120
{
	m_dCheatStack = m_dOriginalCheatStack;
	m_bFailed = false;
}

bool _UI::TCheatCodeChecker::IsEntered() // FUNCTION: SHH 0x10dc3150
{
	return m_dCheatStack.IsEmpty();
}

bool _UI::TCheatCodeChecker::IsFailed() // FUNCTION: SHH 0x10dc3170
{
	return m_bFailed;
}







_UI::TUISaveGameScript::TUISaveGameScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dc3190
	: TUISilentHillScript(pMasterScript), m_bDeviceWasRemoved(false), m_bDeviceWasSelected(false), m_bSelectedNewGame(false)
{
}

_UI::TUISaveGameScript::~TUISaveGameScript() // FUNCTION: SHH 0x10dc31d0
{
}


void _UI::TUISaveGameScript::Init() // FUNCTION: SHH 0x10dc3200
{
	ClearSaveGameState();
}


bool _UI::TUISaveGameScript::Call(TIDString message) // FUNCTION: SHH 0x10dc3220
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUISaveGameScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc3290
{
	DecrementPopupTimer(elapsed);
}









void _UI::TUISaveGameScript::ResetPopupTimer() // FUNCTION: SHH 0x10dc32b0
{
	m_popupMessageTimer = POPUP_MESSAGE_DURATION;
}
void _UI::TUISaveGameScript::DecrementPopupTimer(float elapsed) // FUNCTION: SHH 0x10dc32d0
{
	if (m_popupMessageTimer - elapsed > 0.0)
	{
		m_popupMessageTimer -= elapsed;
	}
}

void _UI::TUISaveGameScript::ClearSaveGameState() // FUNCTION: SHH 0x10dc3320
{
	m_eSaveGameState = SaveGameState_None;
	m_bDeviceWasRemoved = false;
	m_bDeviceWasSelected = false;

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);
}







void _UI::TUISaveGameScript::OnUserSignedIn() // FUNCTION: SHH 0x10dc3380
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		StartLoadGame();
	}
}

void _UI::TUISaveGameScript::OnDeviceSelected() // FUNCTION: SHH 0x10dc33b0
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		m_bDeviceWasSelected = true;
		StartLoadGame();
	}
}















































void _UI::TUISaveGameScript::StartSaveGame() // STUB: SHH 0x10dc4c90
{
	// statement

	// statement

	// statement
}













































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

void _UI::TUISaveGameScript::OnTryToLoadAgain() // FUNCTION: SHH 0x10dc47b0
{
	ClearSaveGameState();
	StartLoadGame();
}
















































void _UI::TUISaveGameScript::OnLoadGameSuccess() // STUB: SHH 0x10dc6e30
{
	// statement


	// statement

	// statement

	// statement

	// statement

	// statement


	// statement



}

void _UI::TUISaveGameScript::FinishLoadGame() // STUB: SHH 0x10dc74f0
{
	// statement


	// statement

	// statement
	// statement


	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

}

void _UI::TUISaveGameScript::OnSaveGameFailed(int returnCode) // STUB: SHH 0x10dc7680
{
	// statement

	// statement

	// statement

	// statement


	// statement



	// statement


	// statement

	// statement

	// statement




	// statement


	// statement
}

void _UI::TUISaveGameScript::OnSaveGameSuccess() // STUB: SHH 0x10dc7f70
{
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
}
#include "SHV_TSilentHillLoadSaveInterface.h"
void _UI::TUISaveGameScript::GetMapNameToLaunch(int slotIndex, TString& mapToLaunch) // FUNCTION: SHH 0x10dc8210
{
	TArray<TString> dSlotLevelNameList;
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetGameData()->GetSlotLevelNameList(dSlotLevelNameList);

	if (slotIndex < dSlotLevelNameList.Length())
		mapToLaunch = dSlotLevelNameList[slotIndex];
}
#include "SHV_IPersistentData.h"
void _UI::TUISaveGameScript::LaunchGame(int slotIndex) // STUB: SHH 0x10dc82a0
{
	// statement

	// statement




	// statement

	// statement


	// statement




	// statement
}

bool _UI::TUISaveGameScript::CopyCurrentDataToSlot(int slotIndex, bool bVerifiedOverwrite) // STUB: SHH 0x10dc8610
{
	// statement



	// statement
	// statement


	// statement

	// statement

	// statement

	return false;
}
#include "SHV_ControllerRemap.h"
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







































void _UI::TUISaveGameScript::PopulateSaveGameList() // STUB: SHH 0x10dc8bc0
{
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement

	// statement

	// statement


	// statement
	// statement


	// statement
	// statement
	// statement

	// statement
	// statement

	// statement
	// statement
}









void _UI::TUISaveGameScript::ActivateCorrectInputListener() // STUB: SHH 0x10dc8f60
{
	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement


	// statement

	// statement
	// statement
}























void _UI::TUISaveGameScript::ParseScriptMessage(TIDString) // STUB: SHH 0x10dc93a0
{
	// statement


	// statement
	// statement

	// statement


	// statement
	// statement

	// statement



















































	// statement









	// statement

	// statement
	// statement


	// statement


	// statement
	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement


	// statement

	// statement
	// statement

	// statement



	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement
	// statement









	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement


}




















































































































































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

void _UI::TUISaveGameScript::ActivateSaveGameList() // FUNCTION: SHH 0x10dc8ea0
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SaveGameScreen"))->GetController("ActivateSaveSlotList"));
	if (pController)
		pController->Trigger(0);
}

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

_UI::TUIStartScreenScript::TUIStartScreenScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dcac10
	: TUISilentHillScript(pMasterScript), m_bDisabled(false), m_bAttractActive(false)
{
}

_UI::TUIStartScreenScript::~TUIStartScreenScript() // FUNCTION: SHH 0x10dcac90
{
}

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

void _UI::TUIStartScreenScript::StartAttractMode() // FUNCTION: SHH 0x10dcb030
{
	m_bAttractActive = true;
	m_timeUntilCanEndAttract = TIME_UNTIL_CAN_END_ATTRACT;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("StartAttractMode"));
	if (pController)
		pController->Trigger(0);
}

void _UI::TUIStartScreenScript::EndAttractMode() // FUNCTION: SHH 0x10dcb100
{
	m_bAttractActive = false;
	m_attractCountdown = ATTRACT_MODE_COUNTDOWN;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("SplashScreen"))->GetController("EndAttractMode"));
	if (pController)
		pController->Trigger(0);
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

template TArray<_UI::TUINonLocalizedTextScreenItem*>::~TArray();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUINonLocalizedTextScreenItem*>::Add(_UI::TUINonLocalizedTextScreenItem* const&);
template _UI::TUINonLocalizedTextScreenItem*& TArray<_UI::TUINonLocalizedTextScreenItem*>::At(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::SetAllocLength(int);
template _UI::TUINonLocalizedTextScreenItem** TArray<_UI::TUINonLocalizedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Erase(_UI::TUINonLocalizedTextScreenItem**, _UI::TUINonLocalizedTextScreenItem**);
// FUNCTION: SHH 0x10dce5a0 ??_G?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dce030 ??_GTUISaveGameScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce1b0 ??_GTUIStartScreenScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce1f0 ??1TCheatCodeChecker@_UI@@QAE@XZ
