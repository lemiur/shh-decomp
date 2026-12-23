#ifndef SHV_SHELL_COMBATWHEEL_H
#define SHV_SHELL_COMBATWHEEL_H
#include "CameraPriorityNames.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "CameraDebugModes.h"
struct IWeapon;
#include "SHV_UIScript.h"
namespace _UI { struct TUIController; }
namespace _UI { struct TUIScriptInterface; }
namespace _UI { struct TUISilentHillScriptInterface; }
struct TInspectItem;
struct TTypeInfoPrim;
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
	IInstancePtr<IWeapon> GetWeapon() const { return m_pWeapon; } // FUNCTION: SHH 0x10d8c520 // The inline body still needs a caller that emits the retail out-of-line copy.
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

struct TUICombatWheelScript : public TUISilentHillScript
{
	TUICombatWheelScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUICombatWheelScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("CombatWheelScript"); } // FUNCTION: SHH 0x10d8c060
	// FUNCTION: SHH 0x10d8c0a0
	// FUNCTION: SHH 0x10d8c0d0
	// FUNCTION: SHH 0x10d8c150
	// FUNCTION: SHH 0x10d8c180
	RTTI_DECLARE(TUICombatWheelScript, TUISilentHillScript)
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual void OnMapUnload();
	void DisableWheel(bool bDisable);
	void Activate();
	bool IsWheelLockedOn() const { return m_bLockedOn; }
	bool IsWheelActive() const { return m_bWheelActive; }
	bool IsWheelDisabled() const;
	bool ShouldWheelTick() const;
	bool InInspectionMode() const { return m_pInspectItem != NULL; }
protected:
	void TurnOnWheel(bool bLockOn);
	void TurnOffWheel(bool bEquipSelectedItem);
	void TurnOnController(int nodeIndex);
	void TurnOffController(int nodeIndex);
	void AnimateSelectedWeapon(int nodeIndex);
	void SendEquipMessageToScript(int nodeIndex, bool& bAlreadyEquipped);
	void SetupNodeList();
	void ClearNodeList();
	void PopulateNodeList();
	void EnterInspectionMode();
	void ClearInspectionMode();
	void UpdateCurrentItemTitle();
	void UpdateFlashlight();
	void UpdateRadio();
	void ToggleFlashlight();
	void ToggleRadio();
	void IncrementCurrentWeapon();
	void DecrementCurrentWeapon();
	bool IsFlashlightAvailable();
	bool IsRadioAvailable();
	int GetSelectedIndex() const;
	int GetClosestSelectedIndex(int index) const;
	int GetIndexOfWeapon(IInstancePtr<IWeapon>) const;
	int GetNumberOfActiveNodes() const;
	TUIController* GetWheelTurnOnController() const;
	TUIController* GetWheelTurnOffController() const;
private:
	TCombatWheelNode m_dNodeList[8];
	TInspectItem* m_pInspectItem;
	float m_wheelButtonHeldElapsed;
	float m_timeUntilNextDpadPress;
	int m_currentSelectedIndex;
	int m_wheelDisabledCounter;
	bool m_bWheelActive;
	bool m_bLockedOn;
};

}

#endif
