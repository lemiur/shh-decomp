#ifndef SHV_UISCRIPT_H
#define SHV_UISCRIPT_H
#include "SHV_CharClassNames.h"
#include "../../SrcCore/GCore/UIScript.h"

struct TPopupMessageData;
struct TDialogueTreeUIData;
struct TRGBA;
struct TUIHelpButtonData;

namespace localization { struct TText; }

namespace _UI
{
struct TUISilentHillScriptInterface;

struct TUISilentHillScript : public TUIScript
{
	TUISilentHillScript(TUISilentHillScriptInterface* pScriptInterface);
	// FUNCTION: SHH 0x10d8bf10
	// FUNCTION: SHH 0x10d8bf40
	// FUNCTION: SHH 0x10d8bfc0
	// FUNCTION: SHH 0x10d8bff0
	RTTI_DECLARE(TUISilentHillScript, TUIScript)
	virtual ~TUISilentHillScript() {} // FUNCTION: SHH 0x10d8bee0
	TUISilentHillScriptInterface* GetSilentHillScriptInterface() const;
};

struct TUISilentHillScriptInterface : public TUIScriptInterface
{
	TUISilentHillScriptInterface(IUIManager* pManager);
	virtual ~TUISilentHillScriptInterface();
	// FUNCTION: SHH 0x10dd5c60
	// FUNCTION: SHH 0x10dd5c90
	// FUNCTION: SHH 0x10dd5d10
	// FUNCTION: SHH 0x10dd5d40
	RTTI_DECLARE(TUISilentHillScriptInterface, TUIScriptInterface)
	virtual void ReceiveEvent(int eEventType);
	virtual void SerializePersistentData(TArchive& archive);
	virtual bool CallScript(TIDString scriptName, TIDString scriptMessage);
	virtual void CleanupLevelData();
	bool IsHUDActive() const;
	TUISilentHillScript* GetSilentHillScript(TIDString scriptName) const;
	void Death_TriggerScreen();
	void Death_UnTriggerScreen();
	void PopupMessage_Queue(const TPopupMessageData& popupData, bool bForceAsCurrent);
	void PopupMessage_Remove(TIDString);
	void PopupMessage_AdjustTime(TIDString, float);
	void PopupMessage_ClearAll();
	bool PopupMessage_IsActive();
	bool PopupMessage_IsCurrent(TIDString);
	bool PopupMessage_IsInQueue(TIDString);
	void PopupMessage_ForceRender();
	void HealthBar_Activate(float activeTime);
	void HealthBar_Deactivate();
	void HealthBar_IncreaseMax();
	void CombatWheel_Activate();
	void CombatWheel_DisableWheel(bool bDisabled);
	bool CombatWheel_IsActive();
	bool CombatWheel_IsDisabled();
	void QuickInventory_Activate();
	void QuickInventory_DisableWheel(bool bDisabled);
	bool QuickInventory_IsActive();
	bool QuickInventory_IsDisabled();
	void Subtitle_Queue(localization::TText, localization::TText, int, float);
	bool Subtitle_IsActive();
	void Subtitle_ForceTick(float elapsed);
	void Subtitle_ClearAll();
	void Subtitle_ForceRender();
	void StrugglePrompt_Activate(int struggleType);
	void StrugglePrompt_Deactivate();
	bool StrugglePrompt_IsActive();
	void TextMessage_Queue(TIDString, TIDString, float, unsigned int, unsigned int, bool);
	void TextMessage_Remove(TIDString);
	bool TextMessage_IsActive();
	bool TextMessage_IsCurrent(TIDString);
	bool TextMessage_IsInQueue(TIDString);
	void DialogueTree_Activate();
	void DialogueTree_Deactivate();
	void DialogueTree_ActivateResponseList(const TArray<TDialogueTreeUIData>& dResponeList);
	void DialogueTree_DeactivateResponseList();
	void DialogueTree_AnimateResponse(int eCommand);
	void Inspection_Activate(int entityID, bool bPauseGame);
	void Inspection_Deactivate();
	bool Inspection_IsActive();
	void Reticule_SetColor(const TRGBA& color);
	bool Reticule_IsActive();
	void Reticule_Enable();
	void Reticule_Disable();
	void MapScreen_Activate();
	void JournalIcon_Activate();
	void JournalScreen_Activate();
	void ObjectiveIcon_Activate();
	void ObjectiveList_Activate();
	void ObjectiveList_Deactivate();
	bool ObjectiveList_IsActive();
	void HelpButton_Activate(TArray<TUIHelpButtonData>& dButtonList);
	void HelpButton_Deactivate(int numberOfButtons);
	void SaveGame_StartLoadGame();
	void SaveGame_OnUserSignedIn();
	void SaveGame_OnDeviceSelected();
	void SaveGame_OnDeviceChanged();
	void SaveGame_OnGuideDeactivated();
	void SaveGame_LoadGameSuccess();
	void SaveGame_LoadGameFailed(int returnCode);
	void SaveGame_SaveGameSuccess();
	void SaveGame_SaveGameFailed(int returnCode);
	void SelectionAnimation_Disable(bool bDisable);
	void PauseIndicator_Enable();
	void PauseIndicator_Disable();
	void AmmoCount_TurnOffInstantly();
protected:
	virtual void CreateScripts();
	virtual void PreCacheEvent();
	virtual void InitEvent();
	virtual void InitInLevelEvent();
	virtual void TickEvent();
	virtual void RenderEvent();
	bool IsControllerRemovedPopupActive();
	bool IsControllerInserted(int inputStream);
	void PollForController();
	void UpdateFocusAnimationTarget(TIDString);
	bool m_bControllerRemovalFrozeGame;
};

struct TUISilentHillLoadingScreenScriptInterface : public TUIScriptInterface
{
	TUISilentHillLoadingScreenScriptInterface(IUIManager* pManager);
	virtual ~TUISilentHillLoadingScreenScriptInterface();
	// FUNCTION: SHH 0x10dd5da0
	// FUNCTION: SHH 0x10dd5dd0
	// FUNCTION: SHH 0x10dd5e50
	// FUNCTION: SHH 0x10dd5e80
	RTTI_DECLARE(TUISilentHillLoadingScreenScriptInterface, TUIScriptInterface)
	virtual void ReceiveEvent(int eEventType);
	virtual bool CallScript(TIDString scriptName, TIDString scriptMessage);
	bool LoadingScreen_IsTitleScreenLoading();
private:
	// FUNCTION: SHH 0x10dd5ea0
	virtual float GetElapsedTime() const { return 0.04f; }
	virtual void CreateScripts();
};

}

#endif
