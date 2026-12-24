#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_CharacterInventorySilentHill.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/IPickup.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "SHV_WpncomSHVInfo.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
enum { RND_STATEFLAG_HELD_UNK2000000 = 0x2000000 };







// Creates an empty inventory for the given character.
TCharacterInventorySilentHill::TCharacterInventorySilentHill(ICharacter* pCharacter) : TCharacterInventory(pCharacter) // FUNCTION: SHH 0x10dd66e0
{

}



// Nothing to release beyond what the base inventory releases.
TCharacterInventorySilentHill::~TCharacterInventorySilentHill() // FUNCTION: SHH 0x10dd6710
{

}



// Updates the inventory without adding anything to the base behaviour.
void TCharacterInventorySilentHill::Tick(float Time) // FUNCTION: SHH 0x10dd6730
{
	TCharacterInventory::Tick(Time);
}




// Returns true if the item is in the character's hand, just as the base inventory does.
bool TCharacterInventorySilentHill::IsHeld(IPickup* pPickup) const // FUNCTION: SHH 0x10dd6750
{
	return TCharacterInventory::IsHeld(pPickup);
}




// Puts an item into the character's hand and marks its model for motion blur, which is never drawn.
void TCharacterInventorySilentHill::Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary) // FUNCTION: SHH 0x10dd6770
{
	TCharacterInventory::Equip(pPickup, bSnapTween, UseSecondary);
	if (pPickup && pPickup->IsHeld() && pPickup->m_pMesh && pPickup->m_pMesh->m_pModel.IsPtrValid())
	{
		pPickup->m_pMesh->m_pModel->EnableMotionBlur();
	}
}


// Asks the base inventory to take an item out. That only records the request: nothing then puts a carried item
// into the hand. A held item that can't be stowed is dropped.
void TCharacterInventorySilentHill::TakeOut(IPickup* pPickup, bool bInTransition, bool bSuperFast) // FUNCTION: SHH 0x10dd6830
{
	TCharacterInventory::TakeOut(pPickup, bInTransition, bSuperFast);
}



// Asks the base inventory to put the held item away. That only records the request: nothing then stows the
// item. An item that can't be stowed is dropped at once.
void TCharacterInventorySilentHill::PutAway(IPickup* pPickup, bool bSuperFast, IPickup* pItemWeWillGrab) // FUNCTION: SHH 0x10dd6860
{
	TCharacterInventory::PutAway(pPickup, bSuperFast, pItemWeWillGrab);
}

// Takes an item out of the inventory, just as the base inventory does.
void TCharacterInventorySilentHill::Remove(IPickup* pPickup) // FUNCTION: SHH 0x10dd6890
{
	TCharacterInventory::Remove(pPickup);
}



// Drops the item with the given id. Returns false if the character does not carry it. The result is true even
// if the item may not be dropped and stays.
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


// Drops an item into the world and clears its motion blur mark. Does nothing for an item that cannot be
// dropped.
void TCharacterInventorySilentHill::Drop(IPickup* pPickup) // FUNCTION: SHH 0x10dd6900
{
	if (!pPickup->CanBeDropped())
		return;
	TCharacterInventory::Drop(pPickup);
	if (pPickup && pPickup->m_pMesh && pPickup->m_pMesh->m_pModel.IsPtrValid())
	{
		pPickup->m_pMesh->m_pModel->DisableMotionBlur();
	}
}

// Stows an item and clears its motion blur mark. For a weapon that was not in the hand, such as a newly found
// one, it then runs the script function named in the weapon's settings, except while loading. If the script
// refuses, the item is dropped again and the result is false; the script can also have the item deleted.
bool TCharacterInventorySilentHill::Pack(IPickup* pPickup) // FUNCTION: SHH 0x10dd69b0
{
	IPickup* pHeldItem = m_pHeldItem;
	if (!TCharacterInventory::Pack(pPickup))
		return false;

	if (pPickup && pPickup->m_pMesh && pPickup->m_pMesh->m_pModel.IsPtrValid())
	{
		pPickup->m_pMesh->m_pModel->DisableMotionBlur();
	}

	if (pHeldItem != pPickup)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup);
		if (pWeapon)
		{
			TArray<TWeaponComponentBase*> dComponents;
			pWeapon->GetComponents("SHVInfo", dComponents);
			if (dComponents.Length())
			{
				TWeaponComponentSHVInfo* pSHVInfo = rtti_cast<TWeaponComponentSHVInfo>(dComponents[0]);
				if (pSHVInfo)
				{
					TIDString scriptFunction = pSHVInfo->GetScriptFunctionWhenPickedUp();
					TGrabPickupMessage scriptMessage;
					if (!scriptFunction.IsEmpty() && !IsLoading())
					{
						m_pCharacter->ExecuteScript(scriptFunction, 0.0f, &scriptMessage);
						if (!scriptMessage.m_bSuccessful)
						{
							Drop(pPickup);
							return false;
						}
						if (scriptMessage.m_bDelete)
						{
							Remove(pPickup);
							TGO::Object_Delete(pPickup);
						}
					}
				}
			}
		}
	}

	return true;
}



// Stows the held item, or drops it if it can't be stowed and the flag allows that, as the base inventory does.
void TCharacterInventorySilentHill::PackAll(bool bDropUnPackable) // FUNCTION: SHH 0x10dd6c30
{
	TCharacterInventory::PackAll(bDropUnPackable);
}

// Returns true if the held item must go first: it is in the same hand as the new item, or is held in both.
bool TCharacterInventorySilentHill::IsHeldItem_NeedRemove(IPickup* aboutToEquip) const // FUNCTION: SHH 0x10dd6c50
{
	bool doRemoveHeldItem = true;

	doRemoveHeldItem &= (doRemoveHeldItem && (HeldItem() != 0));
	doRemoveHeldItem &= (doRemoveHeldItem && ((HeldItem()->GetHand() == aboutToEquip->GetHand()) || (HeldItem()->GetHand() == 2)));

	return doRemoveHeldItem;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd6eb0 ??_GTCharacterInventorySilentHill@@UAEPAXI@Z
