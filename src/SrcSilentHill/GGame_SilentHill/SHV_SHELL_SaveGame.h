#ifndef SHV_SHELL_SAVEGAME_H
#define SHV_SHELL_SAVEGAME_H

#include "SHV_UIScript.h"

namespace _UI { struct TUINonLocalizedTextScreenItem; }
namespace _UI { struct TUISilentHillScriptInterface; }
namespace _UI { struct TUITextScreenItem; }
struct TIDString;
struct TString;
struct TTypeInfoPrim;

namespace _UI
{
enum ESaveGameState
{
	SaveGameState_None = 0,
	SaveGameState_Saving = 1,
	SaveGameState_Loading = 2,
	SaveGameState_Count = 3,
};

struct TCheatCodeChecker
{
	TCheatCodeChecker();
	void Update();
	void Init(int inputStream, const TArray<int> cheatStack);
	void Reset();
	bool IsEntered();
	bool IsFailed();

private:
	TArray<int> m_dCheatStack;
	TArray<int> m_dOriginalCheatStack;
	int m_inputStream;
	bool m_bFailed;
};

struct TUISaveGameScript : public TUISilentHillScript
{
	TUISaveGameScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUISaveGameScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("SaveGameScript"); } // FUNCTION: SHH 0x10dcdef0
	// FUNCTION: SHH 0x10dcdf30
	// FUNCTION: SHH 0x10dcdf60
	// FUNCTION: SHH 0x10dcdfe0
	// FUNCTION: SHH 0x10dce010
	RTTI_DECLARE(TUISaveGameScript, TUISilentHillScript)
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
	void StartLoadGame();
	void StartSaveGame();
	void OnUserSignedIn();
	void OnDeviceSelected();
	void OnDeviceChanged();
	void OnGuideDeactivated();
	void OnLoadGameSuccess();
	void OnSaveGameSuccess();
	void OnSaveGameFailed(int returnCode);
	void OnLoadGameFailed(int returnCode);
	void OnContinueWithoutSaving();
	void OnTryToLoadAgain();
	void ForceExitSaveGameScreen();
protected:
	void ResetPopupTimer();
	void DecrementPopupTimer(float elapsed);
	void ClearSaveGameState();
	void FinishLoadGame();
	void ParseScriptMessage(TIDString);
	void GetMapNameToLaunch(int slotIndex, TString& mapToLaunch);
	void LaunchGame(int slotIndex);
	void PopulateSaveGameList();
	void ActivateSaveGameList();
	void ActivateCorrectInputListener();
	void GetSaveGameScreenItemList(TArray<TUITextScreenItem *>& dSaveGameScreenItemList);
	void GetDateAndTimeScreenItemList(TArray<TUINonLocalizedTextScreenItem *>& dDateAndTimeScreenItemList);
	bool CopyCurrentDataToSlot(int slotIndex, bool bVerifiedOverwrite);
	bool CopySlotToCurrentData(int slotIndex);
	bool IsShellVersion() const;
private:
	ESaveGameState m_eSaveGameState;
	float m_popupMessageTimer;
	int m_currentSlotIndex;
	bool m_bDeviceWasRemoved;
	bool m_bDeviceWasSelected;
	bool m_bSelectedNewGame;
};

struct TUIStartScreenScript : public TUISilentHillScript
{
	static bool m_bYoungAlexUnlocked;

	TUIStartScreenScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIStartScreenScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("StartScreenScript"); } // FUNCTION: SHH 0x10dce070
	// FUNCTION: SHH 0x10dce0b0
	// FUNCTION: SHH 0x10dce0e0
	// FUNCTION: SHH 0x10dce160
	// FUNCTION: SHH 0x10dce190
	RTTI_DECLARE(TUIStartScreenScript, TUISilentHillScript)
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);

protected:
	void StartAttractMode();
	void EndAttractMode();

private:
	TCheatCodeChecker m_cheatCodeChecker[4];
	float m_attractCountdown;
	float m_timeUntilCanEndAttract;
	bool m_bDisabled;
	bool m_bAttractActive;
};

}

#endif
