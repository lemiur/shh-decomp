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












void _UI::ISilentHillUIManager::PreCacheForLevelSpecificSingleton() // FUNCTION: SHH 0x10d53880
{
}
































































void _UI::ISilentHillUIManager::CleanupSingleton() // FUNCTION: SHH 0x10d53c20
{
	GetSilentHillUIScript()->CleanupLevelData();
	IUIManager::CleanupSingleton();
}

















































































































_UI::TUISilentHillScriptInterface* _UI::ISilentHillUIManager::GetSilentHillUIScript() const // STUB: SHH 0x10d54530 // The retail body inlines IUIManager::GetScriptInterface.
{
	return rtti_cast<TUISilentHillScriptInterface>(GetScriptInterface());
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






















































































_UI::TUISilentHillScriptInterface* _UI::ISilentHillShellManager::GetSilentHillUIScript() const // STUB: SHH 0x10d556d0 // The retail body inlines IUIManager::GetScriptInterface.
{
	return rtti_cast<TUISilentHillScriptInterface>(GetScriptInterface());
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
