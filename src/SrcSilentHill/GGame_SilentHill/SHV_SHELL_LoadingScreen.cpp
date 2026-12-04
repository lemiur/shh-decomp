#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_LoadingScreen.h"
#include "StdTrivialMemoryPool.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"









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


void _UI::TUILoadingScreenScript::GetTipListFromLevel(TArray<TIDString>& dPossibleTipList, const TString& levelName) // STUB: SHH 0x10d96310
{
	// statement




	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement



	// statement



	// statement



	// statement



	// statement



	// statement





	// statement
	// statement
	// statement
	// statement

}


void _UI::TUILoadingScreenScript::GetNextTip(TIDString& nextTip) // FUNCTION: SHH 0x10d972f0
{
	if (IStandard->base.pIF->pStaticParams->strLoadingScreenTip.Length())
	{
		nextTip = TIDString(IStandard->base.pIF->pStaticParams->strLoadingScreenTip);
		IStandard->base.pIF->pStaticParams->strLoadingScreenTip = "";
	}
	else
	{
		if (m_dPossibleTipList.Length() < 1)
			return;

		nextTip = m_dPossibleTipList[TGO::RandInt(m_dPossibleTipList.Length())];
	}
}

// FUNCTION: SHH 0x10d994c0 ??$rtti_cast@UTUIControllerTextureSwitcher@_UI@@@@YAPAUTUIControllerTextureSwitcher@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerTextureSwitcher* rtti_cast<_UI::TUIControllerTextureSwitcher>(TRTTI*);

// FUNCTION: SHH 0x10d99310 ??1TUIScript@_UI@@UAE@XZ
// FUNCTION: SHH 0x10d99480 ??_GTUILoadingScreenScript@_UI@@UAEPAXI@Z
























void _UI::TUILoadingScreenScript::LockAllTipsIntoMemoryPool() // STUB: SHH 0x10d97680
{
	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement


	// statement

}

void _UI::TUILoadingScreenScript::LoadSplashScreenIntoMemoryPool() // STUB: SHH 0x10d97950
{
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement



	// statement
	// statement
}

void _UI::TUILoadingScreenScript::RemoveSplashScreenFromMemoryPool() // STUB: SHH 0x10d97b90
{
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement
	// statement


	// statement

	// statement
}

void _UI::TUILoadingScreenScript::InitializeTips() // STUB: SHH 0x10d97dd0
{
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement


	// statement

	// statement
	// statement


	// statement
}

bool _UI::TUILoadingScreenScript::Call(TIDString) // STUB: SHH 0x10d97f00
{
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement



	// statement
	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement


	// statement
	// statement

	return false;
}
