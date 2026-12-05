#include "SHV_BaseCharacter.h"
#include "SHV_HumanInventory.h"
// flags: /D GCORE_IMPORT
#include "GO.h"








void HumanInventoryVariables::SetLoadout(int iMeleeID, int iRangedID, int iTemporaryID, int iStartingSlot, bool bEquipNow) // FUNCTION: SHH 0x10bc1130
{
	if (IsEquipped)
		return;


	bEquipNow |= pMe->StartWeaponArmed();

	Melee_PickupID = iMeleeID; Inventory_MeleeID = iMeleeID; Inventory_Melee = GetInventoryFromID(iMeleeID);
	Ranged_PickupID = iRangedID; Inventory_RangedID = iRangedID; Inventory_Ranged = GetInventoryFromID(iRangedID);
	Temporary_PickupID = iTemporaryID;

	const bool bValidMeleeIDSet = Melee_PickupID != -1;
	const bool bValidRangedIDSet = Ranged_PickupID != -1;
	const bool bValidTemporaryIDSet = Temporary_PickupID != -1;



	const bool bStartArmedValid = (iStartingSlot == 1 && bValidMeleeIDSet) || (iStartingSlot == 2 && bValidRangedIDSet) || (iStartingSlot == 3 && bValidTemporaryIDSet);

	Selected_Slot = bStartArmedValid ? iStartingSlot : 1;
	Selected_LastSlot = Selected_Slot != 3 ? Selected_Slot : 1;

	UpdateSelected();



	if (bStartArmedValid && bEquipNow)
	{
		if (iStartingSlot == 3)
			EquipTemporary = true;
		else if (iStartingSlot == 2)
			EquipRanged = true;
		else
			EquipMelee = true;
	}
	else
	{
		Current_EquipType = 0;
	}
}




void HumanInventoryVariables::SetMelee(int iMeleeID, bool bEquipNow) // FUNCTION: SHH 0x10bc12e0
{
	bEquipNow &= (iMeleeID != -1);
	if (bEquipNow) Selected_Slot = 1;
	bool unk1 = Selected_Slot == 1 ? true : false;
	if (IsEquipped && unk1) return;
	Melee_PickupID = iMeleeID;
	Inventory_MeleeID = iMeleeID;
	Inventory_Melee = GetInventoryFromID(iMeleeID);
	if (unk1) UpdateSelected();
	EquipMelee = bEquipNow;







}




void HumanInventoryVariables::SetRanged(int iRangedID, bool bEquipNow) // FUNCTION: SHH 0x10bc1390
{
	bEquipNow &= (iRangedID != -1);
	if (bEquipNow) Selected_Slot = 2;
	bool unk1 = Selected_Slot == 2 ? true : false;
	if (IsEquipped && unk1) return;
	Ranged_PickupID = iRangedID;
	Inventory_RangedID = iRangedID;
	Inventory_Ranged = GetInventoryFromID(iRangedID);
	if (unk1) UpdateSelected();
	EquipRanged = bEquipNow;







}




void HumanInventoryVariables::SetTemporary(int iTemporaryID, bool bEquipNow) // FUNCTION: SHH 0x10bc1440
{
	bEquipNow &= (iTemporaryID != -1);
	if (bEquipNow && Selected_Slot != 3)
	{
		Selected_LastSlot = Selected_Slot;
		Selected_Slot = 3;
	}
	bool unk1 = Selected_Slot == 3 ? true : false;
	if (IsEquipped && unk1) return;
	Temporary_PickupID = iTemporaryID;
	if (unk1) UpdateSelected();
	EquipTemporary = bEquipNow;








}




void HumanInventoryVariables::SetEquipped(bool bIsEquipped) // FUNCTION: SHH 0x10bc14e0
{
	IsEquipped = bIsEquipped;
}





bool HumanInventoryVariables::CanSelectSlot(int iSlot) // FUNCTION: SHH 0x10bc1500
{
	const bool bInvalidSlot = iSlot <= 0 || iSlot >= 4;
	const bool bSlotIsEquipped = IsEquipped && iSlot == Selected_Slot;

	const bool bNoMelee = iSlot == 1 && Melee_PickupID == -1;
	const bool bNoRanged = iSlot == 2 && Ranged_PickupID == -1;
	const bool bNoTemporary = iSlot == 3 && Temporary_PickupID == -1;

	if (IsBusy() || bInvalidSlot || bSlotIsEquipped || bNoMelee || bNoRanged || bNoTemporary)
		return false;

	return true;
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





void HumanInventoryVariables::UpdateSelected() // FUNCTION: SHH 0x10bc1650
{
	switch (Selected_Slot)
	{
	case 1:
		Selected_PickupID = Melee_PickupID;
		break;
	case 2:
		Selected_PickupID = Ranged_PickupID;
		break;
	case 3:
		Selected_PickupID = Temporary_PickupID;
		break;
	}
	int unk1 = Selected_PickupID;
	Selected_EquipType = pMe->Weapon_GetEquipType(unk1);
	Selected_FireDelay = 0;










}





void HumanInventoryVariables::UpdateAvailabilties() // FUNCTION: SHH 0x10bc16f0
{
	Inventory_MeleeTotal = 1;
	SetAvailability(BareHands_ID, BareHands_Owned, Inventory_MeleeTotal);
	SetAvailability(LargeKnife_ID, LargeKnife_Owned, Inventory_MeleeTotal);
	SetAvailability(Dagger_ID, Dagger_Owned, Inventory_MeleeTotal);
	SetAvailability(Pipe_ID, Pipe_Owned, Inventory_MeleeTotal);
	SetAvailability(BarbedPipe_ID, BarbedPipe_Owned, Inventory_MeleeTotal);
	SetAvailability(Axe_ID, Axe_Owned, Inventory_MeleeTotal);
	SetAvailability(Saw_ID, Saw_Owned, Inventory_MeleeTotal);
	SetAvailability(Scalpel_ID, Scalpel_Owned, Inventory_MeleeTotal);
	SetAvailability(Sword_ID, Sword_Owned, Inventory_MeleeTotal);

	Inventory_RangedTotal = 11;
	SetAvailability(Pistol_ID, Pistol_Owned, Inventory_RangedTotal);
	SetAvailability(Shotgun_ID, Shotgun_Owned, Inventory_RangedTotal);
	SetAvailability(Rifle_ID, Rifle_Owned, Inventory_RangedTotal);
	SetAvailability(Laser_ID, Laser_Owned, Inventory_RangedTotal);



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




const char* HumanInventoryVariables::GetNameFromID(int iPickupID) // FUNCTION: SHH 0x10bc1950
{
	const char* unk1 = 0;
	if (iPickupID == BareHands_ID) unk1 = "barehands";
	else if (iPickupID == LargeKnife_ID) unk1 = "largeknife";
	else if (iPickupID == Dagger_ID) unk1 = "dagger";
	else if (iPickupID == Pipe_ID) unk1 = "pipe";
	else if (iPickupID == BarbedPipe_ID) unk1 = "barbedpipe";
	else if (iPickupID == Axe_ID) unk1 = "axe";
	else if (iPickupID == Saw_ID) unk1 = "saw";
	else if (iPickupID == Scalpel_ID) unk1 = "scalpel";
	else if (iPickupID == Branch_ID) unk1 = "branch";
	else if (iPickupID == Sword_ID) unk1 = "sword";
	else if (iPickupID == Pistol_ID) unk1 = "pistol";
	else if (iPickupID == Shotgun_ID) unk1 = "shotgun";
	else if (iPickupID == Rifle_ID) unk1 = "rifle";
	else if (iPickupID == Laser_ID) unk1 = "laser";
	return unk1;

















}




const char* HumanInventoryVariables::GetDebugTextFromID(int iPickupID) // FUNCTION: SHH 0x10bc1ab0
{
	const char* unk1 = "NO WEAPON";
	if (iPickupID == BareHands_ID) unk1 = "BARE HANDS";
	else if (iPickupID == LargeKnife_ID) unk1 = "the LARGE KNIFE";
	else if (iPickupID == Dagger_ID) unk1 = "the CEREMONIAL DAGGER";
	else if (iPickupID == Pipe_ID) unk1 = "the PIPE";
	else if (iPickupID == BarbedPipe_ID) unk1 = "the BARBED-WIRE PIPE";
	else if (iPickupID == Axe_ID) unk1 = "the AXE";
	else if (iPickupID == Saw_ID) unk1 = "the SAW";
	else if (iPickupID == Scalpel_ID) unk1 = "the DOCTOR'S SCALPEL";
	else if (iPickupID == Sword_ID) unk1 = "PYRAMID HEAD'S SWORD";
	else if (iPickupID == Pistol_ID) unk1 = "the PISTOL";
	else if (iPickupID == Shotgun_ID) unk1 = "the SHOTGUN";
	else if (iPickupID == Rifle_ID) unk1 = "the ASSAULT RIFLE";
	else if (iPickupID == Laser_ID) unk1 = "the LASER";
	return unk1;
















}




int HumanInventoryVariables::GetInventoryFromID(int iPickupID) // FUNCTION: SHH 0x10bc1bf0
{
	int unk1 = 1;
	if (iPickupID == BareHands_ID) unk1 = 1;
	else if (iPickupID == LargeKnife_ID) unk1 = 2;
	else if (iPickupID == Dagger_ID) unk1 = 3;
	else if (iPickupID == Pipe_ID) unk1 = 4;
	else if (iPickupID == BarbedPipe_ID) unk1 = 5;
	else if (iPickupID == Axe_ID) unk1 = 6;
	else if (iPickupID == Saw_ID) unk1 = 7;
	else if (iPickupID == Scalpel_ID) unk1 = 8;
	else if (iPickupID == Sword_ID) unk1 = 9;
	else if (iPickupID == Pistol_ID) unk1 = 0xb;
	else if (iPickupID == Shotgun_ID) unk1 = 0xc;
	else if (iPickupID == Rifle_ID) unk1 = 0xd;
	else if (iPickupID == Laser_ID) unk1 = 0xe;
	return unk1;
	// The table has no Branch entry, and the default slot 1 is also BareHands' slot, as in the original.















}




bool HumanInventoryVariables::GetAvailabilityFromID(int iPickupID) // FUNCTION: SHH 0x10bc1d30
{
	if (iPickupID == BareHands_ID) return BareHands_Owned;
	else if (iPickupID == LargeKnife_ID) return LargeKnife_Owned;
	else if (iPickupID == Dagger_ID) return Dagger_Owned;
	else if (iPickupID == Pipe_ID) return Pipe_Owned;
	else if (iPickupID == BarbedPipe_ID) return BarbedPipe_Owned;
	else if (iPickupID == Axe_ID) return Axe_Owned;
	else if (iPickupID == Saw_ID) return Saw_Owned;
	else if (iPickupID == Scalpel_ID) return Scalpel_Owned;
	else if (iPickupID == Sword_ID) return Sword_Owned;
	else if (iPickupID == Pistol_ID) return Pistol_Owned;
	else if (iPickupID == Shotgun_ID) return Shotgun_Owned;
	else if (iPickupID == Rifle_ID) return Rifle_Owned;
	else if (iPickupID == Laser_ID) return Laser_Owned;
	return false;
	// The table has no Branch entry, so Branch_Owned is never read here, as in the original.














}




int HumanInventoryVariables::GetIDFromInventory(int iInventory) // FUNCTION: SHH 0x10bc1ec0
{
	int unk1 = -1;
	if (iInventory == 1) unk1 = BareHands_ID;
	else if (iInventory == 2) unk1 = LargeKnife_ID;
	else if (iInventory == 3) unk1 = Dagger_ID;
	else if (iInventory == 4) unk1 = Pipe_ID;
	else if (iInventory == 5) unk1 = BarbedPipe_ID;
	else if (iInventory == 6) unk1 = Axe_ID;
	else if (iInventory == 7) unk1 = Saw_ID;
	else if (iInventory == 8) unk1 = Scalpel_ID;
	else if (iInventory == 9) unk1 = Sword_ID;
	else if (iInventory == 0xb) unk1 = Pistol_ID;
	else if (iInventory == 0xc) unk1 = Shotgun_ID;
	else if (iInventory == 0xd) unk1 = Rifle_ID;
	else if (iInventory == 0xe) unk1 = Laser_ID;
	return unk1;
	// The table has no slot 10 and no Branch entry, as in the original.















}





void HumanInventoryVariables::UpdateIDsToInventory() // FUNCTION: SHH 0x10bc1fe0
{
	Melee_PickupID = Inventory_MeleeID;
	Ranged_PickupID = Inventory_RangedID;
}




void HumanInventoryVariables::UpdateSelectedToInventory() // FUNCTION: SHH 0x10bc2010
{
	UpdateIDsToInventory();
	if ((Selected_Slot == 1 && Selected_PickupID != Melee_PickupID)
		|| (Selected_Slot == 2 && Selected_PickupID != Ranged_PickupID))
		UpdateSelected();
}






void HumanInventoryVariables::UpdateRanged() // FUNCTION: SHH 0x10bc2070
{
	switch (Inventory_Ranged)
	{
	case 11: default: Inventory_RangedID = Pistol_ID; break;
	case 12: Inventory_RangedID = Shotgun_ID; break;
	case 13: Inventory_RangedID = Rifle_ID; break;
	case 14: Inventory_RangedID = Laser_ID; break;
	}
	TGO::UIMessage(TString("INVENTORY UPDATE:  RANGED weapon set to %s.", GetDebugTextFromID(Inventory_RangedID)), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);



}




void HumanInventoryVariables::GUI_SetRanged() // FUNCTION: SHH 0x10bc21a0
{
	ForceRanged = true;
	Inventory_Ranged = GetInventoryFromID(GUI_Equip_PickupID);
	UpdateRanged();

}




void HumanInventoryVariables::QuickSwap_RangedNext() // FUNCTION: SHH 0x10bc21e0
{
	ForceRanged = true;
	if (RangedIsEquipped())
	{
		int iOrignial_Ranged = Inventory_Ranged;
		do
		{
			Inventory_Ranged++;
			if (Inventory_Ranged >= 15) Inventory_Ranged = 11;
			if (GetAvailabilityFromID(GetIDFromInventory(Inventory_Ranged))) break;
		} while (Inventory_Ranged != iOrignial_Ranged);
	}
	UpdateRanged();






}




void HumanInventoryVariables::QuickSwap_RangedPrevious() // FUNCTION: SHH 0x10bc22b0
{
	ForceRanged = true;
	if (RangedIsEquipped())
	{
		int iOrignial_Ranged = Inventory_Ranged;
		do
		{
			Inventory_Ranged--;
			if (Inventory_Ranged < 11) Inventory_Ranged = 14;
			if (GetAvailabilityFromID(GetIDFromInventory(Inventory_Ranged))) break;
		} while (Inventory_Ranged != iOrignial_Ranged);
	}
	UpdateRanged();






}





void HumanInventoryVariables::UpdateMelee() // FUNCTION: SHH 0x10bc2380
{
	switch (Inventory_Melee)
	{
	case 1: default: Inventory_MeleeID = BareHands_ID; break;
	case 2: Inventory_MeleeID = LargeKnife_ID; break;
	case 3: Inventory_MeleeID = Dagger_ID; break;
	case 4: Inventory_MeleeID = Pipe_ID; break;
	case 5: Inventory_MeleeID = BarbedPipe_ID; break;
	case 6: Inventory_MeleeID = Axe_ID; break;
	case 7: Inventory_MeleeID = Saw_ID; break;
	case 8: Inventory_MeleeID = Scalpel_ID; break;
	case 9: Inventory_MeleeID = Sword_ID; break;
	}
	TGO::UIMessage(TString("INVENTORY UPDATE:  MELEE weapon set to %s.", GetDebugTextFromID(Inventory_MeleeID)), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);


}




void HumanInventoryVariables::GUI_SetMelee() // FUNCTION: SHH 0x10bc2520
{
	ForceMelee = true;
	Inventory_Melee = GetInventoryFromID(GUI_Equip_PickupID);
	UpdateMelee();

}




void HumanInventoryVariables::QuickSwap_MeleeNext() // FUNCTION: SHH 0x10bc2560
{
	ForceMelee = true;
	if (MeleeIsEquipped())
	{
		int iOrignial_Melee = Inventory_Melee;
		do
		{
			Inventory_Melee++;
			if (Inventory_Melee >= 10) Inventory_Melee = 1;
			if (GetAvailabilityFromID(GetIDFromInventory(Inventory_Melee))) break;
		} while (Inventory_Melee != iOrignial_Melee);
	}
	UpdateMelee();






}




void HumanInventoryVariables::QuickSwap_MeleePrevious() // FUNCTION: SHH 0x10bc2630
{
	ForceMelee = true;
	if (MeleeIsEquipped())
	{
		int iOrignial_Melee = Inventory_Melee;
		do
		{
			Inventory_Melee--;
			if (Inventory_Melee < 1) Inventory_Melee = 9;
			if (GetAvailabilityFromID(GetIDFromInventory(Inventory_Melee))) break;
		} while (Inventory_Melee != iOrignial_Melee);
	}
	UpdateMelee();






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
