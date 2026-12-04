#ifndef SHV_SHELL_CREDITS_H
#define SHV_SHELL_CREDITS_H

#include "SHV_UIScript.h"

namespace _UI
{
struct TUIScreenItem;
struct TUIController;
struct TUINonLocalizedTextScreenItem;
struct TUIControllerMovementTimer;

struct TUICreditsScript : public TUISilentHillScript
{
	TUICreditsScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUICreditsScript();





	virtual TIDString GetScriptName() { return TIDStringLiteral("CreditsScript"); } RTTI_DECLARE(TUICreditsScript, TUISilentHillScript) // FUNCTION: SHH 0x10d8e0e0 // FUNCTION: SHH 0x10d8e120 // FUNCTION: SHH 0x10d8e150 // FUNCTION: SHH 0x10d8e1d0 // FUNCTION: SHH 0x10d8e200
	virtual void PreCache();
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool Call(TIDString);
	virtual void OnMapUnload();
protected:
	TUIScreenItem* GetCreditsListScreenItem() const;
	TUIController* GetCreditsMoverListScreenItem() const;
	TUINonLocalizedTextScreenItem* GetNextCredit() const;
	TUIControllerMovementTimer* GetNextCreditMover() const;
	void IncrementCreditScreenItemIndex();
	void ResetCreditMovers();
private:
	TArray<TString> m_dCreditsList;
	float m_timeUntilNextCredit;
	int m_currentCreditIndex;
	int m_currentCreditScreenItemIndex;
};
}

#endif
