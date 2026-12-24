#ifndef SHV_SHELL_ONSCREENTEXT_H
#define SHV_SHELL_ONSCREENTEXT_H

#include "SHV_UIScript.h"

namespace _UI { struct TResponseData; }
namespace _UI { struct TSubtitleData; }
namespace _UI { struct TTextMessageData; }
namespace _UI { struct TUIController; }
namespace _UI { struct TUIControllerMovementTimer; }
namespace _UI { struct TUIControllerTextureSwitcher; }
namespace _UI { struct TUINonLocalizedTextScreenItem; }
namespace _UI { struct TUIScreenItem; }
namespace _UI { struct TUIScriptInterface; }
namespace _UI { struct TUISilentHillScriptInterface; }
namespace _UI { struct TUITextScreenItem; }
namespace _UI { struct TUITextureScreenItem; }
namespace _UI { struct TUIWordWrappedTextScreenItem; }
namespace localization { struct TText; }
struct IWeapon;
struct TDialogueTreeUIData;
struct TInspectItem;
struct TTypeInfoPrim;
struct TUIHelpButtonData;

#include "StdIDString.hpp"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
enum TextMessageLocation
{
	TML_Middle,
	TML_Bottom,
	TML_Count
};
namespace _UI
{
struct TUISilentHillScriptInterface;
struct TSubtitleData
{
	TSubtitleData();
	localization::TText speakerTag;
	localization::TText dialogueTag;
	float timeToDisplay;
	float elapsedDisplay;
	int soundHandle;
};
struct TTextMessageData
{
	TTextMessageData();
	TIDString textTag;
	TIDString colorName;
	float timeToDisplay;
	float elapsedDisplay;
	TextMessageLocation eLocation;
	UIJustification eJustification;
};
enum ESelectionAnimationState
{
	SelectionAnimation_Flicker = 0,
	SelectionAnimation_Blur = 1,
	SelectionAnimation_Count = 2,
};
struct TResponseData
{
	TResponseData(TUISilentHillScriptInterface* pScriptInterface, TIDString, TIDString, TIDString, TIDString, int);
	TUISilentHillScriptInterface* GetScriptInterface();
	TUITextScreenItem* GetResponseText();
	TUISilentHillScriptInterface* m_pScriptInterface;
	TUIScreenItem* m_pContainer;
	TUIController* m_pActivateController;
	TUIController* m_pDeactivateController;
	TUIController* m_pAnimateController;
	bool m_bActive;
	int m_eCommand;
};
inline TSubtitleData::TSubtitleData() // FUNCTION: SHH 0x10da7fe0
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), soundHandle(0)
{
}




























// Starts a message in the middle of the screen without a time limit, so it stays until it is removed. The
// justification is not set.
inline TTextMessageData::TTextMessageData() // FUNCTION: SHH 0x10da8250
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), eLocation(TML_Middle)
{
}
// Links a weapon name to the HUD icon for its ammunition.
struct TUIAmmoCountData
{
	TUIAmmoCountData() : weaponName(0) {} // FUNCTION: SHH 0x10da85f0
	const char* weaponName;
	TIDString screenItemName;
};
// Queues lines of dialogue and shows them on the HUD one after the other, with the speaker's name.
struct TUISubtitleScript : public TUISilentHillScript
{
	TUISubtitleScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUISubtitleScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("SubtitleScript"); } // FUNCTION: SHH 0x10da7e60
	RTTI_DECLARE(TUISubtitleScript, TUISilentHillScript) // FUNCTION: SHH 0x10da7ea0 // FUNCTION: SHH 0x10da7ed0 // FUNCTION: SHH 0x10da7f50 // FUNCTION: SHH 0x10da7f80
	virtual void Tick(float elapsed);
	void QueueSubtitle(localization::TText, localization::TText, int, float);
	bool IsSubtitleActive() const;
	void ForceTick(float elapsed);
	void ForceRender();
	virtual void CleanupLevelData();
protected:
	void StartSubtitle();
	void EndSubtitle();
	void ActivateSubtitleScreenItem();
	void DeactivateSubtitleScreenItem();
	TSubtitleData* GetCurrentSubtitle() const;
	TUITextScreenItem* GetSpeakerTextScreenItem() const;
	TUIWordWrappedTextScreenItem* GetDialogueTextScreenItem() const;
	TUIScreenItem* GetSubtitleContainer() const;
	TUIScreenItem* GetSpeakerContainer() const;
	TUIController* GetSubtitleTurnOnController() const;
	TUIController* GetSubtitleTurnOffController() const;
private:
	TArray<TSubtitleData *> m_dSubtitleDataList;
	TSubtitleData* m_pCurrentSubtitle;
	float m_cooldownBetweenSubtitles;
	bool m_bSubtitleScreenItemActive;
};
// Queues short messages for the player, such as pickup texts, and shows them on the HUD one at a time.
struct TUITextMessageScript : public TUISilentHillScript
{
	TUITextMessageScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUITextMessageScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("TextMessageScript"); } // FUNCTION: SHH 0x10da80d0
	RTTI_DECLARE(TUITextMessageScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8110 // FUNCTION: SHH 0x10da8140 // FUNCTION: SHH 0x10da81c0 // FUNCTION: SHH 0x10da81f0
	virtual void Tick(float elapsed);
	virtual void CleanupLevelData();
	void QueueTextMessage(TIDString, TIDString, float, TextMessageLocation, UIJustification, bool);
	void RemoveTextMessage(TIDString);
	bool IsTextMessgeActive() const;
	bool IsTextMessageCurrent(TIDString) const;
	bool IsTextMessageInQueue(TIDString) const;
protected:
	void StartTextMessage();
	void EndTextMessage();
	void ActivateTextMessageScreenItem();
	void DeactivateTextMessageScreenItem();
	void AdjustForSubtitles();
	TTextMessageData* GetCurrentTextMessage() const;
	TUITextScreenItem* GetTextMessageScreenItem() const;
	TUIScreenItem* GetTextMessageContainerScreenItem() const;
	TUIController* GetTextMessageActivateController() const;
	TUIController* GetTextMessageDeactivateController() const;
private:
	TArray<TTextMessageData *> m_dTextMessageDataList;
	TTextMessageData* m_pCurrentTextMessage;
	float m_cooldownBetweenTextMessages;
	bool m_bTextMessageScreenItemActive;
};
// Shows the button the player has to press during a struggle.
struct TUIStrugglePromptScript : public TUISilentHillScript
{
	TUIStrugglePromptScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIStrugglePromptScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("StrugglePromptScript"); } // FUNCTION: SHH 0x10da82f0
	RTTI_DECLARE(TUIStrugglePromptScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8330 // FUNCTION: SHH 0x10da8360 // FUNCTION: SHH 0x10da83e0 // FUNCTION: SHH 0x10da8410
	void ActivateStrugglePrompt(int eCommand);
	void DeactivateStrugglePrompt();
	bool IsStrugglePromptActive() const { return m_bActive; }
protected:
	TUITextureScreenItem* GetStrugglePromptTexture() const;
	TUIController* GetStrugglePromptActivateController() const;
	TUIController* GetStrugglePromptDeactivateController() const;
	TUIController* GetStrugglePromptAnimationListController() const;
	TUIControllerTextureSwitcher* GetTextureSwitcherByCommand(int eCommand) const;
private:
	bool m_bActive;
};
// Shows the answers the player can choose from in a conversation, one for each of four buttons.
struct TUIDialogueTreeScript : public TUISilentHillScript
{
	TUIDialogueTreeScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIDialogueTreeScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("DialogueTreeScript"); } // FUNCTION: SHH 0x10da8470
	RTTI_DECLARE(TUIDialogueTreeScript, TUISilentHillScript) // FUNCTION: SHH 0x10da84b0 // FUNCTION: SHH 0x10da84e0 // FUNCTION: SHH 0x10da8560 // FUNCTION: SHH 0x10da8590
	virtual void Init();
	virtual void OnMapUnload();
	void Activate();
	void Deactivate();
	void ActivateResponseList(const TArray<TDialogueTreeUIData>& dResponseList);
	void DeactivateResponseList();
	void AnimateResponse(int eCommand);
private:
	TArray<TResponseData> m_dResponseDataList;
	bool m_bActive;
	bool m_bResponseListActive;
	int m_lastSelectedResponse;
};
// Runs the close-up view of an object that the player picks up.
struct TUIInspectionScript : public TUISilentHillScript
{
	TUIInspectionScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIInspectionScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("InspectionScript"); } // FUNCTION: SHH 0x10da87c0
	RTTI_DECLARE(TUIInspectionScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8800 // FUNCTION: SHH 0x10da8830 // FUNCTION: SHH 0x10da88b0 // FUNCTION: SHH 0x10da88e0
	virtual void Tick(float elapsed);
	virtual void OnMapUnload();
	void Activate(int entityID, bool bPauseGame);
	void Deactivate();
	bool IsActive() const;
protected:
	void EnableHelpButtons();
	void DisableHelpButtons();
private:
	TInspectItem* m_pInspectItem;
	TIDString m_pickupTextTag;
	float m_timeUntilCanInteract;
	bool m_bGamePaused;
};
// Makes the selected menu text flicker, using two extra copies of it on the foreground screen.
struct TUISelectionAnimationScript : public TUIScript
{
	TUISelectionAnimationScript(TUIScriptInterface* pMasterScript);
	virtual ~TUISelectionAnimationScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("SelectionAnimationScript"); } // FUNCTION: SHH 0x10da8990
	RTTI_DECLARE(TUISelectionAnimationScript, TUIScript) // FUNCTION: SHH 0x10da89d0 // FUNCTION: SHH 0x10da8a00 // FUNCTION: SHH 0x10da8a80 // FUNCTION: SHH 0x10da8ab0
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
	void Activate(TIDString);
	void Deactivate();
	bool IsActive() const;
	bool IsAnimationPlaying() const;
	void Disable(bool bDisable) { m_bDisabled = bDisable; }
protected:
	void ChangeState();
	void PlayAnimation();
	TUITextScreenItem* GetCurrentScreenItem() const;
private:
	TUIScreenItem* m_pCurrentScreenItem;
	TUITextScreenItem* m_pBackupTextScreenItem;
	TUITextScreenItem* m_pBackupTextScreenItem_2;
	TUIControllerMovementTimer* m_pMovementTimer_Main;
	TUIControllerMovementTimer* m_pMovementTimer_Backup;
	TUIControllerMovementTimer* m_pMovementTimer_Backup_2;
	TIDString m_queuedScreenItemName;
	ESelectionAnimationState m_eSelectionAnimationState;
	float m_cooldownUntilNextAnimation;
	int m_numberOfSteps;
	bool m_bDisabled;
};
// Shows the loaded and spare rounds of the player's gun on the HUD, with an icon for the weapon.
struct TUIAmmoCountScript : public TUISilentHillScript
{
	TUIAmmoCountScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIAmmoCountScript();
	void TurnOffInstantly();
	virtual TIDString GetScriptName() { return TIDStringLiteral("AmmoCountScript"); } // FUNCTION: SHH 0x10da8620
	RTTI_DECLARE(TUIAmmoCountScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8660 // FUNCTION: SHH 0x10da8690 // FUNCTION: SHH 0x10da8710 // FUNCTION: SHH 0x10da8740
	virtual void Init();
	virtual void Tick(float elapsed);
	void ActivateAmmoCount();
	void DeactivateAmmoCount();
	bool IsActive() const { return m_bActive; }
protected:
	TUINonLocalizedTextScreenItem* GetCurrentAmmoScreenItem() const;
	TUINonLocalizedTextScreenItem* GetTotalAmmoScreenItem() const;
	TUINonLocalizedTextScreenItem* GetOldAmmoScreenItem() const;
	TUIController* GetAmmoCountActivateController() const;
	TUIController* GetAmmoCountDeactivateController() const;
	void UpdateAmmoCount();
	void TurnOnFireAnimation();
	IWeapon* GetPlayerHeldWeapon() const;
private:
	TUIAmmoCountData m_dAmmoDataList[4];
	TUIScreenItem* m_dAmmoDataListScreenItem[4];
	TUINonLocalizedTextScreenItem* m_pCurrentAmmoScreenItem;
	TUINonLocalizedTextScreenItem* m_pTotalAmmoScreenItem;
	TUINonLocalizedTextScreenItem* m_pOldAmmoScreenItem;
	TUINonLocalizedTextScreenItem* m_pAmmoSlashScreenItem;
	bool m_bActive;
	bool m_bAutoControl;
	int m_lastKnownAmmoInClip;
	int m_lastKnownWeaponID;
};
// Highlights the selected item of a menu screen.
struct TUISelectionHighlightScript : public TUISilentHillScript
{
	TUISelectionHighlightScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUISelectionHighlightScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("SelectionHighlightScript"); } // FUNCTION: SHH 0x10da8b10
	RTTI_DECLARE(TUISelectionHighlightScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8b50 // FUNCTION: SHH 0x10da8b80 // FUNCTION: SHH 0x10da8c00 // FUNCTION: SHH 0x10da8c30
	virtual void Init();
	virtual bool Call(TIDString);
	void Activate(TIDString);
	void Deactivate();
	bool IsActive() const;
protected:
	TUITextScreenItem* GetCurrentScreenItem() const;
	void SetTargetScreenItem(TUIController* pController);
private:
	TUIScreenItem* m_pCurrentScreenItem;
	TUIController* m_pSelectionHighlightOn;
	TUIController* m_pSelectionHighlightOff;
};
// Shows four white, see-through copies of a text, shifted by 5 pixels each, as a burn-in effect.
struct TUIBurnInTextScript : public TUISilentHillScript
{
	TUIBurnInTextScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIBurnInTextScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("BurnInTextScript"); } // FUNCTION: SHH 0x10da8c90
	RTTI_DECLARE(TUIBurnInTextScript, TUISilentHillScript) // FUNCTION: SHH 0x10da8cd0 // FUNCTION: SHH 0x10da8d00 // FUNCTION: SHH 0x10da8d80 // FUNCTION: SHH 0x10da8db0
	virtual void Init();
	virtual bool Call(TIDString);
	void Activate(TIDString);
private:
	TUIScreenItem* m_pBurnInText_Container;
	TUIController* m_pBurnInText_AlphaTimer;
};
// Shows up to four button hints on the foreground screen, each with an icon and a text.
struct TUIHelpButtonScript : public TUIScript
{
	TUIHelpButtonScript(TUIScriptInterface* pMasterScript);
	virtual ~TUIHelpButtonScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("HelpButtonScript"); } // FUNCTION: SHH 0x10da8e10
	RTTI_DECLARE(TUIHelpButtonScript, TUIScript) // FUNCTION: SHH 0x10da8e50 // FUNCTION: SHH 0x10da8e80 // FUNCTION: SHH 0x10da8f00 // FUNCTION: SHH 0x10da8f30
	virtual void OnMapUnload();
	void Activate(TArray<TUIHelpButtonData>& dButtonList);
	void Deactivate(int numberOfButtons);
	int Push(TArray<TUIHelpButtonData>&);
	void Pop(int);
private:
	TUITextScreenItem* GetButtonTextScreenItem(int buttonIndex) const;
	TUITextureScreenItem* GetButtonIconScreenItem(int buttonIndex) const;
	void TurnOnButtons(int numberOfButtons);
	void TurnOffButtons(int numberOfButtons);
};

}

#endif
