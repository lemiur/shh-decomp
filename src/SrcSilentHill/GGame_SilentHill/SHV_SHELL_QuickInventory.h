#ifndef SHV_SHELL_QUICKINVENTORY_H
#define SHV_SHELL_QUICKINVENTORY_H

#include "SHV_UIScript.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

namespace _UI { struct TUIController; }
namespace _UI { struct TUIScriptInterface; }
namespace _UI { struct TUISilentHillScriptInterface; }
struct IWeapon;
struct TIDString;
struct TInspectItem;
struct TTypeInfoPrim;
struct TWeaponComponentSHVInfo;

namespace _UI
{
struct TInventoryWheelNode
{
	TInventoryWheelNode();
	void Setup(const TIDString& screenItemName, const TIDString& turnOnController, const TIDString& turnOffController, const TIDString& selectController);
	void SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo);
	void Clear();
	void Reset();
	void TurnOn();
	void TurnOff();
	void Select();
	bool IsAvailable() const;
	IInstancePtr<IWeapon> GetWeapon() const { return m_pWeapon; } // FUNCTION: SHH 0x10dc0180
	TWeaponComponentSHVInfo* GetWeaponInfo() const { return m_pWeaponInfo; }
	TUIScriptInterface* GetScriptInterface() const;
private:
	IInstancePtr<IWeapon> m_pWeapon;
	TWeaponComponentSHVInfo* m_pWeaponInfo;
	TIDString m_screenItemName;
	TIDString m_turnOnControllerName;
	TIDString m_turnOffControllerName;
	TIDString m_selectControllerName;
};

struct TInventoryHealthItem
{
	TInventoryHealthItem();
	void Setup(const TString& pickupName, const TIDString& screenItemName);
	void SetItem(IWeapon* pWeapon, TWeaponComponentSHVInfo* pWeaponInfo, int count);
	void Clear();
	void Reset();
	bool IsAvailable() const;
	IInstancePtr<IWeapon> GetWeapon() const { return m_pWeapon; } // FUNCTION: SHH 0x10dc0210
	TWeaponComponentSHVInfo* GetWeaponInfo() const { return m_pWeaponInfo; }
	const char* GetPickupName() const { return *m_pickupName; }
	TUIScriptInterface* GetScriptInterface() const;
private:
	IInstancePtr<IWeapon> m_pWeapon;
	TWeaponComponentSHVInfo* m_pWeaponInfo;
	TString m_pickupName;
	TIDString m_screenItemName;
};

struct TUIInventoryWheelScript : public TUISilentHillScript
{
	TUIInventoryWheelScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIInventoryWheelScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("InventoryWheelScript"); } // FUNCTION: SHH 0x10dbfe90
	RTTI_DECLARE(TUIInventoryWheelScript, TUISilentHillScript) // FUNCTION: SHH 0x10dbfed0 // FUNCTION: SHH 0x10dbff00 // FUNCTION: SHH 0x10dbff80 // FUNCTION: SHH 0x10dbffb0
	virtual void InitInLevel();
	virtual void Tick(float elapsed);
	virtual void CleanupLevelData();
	virtual void OnMapUnload();
	void DisableWheel(bool bDisable);
	void Activate();
	bool IsWheelLockedOn() const { return m_bLockedOn; }
	bool IsWheelActive() const { return m_bWheelActive; }
	bool IsWheelDisabled() const;
	bool ShouldWheelTick() const;
	bool InInspectionMode() const { return m_pInspectItem != 0; }
protected:
	void TurnOnWheel(bool bLockOn);
	void TurnOffWheel(bool bEquipSelectedItem);
	void TurnOnController(int nodeIndex);
	void TurnOffController(int nodeIndex);
	void AnimateSelectedWeapon(int nodeIndex);
	bool UseCurrentItem();
	bool UseHealthItem(int healthItemIndex);
	void SetupNodeList();
	void ClearNodeList();
	void PopulateNodeList();
	void SetupHealthItems();
	void ClearHealthItems();
	void PopulateHealthItems();
	void EnterInspectionMode();
	void ClearInspectionMode();
	void UpdateCurrentItemTitle();
	int GetSelectedIndex() const;
	int GetClosestSelectedIndex(int index) const;
	int GetNumberOfActiveNodes() const;
	TUIController* GetWheelTurnOnController() const;
	TUIController* GetWheelTurnOffController() const;
private:
	TInventoryWheelNode m_dNodeList[12];
	TInventoryHealthItem m_dHealthList[2];
	TInspectItem* m_pInspectItem;
	float m_wheelButtonHeldElapsed;
	float m_timeUntilNextStickScan;
	int m_currentSelectedIndex;
	int m_wheelDisabledCounter;
	bool m_bWheelActive;
	bool m_bLockedOn;
};

}

#endif
