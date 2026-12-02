#include "SHV_SHELL_CombatWheel.h"
#include "IWeapon.h"
#include "SHV_TBlurJitter.h"
















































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
