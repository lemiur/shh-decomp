#include "SHV_HumanInventory.h"
#include "SHV_BaseCharacter.h"










void HumanInventoryVariables::SetLoadout(int iMeleeID, int iRangedID, int iTemporaryID, int iStartingSlot, bool bEquipNow) // STUB: SHH 0x10bc1130 // Needs the inventory mapping, cycling, or equip state transitions.
{






































}




void HumanInventoryVariables::SetMelee(int iMeleeID, bool bEquipNow) // STUB: SHH 0x10bc12e0 // Needs the inventory mapping, cycling, or equip state transitions.
{
















}




void HumanInventoryVariables::SetRanged(int iRangedID, bool bEquipNow) // STUB: SHH 0x10bc1390 // Needs the inventory mapping, cycling, or equip state transitions.
{
















}




void HumanInventoryVariables::SetTemporary(int iTemporaryID, bool bEquipNow) // STUB: SHH 0x10bc1440 // Needs the inventory mapping, cycling, or equip state transitions.
{



















}




void HumanInventoryVariables::SetEquipped(bool bIsEquipped) // FUNCTION: SHH 0x10bc14e0
{
	IsEquipped = bIsEquipped;
}





bool HumanInventoryVariables::CanSelectSlot(int iSlot) // STUB: SHH 0x10bc1500 // Needs the temporary slot and weapon availability checks.
{
	// Needs the temporary slot and weapon availability checks.
	return false;









}




void HumanInventoryVariables::SelectSlot(int iSlot) // FUNCTION: SHH 0x10bc1600
{
	if (iSlot == 3)
		Selected_LastSlot = Selected_Slot;
	Selected_Slot = iSlot;
	ForceMelee = false;
	ForceRanged = false;
	ForceTemporary = false;
	UpdateSelected();


}





void HumanInventoryVariables::UpdateSelected() // STUB: SHH 0x10bc1650 // Needs the inventory mapping, cycling, or equip state transitions.
{

























}





void HumanInventoryVariables::UpdateAvailabilties() // STUB: SHH 0x10bc16f0 // Needs the inventory mapping, cycling, or equip state transitions.
{



















}




void HumanInventoryVariables::SetAvailability(int iPickupID, bool& bPickupOwned, int& iWeaponTypeMax) // FUNCTION: SHH 0x10bc18f0
{
	if (iPickupID != -1)
	{
		const char* pName = GetNameFromID(iPickupID);
		if (pName)
		{
			bPickupOwned = pMe->Inventory_Contains(pName);
			if (bPickupOwned)
				++iWeaponTypeMax;
		}
	}






}




const char* HumanInventoryVariables::GetNameFromID(int iPickupID) // STUB: SHH 0x10bc1950 // Needs the pickup ID to name mapping.
{
	// Needs the pickup ID to name mapping.
	return 0;































}




const char* HumanInventoryVariables::GetDebugTextFromID(int iPickupID) // STUB: SHH 0x10bc1ab0 // Needs the pickup ID to debug-name mapping.
{
	// Needs the pickup ID to debug-name mapping.
	return 0;





























}




int HumanInventoryVariables::GetInventoryFromID(int iPickupID) // STUB: SHH 0x10bc1bf0 // Needs the pickup ID to persistent inventory slot mapping.
{
	// Needs the pickup ID to persistent inventory slot mapping.
	return 0;





























}




bool HumanInventoryVariables::GetAvailabilityFromID(int iPickupID) // STUB: SHH 0x10bc1d30 // Needs the stored ownership fields for each pickup.
{
	// Needs the stored ownership fields for each pickup.
	return false;



























}




int HumanInventoryVariables::GetIDFromInventory(int iInventory) // STUB: SHH 0x10bc1ec0 // Needs the persistent inventory slot to pickup ID mapping.
{
	// Needs the persistent inventory slot to pickup ID mapping.
	return 0;





























}





void HumanInventoryVariables::UpdateIDsToInventory() // STUB: SHH 0x10bc1fe0 // Needs the inventory mapping, cycling, or equip state transitions.
{


}




void HumanInventoryVariables::UpdateSelectedToInventory() // STUB: SHH 0x10bc2010 // Needs the inventory mapping, cycling, or equip state transitions.
{




}






void HumanInventoryVariables::UpdateRanged() // STUB: SHH 0x10bc2070 // Needs the inventory mapping, cycling, or equip state transitions.
{











}




void HumanInventoryVariables::GUI_SetRanged() // STUB: SHH 0x10bc21a0 // Needs the inventory mapping, cycling, or equip state transitions.
{




}




void HumanInventoryVariables::QuickSwap_RangedNext() // STUB: SHH 0x10bc21e0 // Needs the inventory mapping, cycling, or equip state transitions.
{


















}




void HumanInventoryVariables::QuickSwap_RangedPrevious() // STUB: SHH 0x10bc22b0 // Needs the inventory mapping, cycling, or equip state transitions.
{


















}





void HumanInventoryVariables::UpdateMelee() // STUB: SHH 0x10bc2380 // Needs the inventory mapping, cycling, or equip state transitions.
{















}




void HumanInventoryVariables::GUI_SetMelee() // STUB: SHH 0x10bc2520 // Needs the inventory mapping, cycling, or equip state transitions.
{




}




void HumanInventoryVariables::QuickSwap_MeleeNext() // STUB: SHH 0x10bc2560 // Needs the inventory mapping, cycling, or equip state transitions.
{


















}




void HumanInventoryVariables::QuickSwap_MeleePrevious() // STUB: SHH 0x10bc2630 // Needs the inventory mapping, cycling, or equip state transitions.
{


















}





bool HumanInventoryVariables::Pickup_EquipOnPickup(int iPickupID) // FUNCTION: SHH 0x10bc2700
{
	return pMe->Weapon_GetEquipType(iPickupID) > 0;
}




bool HumanInventoryVariables::Pickup_IsEquippable(int iPickupID) // FUNCTION: SHH 0x10bc2730
{
	return pMe->Weapon_GetEquipType(iPickupID) > 0;
}




bool HumanInventoryVariables::Pickup_IsEquipAndPack(int iPickupID) // FUNCTION: SHH 0x10bc2760
{
	return pMe->Weapon_GetEquipType(iPickupID) == 7;
}






bool HumanInventoryVariables::Pickup_IsRanged(int iPickupID) // FUNCTION: SHH 0x10bc2790
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 3 || iEquipType == 4;

}




bool HumanInventoryVariables::Pickup_IsMelee(int iPickupID) // FUNCTION: SHH 0x10bc27d0
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 1 || iEquipType == 2;

}




bool HumanInventoryVariables::Pickup_IsTemp(int iPickupID) // FUNCTION: SHH 0x10bc2810
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 5 || iEquipType == 6;

}
