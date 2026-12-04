#ifndef SHV_ISILENTHILLGUIMANAGER_H
#define SHV_ISILENTHILLGUIMANAGER_H

#include "../../SrcCore/GCore/IUIManager.h"

struct IWeapon;

namespace _UI
{
struct TUISilentHillScriptInterface;

struct ISilentHillUIManager : public _UI::IUIManager
{
	INSTANCE_DECLARE(ISilentHillUIManager, IUIManager, false) // FUNCTION: SHH 0x10d56720 // FUNCTION: SHH 0x10d56750 // FUNCTION: SHH 0x10d567f0 // FUNCTION: SHH 0x10d56820 // FUNCTION: SHH 0x10d56840
	ISilentHillUIManager();
	virtual ~ISilentHillUIManager();
	virtual void PreCache();
	virtual void PreCacheForLevelSpecificSingleton();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void RenderSetup(const TGTickParams& params);
	virtual void CleanupSingleton();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	virtual _UI::TUIController* ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize);
	virtual _UI::TUIScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize);
	virtual void TriggerTip(TIDString, float, bool, unsigned char);
	virtual bool UntriggerTip(TIDString);
	virtual void TriggerText(TIDString);
	virtual void UntriggerText(TIDString);
	_UI::TUISilentHillScriptInterface* GetSilentHillUIScript() const;
	void TriggerInspectionMesh(const TString& meshName);
	void UntriggerInspectionMesh();
	void TriggerInspectionWeapon(const IWeapon* pWeapon, TIDString& glowName);
	void SetInspectionMeshOrientation(int xRotation, int yRotation, int zRotation);
	void SetInspectionMeshDepth(float depth);
	void SetInspectionMeshOffset(TVector& offset);
	bool IsInspectionMeshActive() const;
	bool IsHudScreenActive() const;
protected:
	virtual _UI::TUIScriptInterface* CreateScriptInterface();
	const char* GetSilentHillXMLFileName();
private:
	void PreCacheFonts();
	void InitializeFonts();
	void DestroyFonts();
};

struct ISilentHillShellManager : public _UI::IUIManager
{
	INSTANCE_DECLARE(ISilentHillShellManager, IUIManager, false) // FUNCTION: SHH 0x10d56890 // FUNCTION: SHH 0x10d568c0 // FUNCTION: SHH 0x10d56960 // FUNCTION: SHH 0x10d56990 // FUNCTION: SHH 0x10d569b0
	ISilentHillShellManager();
	virtual ~ISilentHillShellManager();
	virtual void PreCache();
	virtual void PreCacheForLevelSpecificSingleton();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void RenderSetup(const TGTickParams& params);
	virtual void CleanupSingleton();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	virtual _UI::TUIController* ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize);
	virtual _UI::TUIScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize);
	_UI::TUISilentHillScriptInterface* GetSilentHillUIScript() const;
	virtual bool IsShell() const { return true; } // FUNCTION: SHH 0x10d569c0
protected:
	virtual _UI::TUIScriptInterface* CreateScriptInterface();
	const char* GetSilentHillXMLFileName();
private:
	void PreCacheFonts();
	void InitializeFonts();
	void DestroyFonts();
};

struct TUISilentHillLoadingScreenScriptInterface;

struct ISilentHillLoadingScreenManager : public ILoadingScreenManager
{
	INSTANCE_DECLARE(ISilentHillLoadingScreenManager, ILoadingScreenManager, false) // FUNCTION: SHH 0x10d56a10 // FUNCTION: SHH 0x10d56a40 // FUNCTION: SHH 0x10d56ae0 // FUNCTION: SHH 0x10d56b10 // FUNCTION: SHH 0x10d56b30
	ISilentHillLoadingScreenManager();
	virtual ~ISilentHillLoadingScreenManager();
	TUISilentHillLoadingScreenScriptInterface* GetSilentHillLoadingScreenScript() const;
	virtual void LoadingScreen_Destroy();
	virtual void LoadingScreen_Disable();
protected:
	virtual TUIScriptInterface* CreateScriptInterface();
	virtual bool LoadingScreen_Init();
private:
	void PreCacheFonts();
	void InitializeFonts();
	void DestroyFonts();
};

}

#endif
