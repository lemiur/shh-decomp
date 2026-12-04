#include "SHV_CharacterInventorySilentHill.h"





















TCharacterInventorySilentHill::TCharacterInventorySilentHill(ICharacter* pCharacter) : TCharacterInventory(pCharacter) // FUNCTION: SHH 0x10dd66e0
{

}




TCharacterInventorySilentHill::~TCharacterInventorySilentHill() // FUNCTION: SHH 0x10dd6710
{

}




void TCharacterInventorySilentHill::Tick(float Time) // FUNCTION: SHH 0x10dd6730
{
	TCharacterInventory::Tick(Time);
}





bool TCharacterInventorySilentHill::IsHeld(IPickup* pPickup) const // FUNCTION: SHH 0x10dd6750
{
	return TCharacterInventory::IsHeld(pPickup);
}





void TCharacterInventorySilentHill::Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary) // STUB: SHH 0x10dd6770 // Needs the Silent Hill equip, pack, and discard policy.
{





}




void TCharacterInventorySilentHill::TakeOut(IPickup* pPickup, bool bInTransition, bool bSuperFast) // FUNCTION: SHH 0x10dd6830
{
	TCharacterInventory::TakeOut(pPickup, bInTransition, bSuperFast);
}





void TCharacterInventorySilentHill::PutAway(IPickup* pPickup, bool bSuperFast, IPickup* pItemWeWillGrab) // FUNCTION: SHH 0x10dd6860
{
	TCharacterInventory::PutAway(pPickup, bSuperFast, pItemWeWillGrab);
}


void TCharacterInventorySilentHill::Remove(IPickup* pPickup) // FUNCTION: SHH 0x10dd6890
{
	TCharacterInventory::Remove(pPickup);
}





bool TCharacterInventorySilentHill::Drop(int EntityId) // FUNCTION: SHH 0x10dd68b0
{
	IPickup* pPickup = 0;
	if (!pPickup)
		pPickup = Find(EntityId, 0);
	if (pPickup)
	{
		TCharacterInventory::Drop(pPickup);
		return true;
	}
	return false;





}




void TCharacterInventorySilentHill::Drop(IPickup* pPickup) // STUB: SHH 0x10dd6900 // Needs the Silent Hill equip, pack, and discard policy.
{








}




bool TCharacterInventorySilentHill::Pack(IPickup* pPickup) // STUB: SHH 0x10dd69b0 // Needs the Silent Hill inventory storage assignment.
{
	// Needs the Silent Hill inventory storage assignment.
	return false;



















































}




void TCharacterInventorySilentHill::PackAll(bool bDropUnPackable) // FUNCTION: SHH 0x10dd6c30
{
	TCharacterInventory::PackAll(bDropUnPackable);
}


bool TCharacterInventorySilentHill::IsHeldItem_NeedRemove(IPickup* aboutToEquip) const // STUB: SHH 0x10dd6c50 // Needs the pickup class and active inventory slot checks.
{
	// Needs the pickup class and active inventory slot checks.
	return false;




}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd6eb0 ??_GTCharacterInventorySilentHill@@UAEPAXI@Z

// STUB: SHH 0x10dd6ef0 ?GetScriptFunctionWhenPickedUp@TWeaponComponentSHVInfo@@QBE?AUTIDString@@XZ // Needs the Silent Hill equip, pack, and discard policy.
