#ifndef IUIMANAGER_H
#define IUIMANAGER_H

#include "StdRtti.h"
#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathMatrix.h"
#include "StdGlobalResource.h"
#include "GObjects/IEntity.h"

struct TOptionsList;
struct TXMLPropertyFormatter;
struct TRndCamera;
struct TRndTexture;
struct TThread;
struct TSynchronizationEvent;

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

enum UIJustification
{
	Justify_Left = 0,
	Justify_Right = 1,
	Justify_Center = 2,
	Justify_Center_Left_Aligned = 3
};
extern const char* UI_HORIZONTAL_TEXT_JUSTIFICATION[];
struct TUITextureVertex
{
	TColor color;
	TVector position;
	float U;
	float V;
};
// A textured 2D quad, given by its four corners, that IUIManager::RenderTexture() can draw.
struct TUISimpleRenderParameters
{
	void Create(TResource<TRndTexture>, unsigned int, unsigned int, TVector&, float, float, float, bool);
	void JustifyVertically(UIJustification eJustification);
	void JustifyHorizontally(UIJustification eJustification);
	void Rotate(int degrees);
	void InvertVertically();
	void InvertHorizontally();
	void AdjustRenderPosition(const TVector& renderPosition);
	float GetLeftMostPoint();
	float GetRightMostPoint();
	float GetTopMostPoint();
	float GetBottomMostPoint();
	float GetWidth();
	float GetHeight();
	float GetCenterX();
	float GetCenterY();

	TUITextureVertex VertexList[4];
	TResource<TRndTexture> Texture;
	TRndTexture* TextureOverride;
	unsigned int FinalBlendType;
	unsigned int RenderFlags;
	bool Post3D;
};

// iuimanager.h:132-165
inline void TUISimpleRenderParameters::Create(TResource<TRndTexture> pTexture, unsigned int renderFlags, unsigned int finalBlendType, TVector& upperLeftCorner, float width, float height, float alpha, bool bPost3D) // FUNCTION: SHH 0x10805250
{
	Texture = pTexture;
	TextureOverride = NULL;
	RenderFlags = renderFlags;
	FinalBlendType = finalBlendType;
	Post3D = bPost3D;

	TColor color(255, 255, 255, 255);
	color.a = (unsigned char)(alpha * 255.0);

	VertexList[0].U = 0.0f; VertexList[0].V = 0.0f; VertexList[0].color = color; VertexList[0].position.x = upperLeftCorner.x; VertexList[0].position.y = upperLeftCorner.y;
	VertexList[2].U = 1.0f; VertexList[2].V = 0.0f; VertexList[2].color = color; VertexList[2].position.x = upperLeftCorner.x + width; VertexList[2].position.y = upperLeftCorner.y;
	VertexList[1].U = 0.0f; VertexList[1].V = 1.0f; VertexList[1].color = color; VertexList[1].position.x = upperLeftCorner.x; VertexList[1].position.y = upperLeftCorner.y + height;
	VertexList[3].U = 1.0f; VertexList[3].V = 1.0f; VertexList[3].color = color; VertexList[3].position.x = upperLeftCorner.x + width; VertexList[3].position.y = upperLeftCorner.y + height;
}
// A textured quad with its own render list, coordinate system and, for 3D, world matrix.
struct TUIAdvancedRenderParameters
{
	TUITextureVertex VertexList[4];
	TMatrix4 Matrix;
	TRndTexture* Texture;
	unsigned int RenderFlags;
	unsigned int CoordinateSystem;
	unsigned int RenderList;
};
// Base of everything that an interface XML file defines by name.
struct TUIElement : public TRTTI
{
	TUIElement();
	virtual ~TUIElement();






























































































































































































































































	UI_XML_DECLARE("Element") // FUNCTION: SHH 0x107d56c0
	RTTI_DECLARE(TUIElement, TRTTI) // FUNCTION: SHH 0x107d56e0 // FUNCTION: SHH 0x107d5710 // FUNCTION: SHH 0x107d57b0 // FUNCTION: SHH 0x107d57e0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);


	TIDString GetName() const { return m_name; }
	virtual TUIElement* Find(const TIDString& name);
private:
	TIDString m_name;
};
// A named text color from the screen list file.
struct TUITextColor : public TUIElement
{
	TUITextColor();
	virtual ~TUITextColor();
	UI_XML_DECLARE("TextColor") // FUNCTION: SHH 0x107d5840
	RTTI_DECLARE(TUITextColor, TUIElement) // FUNCTION: SHH 0x107d5860 // FUNCTION: SHH 0x107d5890 // FUNCTION: SHH 0x107d5910 // FUNCTION: SHH 0x107d5940
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	void GetColor(TColor& color) const { color = m_color; }
private:
	TColor m_color;
};
// A named font from the screen list file.
struct TUIFont : public TUIElement
{
	TUIFont();
	UI_XML_DECLARE("Font") // FUNCTION: SHH 0x107d59a0
	RTTI_DECLARE(TUIFont, TUIElement) // FUNCTION: SHH 0x107d59c0 // FUNCTION: SHH 0x107d59f0 // FUNCTION: SHH 0x107d5a70 // FUNCTION: SHH 0x107d5aa0
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetOptions(TOptionsList& aOptionsList);
	const char* GetFontName() const { return *m_fontName; }
private:
	TString m_fontName;
};
// One interface screen, such as the HUD: its items, its controllers and the input focus.
struct TUIScreen : public TUIElement
{
	TUIScreen(TUIScreenList* pScreenList);
	virtual ~TUIScreen();



















































	UI_XML_DECLARE("Screen") // FUNCTION: SHH 0x107d5b40
	RTTI_DECLARE(TUIScreen, TUIElement) // FUNCTION: SHH 0x107d5b60 // FUNCTION: SHH 0x107d5b90 // FUNCTION: SHH 0x107d5c10 // FUNCTION: SHH 0x107d5c40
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
	TIDString GetTriggerOnGainFocus() const { return m_triggerOnGainFocus; } // FUNCTION: SHH 0x107d5ca0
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
// All screens, fonts and text colors of an interface, and which screens are on display.
struct TUIScreenList
{
	TUIScreenList(IUIManager* pManager);
	virtual ~TUIScreenList();



































	UI_XML_DECLARE("ScreenList") // FUNCTION: SHH 0x107d5cf0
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
	TUIScreen* GetCurrentScreen() const { return m_pCurrentScreen; }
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
// Creates the input triggers of an input listener, a kind of controller, while they are read from XML.
struct TUIInputTriggerSerializer
{
	TUIInputTriggerSerializer(TUIScreen* pScreen, IUIManager* pManager);
	TUIInputTrigger* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIScreen* m_pScreen;
	IUIManager* m_pManager;
};
// Creates screen items below a parent item, or directly on a screen, while they are read from XML.
struct TUIScreenItemSerializer
{
	TUIScreenItemSerializer(TUIScreenItem* pParent, TUIScreen* pScreen, IUIManager* pManager);
	TUIScreenItem* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIScreenItem* m_pParent;
	TUIScreen* m_pScreen;
	IUIManager* m_pManager;
};
// Creates controllers below a parent controller, or directly on a screen, while they are read from XML.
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
// The camera for the 3D items of the interface.
struct TUICamera
{
	TUICamera();
	virtual ~TUICamera();
	void Tick(float elapsed);
	void ProjectScreenToWorld(TVector& outPoint, const TVector2& inPoint, bool clipNearDepth, float depth);
	bool ProjectWorldToScreen(TVector2& outPoint, const TVector& inPoint);
private:
	TRndCamera* m_pCamera;
};
// Owns the screens, scripts and camera of an interface. The game derives the HUD and the shell menus from it.
struct IUIManager : public IEntity
{
	static IUIManager* Instance() { return m_spInstance; }
	INSTANCE_DECLARE(IUIManager, IEntity, false) // FUNCTION: SHH 0x107d5d90 // FUNCTION: SHH 0x107d5dc0 // FUNCTION: SHH 0x107d5e50 // FUNCTION: SHH 0x107d5e80 // FUNCTION: SHH 0x107d5ea0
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
	TUICamera* GetCamera() const { return m_pUICamera; }
	void SetManagerEnabled(bool bEnabled) { m_bManagerEnabled = bEnabled; }
	void SetInputEnabled(bool bEnabled);
	bool IsManagerEnabled() const { return m_bManagerEnabled; }
	bool IsInputEnabled() const;
	virtual bool IsShell() const { return false; } // FUNCTION: SHH 0x107d5eb0
	virtual int GetUIStreamingBucketSize() const;
	int GetUIStreamingBucketIndex() const;
	int GetUIDefaultStreamGroupIndex() const;
	TIDString GetUIStreamingBucketName() const { return m_streamingBucketName; } // FUNCTION: SHH 0x107f8b10
	TIDString GetUIDefaultStreamGroupName() const;
	void CreateUIStreamingBucket();
	void CreateUIDefaultStreamGroup();
	void CreateUICamera();
	virtual void TriggerTip(TIDString, float, bool, unsigned char) {} // FUNCTION: SHH 0x107d5ec0
	virtual bool UntriggerTip(TIDString) { return false; } // FUNCTION: SHH 0x107d5ee0
	virtual void TriggerText(TIDString) {} // FUNCTION: SHH 0x107d5f10
	virtual void UntriggerText(TIDString) {} // FUNCTION: SHH 0x107d5f30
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
	void EnableCursor();
	void DisableCursor();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	void AddTriggerDebugLine(TUIController*);
	void AddErrorDebugLine(const char*);
protected:






























	// Returns 0, for an interface without scripts. Managers with scripts create their script interface here.
	virtual TUIScriptInterface* CreateScriptInterface() { return 0; } // FUNCTION: SHH 0x107d5f50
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
// The loading screen: an interface that a separate thread draws while the game loads.
struct ILoadingScreenManager : public IUIManager
{
	static void LoadingScreen_Start();
	static void LoadingScreen_Stop();
	static bool LoadingScreen_IsGameLoading() { return m_bGameIsLoading; }
	static bool LoadingScreen_ShutdownRequested() { return m_bShutdownThread; }
	static void LoadingScreen_Shutdown();
	INSTANCE_DECLARE(ILoadingScreenManager, IUIManager, false) // FUNCTION: SHH 0x107d6100 // FUNCTION: SHH 0x107d6130 // FUNCTION: SHH 0x107d61d0 // FUNCTION: SHH 0x107d6200 // FUNCTION: SHH 0x107d6220
	ILoadingScreenManager();
	virtual ~ILoadingScreenManager();
	virtual void LoadingScreen_Tick(float elapsed);
	virtual void LoadingScreen_Render();
	virtual void LoadingScreen_Disable();
	virtual void LoadingScreen_Destroy();
	virtual int Get2DRenderList(bool bPost3D);
	virtual void CleanupSingleton();
protected:
	virtual bool LoadingScreen_Init();
private:
	static volatile bool m_bGameIsLoading; // volatile: X360 PDB
	static volatile bool m_bShutdownThread; // volatile: X360 PDB
	static ILoadingScreenManager* m_spInstance;
	TThread* m_pThread;
	bool m_bInitialized;
public:
	static volatile bool m_bLoadingScreenActive; // volatile: X360 PDB
	static TSynchronizationEvent* s_pLoadingThreadSync;
	static TSynchronizationEvent* s_pLoadingThreadSignal;
	static volatile bool m_bWtf; // volatile: X360 PDB
};

extern const char* UI_LANGUAGES[];

} // namespace _UI

namespace _UI
{
struct TUITextColorSerializer
{
	TUITextColorSerializer(IUIManager* pManager);
	TUITextColor* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	IUIManager* m_pManager;
};
// Creates the fonts of a screen list while they are read from XML.
struct TUIFontSerializer
{
	TUIFontSerializer(IUIManager* pManager);
	TUIFont* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	IUIManager* m_pManager;
};
// Creates the screens of a list from XML. Not used: TUIScreenList::LoadScreens() creates them itself.
struct TUIScreenSerializer
{
	TUIScreenSerializer(TUIScreenList* pScreenList, IUIManager* pManager);
	TUIScreen* operator()(TXMLPropertyFormatter& f, const char* name) const;
private:
	TUIScreenList* m_pScreenList;
	IUIManager* m_pManager;
};
}

#endif
