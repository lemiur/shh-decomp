#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_Credits.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdFileName.h"
#include "StdDynArray.hpp"
#include "StdTextReader.h"
#include "SHV_Main.h"
#include "SHV_AchievementSystem.h"
#include "GO.h"





















_UI::TUICreditsScript::TUICreditsScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d8cc10
	: TUISilentHillScript(pMasterScript), m_timeUntilNextCredit(0.0f), m_currentCreditIndex(0), m_currentCreditScreenItemIndex(0)
{
}

_UI::TUICreditsScript::~TUICreditsScript() // FUNCTION: SHH 0x10d8cca0
{
}


void _UI::TUICreditsScript::PreCache() // FUNCTION: SHH 0x10d8cd10
{
	IStandard->base.pIF->pRes->PreCache("SHVcredits", RESOURCETYPE_STANDARDTEXT, 0);
}
void _UI::TUICreditsScript::OnMapUnload() // FUNCTION: SHH 0x10d8cd80
{
	if (TManager_SilentHill::GameMode() == GAMEMODE_Game)
	{
		if (GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen())
		{
			if (GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("CreditsScreen"))
			{
				GetSilentHillScriptInterface()->GetManager()->GetScreenList()->ChangeCurrentScreen(TIDStringLiteral("HUD"));
			}
		}
	}
}

void _UI::TUICreditsScript::Init() // FUNCTION: SHH 0x10d8cf70
{
	m_dCreditsList.Clear();

	TTextReaderParams textParams("", "\n", "", "#");
	textParams.bReturnBlankEntries = true;

	TResource<TTextReader> pTextReader;
	IStandard->base.pIF->pRes->GetResource(pTextReader, TString("%s\\%s", "GameInfo", "SHVcredits"), RESOURCETYPE_STANDARDTEXT);

	IStandard->base.pIF->Res()->Lock(pTextReader.m_pResBase, &textParams);
	if (!pTextReader.IsPtrValid())
		return;

	for (unsigned int i = 0; i < pTextReader->nStrings; ++i)
	{
		TString currentLine(pTextReader->GetString(i));
		m_dCreditsList.Add(currentLine);
	}

	IStandard->base.pIF->Res()->Unlock(pTextReader.m_pResBase, false, false);
}

bool _UI::TUICreditsScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10d8d1a0
{


	m_currentCreditScreenItemIndex = 0; m_currentCreditIndex = 0; m_timeUntilNextCredit = 0.0f;

	ResetCreditMovers();

	return true;
}

void _UI::TUICreditsScript::Tick(float elapsed) // FUNCTION: SHH 0x10d8d220
{
	if (GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName() != TIDStringLiteral("CreditsScreen"))
	{
		return;
	}

	if (TManager_SilentHill::GameMode() == GAMEMODE_Game &&
		ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger &&
		TGO::GetButton(0x30, GetSilentHillScriptInterface()->GetPlayerInputStream(), true))
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetController("CreditsFadeOut"));
		if (pController)
		{
			pController->Trigger(0);
		}
		if (ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger)
		{
			ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger->FinishCredits();
		}
	}

	if (m_timeUntilNextCredit > 0.0f)
	{
		m_timeUntilNextCredit -= elapsed;
		return;
	}

	if (m_currentCreditIndex >= m_dCreditsList.Length())
	{
		static float s_letCreditsFinish = 12.0f;
		s_letCreditsFinish -= elapsed;
		if (s_letCreditsFinish < 0.0f)
		{
			s_letCreditsFinish = 12.0f;
			if (TManager_SilentHill::GameMode() == GAMEMODE_Game)
			{
				if (ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger)
				{
					ISilentHillCreditsTrigger::m_sCurrentCreditsTrigger->FinishCredits();
				}
			}
			else
			{
				TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetController("SwitchToStartScreen"));
				if (pController)
				{
					pController->Trigger(0);
				}
			}
		}
		return;
	}

	TString creditText = m_dCreditsList[m_currentCreditIndex];

	if (creditText == "<space>")
	{
		m_timeUntilNextCredit = 1.25f;
	}
	else if (creditText == "<havoklogo>")
	{
		TUIControllerMovementTimer* pNextCreditMover = rtti_cast<TUIControllerMovementTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetController("HavokLogo_Mover"));
		if (pNextCreditMover)
		{
			pNextCreditMover->Trigger(0);
		}
		m_timeUntilNextCredit = 0.5f;
		++m_currentCreditIndex;
		return;
	}
	else
	{
		m_timeUntilNextCredit = 0.5f;
	}

	TUINonLocalizedTextScreenItem* pNextCredit = GetNextCredit();
	if (pNextCredit)
	{
		pNextCredit->SetNonLocalizedText(creditText);
	}

	TUIControllerMovementTimer* pNextCreditMover = GetNextCreditMover();
	if (pNextCreditMover)
	{
		pNextCreditMover->Trigger(0);
	}

	++m_currentCreditIndex;
	IncrementCreditScreenItemIndex();
}


void _UI::TUICreditsScript::IncrementCreditScreenItemIndex() // FUNCTION: SHH 0x10d8d800
{
	++m_currentCreditScreenItemIndex;

	TUIScreenItem* pCreditsList = GetCreditsListScreenItem();

	if (pCreditsList)
	{
		TArray<TUIScreenItem *> dChildren;
		pCreditsList->GetChildren(dChildren, false);

		if (m_currentCreditScreenItemIndex >= dChildren.Length())
			m_currentCreditScreenItemIndex = 0;
	}
}
_UI::TUINonLocalizedTextScreenItem* _UI::TUICreditsScript::GetNextCredit() const // FUNCTION: SHH 0x10d8d8a0
{
	TUIScreenItem* pCreditsList = GetCreditsListScreenItem();

	if (pCreditsList)
	{
		TArray<TUIScreenItem *> dChildren;
		pCreditsList->GetChildren(dChildren, false);

		if (m_currentCreditScreenItemIndex < dChildren.Length())
			return rtti_cast<TUINonLocalizedTextScreenItem>(dChildren[m_currentCreditScreenItemIndex]);
	}

	return 0;
}

_UI::TUIControllerMovementTimer* _UI::TUICreditsScript::GetNextCreditMover() const // FUNCTION: SHH 0x10d8d960
{
	TUIController* pCreditsMoverList = GetCreditsMoverListScreenItem();

	if (pCreditsMoverList)
	{
		TArray<TUIController *> dChildren;
		pCreditsMoverList->GetChildren(dChildren, false);

		if (m_currentCreditScreenItemIndex < dChildren.Length())
			return rtti_cast<TUIControllerMovementTimer>(dChildren[m_currentCreditScreenItemIndex]);
	}

	return 0;
}

void _UI::TUICreditsScript::ResetCreditMovers() // FUNCTION: SHH 0x10d8da20
{
	TUIController* pCreditsListController = GetCreditsMoverListScreenItem();

	if (pCreditsListController)
	{
		TArray<TUIController *> dChildren;
		pCreditsListController->GetChildren(dChildren, false);

		for (int i = 0; i < dChildren.Length(); ++i)
		{
			dChildren[i]->Untrigger();
		}
	}

	TUIControllerMovementTimer* pHavokLogoMover = rtti_cast<TUIControllerMovementTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetController("HavokLogo_Mover"));
	if (pHavokLogoMover)
	{
		pHavokLogoMover->Untrigger();
	}
}

_UI::TUIScreenItem* _UI::TUICreditsScript::GetCreditsListScreenItem() const // FUNCTION: SHH 0x10d8db60
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetScreenItem("CreditsList"));
}

_UI::TUIController* _UI::TUICreditsScript::GetCreditsMoverListScreenItem() const // FUNCTION: SHH 0x10d8dc10
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("CreditsScreen"))->GetController("CreditsMoverList"));
}








// FUNCTION: SHH 0x10d8e260 ??$rtti_cast@UTUIControllerMovementTimer@_UI@@@@YAPAUTUIControllerMovementTimer@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerMovementTimer* rtti_cast<_UI::TUIControllerMovementTimer>(TRTTI*);

// FUNCTION: SHH 0x10d8e220 ??_ETUICreditsScript@_UI@@UAEPAXI@Z
