#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_HealthBar.h"
#include "StdDynArray.hpp"



























_UI::TUIHealthBarScript::TUIHealthBarScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d8e2d0
	: TUISilentHillScript(pMasterScript), m_pHealthBarFill(0), m_activeTimeCountdown(0.0f), m_currentHealth(0.0f), m_bActive(false)
{
}

_UI::TUIHealthBarScript::~TUIHealthBarScript() // FUNCTION: SHH 0x10d8e380
{
}


void _UI::TUIHealthBarScript::Init() // FUNCTION: SHH 0x10d8e400
{
	InitHealthBarData();
}

void _UI::TUIHealthBarScript::InitInLevel() // STUB: SHH 0x10d8e420
{
	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

}

void _UI::TUIHealthBarScript::Tick(float elapsed) // STUB: SHH 0x10d8e4b0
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

}

void _UI::TUIHealthBarScript::Activate(float activeTime) // STUB: SHH 0x10d8e8b0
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
}

void _UI::TUIHealthBarScript::Deactivate() // FUNCTION: SHH 0x10d8ea90
{
	if (!IsActive())
		return;

	if (GetSilentHillScriptInterface()->CombatWheel_IsActive() || GetSilentHillScriptInterface()->QuickInventory_IsActive())
		return;

	m_bActive = false;
	TUIController* pController = GetHealthBarDeactivateController();
	if (pController)
		pController->Trigger(0);
}




void _UI::TUIHealthBarScript::IncreaseMax() // STUB: SHH 0x10d8eb10
{
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement
}

void _UI::TUIHealthBarScript::TurnOffAllHealthBars() // STUB: SHH 0x10d8ec80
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

void _UI::TUIHealthBarScript::TurnOnActiveHealthBar() // STUB: SHH 0x10d8eea0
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

int _UI::TUIHealthBarScript::GetMaxHealthIncreasesFound() const // STUB: SHH 0x10d8f130
{
	// statement

	// statement

	// statement

	// statement
	// statement


	// statement


	return 0;
}

_UI::TUIController* _UI::TUIHealthBarScript::GetHealthBarActivateController() const // FUNCTION: SHH 0x10d8f2c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("HealthBarActivate"));
}

_UI::TUIController* _UI::TUIHealthBarScript::GetHealthBarDeactivateController() const // FUNCTION: SHH 0x10d8f370
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("HealthBarDeactivate"));
}

void _UI::TUIHealthBarScript::InitHealthBarData() // STUB: SHH 0x10d8f420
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
}

void _UI::TUIHealthBarScript::OnMapUnload() // FUNCTION: SHH 0x10d8e480
{
	if (IsActive())
		Deactivate();
}

// FUNCTION: SHH 0x10d911a0 ??$rtti_cast@UTUIControllerTimer@_UI@@@@YAPAUTUIControllerTimer@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerTimer* rtti_cast<_UI::TUIControllerTimer>(TRTTI*);

// FUNCTION: SHH 0x10d91040 ??_ETUIHealthBarScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d91080 ??0THealthBarData@@QAE@XZ
// FUNCTION: SHH 0x10d91110 ??1THealthBarData@@QAE@XZ
