#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_Credits.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdFileName.h"
#include "StdDynArray.hpp"





















_UI::TUICreditsScript::TUICreditsScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d8cc10
	: TUISilentHillScript(pMasterScript), m_timeUntilNextCredit(0.0f), m_currentCreditIndex(0), m_currentCreditScreenItemIndex(0)
{
}

_UI::TUICreditsScript::~TUICreditsScript() // FUNCTION: SHH 0x10d8cca0
{
}


void _UI::TUICreditsScript::PreCache() // STUB: SHH 0x10d8cd10 // The temporary filename lands at a different stack offset in the PC unwind frame.
{
	TFileName fileName("SHVcredits", LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_STANDARDTEXT, 0);
}
void _UI::TUICreditsScript::OnMapUnload() // STUB: SHH 0x10d8cd80
{
	// statement

	// statement

	// statement

	// statement



}

void _UI::TUICreditsScript::Init() // STUB: SHH 0x10d8cf70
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

bool _UI::TUICreditsScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10d8d1a0
{


	m_currentCreditScreenItemIndex = 0; m_currentCreditIndex = 0; m_timeUntilNextCredit = 0.0f;

	ResetCreditMovers();

	return true;
}

void _UI::TUICreditsScript::Tick(float elapsed) // STUB: SHH 0x10d8d220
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
_UI::TUINonLocalizedTextScreenItem* _UI::TUICreditsScript::GetNextCredit() const // STUB: SHH 0x10d8d8a0 // Retail keeps the TArray::At reference and the index in two temps (frame 0x6c, ours 0x64).
{
	TUIScreenItem* pCreditsList = GetCreditsListScreenItem();

	if (pCreditsList)
	{
		TArray<TUIScreenItem *> dChildren;
		pCreditsList->GetChildren(dChildren, false);

		if (m_currentCreditScreenItemIndex < dChildren.Length())
			return rtti_cast<TUINonLocalizedTextScreenItem>(dChildren.At(m_currentCreditScreenItemIndex));
	}

	return 0;
}

_UI::TUIControllerMovementTimer* _UI::TUICreditsScript::GetNextCreditMover() const // STUB: SHH 0x10d8d960 // Same TArray::At reference temps as GetNextCredit (frame 0x6c, ours 0x64).
{
	TUIController* pCreditsMoverList = GetCreditsMoverListScreenItem();

	if (pCreditsMoverList)
	{
		TArray<TUIController *> dChildren;
		pCreditsMoverList->GetChildren(dChildren, false);

		if (m_currentCreditScreenItemIndex < dChildren.Length())
			return rtti_cast<TUIControllerMovementTimer>(dChildren.At(m_currentCreditScreenItemIndex));
	}

	return 0;
}

void _UI::TUICreditsScript::ResetCreditMovers() // STUB: SHH 0x10d8da20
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
