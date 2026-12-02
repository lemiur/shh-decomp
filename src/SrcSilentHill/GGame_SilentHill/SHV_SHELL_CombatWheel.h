#ifndef SHV_SHELL_COMBATWHEEL_H
#define SHV_SHELL_COMBATWHEEL_H

#include "StdString.h"
#include "StdIDString.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct IWeapon;
struct TWeaponComponentSHVInfo;

namespace _UI
{
struct TUIScriptInterface;

struct TCombatWheelNode
{
	TCombatWheelNode();
	void Setup(const TString& pickupName, const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName);
	void SetupUpgrade(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController, const TIDString& ammoScreenItemName);
	void SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo);
	void Clear();
	void TurnOn();
	void TurnOff();
	void Select();
	bool IsAvailable() const;
	bool IsUpgraded() const;
	IInstancePtr<IWeapon> GetWeapon() const { return m_pWeapon; }
	TWeaponComponentSHVInfo* GetWeaponInfo() const { return m_pWeaponInfo; }
	IInstancePtr<IWeapon> GetUpgradedWeapon() const;
	TWeaponComponentSHVInfo* GetUpgradedWeaponInfo() const;
	const char* GetPickupName() const { return *m_pickupName; }
	_UI::TUIScriptInterface* GetScriptInterface() const;
protected:
	void UpdateAmmoCount();
private:
	IInstancePtr<IWeapon> m_pWeapon;
	TWeaponComponentSHVInfo* m_pWeaponInfo;
	TString m_pickupName;
	TIDString m_ammoScreenItemName;
	TIDString m_screenItemName;
	TIDString m_turnOnControllerName;
	TIDString m_turnOffControllerName;
	TIDString m_selectControllerName;
	TIDString m_upgradedAmmoScreenItemName;
	TIDString m_upgradedScreenItemName;
	TIDString m_upgradedTurnOnControllerName;
	TIDString m_upgradedTurnOffControllerName;
	TIDString m_upgradedSelectControllerName;
};
}

#endif
