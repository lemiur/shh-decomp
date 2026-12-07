#ifndef SHV_HUMANINVENTORY_H
#define SHV_HUMANINVENTORY_H


enum WeaponState
{
	STATE_Waiting = 0,
	STATE_Ready = 1,
	STATE_Firing = 2,
	STATE_Reloading = 3,
	STATE_Equipping = 4,
	STATE_MaxWeaponStates = 5,
};

struct char_script_BaseCharacter;
namespace scripting { struct TSequence; }
struct HumanInventoryVariables
{
	char_script_BaseCharacter* pMe;
	WeaponState State;
	int TicksUntilNextPoll;
	float FrameRate;
	int AutomaticFireRate;
	float LStick_Accuracy;
	float RStick_Accuracy;
	float Recoil_Accuracy;
	bool InMeleeSqCat;
	bool IsEquipped;
	bool InEquipSwitch;
	bool ReEquip_InPrecision;
	bool ReEquip_InStalk;
	bool EquipMelee;
	bool EquipRanged;
	bool EquipTemporary;
	bool TryingToFire;
	bool TryingToReload;
	bool ForceGrab;
	bool ForceFire;
	bool ForceReload;
	bool ForceEquip;
	bool ForcePack;
	bool ForceMelee;
	bool ForceRanged;
	bool ForceTemporary;
	int AimTimer;
	int FireTimer;
	int RecoilTimer;
	int AutoFireCounter;
	bool IncrementRecoil;
	bool ReticuleEnabled;
	int ReticuleState;
	int TargetState;
	bool Aiming;
	bool Firing;
	bool Reloading;
	bool Equipping;
	bool Packing;
	bool PackTweenOut;
	scripting::TSequence* PackPtr;
	int WeaponToRestore_ID;
	int BareHands_ID;
	int LargeKnife_ID;
	int Dagger_ID;
	int Pipe_ID;
	int BarbedPipe_ID;
	int Axe_ID;
	int Saw_ID;
	int Scalpel_ID;
	int Branch_ID;
	int Sword_ID;
	int Pistol_ID;
	int Shotgun_ID;
	int Rifle_ID;
	int Laser_ID;
	bool BareHands_Owned;
	bool LargeKnife_Owned;
	bool Dagger_Owned;
	bool Pipe_Owned;
	bool BarbedPipe_Owned;
	bool Axe_Owned;
	bool Saw_Owned;
	bool Scalpel_Owned;
	bool Branch_Owned;
	bool Sword_Owned;
	bool Pistol_Owned;
	bool Shotgun_Owned;
	bool Rifle_Owned;
	bool Laser_Owned;
	bool WalkieTalkie_MeshHidden;
	bool LargeKnife_MeshHidden;
	int Inventory_MeleeTotal;
	int Inventory_RangedTotal;
	int InventoryTimer;
	int Inventory_Ranged;
	int Inventory_Melee;
	int Inventory_RangedID;
	int Inventory_MeleeID;
	int Melee_PickupID;
	int Ranged_PickupID;
	int Temporary_PickupID;
	int Selected_Slot;
	int Selected_LastSlot;
	int Selected_PickupID;
	int Selected_FireDelay;
	int Selected_EquipType;
	int Current_PickupID;
	int Current_EquipType;
	bool Pickup_TipTriggered;
	int Grab_ObjectID;
	int Grab_PickupID;
	int Grab_EquipType;
	float Grab_VerticalDist;
	int GUI_View_ObjectID;
	int GUI_Equip_PickupID;
	int GUI_Use_PickupID;
	HumanInventoryVariables() {}
	void Init(char_script_BaseCharacter* pChar);
	void SetLoadout(int iMeleeID, int iRangedID, int iTemporaryID, int iStartingSlot, bool bEquipNow);
	void SetMelee(int iMeleeID, bool bEquipNow);
	void SetRanged(int iRangedID, bool bEquipNow);
	void SetTemporary(int iTemporaryID, bool bEquipNow);
	void SetEquipped(bool bIsEquipped);
	bool CanSelectSlot(int iSlot);
	void SelectSlot(int iSlot);
	void UpdateSelected();
	void UpdateAvailabilties();
	void SetAvailability(int iPickupID, bool& bPickupOwned, int& iWeaponTypeMax);
	const char* GetNameFromID(int iPickupID);
	const char* GetDebugTextFromID(int iPickupID);
	int GetInventoryFromID(int iPickupID);
	bool GetAvailabilityFromID(int iPickupID);
	int GetIDFromInventory(int iInventory);
	void UpdateIDsToInventory();
	void UpdateSelectedToInventory();
	void UpdateRanged();
	void GUI_SetRanged();
	void QuickSwap_RangedNext();
	void QuickSwap_RangedPrevious();
	void UpdateMelee();
	void GUI_SetMelee();
	void QuickSwap_MeleeNext();
	void QuickSwap_MeleePrevious();
	bool Pickup_EquipOnPickup(int iPickupID);
	bool Pickup_IsEquippable(int iPickupID);
	bool Pickup_IsEquipAndPack(int iPickupID);
	bool Pickup_IsRanged(int iPickupID);
	bool Pickup_IsMelee(int iPickupID);
	bool Pickup_IsTemp(int iPickupID);
	int GetEquipType(int iPickupID) { return pMe->Weapon_GetEquipType(iPickupID); }
	void ResetEquipData() { EquipTemporary = false; EquipRanged = false; EquipMelee = false; ResetForceData(); }
	void ResetForceData() { ForceTemporary = false; ForceRanged = false; ForceMelee = false; ForcePack = false; ForceEquip = false; ForceReload = false; ForceFire = false; ForceGrab = false; } // FUNCTION: SHH 0x108d3d50
	void ResetGrabData() { Grab_EquipType = 0; Grab_PickupID = 0; Grab_ObjectID = 0; Grab_ObjectID = 0; Grab_VerticalDist = 0.0f; }
	bool IsBusy() { return Equipping || Packing || FireTimer || Firing || Reloading || InMeleeSqCat; } // FUNCTION: SHH 0x108cc020
	bool RangedIsEquipped() { return IsEquipped && (Current_EquipType == 3 || Current_EquipType == 4); }
	bool RangedCanUpdate();
	bool MeleeIsEquipped() { return IsEquipped && (Current_EquipType == 1 || Current_EquipType == 2); }
	bool MeleeCanUpdate();
	void Precision_Enter() { if (!IsEquipped || Equipping) RecoilTimer = 20; }
	void Precision_Exit() { ForceFire = false; if (!IsEquipped || Packing) RecoilTimer = 0; }
};

#endif
