#ifndef SHV_SHELL_HEALTHBAR_H
#define SHV_SHELL_HEALTHBAR_H

#include "SHV_UIScript.h"

namespace _UI { struct TUIController; }
namespace _UI { struct TUIHeavyTextureScreenItem; }
namespace _UI { struct TUISilentHillScriptInterface; }
struct TIDString;
struct TTypeInfoPrim;

struct THealthBarData
{
	TIDString topVeilName;
	TIDString bottomVeilName;
	TIDString fillName;
	TIDString growControllerName;
	int topWastePixels;
	int bottomWastePixels;
	float fillHeightScale;
	float fillWidthScale;
};

namespace _UI
{
struct TUIHealthBarScript : public TUISilentHillScript
{
	TUIHealthBarScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIHealthBarScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("HealthBarScript"); } // FUNCTION: SHH 0x10d90f00
	RTTI_DECLARE(TUIHealthBarScript, TUISilentHillScript) // FUNCTION: SHH 0x10d90f40 // FUNCTION: SHH 0x10d90f70 // FUNCTION: SHH 0x10d90ff0 // FUNCTION: SHH 0x10d91020
	virtual void Init();
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	void Activate(float activeTime);
	void Deactivate();
	bool IsActive() const { return m_bActive; }
	void IncreaseMax();
protected:
	TUIController* GetHealthBarActivateController() const;
	TUIController* GetHealthBarDeactivateController() const;
	void InitHealthBarData();
	int GetMaxHealthIncreasesFound() const;
	void TurnOffAllHealthBars();
	void TurnOnActiveHealthBar();
private:
	THealthBarData m_dHealthBarDataList[11];
	TUIHeavyTextureScreenItem* m_pHealthBarFill;
	float m_activeTimeCountdown;
	float m_currentHealth;
	int m_activeBarIndex;
	bool m_bActive;
public:
	virtual void OnMapUnload();
};

}

#endif
