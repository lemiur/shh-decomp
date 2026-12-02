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
inline TSubtitleData::TSubtitleData() // STUB: SHH 0x10da7fe0 // The inline constructor needs the subtitle queue caller to emit it.
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), soundHandle(0)
{
}






























inline TTextMessageData::TTextMessageData() // STUB: SHH 0x10da8250 // The inline constructor needs the text-message queue caller to emit it.
	: timeToDisplay(0.0f), elapsedDisplay(0.0f), eLocation(TML_Middle)
{
}

struct TUIAmmoCountData
{
	const char* weaponName;
	TIDString screenItemName;
};

struct TUISubtitleScript : public TUISilentHillScript
{
	TUISubtitleScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUISubtitleScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUISubtitleScript, TUISilentHillScript)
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

struct TUITextMessageScript : public TUISilentHillScript
{
	TUITextMessageScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUITextMessageScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUITextMessageScript, TUISilentHillScript)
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

struct TUIStrugglePromptScript : public TUISilentHillScript
{
	TUIStrugglePromptScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIStrugglePromptScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIStrugglePromptScript, TUISilentHillScript)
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

struct TUIDialogueTreeScript : public TUISilentHillScript
{
	TUIDialogueTreeScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIDialogueTreeScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIDialogueTreeScript, TUISilentHillScript)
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

struct TUIInspectionScript : public TUISilentHillScript
{
	TUIInspectionScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIInspectionScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIInspectionScript, TUISilentHillScript)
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

struct TUISelectionAnimationScript : public TUIScript
{
	TUISelectionAnimationScript(TUIScriptInterface* pMasterScript);
	virtual ~TUISelectionAnimationScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUISelectionAnimationScript, TUIScript)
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

struct TUIAmmoCountScript : public TUISilentHillScript
{
	TUIAmmoCountScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIAmmoCountScript();
	void TurnOffInstantly();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIAmmoCountScript, TUISilentHillScript)
	virtual void Init();
	virtual void Tick(float elapsed);
	void ActivateAmmoCount();
	void DeactivateAmmoCount();
	bool IsActive() const;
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

struct TUIHelpButtonScript : public TUIScript
{
	TUIHelpButtonScript(TUIScriptInterface* pMasterScript);
	virtual ~TUIHelpButtonScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIHelpButtonScript, TUIScript)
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
