#include "RenderAPI.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRtti.h"
#include "SHV_SHELL_LoadingScreen.h"
#include "StdTrivialMemoryPool.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"







// Starts with no title screen showing. The memory pool for the tip images is created later, in Init.
_UI::TUILoadingScreenScript::TUILoadingScreenScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d960f0
	: TUIScript(pMasterScript), m_pLoadingScreenPool(0), m_bTitleScreenActive(false)
{
}
// Frees the memory pool of the loading screen images.
_UI::TUILoadingScreenScript::~TUILoadingScreenScript() // FUNCTION: SHH 0x10d96180
{
	if (m_pLoadingScreenPool)
	{
		delete m_pLoadingScreenPool;
		m_pLoadingScreenPool = 0;
	}
}
// Creates the 768 KB pool for the loading screen's texture objects, if needed. Direct3D holds the pixels.
void _UI::TUILoadingScreenScript::Init() // FUNCTION: SHH 0x10d96260
{
	if (!m_pLoadingScreenPool)
	{
		m_pLoadingScreenPool = new TTrivialMemoryPool(0, 768 * 1024, 0, PoolUse_LevelStreaming);
		m_pLoadingScreenPool->Init();
	}
}
// Does nothing. The loading screen has nothing to set up per level.
void _UI::TUILoadingScreenScript::InitInLevel() // FUNCTION: SHH 0x10d96300
{
}

// Adds the tips that fit the level, including those of earlier levels. The M15 levels get none.
void _UI::TUILoadingScreenScript::GetTipListFromLevel(TArray<TIDString>& dPossibleTipList, const TString& levelName) // FUNCTION: SHH 0x10d96310
{
	if (!StrICmp(*levelName, "M01_Nightmare"))
	{
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_3"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_4"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_5"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_6"));
	}
	else if (!StrICmp(*levelName, "M02_SGTown1"))
	{
		GetTipListFromLevel(dPossibleTipList, "M01_Nightmare");

		dPossibleTipList.Add(TIDStringLiteral("SwarmTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("SwarmTip_2"));
	}
	else if (!StrICmp(*levelName, "M03_Alex1"))
	{
		GetTipListFromLevel(dPossibleTipList, "M02_SGTown1");

		dPossibleTipList.Add(TIDStringLiteral("CombatTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_2"));
	}
	else if (!StrICmp(*levelName, "M04_SGTown2"))
	{
		GetTipListFromLevel(dPossibleTipList, "M03_Alex1");

		dPossibleTipList.Add(TIDStringLiteral("LurkerTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("LurkerTip_2"));
	}
	else if (!StrICmp(*levelName, "M05_Hotel"))
	{
		GetTipListFromLevel(dPossibleTipList, "M04_SGTown2");

		dPossibleTipList.Add(TIDStringLiteral("FeralTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("FeralTip_2"));
		dPossibleTipList.Add(TIDStringLiteral("FeralTip_3"));
		dPossibleTipList.Add(TIDStringLiteral("SmogTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("SmogTip_2"));
	}
	else if (!StrICmp(*levelName, "M06_SGTown3"))
	{
		GetTipListFromLevel(dPossibleTipList, "M05_Hotel");
	}
	else if (!StrICmp(*levelName, "M06_SGTown3b"))
	{
		GetTipListFromLevel(dPossibleTipList, "M06_SGTown3");

		dPossibleTipList.Add(TIDStringLiteral("SchismTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("SchismTip_2"));
		dPossibleTipList.Add(TIDStringLiteral("SiamTip_1"));
		dPossibleTipList.Add(TIDStringLiteral("SiamTip_2"));
		dPossibleTipList.Add(TIDStringLiteral("NeedlerTip_2"));
		dPossibleTipList.Add(TIDStringLiteral("NeedlerTip_3"));
	}
	else if (!StrICmp(*levelName, "M07_Descent"))
	{
		GetTipListFromLevel(dPossibleTipList, "M06_SGTown3b");
	}
	else if (!StrICmp(*levelName, "M08_SGTown4"))
	{
		GetTipListFromLevel(dPossibleTipList, "M07_Descent");
	}
	else if (!StrICmp(*levelName, "M08B_SGTown4"))
	{
		GetTipListFromLevel(dPossibleTipList, "M08_SGTown4");
	}
	else if (!StrICmp(*levelName, "M09_Alex2"))
	{
		GetTipListFromLevel(dPossibleTipList, "M08B_SGTown4");
	}
	else if (!StrICmp(*levelName, "m09_050b_lake"))
	{
		GetTipListFromLevel(dPossibleTipList, "M08B_SGTown4");
	}
	else if (!StrICmp(*levelName, "M10A_SHTown1"))
	{
		GetTipListFromLevel(dPossibleTipList, "M09_Alex2");
	}
	else if (!StrICmp(*levelName, "M10B_SHTown2"))
	{
		GetTipListFromLevel(dPossibleTipList, "M10A_SHTown1");

		dPossibleTipList.Add(TIDStringLiteral("OrderTip_1"));
	}
	else if (!StrICmp(*levelName, "M11_Prison"))
	{
		GetTipListFromLevel(dPossibleTipList, "M10B_SHTown2");
	}
	else if (!StrICmp(*levelName, "M12_SHTown3"))
	{
		GetTipListFromLevel(dPossibleTipList, "M11_Prison");
	}
	else if (!StrICmp(*levelName, "M13_Church"))
	{
		GetTipListFromLevel(dPossibleTipList, "M12_SHTown3");
	}
	else if (!StrICmp(*levelName, "M14_Lair"))
	{
		GetTipListFromLevel(dPossibleTipList, "M13_Church");
	}
	else if (!StrICmp(*levelName, "M15_010_010"))
	{
	}
	else if (!StrICmp(*levelName, "M15_020"))
	{
	}
	else if (!StrICmp(*levelName, "M15_030_010"))
	{
	}
	else if (!StrICmp(*levelName, "M15_040"))
	{
	}
	else if (!StrICmp(*levelName, "M15_045_010"))
	{
	}
	else if (!StrICmp(*levelName, "M15_060"))
	{
	}
	else
	{
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_3"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_4"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_5"));
		dPossibleTipList.Add(TIDStringLiteral("CombatTip_6"));
	}
}

// Returns the tip requested by the level script, once, or else a random one from the list for this level.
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


// FUNCTION: SHH 0x10d99310 ??1TUIScript@_UI@@UAE@XZ
// FUNCTION: SHH 0x10d99480 ??_GTUILoadingScreenScript@_UI@@UAEPAXI@Z























// Unlocks the textures of all current tips and empties the memory pool they were loaded into.
void _UI::TUILoadingScreenScript::CleanupMemoryPool() // FUNCTION: SHH 0x10d973e0
{
	if (m_dPossibleTipList.Length())
	{
		for (int i = 0; i < m_dPossibleTipList.Length(); ++i)
		{
			TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController(m_dPossibleTipList[i]));

			if (pController)
			{
				TArray<TUIController*> dChildren;
				pController->GetChildren(dChildren, false);

				for (int j = 0; j < dChildren.Length(); ++j)
				{
					TUIControllerTextureSwitcher* pTextureSwitcher = rtti_cast<TUIControllerTextureSwitcher>(dChildren[j]);

					if (pTextureSwitcher)
					{
						TResource_Base* pResource = IStandard->base.pIF->pRes->GetResource(pTextureSwitcher->GetNewTextureFilename(), RESOURCETYPE_TEXTURE);
						IStandard->base.pIF->Res()->Unlock(pResource, true, false);
						pResource->m_pData = 0;
					}
				}
			}
		}

		m_pLoadingScreenPool->Reset();
	}
}
// Loads the textures of the chosen tips and locks each three times. Only the texture objects use the pool.
void _UI::TUILoadingScreenScript::LockAllTipsIntoMemoryPool() // FUNCTION: SHH 0x10d97680
{
	for (int i = 0; i < m_dPossibleTipList.Length(); ++i)
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController(m_dPossibleTipList[i]));

		if (pController)
		{
			TArray<TUIController*> dChildren;
			pController->GetChildren(dChildren, false);

			for (int j = 0; j < dChildren.Length(); ++j)
			{
				TUIControllerTextureSwitcher* pTextureSwitcher = rtti_cast<TUIControllerTextureSwitcher>(dChildren[j]);

				if (pTextureSwitcher)
				{
					TTrivialMemoryPool::PushMemoryPool(m_pLoadingScreenPool);
					TResource<TRndTexture> pResource = IStandard->base.pIF->pRes->GetResource(pTextureSwitcher->GetNewTextureFilename(), RESOURCETYPE_TEXTURE);
					IStandard->base.pIF->Res()->Lock(pResource.m_pResBase, 0);
					IStandard->base.pIF->Res()->Lock(pResource.m_pResBase, 0);
					IStandard->base.pIF->Res()->Lock(pResource.m_pResBase, 0);
					TTrivialMemoryPool::PopMemoryPool();
				}
			}
		}
	}
}
// Loads the title screen images, then shows them. Only their texture objects use the loading screen's pool.
void _UI::TUILoadingScreenScript::LoadSplashScreenIntoMemoryPool() // FUNCTION: SHH 0x10d97950
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController("LoadSplashScreenIntoMemoryPool"));

	if (pController)
	{
		TArray<TUIController*> dChildren;
		pController->GetChildren(dChildren, false);

		for (int j = 0; j < dChildren.Length(); ++j)
		{
			TUIControllerTextureSwitcher* pTextureSwitcher = rtti_cast<TUIControllerTextureSwitcher>(dChildren[j]);

			if (pTextureSwitcher)
			{
				TTrivialMemoryPool::PushMemoryPool(m_pLoadingScreenPool);
				TResource<TRndTexture> pResource = IStandard->base.pIF->pRes->GetResource(pTextureSwitcher->GetNewTextureFilename(), RESOURCETYPE_TEXTURE);
				IStandard->base.pIF->Res()->Lock(pResource.m_pResBase, 0);
				TTrivialMemoryPool::PopMemoryPool();
			}
		}

		pController->Trigger(0);
	}
}
// Unlocks the title screen images and empties the memory pool they were loaded into.
void _UI::TUILoadingScreenScript::RemoveSplashScreenFromMemoryPool() // FUNCTION: SHH 0x10d97b90
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController("LoadSplashScreenIntoMemoryPool"));

	if (pController)
	{
		TArray<TUIController*> dChildren;
		pController->GetChildren(dChildren, false);

		for (int j = 0; j < dChildren.Length(); ++j)
		{
			TUIControllerTextureSwitcher* pTextureSwitcher = rtti_cast<TUIControllerTextureSwitcher>(dChildren[j]);

			if (pTextureSwitcher)
			{
				TResource_Base* pResource = IStandard->base.pIF->pRes->GetResource(pTextureSwitcher->GetNewTextureFilename(), RESOURCETYPE_TEXTURE);
				IStandard->base.pIF->Res()->Unlock(pResource, false, false);
				pResource->m_pData = 0;
			}
		}
	}

	m_pLoadingScreenPool->Reset();
}
// Picks up to three random tips for the level, puts a tip requested by script among them, and loads them.
void _UI::TUILoadingScreenScript::InitializeTips() // FUNCTION: SHH 0x10d97dd0
{
	CleanupMemoryPool();

	TString levelName = IStandard->base.pIF->pStaticParams->strLevelName;

	m_dPossibleTipList.Clear();
	GetTipListFromLevel(m_dPossibleTipList, levelName);

	while (m_dPossibleTipList.Length() > 3)
	{
		int removeIndex = TGO::RandInt(m_dPossibleTipList.Length());
		m_dPossibleTipList.Remove(removeIndex);
	}

	if (IStandard->base.pIF->pStaticParams->strLoadingScreenTip.Length())
	{
		m_dPossibleTipList.Remove(0);
		m_dPossibleTipList.Add(TIDString(IStandard->base.pIF->pStaticParams->strLoadingScreenTip));
	}

	LockAllTipsIntoMemoryPool();
}
// Runs a loading screen command: title screen or tip set-up. Any other message shows the next tip.
bool _UI::TUILoadingScreenScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10d97f00
{
	if (scriptMessage == TIDStringLiteral("ShouldUseTitleScreen"))
	{
		if ((IStandard->base.pIF->pStaticParams->strLevelName.IsEmpty() || IStandard->base.pIF->pStaticParams->strLevelName == "shell") && !IStandard->base.pIF->pStaticParams->loadPersistentData)
			return true;

		return false;
	}
	else if (scriptMessage == TIDStringLiteral("TitleScreenStart"))
	{
		LoadSplashScreenIntoMemoryPool();
		m_bTitleScreenActive = true;
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("TitleScreenFinished"))
	{
		RemoveSplashScreenFromMemoryPool();
		m_bTitleScreenActive = false;
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("CleanupTips"))
	{
		CleanupMemoryPool();
		return true;
	}
	else if (scriptMessage == TIDStringLiteral("InitializeTips"))
	{
		InitializeTips();
		return true;
	}

	TIDString nextTip;
	GetNextTip(nextTip);

	if (!nextTip.IsEmpty())
	{
		while (m_lastTip == nextTip || (m_dPossibleTipList.Length() > 2 && m_lastTip2 == nextTip))
			GetNextTip(nextTip);
	}

	TUIController* pOffController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController("SingleImage_Animation_StopAll"));

	if (pOffController)
		pOffController->Trigger(0);

	TUIController* pLastController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController(m_lastTip));

	if (pLastController)
	{
		TUIController* pTimer = pLastController->GetChild(TIDStringLiteral("TipRandomTimer"));

		if (pTimer)
			pTimer->Untrigger();
	}

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("LoadingScreen"))->GetController(nextTip));

	if (pController)
		pController->Trigger(0);

	m_lastTip2 = m_lastTip;
	m_lastTip = nextTip;

	return true;
}
