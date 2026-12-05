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
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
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

enum { RESOURCEFLAG_FONT_UNK2000 = 0x2000 };







































namespace _UI { INSTANCE_IMPLEMENT(ISilentHillUIManager, IUIManager) } // FUNCTION: SHH 0x10d53660 // FUNCTION: SHH 0x10d53670 // FUNCTION: SHH 0x10d53680 // FUNCTION: SHH 0x10d53690 // FUNCTION: SHH 0x10d536a0

_UI::ISilentHillUIManager::ISilentHillUIManager() // FUNCTION: SHH 0x10d536e0
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}


_UI::ISilentHillUIManager::~ISilentHillUIManager() // FUNCTION: SHH 0x10d53750
{
}


_UI::TUIScriptInterface* _UI::ISilentHillUIManager::CreateScriptInterface() // FUNCTION: SHH 0x10d53770
{
	return new TUISilentHillScriptInterface(this);
}

const char* _UI::ISilentHillUIManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d537f0
{
	return "game.xml";
}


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



bool _UI::ISilentHillUIManager::Init() // FUNCTION: SHH 0x10d53890
{
	if (m_xmlFileName.IsEmpty())
	{
		SetXMLFileName(GetSilentHillXMLFileName());
	}

	InitializeFonts();

	return IUIManager::Init();
}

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

void _UI::ISilentHillUIManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d539d0
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}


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

void _UI::ISilentHillUIManager::CleanupSingleton() // FUNCTION: SHH 0x10d53c20
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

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

_UI::TUIController* _UI::ISilentHillUIManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54020
{
	if (StrICmp(name, "PopupMessageTrigger") == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}

_UI::TUIScreenItem* _UI::ISilentHillUIManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d54180
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}

void _UI::ISilentHillUIManager::TriggerTip(TIDString tidTip, float time, bool, unsigned char) // FUNCTION: SHH 0x10d54260
{
	GetSilentHillUIScript()->TextMessage_Queue(tidTip, TIDStringLiteral("White"), time, 1, 3, false);
}

bool _UI::ISilentHillUIManager::UntriggerTip(TIDString tidTip) // FUNCTION: SHH 0x10d54320
{
	if (tidTip.IsEmpty())
		return false;

	GetSilentHillUIScript()->TextMessage_Remove(tidTip);
	return false;
}

void _UI::ISilentHillUIManager::TriggerText(TIDString tidText) // FUNCTION: SHH 0x10d543d0
{
	GetSilentHillUIScript()->TextMessage_Queue(tidText, TIDStringLiteral("White"), -1.0f, 1, 3, false);
}

void _UI::ISilentHillUIManager::UntriggerText(TIDString tidText) // FUNCTION: SHH 0x10d54490
{
	if (tidText.IsEmpty())
		return;

	GetSilentHillUIScript()->TextMessage_Remove(tidText);
}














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

void _UI::ISilentHillUIManager::TriggerInspectionMesh(const TString& meshName) // FUNCTION: SHH 0x10d54610
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetMesh(meshName);
		pMesh->SetVisible(true);
	}
}

void _UI::ISilentHillUIManager::UntriggerInspectionMesh() // FUNCTION: SHH 0x10d546c0
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetVisible(false);
		pMesh->Release();
	}
}

void _UI::ISilentHillUIManager::TriggerInspectionWeapon(const IWeapon* pWeapon, TIDString& glowName) // FUNCTION: SHH 0x10d54770
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetWeapon(pWeapon, glowName);
		pMesh->SetVisible(true);
	}
}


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

void _UI::ISilentHillUIManager::SetInspectionMeshOffset(TVector& offset) // FUNCTION: SHH 0x10d54a20
{
	TUIMeshScreenItem* pMesh = rtti_cast<TUIMeshScreenItem>(GetScreenItem(TIDStringLiteral("InspectionMesh")));

	if (pMesh)
	{
		pMesh->SetBasePosition(offset);
		pMesh->UpdateMesh(0.0f);
	}
}


bool _UI::ISilentHillUIManager::IsHudScreenActive() const // FUNCTION: SHH 0x10d54af0
{
	TUIScreen* pScreen = GetScreenList()->GetCurrentScreen();

	if (!pScreen)
		return false;

	if (pScreen->GetName() != TIDStringLiteral("HUD"))
		return false;

	return true;
}






namespace _UI { INSTANCE_IMPLEMENT(ISilentHillShellManager, IUIManager) } // FUNCTION: SHH 0x10d54c10 // FUNCTION: SHH 0x10d54c20 // FUNCTION: SHH 0x10d54c30 // FUNCTION: SHH 0x10d54c40 // FUNCTION: SHH 0x10d54c50

_UI::ISilentHillShellManager::ISilentHillShellManager() // FUNCTION: SHH 0x10d54c90
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK400;
	SetScriptInterface(CreateScriptInterface());
}


_UI::ISilentHillShellManager::~ISilentHillShellManager() // FUNCTION: SHH 0x10d54d00
{
}


_UI::TUIScriptInterface* _UI::ISilentHillShellManager::CreateScriptInterface() // FUNCTION: SHH 0x10d54d20
{
	return new TUISilentHillScriptInterface(this);
}

const char* _UI::ISilentHillShellManager::GetSilentHillXMLFileName() // FUNCTION: SHH 0x10d54da0
{
	return "shell.xml";
}

void _UI::ISilentHillShellManager::PreCache() // FUNCTION: SHH 0x10d54db0
{
}


void _UI::ISilentHillShellManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d54dc0
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;


	SetXMLFileName(GetSilentHillXMLFileName());
	IUIManager::PreCache();
}

bool _UI::ISilentHillShellManager::Init() // FUNCTION: SHH 0x10d54e40
{


	if (!m_pObjectTickData)
		m_pObjectTickData = new TObjectTickData;


	CreateUICamera();


	if (Mem_IsInLevelHeap())
		IUIManager::Init();

	return true;
}

void _UI::ISilentHillShellManager::InitInLevel() // FUNCTION: SHH 0x10d54ef0
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::InitInLevel();
}


void _UI::ISilentHillShellManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10d54f10
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::Tick(params);
}


void _UI::ISilentHillShellManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x10d54f40
{
	if (TManager_SilentHill::GameMode() != GAMEMODE_Shell)
		return;
	IUIManager::RenderSetup(params);
}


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

void _UI::ISilentHillShellManager::CleanupSingleton() // FUNCTION: SHH 0x10d55090
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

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

_UI::TUIController* _UI::ISilentHillShellManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d55490
{
	if (StrICmp(name, "PopupMessageTrigger") == 0) { TUIControllerPopupMessageTrigger* p = new TUIControllerPopupMessageTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, TUIControllerButtonIconChanger::XML_GetName()) == 0) { TUIControllerButtonIconChanger* p = new TUIControllerButtonIconChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomControllers(f, name, pParent, pScreen, bSerialize);
}

_UI::TUIScreenItem* _UI::ISilentHillShellManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x10d555f0
{
	if (StrICmp(name, TUITipScreenItem::XML_GetName()) == 0) { TUITipScreenItem* p = new TUITipScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	return IUIManager::ConstructCustomScreenItems(f, name, pParent, pScreen, bSerialize);
}














_UI::TUISilentHillScriptInterface* _UI::ISilentHillShellManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d556d0 // The retail body inlines IUIManager::GetScriptInterface.
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
}
































namespace _UI { INSTANCE_IMPLEMENT(ISilentHillLoadingScreenManager, ILoadingScreenManager) } // FUNCTION: SHH 0x10d55700 // FUNCTION: SHH 0x10d55710 // FUNCTION: SHH 0x10d55720 // FUNCTION: SHH 0x10d55730 // FUNCTION: SHH 0x10d55740

_UI::ISilentHillLoadingScreenManager::ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d55780
{
	SetScriptInterface(CreateScriptInterface());
}

_UI::ISilentHillLoadingScreenManager::~ISilentHillLoadingScreenManager() // FUNCTION: SHH 0x10d557e0
{
}


_UI::TUIScriptInterface* _UI::ISilentHillLoadingScreenManager::CreateScriptInterface() // FUNCTION: SHH 0x10d55800
{
	return new TUISilentHillLoadingScreenScriptInterface(this);
}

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

bool _UI::ISilentHillLoadingScreenManager::LoadingScreen_Init() // FUNCTION: SHH 0x10d55c40
{
	PreCacheFonts();
	InitializeFonts();

	return ILoadingScreenManager::LoadingScreen_Init();
}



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

void _UI::ISilentHillLoadingScreenManager::LoadingScreen_Destroy() // FUNCTION: SHH 0x10d55d10
{
	DestroyFonts();
	ILoadingScreenManager::LoadingScreen_Destroy();
}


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
template IInstance* TScriptDefTemplate<_UI::ISilentHillUIManager>::CreateInstance();
// FUNCTION: SHH 0x10d56de0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillUIManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d56e10 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillUIManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ISilentHillUIManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d57000 ?CreateInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ISilentHillShellManager>::CreateInstance();
// FUNCTION: SHH 0x10d57180 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillShellManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d571b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillShellManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ISilentHillShellManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x10d56b80 ??$rtti_cast@UTUISilentHillScriptInterface@_UI@@@@YAPAUTUISilentHillScriptInterface@_UI@@PAUTRTTI@@@Z
template _UI::TUISilentHillScriptInterface* rtti_cast<_UI::TUISilentHillScriptInterface>(TRTTI*);

// FUNCTION: SHH 0x10d56bf0 ??$rtti_cast@UTUISilentHillLoadingScreenScriptInterface@_UI@@@@YAPAUTUISilentHillLoadingScreenScriptInterface@_UI@@PAUTRTTI@@@Z
template _UI::TUISilentHillLoadingScreenScriptInterface* rtti_cast<_UI::TUISilentHillLoadingScreenScriptInterface>(TRTTI*);

// FUNCTION: SHH 0x10d56b40 ??_GISilentHillLoadingScreenManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d576f0 ??_E?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d573a0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::CreateInstance();
// FUNCTION: SHH 0x10d57520 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::GetTypeInfo();
// FUNCTION: SHH 0x10d57550 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillLoadingScreenManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ISilentHillLoadingScreenManager>::CreateDefaultInstance();
