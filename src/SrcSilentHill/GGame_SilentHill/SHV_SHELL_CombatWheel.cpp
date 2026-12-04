#include "SHV_SHELL_CombatWheel.h"
#include "IWeapon.h"
#include "SHV_TBlurJitter.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdSimple.h"
#include "GO.h"
#include "CommandManager.h"
#include "StdMathTrig.h"
#include "SHV_IRadio.h"
#include "ICharacter.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"

namespace
{
	const unsigned char COMBATWHEEL_COMMAND_RELOAD = 10;
	const int COMBATWHEEL_NUM_NODES = 8;
}































_UI::TCombatWheelNode::TCombatWheelNode() // FUNCTION: SHH 0x10d853a0
	: m_pWeapon(0), m_pWeaponInfo(0)
{
}

void _UI::TCombatWheelNode::Setup(const TString& pickupName, const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85490
{
	m_pickupName = pickupName;
	m_screenItemName = screenItemName;
	m_turnOnControllerName = turnOnController;
	m_turnOffControllerName = turnOffController;
	m_selectControllerName = selectController;
	m_ammoScreenItemName = ammoScreenItemName;
}


void _UI::TCombatWheelNode::SetupUpgrade(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName) // FUNCTION: SHH 0x10d85500
{
	m_upgradedScreenItemName = screenItemName;
	m_upgradedTurnOnControllerName = turnOnController;
	m_upgradedTurnOffControllerName = turnOffController;
	m_upgradedSelectControllerName = selectController;
	m_upgradedAmmoScreenItemName = ammoScreenItemName;
}


void _UI::TCombatWheelNode::SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo) // STUB: SHH 0x10d85560
{
	// statement


	// statement

	// statement




	// statement

	// statement

	// statement
	// statement


	// statement
}

void _UI::TCombatWheelNode::Clear() // STUB: SHH 0x10d85700
{
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement
	// statement
}
void _UI::TCombatWheelNode::TurnOn() // FUNCTION: SHH 0x10d85880
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOnControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOnControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
}

void _UI::TCombatWheelNode::TurnOff() // FUNCTION: SHH 0x10d859e0
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedTurnOffControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_turnOffControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
}

void _UI::TCombatWheelNode::Select() // FUNCTION: SHH 0x10d85b40
{
	if (IsUpgraded())
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_upgradedSelectControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
	else
	{
		TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_selectControllerName));
		if (pController)
		{
			pController->Trigger(0);
		}
	}
}













































bool _UI::TCombatWheelNode::IsAvailable() const // FUNCTION: SHH 0x10d86190
{
	return m_pWeapon.GetPtr() != 0;
}









_UI::TUIScriptInterface* _UI::TCombatWheelNode::GetScriptInterface() const // FUNCTION: SHH 0x10d861f0
{
	return static_cast<ISilentHillUIManager*>(ISilentHillUIManager::GetSingleton())->GetSilentHillUIScript();
}











_UI::TUICombatWheelScript::TUICombatWheelScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d86210
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_wheelButtonHeldElapsed(0.0f),
	  m_timeUntilNextDpadPress(0.0f), m_currentSelectedIndex(-1), m_wheelDisabledCounter(0),
	  m_bWheelActive(false), m_bLockedOn(false)
{
}








void _UI::TUICombatWheelScript::InitInLevel() // FUNCTION: SHH 0x10d863d0
{
	SetupNodeList();
	PopulateNodeList();
}

void _UI::TUICombatWheelScript::DisableWheel(bool bDisable) // FUNCTION: SHH 0x10d863f0
{
	if (bDisable)
		++m_wheelDisabledCounter;
	else
		--m_wheelDisabledCounter;

	if (m_wheelDisabledCounter < 0)
	{
		Log(TString("UIError: Input Disable Count reduced below 0"));
	}
}
bool _UI::TUICombatWheelScript::IsWheelDisabled() const // FUNCTION: SHH 0x10d864e0
{
	return m_wheelDisabledCounter > 0;
}

void _UI::TUICombatWheelScript::Activate() // FUNCTION: SHH 0x10d86500
{
	TurnOnWheel(true);
}



bool _UI::TUICombatWheelScript::ShouldWheelTick() const // STUB: SHH 0x10d86520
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

	return false;



}




































































































































































































void _UI::TUICombatWheelScript::OnMapUnload() // FUNCTION: SHH 0x10d87210
{

	if (IsWheelActive())
	{
		TurnOffWheel(false);
	}

	ClearNodeList();
}


void _UI::TUICombatWheelScript::EnterInspectionMode() // STUB: SHH 0x10d87250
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
}

void _UI::TUICombatWheelScript::ClearInspectionMode() // STUB: SHH 0x10d876e0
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
}

void _UI::TUICombatWheelScript::UpdateCurrentItemTitle() // STUB: SHH 0x10d87840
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

void _UI::TUICombatWheelScript::UpdateFlashlight() // STUB: SHH 0x10d87ac0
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

void _UI::TUICombatWheelScript::UpdateRadio() // STUB: SHH 0x10d87c50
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

void _UI::TUICombatWheelScript::ToggleFlashlight() // FUNCTION: SHH 0x10d87dd0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_ToggleOnOffState"), 0.0f, 0);
}

void _UI::TUICombatWheelScript::ToggleRadio() // FUNCTION: SHH 0x10d87e60
{
	if (ISilentHillRadio::s_bToggledOn == true) ISilentHillRadio::s_bToggledOn = false; else ISilentHillRadio::s_bToggledOn = true;




	if (IsRadioAvailable())
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		if (pPlayer)
			pPlayer->ExecuteScript(TIDStringLiteral("Radio_ToggleOnOffState"), 0.0f, 0);
	}

}

bool _UI::TUICombatWheelScript::IsFlashlightAvailable() // FUNCTION: SHH 0x10d87f20
{
	TSlongMessage lightMessage(0, 0);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	if (pPlayer)
		pPlayer->ExecuteScript(TIDStringLiteral("Flashlight_IsPlayerInputAllowed"), 0.0f, &lightMessage);

	if (lightMessage.m_Value == 1)
		return true;

	return false;
}












int _UI::TUICombatWheelScript::GetClosestSelectedIndex(int index) const // STUB: SHH 0x10d88190
{
	if (m_dNodeList[index].IsAvailable())
		return index;

	int minDist = COMBATWHEEL_NUM_NODES;
	int closestIndex = -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (!m_dNodeList[i].IsAvailable())
			continue;

		int dist1 = MAbs(index - i);
		int dist2 = MAbs(index - i - COMBATWHEEL_NUM_NODES);

		if (dist1 < minDist)
		{
			minDist = dist1;
			closestIndex = i;
		}
		if (dist2 < minDist)
		{
			minDist = dist2;
			closestIndex = i;
		}
	}

	return closestIndex;
}







































int _UI::TUICombatWheelScript::GetIndexOfWeapon(IInstancePtr<IWeapon> pWeapon) const // STUB: SHH 0x10d88930
{
	if (!pWeapon.GetPtr())
		return -1;

	for (int i = 0; i < COMBATWHEEL_NUM_NODES; ++i)
	{
		if (m_dNodeList[i].GetWeapon().GetPtr() == pWeapon.GetPtr())
			return i;
	}

	return -1;
}

int _UI::TUICombatWheelScript::GetNumberOfActiveNodes() const // FUNCTION: SHH 0x10d88a30
{
	int count = 0;

	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		if (m_dNodeList[i].IsAvailable())
			++count;
	}

	return count;
}


void _UI::TUICombatWheelScript::TurnOnWheel(bool bLockOn) // FUNCTION: SHH 0x10d88a90
{
	if (IsWheelActive())
		return;

	if (!ShouldWheelTick())
		return;

	m_bWheelActive = true;
	m_bLockedOn = bLockOn;
	m_currentSelectedIndex = -1;

	ClearNodeList();
	PopulateNodeList();
	UpdateCurrentItemTitle();
	UpdateFlashlight();
	UpdateRadio();

	GetSilentHillScriptInterface()->HealthBar_Activate(0.5f);
	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(false);
	TGO::OverrideFreezeState(true, false, true, false);

	TUIController* pTurnOnController = GetWheelTurnOnController();
	if (pTurnOnController)
		pTurnOnController->Trigger(0);
}

void _UI::TUICombatWheelScript::TurnOffWheel(bool bEquipSelectedItem) // FUNCTION: SHH 0x10d88b80
{
	ClearInspectionMode();

	m_bWheelActive = false;
	m_timeUntilNextDpadPress = 0.5f;
	m_bLockedOn = false;
	m_wheelButtonHeldElapsed = 0.0f;

	unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream());
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMBATWHEEL_COMMAND_RELOAD, true);

	GetSilentHillScriptInterface()->GetManager()->SetInputEnabled(true);
	TGO::ResumeFreezeState();

	TurnOffController(m_currentSelectedIndex);

	TUIController* pTurnOffController = GetWheelTurnOffController();
	if (pTurnOffController)
		pTurnOffController->Trigger(0);

	if (bEquipSelectedItem)
	{
		SendEquipMessageToScript(m_currentSelectedIndex, bEquipSelectedItem);
		AnimateSelectedWeapon(m_currentSelectedIndex);
	}
}

void _UI::TUICombatWheelScript::TurnOnController(int nodeIndex) // FUNCTION: SHH 0x10d88c80
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOn();
}

void _UI::TUICombatWheelScript::TurnOffController(int nodeIndex) // FUNCTION: SHH 0x10d88cd0
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].TurnOff();
}

void _UI::TUICombatWheelScript::AnimateSelectedWeapon(int nodeIndex) // FUNCTION: SHH 0x10d88d20
{
	if (nodeIndex < 0 || !m_dNodeList[nodeIndex].IsAvailable())
		return;

	m_dNodeList[nodeIndex].Select();
}







void _UI::TUICombatWheelScript::SendEquipMessageToScript(int nodeIndex, bool& bAlreadyEquipped) // STUB: SHH 0x10d88d70
{
	// statement


	// statement

	// statement

	// statement
	// statement

	// statement



}

void _UI::TUICombatWheelScript::IncrementCurrentWeapon() // STUB: SHH 0x10d88ea0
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

void _UI::TUICombatWheelScript::DecrementCurrentWeapon() // STUB: SHH 0x10d89010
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

















void _UI::TUICombatWheelScript::ClearNodeList() // FUNCTION: SHH 0x10d8a580
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dNodeList) / sizeof(m_dNodeList[0])); ++i)
	{
		m_dNodeList[i].Clear();
	}
}







































_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOnController() const // FUNCTION: SHH 0x10d8a810
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOn"));
}

_UI::TUIController* _UI::TUICombatWheelScript::GetWheelTurnOffController() const // FUNCTION: SHH 0x10d8a8c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("CombatWheel_TurnOff"));
}


#include "StdDynArray.hpp"
struct IInvestigationFocusPoint;

// FUNCTION: SHH 0x10d8c600 ??1?$IInstancePtr@UIWeapon@@@@QAE@XZ

template IInstancePtr<IWeapon>::~IInstancePtr();
// FUNCTION: SHH 0x10d8c840 ??1?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAE@XZ
template TArray<IInstancePtr<IInvestigationFocusPoint> >::~TArray();
// FUNCTION: SHH 0x10d8c970 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapSwitch();
// FUNCTION: SHH 0x10d8c9b0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IInvestigationFocusPoint> >::OnHeapReset();
// FUNCTION: SHH 0x10d8cbd0 ??_E?$TArray@U?$IInstancePtr@UIInvestigationFocusPoint@@@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10d8c610 ??1?$TArray@UTBlurJitter@@@@UAE@XZ
template TArray<TBlurJitter>::~TArray();
// FUNCTION: SHH 0x10d8c720 ?OnHeapSwitch@?$TArray@UTBlurJitter@@@@UAEXXZ
template void TArray<TBlurJitter>::OnHeapSwitch();
// FUNCTION: SHH 0x10d8c760 ?OnHeapReset@?$TArray@UTBlurJitter@@@@UAEXXZ
template void TArray<TBlurJitter>::OnHeapReset();
// FUNCTION: SHH 0x10d8cb90 ??_E?$TArray@UTBlurJitter@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d8cab0 ??$rtti_cast@UTUINonLocalizedTextScreenItem@_UI@@@@YAPAUTUINonLocalizedTextScreenItem@_UI@@PAUTRTTI@@@Z
template _UI::TUINonLocalizedTextScreenItem* rtti_cast<_UI::TUINonLocalizedTextScreenItem>(TRTTI*);
// FUNCTION: SHH 0x10d8c1a0 ??_GTUICombatWheelScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d8c1e0 ??1TCombatWheelNode@_UI@@QAE@XZ
// FUNCTION: SHH 0x10d8c010 ??_ETUISilentHillScript@_UI@@UAEPAXI@Z

// Compiler-generated in this object:
// STUB: SHH 0x10d8c2f0 ??1IInvestigationFocusState@@QAE@XZ
