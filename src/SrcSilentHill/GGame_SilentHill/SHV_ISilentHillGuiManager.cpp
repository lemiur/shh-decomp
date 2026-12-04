#include "SHV_ISilentHillGuiManager.h"
#include <InstanceManager.h>
#include "SHV_UIScript.h"
#include "StdMem_Track.h"
enum { MANAGERFLAG_UNK400 = 0x400 };

































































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


















































void _UI::ISilentHillUIManager::CleanupSingleton() // FUNCTION: SHH 0x10d53c20
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

















































































































_UI::TUISilentHillScriptInterface* _UI::ISilentHillUIManager::GetSilentHillUIScript() const // FUNCTION: SHH 0x10d54530 // The retail body inlines IUIManager::GetScriptInterface.
{
	TUIScriptInterface* pScriptInterface = m_pScriptInterface;
	return rtti_cast<TUISilentHillScriptInterface>(pScriptInterface);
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





























void _UI::ISilentHillShellManager::InitInLevel() // STUB: SHH 0x10d54ef0 // The game-mode guard needs the canonical TManager_SilentHill declaration.
{
	IUIManager::InitInLevel();
}














































void _UI::ISilentHillShellManager::CleanupSingleton() // FUNCTION: SHH 0x10d55090
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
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

























































bool _UI::ISilentHillLoadingScreenManager::LoadingScreen_Init() // FUNCTION: SHH 0x10d55c40
{
	PreCacheFonts();
	InitializeFonts();

	return ILoadingScreenManager::LoadingScreen_Init();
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
