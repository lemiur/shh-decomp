#ifndef SHV_SHELL_POPUPMESSAGE_H
#define SHV_SHELL_POPUPMESSAGE_H

#include "SHV_UIScript.h"
#include "SHV_SHELL_GameScript.h"
#include "../../SrcCore/GCore/UIControllers.h"
struct TTypeInfoPrim;
struct TXMLPropertyFormatter;
namespace _UI { struct TUIScreen; }
namespace _UI { struct TUIElement; }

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
	virtual TIDString GetScriptName() { return TIDStringLiteral("PopupMessageScript"); } // FUNCTION: SHH 0x10db8510
	RTTI_DECLARE(TUIPopupMessageScript, TUIScript) // FUNCTION: SHH 0x10db8550 // FUNCTION: SHH 0x10db8580 // FUNCTION: SHH 0x10db8600 // FUNCTION: SHH 0x10db8630
	virtual void Tick(float elapsed);
	virtual void OnMapUnload();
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
	bool unk030; // PC-only: the cursor state TurnOnPopupUI saves for TurnOffPopupUI
};

struct TUIControllerPopupMessageTrigger : public _UI::TUIController /* +0x0 */ {
	TUIControllerPopupMessageTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen); // shv_shell_popupmessage.cpp:497
	// [compiler-generated] TUIControllerPopupMessageTrigger(const _UI::TUIControllerPopupMessageTrigger&);
	virtual ~TUIControllerPopupMessageTrigger(); // override, shv_shell_popupmessage.cpp:502
	static const char* XML_GetName(); // shv_shell_popupmessage.h:80
	virtual const char* XML_GetInstName() const; // override, shv_shell_popupmessage.h:80
	RTTI_DECLARE(TUIControllerPopupMessageTrigger, _UI::TUIController) // FUNCTION: SHH 0x10db86b0 // FUNCTION: SHH 0x10db86e0 // FUNCTION: SHH 0x10db8760 // FUNCTION: SHH 0x10db8790
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_shell_popupmessage.cpp:507
	virtual void Trigger(_UI::TUIElement* pCaller); // override, shv_shell_popupmessage.cpp:518
private:
	TIDString m_messageTextTag; /* +0x058 */
	TIDString m_triggerOnConfirmed; /* +0x064 */
	TIDString m_triggerOnDenied; /* +0x070 */
	EPopupState m_eStartState; /* +0x07C */
	EPopupType m_ePopupType; /* +0x080 */
	float m_activeTime; /* +0x084 */
}; // sizeof 0x88

}

#endif
