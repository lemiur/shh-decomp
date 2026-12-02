#ifndef SHV_SHELL_POPUPMESSAGE_H
#define SHV_SHELL_POPUPMESSAGE_H

#include "SHV_UIScript.h"

namespace _UI { struct TUIController; }
namespace _UI { struct TUIScriptInterface; }
namespace _UI { struct TUITextScreenItem; }
namespace _UI { struct TUIWordWrappedTextScreenItem; }
struct TIDString;
struct TPopupMessageData;
struct TTypeInfoPrim;

namespace _UI
{
struct TUIPopupMessageScript : public TUIScript
{
	TUIPopupMessageScript(TUIScriptInterface* pMasterScript);
	virtual ~TUIPopupMessageScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIPopupMessageScript, TUIScript)
	virtual void Tick(float elapsed);
	void ForceRender();
	void QueueMessage(const TPopupMessageData& popupData, bool bForceAsCurrent);
	void RemoveMessage(TIDString);
	void AdjustMessageTime(TIDString, float);
	void ClearOutAllPopups();
	bool IsActive() const;
	bool IsCurrent(TIDString) const;
	bool IsInQueue(TIDString) const;
	TPopupMessageData* GetCurrentPopupMessage() const { return m_pCurrentMessageData; }
	TPopupMessageData* GetPopupMessage(TIDString) const;
protected:
	TUIController* GetPopupActivateController() const;
	TUIController* GetPopupDeactivateController() const;
	TUIWordWrappedTextScreenItem* GetTextScreenItem() const;
	TUITextScreenItem* GetButtonTextScreenItem() const;
	void TurnYesOn();
	void TurnYesOff();
	void TurnNoOn();
	void TurnNoOff();
	void ActivateDecisionContainer();
	void DeactivateDecisionContainer();
	void ActivateButtonPrompt();
	void DeactivateButtonPrompt();
	void StartPopupMessage();
	void EndCurrentPopupMessage(bool bIgnoreTriggers);
	void TickCurrentPopupMessage(float elapsed);
	void CheckCurrentPopupInput();
	void TurnOnPopupUI();
	void TurnOffPopupUI();
	void SendTriggers();
private:
	TArray<TPopupMessageData *> m_dPopupMessageDataList;
	TPopupMessageData* m_pCurrentMessageData;
	float m_cooldownBetweenMessages;
};

}

#endif
