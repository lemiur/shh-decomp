#ifndef SHV_SHELL_MAP_H
#define SHV_SHELL_MAP_H

#include "SHV_UIScript.h"
#include "SHV_MapSystem.h"

namespace _UI { struct TUIMeshScreenItem; }
namespace _UI { struct TUISilentHillScriptInterface; }
struct ICurrentMap;
struct IMapNotation;
struct IObject;
struct TGMAttachment;
struct TIDString;
struct TSilentHillMap;
struct TTypeInfoPrim;
struct TVector;

namespace _UI
{
struct TUIMapScript : public TUISilentHillScript
{
	TUIMapScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIMapScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("MapScript"); } // FUNCTION: SHH 0x10d9d4b0
	RTTI_DECLARE(TUIMapScript, TUISilentHillScript) // FUNCTION: SHH 0x10d9d4f0 // FUNCTION: SHH 0x10d9d520 // FUNCTION: SHH 0x10d9d5a0 // FUNCTION: SHH 0x10d9d5d0
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
	virtual void Render();
	virtual void OnMapUnload();
	void Activate();
	void Deactivate();
	bool IsActive() const { return m_bActive; }
protected:
	bool GetObjectPosition(IInstancePtr<IObject>, TVector&);
	bool GetObjectRotation(IInstancePtr<IObject>, const TVector&, float&);
	void ClearNotationList();
	void ClearMapList();
	void SetupNotationList();
	void SetupMapList();
	bool IncrementCurrentIndex();
	bool DecrementCurrentIndex();
	void ToggleZoomIn();
	void UpdateCurrentMap();
	void UpdatePlayerArrow(float elapsed);
	void UpdateNotationList(float elapsed);
	void UpdateNoMapsText();
	void UpdateNoCurrentMapText();
	void UpdateNavigationArrows();
	TGMAttachment* GetUpperLeftCorner() const;
	TGMAttachment* GetLowerRightCorner() const;
	float GetMapWidth() const;
	float GetMapHeight() const;
	float GetTimeCountdown() const;
	bool IsMapHorizontal() const;
	bool IsZoomedIn() const;
	ICurrentMap* FindMapInLevel(const TIDString& mapName);
private:
	TArray<IMapNotation *> m_dNotationList;
	TArray<TSilentHillMap> m_dMapList;
	TUIMeshScreenItem* m_pCurrentMapScreenItem;
	ICurrentMap* m_pCurrentMapEntity;
	float m_countdownUntilNextInput;
	int m_currentIndex;
	int unk58; // PC-only members: retail reads them as dwords at +0x58 and +0x5C, a float at +0x60, and compares +0x64 with -1
	int unk5C;
	float unk60;
	int unk64;
	bool m_bZoomedIn;
	bool m_bActive;
	bool m_bRenderedLastFrame;
};

}

#endif
