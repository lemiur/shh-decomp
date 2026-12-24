#include "SHV_BaseCharacter.h"
#include "SHV_HumanInventory.h"
// flags: /D GCORE_IMPORT
#include "GO.h"





// Gives the character a melee, a ranged and a temporary weapon (-1 for none) and selects the starting slot, or
// the melee slot if the starting one is empty. A weapon in the starting slot is drawn if bEquipNow or the
// character's "start armed" option asks for it. Does nothing while a weapon is equipped.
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


// Puts a weapon in the melee slot, or empties it with -1. bEquipNow also selects the slot and asks to draw the
// weapon. The weapon does not change while the one from this slot is equipped.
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



// Puts a weapon in the ranged slot, or empties it with -1. Works like SetMelee(), with slot 2.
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


// Puts a temporary weapon in slot 3, or empties the slot with -1. With bEquipNow the old slot is remembered, so
// that the character can go back to it later.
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



// Records whether a weapon is equipped. It does not draw or put away anything.
void HumanInventoryVariables::SetEquipped(bool bIsEquipped) // FUNCTION: SHH 0x10bc14e0
{
	IsEquipped = bIsEquipped;
}



// Returns true if the character can change to a slot (1 melee, 2 ranged, 3 temporary): the slot holds a weapon
// that is not already equipped, and he is not busy with an attack, a shot, a reload or a weapon change.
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


// Makes a slot the selected one and clears ForceMelee, ForceRanged and ForceTemporary, the forced requests to
// change weapons. Going to the temporary slot remembers the old slot.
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




// Refreshes the ID and equip type of the selected weapon from the selected slot, and clears its fire delay.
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



// Checks which weapons the character carries. The totals start at 1 (melee) and 11 (ranged), the first
// inventory numbers of each kind, and grow by one for each weapon owned. The branch is not checked.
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


// Records whether a weapon is carried and, if so, adds one to the total. Unknown pickup IDs leave both as they
// are.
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



// Returns the pickup name of a weapon, such as "largeknife", or null if the ID is not one of the known weapons.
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



// Returns the name of a weapon for on-screen messages, or "NO WEAPON" for an ID that is not in the list.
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


// Converts a pickup ID to an inventory number: 1 to 9 for melee weapons, 11 to 14 for firearms. Unknown IDs
// give 1, which is also the number of the bare hands.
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


// Returns true if the weapon was carried at the last availability check. Always false for the branch and
// unknown IDs.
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


// Converts an inventory number (1 to 9 melee, 11 to 14 ranged) back to a pickup ID, or returns -1 for any other
// number.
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




// Puts the weapons that are chosen in the inventory into the melee and ranged slots.
void HumanInventoryVariables::UpdateIDsToInventory() // FUNCTION: SHH 0x10bc1fe0
{
	Melee_PickupID = Inventory_MeleeID;
	Ranged_PickupID = Inventory_RangedID;
}



// Like UpdateIDsToInventory(), but also refreshes the selected weapon if its slot now holds another one.
void HumanInventoryVariables::UpdateSelectedToInventory() // FUNCTION: SHH 0x10bc2010
{
	UpdateIDsToInventory();
	if ((Selected_Slot == 1 && Selected_PickupID != Melee_PickupID)
		|| (Selected_Slot == 2 && Selected_PickupID != Ranged_PickupID))
		UpdateSelected();
}




// Turns the chosen ranged inventory number into a pickup ID and shows a message with the weapon's name. Unknown
// numbers give the pistol.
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



// Chooses the firearm that the player picked on the combat wheel, and asks to change to the ranged slot.
void HumanInventoryVariables::GUI_SetRanged() // FUNCTION: SHH 0x10bc21a0
{
	ForceRanged = true;
	Inventory_Ranged = GetInventoryFromID(GUI_Equip_PickupID);
	UpdateRanged();

}


// Goes on to the next firearm that the character owns, in the order pistol, shotgun, rifle, laser. If no
// firearm is drawn, it only asks to draw the current one.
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


// Goes back to the previous firearm that the character owns. If no firearm is drawn, it only asks to draw the
// current one.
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



// Turns the chosen melee inventory number into a pickup ID and shows a message with the weapon's name. Unknown
// numbers give the bare hands.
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



// Chooses the melee weapon that the player picked on the combat wheel, and asks to change to the melee slot.
void HumanInventoryVariables::GUI_SetMelee() // FUNCTION: SHH 0x10bc2520
{
	ForceMelee = true;
	Inventory_Melee = GetInventoryFromID(GUI_Equip_PickupID);
	UpdateMelee();

}


// Goes on to the next melee weapon that the character owns, and from the sword back to the bare hands. If no
// melee weapon is drawn, it only asks to draw the current one.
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


// Goes back to the previous melee weapon that the character owns. If none is drawn, it only asks to draw the
// current one.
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



// Returns true if an item should be taken in hand when it is picked up. In fact true for every weapon that has
// an equip type.
bool HumanInventoryVariables::Pickup_EquipOnPickup(int iPickupID) // FUNCTION: SHH 0x10bc2700
{
	return pMe->Weapon_GetEquipType(iPickupID) > 0;
}


// Returns true if an item can be equipped, that is, if it has an equip type. The same test as
// Pickup_EquipOnPickup().
bool HumanInventoryVariables::Pickup_IsEquippable(int iPickupID) // FUNCTION: SHH 0x10bc2730
{
	return pMe->Weapon_GetEquipType(iPickupID) > 0;
}



// Returns true if a pickup has equip type 7. By the name, such an item is equipped and then packed away.
bool HumanInventoryVariables::Pickup_IsEquipAndPack(int iPickupID) // FUNCTION: SHH 0x10bc2760
{
	return pMe->Weapon_GetEquipType(iPickupID) == 7;
}





// Returns true if a pickup is a one-handed or two-handed firearm.
bool HumanInventoryVariables::Pickup_IsRanged(int iPickupID) // FUNCTION: SHH 0x10bc2790
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 3 || iEquipType == 4;

}



// Returns true if a pickup is a one-handed or two-handed melee weapon. Temporary weapons do not count.
bool HumanInventoryVariables::Pickup_IsMelee(int iPickupID) // FUNCTION: SHH 0x10bc27d0
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 1 || iEquipType == 2;

}



// Returns true if a pickup is a one-handed or two-handed temporary weapon.
bool HumanInventoryVariables::Pickup_IsTemp(int iPickupID) // FUNCTION: SHH 0x10bc2810
{
	int iEquipType = pMe->Weapon_GetEquipType(iPickupID);
	return iEquipType == 5 || iEquipType == 6;

}
