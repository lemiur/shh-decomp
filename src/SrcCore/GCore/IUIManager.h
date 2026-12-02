#ifndef IUIMANAGER_H
#define IUIMANAGER_H

#include "StdRTTI.h"
#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "GObjects/IEntity.h"

struct TOptionsList;
struct TXMLPropertyFormatter;

// The paired XML name accessors share one PDB line. The macro name is reconstructed.
#define UI_XML_DECLARE(Name) \
	static const char* XML_GetName() { return Name; } \
	virtual const char* XML_GetInstName() const { return XML_GetName(); }

namespace _UI
{

struct IUIManager;
struct TUICamera;
struct TUISimpleRenderParameters;
struct TUIAdvancedRenderParameters;
struct TUIScriptInterface;
struct TUIController;
struct TUIControllerInputListener;
struct TUIInputTrigger;
struct TUIScreenItem;
struct TUIScreenList;
struct TUITextColor;
struct TUIFont;

struct TUIElement : public TRTTI
{
	TUIElement();
	virtual ~TUIElement();






























































































































































































































































	UI_XML_DECLARE("Element")
	RTTI_DECLARE(TUIElement, TRTTI)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);


	TIDString GetName() const { return m_name; }
	virtual TUIElement* Find(const TIDString& name);
private:
	TIDString m_name;
};

struct TUIScreen : public TUIElement
{
	TUIScreen(TUIScreenList* pScreenList);
	virtual ~TUIScreen();



















































	UI_XML_DECLARE("Screen")
	RTTI_DECLARE(TUIScreen, TUIElement)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	void PreCache();
	void Init();
	void InitInLevel();
	void Tick(float elapsed);
	void Render();
	void FreeLevelData();
	TUIElement* GetElement(const TIDString& name) const;
	TUIController* GetController(const TIDString& name) const;
	TUIController* GetController(const char* name) const;
	TUIScreenItem* GetScreenItem(const TIDString& name) const;
	TUIScreenItem* GetScreenItem(const char* name) const;




	TIDString GetCurrentInputFocus() const { return m_currentFocus; }
	TIDString GetTriggerOnGainFocus() const { return m_triggerOnGainFocus; }
	void SetInputFocus(TIDString);
	void ChangeInputFocus(TIDString, bool);
	void ChangeInputFocus(TUIControllerInputListener* pNewFocus, bool bForceRefresh);
	IUIManager* GetManager() const;


	TUIScreenList* GetScreenList() const { return m_pScreenList; }
	void OnEnterScreen();
	void OnLeaveScreen();
private:
	TArray<TUIController *> m_dControllers;
	TArray<TUIScreenItem *> m_dScreenItems;
	TIDString m_currentFocus;
	TIDString m_triggerOnGainFocus;
	TUIScreenList* m_pScreenList;
};

struct TUIScreenList
{
	TUIScreenList(IUIManager* pManager);
	virtual ~TUIScreenList();



































	UI_XML_DECLARE("ScreenList")
	void XML_Serialize(TXMLPropertyFormatter& f);
	void GetOptions(TOptionsList&);
	void InitializeFonts();
	void PreCache();
	void LoadScreens();
	void Init();
	void InitInLevel();
	void Tick(float elapsed);
	void Render();
	void FreeLevelData();
	void Reset();
	void ChangeCurrentScreen(TIDString);
	void ChangeCurrentScreen(TUIScreen* pScreen);



	IUIManager* GetManager() const { return m_pManager; }
	TUIScreen* GetScreen(const TIDString& name) const;
	TUIScreen* GetCurrentScreen() const;
	TUIScreen* GetForegroundScreen() const;
	TUIScreen* GetBackgroundScreen() const;
	TUITextColor* GetTextColor(const TIDString& name) const;
	TUIScreenItem* GetScreenItem(const TIDString& name) const;
	TUIController* GetController(const TIDString& name) const;
	void TriggerController(const TIDString& name, TUIController* pCaller);
	void UntriggerController(const TIDString& name, TUIController* pCaller);



	void SetBackgroundScreenEnabled(bool bEnabled) { m_bBackgroundScreenEnabled = bEnabled; }
	void SetForegroundScreenEnabled(bool bEnabled) { m_bForegroundScreenEnabled = bEnabled; }
	bool IsForegroundScreenEnabled() const { return m_bForegroundScreenEnabled; }
	bool IsBackgroundScreenEnabled() const { return m_bBackgroundScreenEnabled; }
private:
	TArray<TUIScreen *> m_dScreenList;
	TArray<TUITextColor *> m_dTextColors;
	TArray<TUIFont *> m_dFonts;
	TArray<TString> m_dScreenXMLFileList;
	TIDString m_firstScreen;
	TIDString m_foregroundScreen;
	TIDString m_backgroundScreen;
	IUIManager* m_pManager;
	TUIScreen* m_pCurrentScreen;
	TUIScreen* m_pForegroundScreen;
	TUIScreen* m_pBackgroundScreen;
	bool m_bForegroundScreenEnabled;
	bool m_bBackgroundScreenEnabled;
};

struct TUIInputTriggerSerializer
{
	TUIInputTriggerSerializer(TUIScreen* pScreen, IUIManager* pManager);
	TUIInputTrigger* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIScreen* m_pScreen;
	IUIManager* m_pManager;
};

struct TUIScreenItemSerializer
{
	TUIScreenItemSerializer(TUIScreenItem* pParent, TUIScreen* pScreen, IUIManager* pManager);
	TUIScreenItem* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIScreenItem* m_pParent;
	TUIScreen* m_pScreen;
	IUIManager* m_pManager;
};

struct TUIControllerSerializer
{
	TUIControllerSerializer(TUIController* pParent, TUIScreen* pScreen, IUIManager* pManager);
	TUIController* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIController* m_pParent;
	TUIScreen* m_pScreen;
	IUIManager* m_pManager;
};

enum UILanguage
{
	UILanguage_English = 0,
	UILanguage_French = 1,
	UILanguage_Italian = 2,
	UILanguage_German = 3,
	UILanguage_Spanish = 4,
	UILanguage_Japanese = 5,
	UILanguage_Count = 6
};

enum UIPlatform
{
	UIPlatform_PC = 0,
	UIPlatform_Xbox_360 = 1,
	UIPlatform_Playstation_3 = 2,
	UIPlatform_Count = 3
};

enum UIAspectRatio
{
	UIAspectRatio_16_9 = 0,
	UIAspectRatio_4_3 = 1,
	UIAspectRatio_Count = 2
};

enum UIEventType
{
	UIEvent_Precache = 0,
	UIEvent_Init = 1,
	UIEvent_InitInLevel = 2,
	UIEvent_Tick = 3,
	UIEvent_Render = 4,
	UIEvent_PlaySound = 5,
	UIEvent_ChangeFocus = 6,
	UIEvent_ChangeScreen = 7,
	UIEvent_GamePaused = 8,
	UIEvent_GameUnpaused = 9,
	UIEvent_Count = 10
};

struct IUIManager : public IEntity
{
	static IUIManager* Instance();
	RTTI_DECLARE(IUIManager, IEntity)
	static TScriptDef* GetClassScriptDef();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	virtual bool IsEditorType() const;
	IUIManager();
	virtual ~IUIManager();
	virtual void PreCache();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void RenderSetup(const TGTickParams& params);
	virtual void CleanupSingleton();
	virtual void HandleEvent(UIEventType eEventType);
	virtual bool TriggerScript(TIDString, TIDString);
	virtual TUIScreenItem* GetScreenItem(const char* name) const;
	virtual TUIScreenItem* GetScreenItem(TIDString) const;
	virtual TUIController* GetController(const char* name) const;
	virtual TUIController* GetController(TIDString) const;
	virtual bool TriggerUIController(TIDString);
	virtual bool UnTriggerUIController(TIDString);
	TUIScreenList* GetScreenList() const { return m_pScreenList; }
	TUIScriptInterface* GetScriptInterface() const;
	TUICamera* GetCamera() const;
	void SetManagerEnabled(bool bEnabled);
	void SetInputEnabled(bool bEnabled);
	bool IsManagerEnabled() const;
	bool IsInputEnabled() const;
	virtual bool IsShell() const { return false; }
	virtual int GetUIStreamingBucketSize() const;
	int GetUIStreamingBucketIndex() const;
	int GetUIDefaultStreamGroupIndex() const;
	TIDString GetUIStreamingBucketName() const { return m_streamingBucketName; } // FUNCTION: SHH 0x107f8b10
	TIDString GetUIDefaultStreamGroupName() const;
	void CreateUIStreamingBucket();
	void CreateUIDefaultStreamGroup();
	void CreateUICamera();
	virtual void TriggerTip(TIDString, float, bool, unsigned char);
	virtual bool UntriggerTip(TIDString);
	virtual void TriggerText(TIDString);
	virtual void UntriggerText(TIDString);
	UILanguage GetUILanguage() const;
	UIPlatform GetUIPlatform() const;
	UIAspectRatio GetUIAspectRatio() const;
	virtual TUIElement* ConstructCustomElements(TXMLPropertyFormatter& f, const char* name, bool bSerialize, TUIScreen* pScreen);
	virtual TUIScreen* ConstructCustomScreens(TXMLPropertyFormatter& f, const char* name, TUIScreenList* pScreenList, bool bSerialize);
	virtual TUIController* ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, TUIController* pParent, TUIScreen* pScreen, bool bSerialize);
	virtual TUIScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, TUIScreenItem* pParent, TUIScreen* pScreen, bool bSerialize);
	virtual int Get2DRenderList(bool bPost3D);
	virtual int Get3DRenderList();
	void RenderTexture(TUISimpleRenderParameters& params);
	void RenderTexture(TUIAdvancedRenderParameters& params);
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	void AddTriggerDebugLine(TUIController*);
	void AddErrorDebugLine(const char*);
protected:































	virtual TUIScriptInterface* CreateScriptInterface();
	void SetScriptInterface(TUIScriptInterface* pScript);
	void SetXMLFileName(const TString& fileName);
	void PreCacheXMLFile();
	bool ParseXMLFile();
	TUIScreenList* m_pScreenList;
	TUIScriptInterface* m_pScriptInterface;
	TUICamera* m_pUICamera;
	TString m_xmlFileName;
	TIDString m_streamingBucketName;
	TIDString m_streamingGroupName;
	int m_streamingBucketIndex;
	int m_streamingGroupIndex;
	bool m_bManagerEnabled;
	bool m_bXmlFileDirty;
	bool m_bFirstInit;
	static IUIManager* m_spInstance;
};

extern const char* UI_LANGUAGES[];

} // namespace _UI

#endif
