#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_ISilentHillGuiManager.h"
#include <InstanceManager.h>
#include "SHV_UIScript.h"
#include "StdMem_Track.h"
enum { MANAGERFLAG_UNK400 = 0x400 };
#include "SHV_Main.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "CommandManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdOS/StdThreading.h"
#include "StdGlobalResource.h"
#include "../../SrcCore/GCore/TFontManager.h"
#include "../../SrcCore/GCore/GObjects/IInteractiveMesh.h"
#include "SHV_ITip.h"
#include "SHV_SHELL_PopupMessage.h"
// GLOBAL: SHH 0x118f8650
static const char* g_AllFonts[] = { "shv_digital_font", "shv_fontcento01", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8660
static const char* g_NormalFonts[] = { "shv_digital_font", "shv_fontcento01", 0 };
// GLOBAL: SHH 0x118f866c
static const char* g_JapaneseFonts[] = { "shv_digital_font", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8678
static const char* g_AllLoadingScreenFonts[] = { "shv_fontcento01", "shv_font_japanese", 0 };
// GLOBAL: SHH 0x118f8684
static const char* g_NormalLoadingScreenFonts[] = { "shv_fontcento01", 0 };
// GLOBAL: SHH 0x118f868c
static const char* g_JapaneseLoadingScreenFonts[] = { "shv_font_japanese", 0 };
namespace _UI { int s_bStillLoading = 1; } // GLOBAL: SHH 0x118f8694
enum { RESOURCEFLAG_FONT_UNK2000 = 0x2000 };





































// Registers the in-game UI manager with the instance manager, so that it can be created by name.
namespace _UI { INSTANCE_IMPLEMENT(ISilentHillUIManager, IUIManager) } // FUNCTION: SHH 0x10d53660 // FUNCTION: SHH 0x10d53670 // FUNCTION: SHH 0x10d53680 // FUNCTION: SHH 0x10d53690 // FUNCTION: SHH 0x10d536a0
// Registers as a singleton and creates the script interface for the in-game screens.
_UI::ISilentHillUIManager::ISilentHillUIManager() // FUNCTION: SHH 0x10d536e0
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}

// Nothing to release here. The base class deletes the screens and the script interface.
_UI::ISilentHillUIManager::~ISilentHillUIManager() // FUNCTION: SHH 0x10d53750
{
}

// Creates the interface that gives access to the scripts behind the in-game screens.
_UI::TUIScriptInterface* _UI::ISilentHillUIManager::CreateScriptInterface() // FUNCTION: SHH 0x10d53770
{
	return new TUISilentHillScriptInterface(this);
}
// Names the file that defines the in-game screens.
const char* _UI::ISilentHillUIManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d537f0
{
	return "game.xml";
}

// Requests the fonts and loads the in-game screens. The base class step runs twice.
void _UI::ISilentHillUIManager::PreCache() // FUNCTION: SHH 0x10d53800
{
	PreCacheFonts();

	SetXMLFileName(GetSilentHillXMLFileName());
	IUIManager::PreCache();

	// The PC build calls the base precache twice.
	IUIManager::PreCache();
}
void _UI::ISilentHillUIManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d53880
{
}


// Loads the fonts and sets up the screens, from game.xml if no other file was set.
bool _UI::ISilentHillUIManager::Init() // FUNCTION: SHH 0x10d53890
{
	if (m_xmlFileName.IsEmpty())
	{
		SetXMLFileName(GetSilentHillXMLFileName());
	}

	InitializeFonts();

	return IUIManager::Init();
}
// Turns off the combat wheel and the quick inventory in the m15 levels.
void _UI::ISilentHillUIManager::InitInLevel() // FUNCTION: SHH 0x10d53940
{
	bool bDisableWheel = false;
	char levelName[4];
	StrNCpy(levelName, *IStandard->base.pIF->pStaticParams->levelName, 3);
	levelName[3] = 0;
	if (StrICmp(levelName, "m15") == 0)
		bDisableWheel = true;
	if (bDisableWheel)
	{
		GetSilentHillUIScript()->CombatWheel_DisableWheel(true);
		GetSilentHillUIScript()->QuickInventory_DisableWheel(true);
	}
	IUIManager::InitInLevel();
}
// Updates the in-game screens. Does nothing in the main menu, which has its own manager.
void _UI::ISilentHillUIManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d539d0
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}

// Draws the in-game screens. Subtitles, popups and the pause title are drawn even with the HUD off.
void _UI::ISilentHillUIManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10d53a00
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell)
		return;

	if (!TGO::IsHUDEnabled())
	{
		GetSilentHillUIScript()->Subtitle_ForceRender();
		GetSilentHillUIScript()->PopupMessage_ForceRender();

		IUIManager* pManager = IUIManager::Instance();
		if (pManager && pManager->GetScreenList())
		{
			TUIScreen* pScreen = pManager->GetScreenList()->GetScreen(TIDStringLiteral("ForegroundScreen"));
			if (pScreen)
			{
				TUIScreenItem* pItem = pScreen->GetScreenItem("GamePaused_Title");
				if (pItem && pItem->IsVisible())
					pItem->Render();
			}
		}
	}

	IUIManager::RenderSetup(params);
}
// Links itself to the interactive meshes at map start. At unload, gives back input and the m15 wheels.
void _UI::ISilentHillUIManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d53b30
{
	if (eEvent == IObject::MAPEVENT_PreStart)
	{
		TInteractiveMeshManager::GetSingleton()->m_pGuiManager = this;
	}
	else if (eEvent == IObject::MAPEVENT_Unload)
	{
		if (!IsInputEnabled())
			SetInputEnabled(true);

		bool bDisableWheel = false;
		char levelName[4];
		StrNCpy(levelName, *IStandard->base.pIF->pStaticParams->levelName, 3);
		levelName[3] = 0;
		if (StrICmp(levelName, "m15") == 0)
			bDisableWheel = true;
		if (bDisableWheel)
		{
			GetSilentHillUIScript()->CombatWheel_DisableWheel(false);
			GetSilentHillUIScript()->QuickInventory_DisableWheel(false);
		}
		m_pScriptInterface->OnMapUnload();
	}

	IUIManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}
// Lets the screen scripts drop their level data, then cleans up the base class.
void _UI::ISilentHillUIManager::CleanupSingleton() // FUNCTION: SHH 0x10d53c20
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}
// Requests the textures and definitions of all fonts, whatever the language.
void _UI::ISilentHillUIManager::PreCacheFonts() // FUNCTION: SHH 0x10d53c50
{
	for (unsigned int i = 0; g_AllFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}
// Loads the fonts for the current language: the Japanese set or the normal one.
void _UI::ISilentHillUIManager::InitializeFonts() // FUNCTION: SHH 0x10d53e50
{
	if (!m_bFirstInit)
		return;

	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalFonts[i]);
	}
}
// Unloads the fonts of the current language. Nothing calls this.
void _UI::ISilentHillUIManager::DestroyFonts() // FUNCTION: SHH 0x10d53ef0
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalFonts[i]));
	}
}
// Creates the game's own controllers by name: popup message trigger and button icon changer.
_UI::TUIController* _UI::ISilentHillUIManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54020
{
	if (StrICmp(name, "PopupMessageTrigger") == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}
// Creates the game's tip item by name, and leaves every other name to the base class.
_UI::TUIScreenItem* _UI::ISilentHillUIManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54180
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}
// Shows a tip as on-screen text for time seconds, or until it is removed if time is 0 or less.
void _UI::ISilentHillUIManager::TriggerTip(TIDString tidTip, float time, bool, unsigned char) // FUNCTION: SHH 0x10d54260
{
	GetSilentHillUIScript()->TextMessage_Queue(tidTip, TIDStringLiteral("White"), time, 1, 3, false);
}
// Removes a tip from the screen or the queue. Always returns false.
bool _UI::ISilentHillUIManager::UntriggerTip(TIDString tidTip) // FUNCTION: SHH 0x10d54320
{
	if (tidTip.IsEmpty())
		return false;

	GetSilentHillUIScript()->TextMessage_Remove(tidTip);
	return false;
}
// Shows a text message that stays until UntriggerText removes it.
void _UI::ISilentHillUIManager::TriggerText(TIDString tidText) // FUNCTION: SHH 0x10d543d0
{
	GetSilentHillUIScript()->TextMessage_Queue(tidText, TIDStringLiteral("White"), -1.0f, 1, 3, false);
}
// Removes a text message from the screen or the queue.
void _UI::ISilentHillUIManager::UntriggerText(TIDString tidText) // FUNCTION: SHH 0x10d54490
{
	if (tidText.IsEmpty())
		return;

	GetSilentHillUIScript()->TextMessage_Remove(tidText);
}













// Returns the script interface as the game's own type, or null if it is of another type.
_UI::TUISilentHillScriptInterface* _UI::ISilentHillUIManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d54530 // The retail body inlines IUIManager::GetScriptInterface.
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
}
bool _UI::ISilentHillUIManager::IsInspectionMeshActive() const // FUNCTION: SHH 0x10d54560
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)

		return pMesh->IsVisible();


	return false;
}
// Shows a model for close inspection.
void _UI::ISilentHillUIManager::TriggerInspectionMesh(const TString& meshName) // FUNCTION: SHH 0x10d54610
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetMesh(meshName);
		pMesh->SetVisible(true);
	}
}
// Hides the inspected model or weapon and releases it.
void _UI::ISilentHillUIManager::UntriggerInspectionMesh() // FUNCTION: SHH 0x10d546c0
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetVisible(false);
		pMesh->Release();
	}
}
// Shows a weapon for close inspection and hides the part of its model that has the name glowName.
void _UI::ISilentHillUIManager::TriggerInspectionWeapon(const IWeapon* pWeapon, TIDString& glowName) // FUNCTION: SHH 0x10d54770
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetWeapon(pWeapon, glowName);
		pMesh->SetVisible(true);
	}
}

// Turns the inspected model to the given angles and updates it at once.
void _UI::ISilentHillUIManager::SetInspectionMeshOrientation(int xRotation, int yRotation, int zRotation) // FUNCTION: SHH 0x10d54830
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetXRotation(static_cast<float>(xRotation));
		pMesh->SetYRotation(static_cast<float>(yRotation));
		pMesh->SetZRotation(static_cast<float>(zRotation));
		pMesh->UpdateMesh(0.0f);
	}
}
// Moves the inspected model closer or further away. Only its depth changes.
void _UI::ISilentHillUIManager::SetInspectionMeshDepth(float depth) // FUNCTION: SHH 0x10d54910
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		TVector position;
		pMesh->GetBasePosition(position);
		position.z = depth;
		pMesh->SetBasePosition(position);
		pMesh->UpdateMesh(0.0f);
	}
}
// Moves the inspected model to a new base position and updates it at once.
void _UI::ISilentHillUIManager::SetInspectionMeshOffset(TVector& offset) // FUNCTION: SHH 0x10d54a20
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetBasePosition(offset);
		pMesh->UpdateMesh(0.0f);
	}
}

// Returns true while the HUD is the current screen, so with no menu or other screen in front.
bool _UI::ISilentHillUIManager::IsHudScreenActive() const // FUNCTION: SHH 0x10d54af0
{
	TUIScreen* pScreen = GetScreenList()->GetCurrentScreen();

	if (!pScreen)
		return false;

	if (pScreen->GetName() != TIDStringLiteral("HUD"))
		return false;

	return true;
}





// Registers the main menu manager with the instance manager, so that it can be created by name.
namespace _UI { INSTANCE_IMPLEMENT(ISilentHillShellManager, IUIManager) } // FUNCTION: SHH 0x10d54c10 // FUNCTION: SHH 0x10d54c20 // FUNCTION: SHH 0x10d54c30 // FUNCTION: SHH 0x10d54c40 // FUNCTION: SHH 0x10d54c50
// Registers as a singleton and creates the script interface for the main menu screens.
_UI::ISilentHillShellManager::ISilentHillShellManager() // FUNCTION: SHH 0x10d54c90
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}

// Nothing to release here. The base class deletes the menu screens and their script interface.
_UI::ISilentHillShellManager::~ISilentHillShellManager() // FUNCTION: SHH 0x10d54d00
{
}

// Creates the interface that gives access to the scripts behind the main menu screens.
_UI::TUIScriptInterface* _UI::ISilentHillShellManager::CreateScriptInterface() // FUNCTION: SHH 0x10d54d20
{
	return new TUISilentHillScriptInterface(this);
}
// Names the file that defines the main menu screens.
const char* _UI::ISilentHillShellManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d54da0
{
	return "shell.xml";
}
// Does nothing. The menu screens are loaded in PreCacheForLevelSpecificSingleton instead.
void _UI::ISilentHillShellManager::PreCache() // FUNCTION: SHH 0x10d54db0
{
}

// Loads the screens from shell.xml, but only in the main menu.
void _UI::ISilentHillShellManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d54dc0
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;


	SetXMLFileName(GetSilentHillXMLFileName());
	IUIManager::PreCache();
}
// Creates the camera, but sets up the screens only if level memory is in use. Always returns true.
bool _UI::ISilentHillShellManager::Init() // FUNCTION: SHH 0x10d54e40
{


	if (!m_pObjectTickData)
		m_pObjectTickData = new TObjectTickData;


	CreateUICamera();


	if (Mem_IsInLevelHeap())
		IUIManager::Init();

	return true;
}
// Prepares the screens for the level, but only in the main menu.
void _UI::ISilentHillShellManager::InitInLevel() // FUNCTION: SHH 0x10d54ef0
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::InitInLevel();
}

// Updates the screens, but only in the main menu.
void _UI::ISilentHillShellManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d54f10
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}

// Draws the screens, but only in the main menu.
void _UI::ISilentHillShellManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10d54f40
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::RenderSetup(params);
}

// In the main menu: loads the fonts at map start and locks the input of characters until the map unloads.
void _UI::ISilentHillShellManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10d54f70
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;

	if (eEvent == IObject::MAPEVENT_PreStart)
	{
		if (m_xmlFileName.IsEmpty())
			SetXMLFileName(GetSilentHillXMLFileName());

		InitializeFonts();
	}
	else if (eEvent == IObject::MAPEVENT_PostStart)
	{
		for (int i = 0; i < 4; i++)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(i, true, true);
	}
	else if (eEvent == IObject::MAPEVENT_Unload)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ClearLockedInputStream();
	}


	IUIManager::Singleton_OnMapEvent(szMapName, eEvent, flags);
}
// Lets the menu scripts drop their level data, then cleans up the base class.
void _UI::ISilentHillShellManager::CleanupSingleton() // FUNCTION: SHH 0x10d55090
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}
// Requests the textures and definitions of all fonts for the main menu. Nothing calls this.
void _UI::ISilentHillShellManager::PreCacheFonts() // FUNCTION: SHH 0x10d550c0
{
	for (unsigned int i = 0; g_AllFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}
// Loads the main menu fonts for the current language: the Japanese set or the normal one.
void _UI::ISilentHillShellManager::InitializeFonts() // FUNCTION: SHH 0x10d552c0
{
	if (!m_bFirstInit)
		return;

	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalFonts[i]);
	}
}
// Unloads the main menu fonts of the current language. Nothing calls this.
void _UI::ISilentHillShellManager::DestroyFonts() // FUNCTION: SHH 0x10d55360
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalFonts[i]));
	}
}
// Creates the same two game controllers by name for the main menu as the in-game manager does.
_UI::TUIController* _UI::ISilentHillShellManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d55490
{
	if (StrICmp(name, "PopupMessageTrigger") == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}
// Creates the tip item by name for the main menu. Other names go to the base class.
_UI::TUIScreenItem* _UI::ISilentHillShellManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d555f0
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}













// Returns the main menu's script interface as the game's own type, or null if it is of another type.
_UI::TUISilentHillScriptInterface* _UI::ISilentHillShellManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d556d0 // The retail body inlines IUIManager::GetScriptInterface.
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
}































// Registers the loading screen manager with the instance manager, so that it can be created by name.
namespace _UI { INSTANCE_IMPLEMENT(ISilentHillLoadingScreenManager, ILoadingScreenManager) } // FUNCTION: SHH 0x10d55700 // FUNCTION: SHH 0x10d55710 // FUNCTION: SHH 0x10d55720 // FUNCTION: SHH 0x10d55730 // FUNCTION: SHH 0x10d55740
// Creates the script interface for the loading screen.
_UI::ISilentHillLoadingScreenManager::ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d55780
{
	SetScriptInterface(CreateScriptInterface());
}
// Releases nothing itself. The fonts go in LoadingScreen_Destroy.
_UI::ISilentHillLoadingScreenManager::~ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d557e0
{
}

// Creates the interface that gives access to the script behind the loading screen.
_UI::TUIScriptInterface* _UI::ISilentHillLoadingScreenManager::CreateScriptInterface() // FUNCTION: SHH 0x10d55800
{
	return new TUISilentHillLoadingScreenScriptInterface(this);
}
// Requests the fonts that the loading screen needs, for every language.
void _UI::ISilentHillLoadingScreenManager::PreCacheFonts() // FUNCTION: SHH 0x10d55880
{
	for (unsigned int i = 0; g_AllLoadingScreenFonts[i] != 0; ++i)
	{
		TResource_Base* pResource = IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_TEXTURE, 0);
		if (pResource)
			pResource->m_flags |= RESOURCEFLAG_FONT_UNK2000;

		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(g_AllLoadingScreenFonts[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(g_AllLoadingScreenFonts[i], RESOURCETYPE_XML, 0);
		}
	}
}
// Loads the loading screen font for the current language.
void _UI::ISilentHillLoadingScreenManager::InitializeFonts() // FUNCTION: SHH 0x10d55a80
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_JapaneseLoadingScreenFonts[i]);
	}
	else
	{
		for (unsigned int i = 0; g_NormalLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->LoadFont(g_NormalLoadingScreenFonts[i]);
	}
}
// Unloads the loading screen font of the current language.
void _UI::ISilentHillLoadingScreenManager::DestroyFonts() // FUNCTION: SHH 0x10d55b10
{
	if (GetUILanguage() == UILanguage_Japanese)
	{
		for (unsigned int i = 0; g_JapaneseLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_JapaneseLoadingScreenFonts[i]));
	}
	else
	{
		for (unsigned int i = 0; g_NormalLoadingScreenFonts[i] != 0; ++i)
			TGO::GetFontManager()->UnloadFont(TIDStringLiteral(g_NormalLoadingScreenFonts[i]));
	}
}
// Loads the fonts and then sets up the loading screen. Returns whether the setup worked.
bool _UI::ISilentHillLoadingScreenManager::LoadingScreen_Init() // FUNCTION: SHH 0x10d55c40
{
	PreCacheFonts();
	InitializeFonts();

	return ILoadingScreenManager::LoadingScreen_Init();
}

// Waits until the title screen has finished and then turns the loading screen off. Does not wait while a pak
// file is being built.
void _UI::ISilentHillLoadingScreenManager::LoadingScreen_Disable() // FUNCTION: SHH 0x10d55c70
{

	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{
		// Retail leaves this branch empty: pak creation skips the title-screen wait.
	}
	else
	{
		while (GetSilentHillLoadingScreenScript()->LoadingScreen_IsTitleScreenLoading())
		{
			Threading_Sleep(50.0f, true);
		}
	}

	ILoadingScreenManager::LoadingScreen_Disable();

}
// Unloads the fonts and then removes the loading screen.
void _UI::ISilentHillLoadingScreenManager::LoadingScreen_Destroy() // FUNCTION: SHH 0x10d55d10
{
	DestroyFonts();
	ILoadingScreenManager::LoadingScreen_Destroy();
}

// Returns the loading screen's script interface, or null if it is of another type.
_UI::TUISilentHillLoadingScreenScriptInterface* _UI::ISilentHillLoadingScreenManager::GetSilentHillLoadingScreenScript() const // FUNCTION: SHH 0x10d55d30
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillLoadingScreenScriptInterface>(pScriptInterface);
}




// FUNCTION: SHH 0x10d56850 ??_EISilentHillUIManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d569d0 ??_GISilentHillShellManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d56fb0 ??_G?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d57350 ??_E?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d56c60 ?CreateInstance@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d56de0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d56e10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d57000 ?CreateInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d57180 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d571b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d56b80 ??$rtti_cast@UTUISilentHillScriptInterface@_UI@@@@YAPAUTUISilentHillScriptInterface@_UI@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10d56bf0 ??$rtti_cast@UTUISilentHillLoadingScreenScriptInterface@_UI@@@@YAPAUTUISilentHillLoadingScreenScriptInterface@_UI@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10d56b40 ??_GISilentHillLoadingScreenManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d576f0 ??_E?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d573a0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10d57520 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10d57550 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@MAEPAUIInstance@@XZ

