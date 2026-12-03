#include "SHV_SHELL_CombatWheel.h"
#include "IWeapon.h"
#include "SHV_TBlurJitter.h"
#include "SHV_ISilentHillGuiManager.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdSimple.h"












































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





















































































































































































































































void _UI::TUICombatWheelScript::OnMapUnload() // FUNCTION: SHH 0x10d87210
{

	if (IsWheelActive())
	{
		TurnOffWheel(false);
	}

	ClearNodeList();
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
