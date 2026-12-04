#ifndef SHV_SHELL_RETICULE_H
#define SHV_SHELL_RETICULE_H

#include "SHV_UIScript.h"

namespace _UI { struct TUIController; }
namespace _UI { struct TUIHeavyTextureScreenItem; }
namespace _UI { struct TUISilentHillScriptInterface; }
struct TIDString;
struct TRGBA;
struct TTypeInfoPrim;

namespace _UI
{
struct TReticuleData
{
	TIDString reticulePartName;
	TUIHeavyTextureScreenItem* pScreenItem;
	float minimumWidthScale;
	float minimumHeightScale;
	float minimumXPosition;
	float minimumYPosition;
	float maximumWidthScale;
	float maximumHeightScale;
	float maximumXPosition;
	float maximumYPosition;
};

struct TUIReticuleScript : public TUISilentHillScript
{
	TUIReticuleScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIReticuleScript();
	virtual TIDString GetScriptName();
	RTTI_DECLARE(TUIReticuleScript, TUISilentHillScript) // FUNCTION: SHH 0x10dc17a0 // FUNCTION: SHH 0x10dc17d0 // FUNCTION: SHH 0x10dc1850 // FUNCTION: SHH 0x10dc1880
	virtual void Init();
	virtual void Tick(float elapsed);
	void Disable() { m_bDisabled = true; }
	void Enable() { m_bDisabled = false; }
	bool IsDisabled() const { return m_bDisabled; }
	void Activate();
	void Deactivate();
	bool IsActive() const { return m_bActive; }
	void SetColor(const TRGBA& color);
protected:
	bool ShouldReticuleBeActive() const;
	bool ShouldOuterCircleBeActive() const;
	void SetupReticulePartList();
	void UpdateReticuleSize();
	float GetAccuracy() const;
	TUIController* GetReticuleTurnOnController() const;
	TUIController* GetReticuleTurnOffController() const;
private:
	TReticuleData m_dReticuleDataList[8];
	bool m_bActive;
	bool m_bDisabled;
};

}

#endif
