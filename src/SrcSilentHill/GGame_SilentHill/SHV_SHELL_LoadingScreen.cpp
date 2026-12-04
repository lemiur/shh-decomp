#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_LoadingScreen.h"
#include "StdTrivialMemoryPool.h"













_UI::TUILoadingScreenScript::TUILoadingScreenScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d960f0
	: TUIScript(pMasterScript), m_pLoadingScreenPool(0), m_bTitleScreenActive(false)
{
}

_UI::TUILoadingScreenScript::~TUILoadingScreenScript() // FUNCTION: SHH 0x10d96180
{
	if (m_pLoadingScreenPool)
	{
		delete m_pLoadingScreenPool;
		m_pLoadingScreenPool = 0;
	}
}

void _UI::TUILoadingScreenScript::Init() // FUNCTION: SHH 0x10d96260
{
	if (!m_pLoadingScreenPool)
	{
		m_pLoadingScreenPool = new TTrivialMemoryPool(0, 768 * 1024, 0, PoolUse_LevelStreaming);
		m_pLoadingScreenPool->Init();
	}
}

void _UI::TUILoadingScreenScript::InitInLevel() // FUNCTION: SHH 0x10d96300
{
}



// FUNCTION: SHH 0x10d994c0 ??$rtti_cast@UTUIControllerTextureSwitcher@_UI@@@@YAPAUTUIControllerTextureSwitcher@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerTextureSwitcher* rtti_cast<_UI::TUIControllerTextureSwitcher>(TRTTI*);

// FUNCTION: SHH 0x10d99310 ??1TUIScript@_UI@@UAE@XZ
// FUNCTION: SHH 0x10d99480 ??_GTUILoadingScreenScript@_UI@@UAEPAXI@Z
