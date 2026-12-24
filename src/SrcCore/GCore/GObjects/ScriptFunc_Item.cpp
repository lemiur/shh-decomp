#include "RenderAPI.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "TWeaponManager.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CharacterInventory.h"
#include "IWeapon.h"
#include "IPickup.h"
#undef GetObject
#include "GO.h"
#include "ICharacterCapsules.h"
#include "WpnComMelee.h"
#include "TargetFinder.h"
#include "ITriggerActivate.h"
#include "CharScriptImplement.h"
#include "InstanceManager.h"
#include "WpnComAmmo.h"
#include "TargetHoming.h"
#include "GameCharState.h"
#include "SceneBoneAnimAPI.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "TargetProspect.h"
#include "./PC/StdMathMatrix_pc.hpp"














// Returns true if the game was started with the full-ammo setting.
bool scripting::TScriptCharacter::FullAmmoCheatOn() // FUNCTION: SHH 0x105c14f0
{
	return IStandard->base.pIF && IStandard->base.pIF->pStaticParams->fullAmmo;
}


// Reloads the weapon in the character's hand. Does nothing with empty hands.
void scripting::TScriptCharacter::Weapon_ReloadAmmo(bool bUnlimited) // FUNCTION: SHH 0x105c1530
{


	if (m_owner->Inventory()->HeldItem())
		m_owner->Inventory()->HeldItem()->Weapon_ReloadAmmo(bUnlimited);
}
// Returns true if the item in hand is a weapon that can be reloaded now.
bool scripting::TScriptCharacter::Weapon_IsAbleToReload() // FUNCTION: SHH 0x105c15b0
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_IsAbleToReload();
	return false;
}
// Returns true if the item in hand is a weapon that can make a melee attack.
bool scripting::TScriptCharacter::Weapon_HasMeleeComponent() // FUNCTION: SHH 0x105c1630
{


	if (m_owner->Inventory()->HeldItem())
	{
		IWeapon* pWep = rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem());

		if (pWep) return pWep->HasActionAvailable(WEAPON_ACTION_MELEE, 0) > 0;
	}

	return false;
}
// Returns true if the item in hand is a weapon with ammunition in its clip. Spare ammunition doesn't count.
bool scripting::TScriptCharacter::Weapon_HasAmmo() // FUNCTION: SHH 0x105c16c0
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_HasAmmo();
	return false;
}
// Returns true if the item in hand is a weapon that is ready to fire now, in any of its groups and modes.
bool scripting::TScriptCharacter::Weapon_FireReady() // FUNCTION: SHH 0x105c1740
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_FireReady(0, 0);
	return false;
}
// Returns true if the item in hand is a weapon (IWeapon) and not just a pickup.
bool scripting::TScriptCharacter::Weapon_IsNewWeapon() // FUNCTION: SHH 0x105c17c0
{


	if (m_owner->Inventory()->HeldItem())
		return rtti_cast<IWeapon>(m_owner->Inventory()->HeldItem()) != 0;
	return false;
}
// Returns the pickup type ID of the item that this or the given character holds, or -1.
int scripting::TScriptCharacter::Inventory_GetPickupID(int target) // FUNCTION: SHH 0x105c1830
{
	IPickup* pPickup = 0;
	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
		return pPickup->GetPickupID();
	else
		return -1;
}
// Returns true if the item that this or the given character holds has been upgraded.
bool scripting::TScriptCharacter::Inventory_IsHeldWeaponUpgraded(int target) // FUNCTION: SHH 0x105c18f0
{
	IPickup* pPickup = 0;

	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
	{
		return pPickup->m_bIsUpgraded;
	}

	return false;
}
// Returns the object ID of the item a character holds, or 0. Also accepts the ID of a character's capsules.
int scripting::TScriptCharacter::Inventory_GetObjectIDOfPickup(int target) // FUNCTION: SHH 0x105c19b0
{
	IPickup* pPickup = 0;
	if (target)
	{
		IObject* pObject = TGO::GetObject(target, false);
		ICharacter* pTarget = rtti_cast<ICharacter>(pObject);
		if (!pTarget)
		{
			ICharacterCapsules* pCaps = rtti_cast<ICharacterCapsules>(pObject);
			if (pCaps)
			{
				pTarget = pCaps->m_pOwner;
			}
		}
		ASSERT(pTarget);
		pPickup = pTarget->Inventory()->HeldItem();
	}
	else
	{
		pPickup = m_owner->Inventory()->HeldItem();
	}

	if (pPickup)
		return pPickup->GetID();
	else
		return 0;
}
// Fades the item in hand into view. The value is a speed, so higher is faster, and 0 shows it at once.
void scripting::TScriptCharacter::Inventory_FadeUp(float time) // FUNCTION: SHH 0x105c1ab0
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();





	if (pHeldItem)
		pHeldItem->FadeUp(time, 0);
}
// Fades the item in hand out of view. The value is a speed, so higher is faster, and 0 hides it at once.
void scripting::TScriptCharacter::Inventory_FadeDown(float time) // FUNCTION: SHH 0x105c1b00
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();





	if (pHeldItem)
		pHeldItem->FadeDown(time);
}
// Picks up one particular item nearby and optionally plays a dialog line. Fails while controls are locked.
bool scripting::TScriptCharacter::Inventory_GrabPickup(int intendedPickupID, bool PlayDialog, bool UseSecondary) // FUNCTION: SHH 0x105c1b50
{
	if (m_scriptData->lCommandLockCount)
		return false;

	m_scriptData->m_pTargetFinder->FindProspects(1, GTARGETTYPE_PICKUP | GTARGETTYPE_TRIGGERACTIVATE);

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(1, sorter);

	if (!m_scriptData->m_pTargetFinder->NumProspects(1))
		return false;

	do
	{
		IPickup* pPickup = Interact_GetPickup();
		if (pPickup && pPickup->GetID() == intendedPickupID)
		{
			if (m_owner->Inventory()->Grab(pPickup, true, UseSecondary))
			{
				m_scriptData->m_pTargetHomer->UnlockTarget();
				m_owner->DLG.m_lastPickup = pPickup->GetID();
				if (PlayDialog)
					m_owner->PlayDialogLine("GOT", 0, false, false, 0);
				return true;
			}
		}
	} while (Interact_FindNextNearby());

	return false;
}












// Scales the attack capsule of the melee weapon in hand. Does nothing for other items.
void scripting::TScriptCharacter::Inventory_CapsuleScale(float scaleRadius, float scaleLength) // FUNCTION: SHH 0x105c1d30
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
	{
		if (IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup))
		{
			for (unsigned int iCmp = 0, nCmp = pWeapon->m_components.Length(); iCmp < nCmp; ++iCmp)
			{



				TWeaponComponentBase* pComp = pWeapon->m_components[iCmp];
				if (pComp && pComp->Question(WEAPON_QUESTION_MELEE, 0))
				{
					TWeaponComponentMelee* pMeleeComp = static_cast<TWeaponComponentMelee*>(pComp);
					pMeleeComp->ScaleAttackRadius(scaleRadius, scaleLength);
					break;
				}
			}
		}
	}
}
// Starts or ends the melee attack of the weapon in hand. bAllowSelfDamage is not used.
void scripting::TScriptCharacter::Inventory_EnableOffensive(bool enabled, bool bAllowSelfDamage) // FUNCTION: SHH 0x105c1e10
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
	{
		if (enabled)
			pPickup->SetAttackerSequence(m_owner);

		if (IWeapon* pWeapon = rtti_cast<IWeapon>(pPickup))
		{
			if (enabled)

				pWeapon->BeginAction(WEAPON_ACTION_MELEE, 0);

			else

				pWeapon->EndAction(WEAPON_ACTION_MELEE);
		}


		ASSERT(!pPickup->Disabled());
	}

}
// Should use the item in hand, but only returns false: no item implements Inventory_Use().
bool scripting::TScriptCharacter::Inventory_UseItem() // FUNCTION: SHH 0x105c1ef0
{


	if (IPickup* pPickup = m_owner->Inventory()->HeldItem())
		return pPickup->Inventory_Use();

	return false;
}
// Should use an item from the inventory, but only returns false, like Inventory_UseItem().
bool scripting::TScriptCharacter::Inventory_UsePackedItem(int iPickupID) // FUNCTION: SHH 0x105c1f40
{


	if (IPickup* pPickup = m_owner->Inventory()->Find(iPickupID, 0))
		return pPickup->Inventory_Use();

	return false;
}
// Returns true if the character holds an item that is visible and is not faded out or fading out.
bool scripting::TScriptCharacter::Inventory_Visible() // FUNCTION: SHH 0x105c1f90
{
	if (!m_owner->Inventory()->HeldItem())
		return false;

	if (m_owner->Inventory()->HeldItem()->Faded())
		return false;

	if (!m_owner->Inventory()->HeldItem()->IsVisible())
		return false;

	return true;
}
// Puts a carried item in the hand. Only works with bInstantEquip. Returns false if it is not carried.
bool scripting::TScriptCharacter::Inventory_EquipID(const int PickupId, bool bInstantEquip, const char* meshName, bool secondary) // FUNCTION: SHH 0x105c2060
{

	if (PickupId < 0)

		return false;


	IPickup* pPickup = m_owner->Inventory()->Find(PickupId, meshName);

	if (!pPickup)
		return false;

	if (bInstantEquip)
		m_owner->Inventory()->Equip(pPickup, false, secondary);
	else
		m_owner->Inventory()->TakeOut(pPickup, false, false);

	return true;
}
// Returns true if the inventory contains an item with this name.
bool scripting::TScriptCharacter::Inventory_Contains(const char* name) // FUNCTION: SHH 0x105c2120
{
	return m_owner->Inventory()->FindByName(TString(name)) != 0;
}
// Returns true if the inventory contains an item with this pickup type ID.
bool scripting::TScriptCharacter::Inventory_ContainsID(const int PickupId) // FUNCTION: SHH 0x105c21b0
{
	return m_owner->Inventory()->Find(PickupId, 0) != 0;
}

// Puts the item in hand away, whatever it is (-1) or only if it has the given type.
void scripting::TScriptCharacter::Inventory_Pack(int pickupID, bool dropIfCannotPack) // FUNCTION: SHH 0x105c21f0
{


	if (pickupID != -1)
	{
		if (m_owner->Inventory()->HeldItem() && m_owner->Inventory()->HeldItem()->GetPickupID() == pickupID)
		{
			if (dropIfCannotPack || m_owner->Inventory()->HeldItem()->CanPack(m_owner))
				m_owner->Inventory()->Pack(m_owner->Inventory()->HeldItem());
		}
	}
	else
	{
		m_owner->Inventory()->PackAll(dropIfCannotPack);
	}
}

// Adds an item from the world to the inventory, unless the character already has it.
void scripting::TScriptCharacter::Inventory_PackObject(int objectID) // FUNCTION: SHH 0x105c2330
{
	IPickup* pPickup = rtti_cast<IPickup>(TGO::GetObject(objectID, false));
	if (pPickup)
	{
		if (!m_owner->Inventory()->Contains(pPickup))
		{
			m_owner->Inventory()->Pack(pPickup);
		}
	}
}
// Drops items: the one in hand (only if overrideCanDrop is set), all of them, or the given type.
void scripting::TScriptCharacter::Inventory_Drop(bool dropAll, int pickupID, bool overrideCanDrop) // FUNCTION: SHH 0x105c23c0
{


	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();

	if (pHeldItem)
	{

		if (pickupID == -1 || pHeldItem->GetPickupID() == pickupID)
		{

			if (overrideCanDrop)
				m_owner->Inventory()->Drop(pHeldItem);
		}
	}

	if (dropAll)
	{

		m_owner->Inventory()->DropAll();
	}


	if (pickupID != -1)
	{
		IPickup* pSpecificPickup = m_owner->Inventory()->Find(pickupID, 0);

		if (pSpecificPickup)
			m_owner->Inventory()->Drop(pSpecificPickup);
	}
}
// Plays an animation on the weapon in hand, or on a carried one of the given type. Needs an item in hand.
void scripting::TScriptCharacter::Inventory_PlayAnimation(const char* anim, int pickupID, float fTweenTime, int skipTicks, bool loop, float speed) // FUNCTION: SHH 0x105c24d0
{
	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
	{
		TGO::UIMessage(TString("No currently held item."), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return;
	}

	if (pickupID == -1)
	{
		if (pHeldItem)
			pHeldItem->PlayAnimation((char*)anim, loop, speed, (short)skipTicks, fTweenTime);
	}
	else
	{
		IPickup* pPickup = m_owner->Inventory()->Find(pickupID, 0);
		if (pPickup)
			pPickup->PlayAnimation((char*)anim, loop, speed, (short)skipTicks, fTweenTime);
	}
}




// Moves on to the next object nearby that the character can interact with. Returns false if there are no more,
// and then stays at the last one.
bool scripting::TScriptCharacter::Interact_FindNextNearby() // FUNCTION: SHH 0x105c2640
{


	if (m_owner->id == -1)
		return false;


	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;




	int iSearch = pTarg->m_Search;
	iSearch++;
	if (iSearch < pTarg->NumProspects(1))
	{
		pTarg->m_Search = iSearch;
		return true;
	}
	else
		return false;
}
// Returns the object nearby that is selected for interaction, or NULL.
IObject* scripting::TScriptCharacter::Interact_GetObject() // FUNCTION: SHH 0x105c26b0
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);
	if (pProsp->type)



		return TGO::GetObject(pProsp->id, false);

	return 0;
}
// Returns the selected interaction object if it is a pickup, else NULL.
IPickup* scripting::TScriptCharacter::Interact_GetPickup() // FUNCTION: SHH 0x105c2740
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	if (pProsp->type & GTARGETTYPE_PICKUP)



		return static_cast<IPickup*>(TGO::GetObject(pProsp->id, false));


	return 0;
}
// Returns the selected interaction object if it is an activation trigger, else NULL.
ITriggerActivate* scripting::TScriptCharacter::Interact_GetTriggerActivate() // FUNCTION: SHH 0x105c27d0
{



	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;



	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	if (pProsp->type & GTARGETTYPE_TRIGGERACTIVATE)
		return static_cast<ITriggerActivate*>(TGO::GetObject(pProsp->id, false));

	return 0;
}
// Returns the sequence for using the selected trigger. For a pickup the result is always NULL.
scripting::TSequence* scripting::TScriptCharacter::Interact_GetSequence() // FUNCTION: SHH 0x105c2860
{
	TTargetFinder* pTarg = m_scriptData->m_pTargetFinder;
	const TGTargetProspect* pProsp = pTarg->GetProspect(1, pTarg->m_Search);

	TSequence* pSeq = NULL;
	if (pProsp->type & GTARGETTYPE_PICKUP)
	{
		TCharacterInventory* pInventory = m_owner->Inventory();
		IPickup* pPickup = static_cast<IPickup*>(TGO::GetObject(pProsp->id, false));
		TString scriptName(pPickup->GetScriptName());

		int len = m_scriptData->nav.m_dPickupRules.Length();
		TGCharInteraction* pData = m_scriptData->nav.m_dPickupRules.Data();
		for (int i = 0; i < len; ++i)
		{
			bool bMatch = false;
			if (!bMatch && StrICmp("BothHands", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 2)
				bMatch = true;
			if (!bMatch && StrICmp("LeftHand", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 0)
				bMatch = true;
			if (!bMatch && StrICmp("RightHand", pData[i].itemClassName.GetBufPtr()) == 0 && pPickup->GetHand() == 1)
				bMatch = true;
			if (!bMatch && StrICmp(scriptName.GetBufPtr() + 1, pData[i].itemClassName.GetBufPtr()) == 0)
				bMatch = true;
		}
	}
	else if (pProsp->type & GTARGETTYPE_TRIGGERACTIVATE)
	{
		return static_cast<ITriggerActivate*>(TGO::GetObject(pProsp->id, false))->GetSequence(m_owner);

	}
	else
		pSeq = NULL;

	return pSeq;
}













































// Looks for a trigger or pickup nearby that the character can use, best first, and starts the interaction
// unless it should only check. Pickups must be within the allowed distance; one that is high up or has
// bMustBeInFront set must also be in front, unless it is within half that distance. Returns true if there is
// one. A pickup only gets its IDs returned: it has no sequence, so no interaction starts.
bool scripting::TScriptCharacter::ProcessUse(bool usePressed, int& pickupID, int& pickupEntityID, float& verticalDist, bool bJustCheckIfAvailable, float rAllowedHorizontalDist, bool bMustBeInFront) // FUNCTION: SHH 0x105c2af0
{
	if (!usePressed || m_owner->Health_Get() <= 0.0f)
		return false;

	if (m_owner->id == -1)
		return false;

	m_scriptData->m_pTargetFinder->FindProspects(1, GTARGETTYPE_PICKUP | GTARGETTYPE_TRIGGERACTIVATE);

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(1, sorter);

	if (!m_scriptData->m_pTargetFinder->NumProspects(1))
		return false;

	do
	{
		ITriggerActivate* pTrig = Interact_GetTriggerActivate();
		if (pTrig)
		{
			if (!bJustCheckIfAvailable)
			{
				TCharacterInventory* pInv = m_owner->Inventory();
				pInv->InitiateInteract(pTrig->GetSequence(m_owner), pTrig, NULL, pTrig);
			}
			return true;
		}

		IPickup* pPickup = Interact_GetPickup();
		if (pPickup)
		{
			TVector diff = pPickup->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
			if (diff.LengthHorizSquared() > rAllowedHorizontalDist * rAllowedHorizontalDist)
				continue;

			verticalDist = pPickup->Mtx_GetWorld().rl.y - m_owner->Mtx_GetWorld().rl.y;
			if (verticalDist > 36.0f)
				bMustBeInFront = true;

			if (bMustBeInFront)
			{
				float halfDist = rAllowedHorizontalDist * 0.5f;
				if (diff.LengthHorizSquared() > halfDist * halfDist)
				{
					TVector dir = pPickup->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
					dir.y = 0.0f;
					dir.Normalize();
					if ((dir ^ m_owner->Mtx_GetWorld().rz) < 0.5f)
						continue;
				}
			}

			pickupID = pPickup->GetID();
			pickupEntityID = pPickup->GetPickupID();

			if (!bJustCheckIfAvailable)
			{
				TSequence* pSeq = Interact_GetSequence();
				if (pSeq)
				{
					TCharacterInventory* pInv = m_owner->Inventory();
					pInv->InitiateInteract(pSeq, pPickup, pPickup, NULL);
				}
			}
			return true;
		}
	} while (Interact_FindNextNearby());

	return false;
}
























// Returns true if a character holds an item. A target of -1 means this character, and 0 always gives false.
bool scripting::TScriptCharacter::Weapon_IsAnythingHeld(int target) // FUNCTION: SHH 0x105c2e70
{
	bool bIsAnythingHeld = false;

	if (target > 0)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);

		bIsAnythingHeld = pTarget->Inventory()->HeldItem() > 0;
	}
	else if (target == -1)
		bIsAnythingHeld = m_owner->Inventory()->HeldItem() > 0;

	return bIsAnythingHeld;
}
// Returns the index of a weapon in the current level's weapon list, or -1 if it is not there.
int scripting::TScriptCharacter::Weapon_GetID(const char* name) // FUNCTION: SHH 0x105c2f40
{
	if (TWeaponManager::GetInstance())
	{
		return TWeaponManager::GetInstance()->GetWeaponID(name);
	}
	return -1;
}
TIDString scripting::TScriptCharacter::Weapon_GetName(int idx) // FUNCTION: SHH 0x105c2f70
{
	TIDString name;

	if (idx == -1)
	{
		if (m_owner->Inventory()->HeldItem())
			name = TIDStringLiteral(m_owner->Inventory()->HeldItem()->GetName());
	}
	else if (TWeaponManager::GetInstance())
		name = TWeaponManager::GetInstance()->GetWeaponNameTIDString(idx);

	return name;
}
// Returns the name of the item the target holds (idx -1), or of a weapon in the level's list.
TIDString scripting::TScriptCharacter::Weapon_TargetGetName(int target, int idx) // FUNCTION: SHH 0x105c30c0
{
	TIDString name;

	if (target)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
		ASSERT(pTarget);

		if (idx == -1)
		{
			if (pTarget->Inventory()->HeldItem())
				name = TIDStringLiteral(pTarget->Inventory()->HeldItem()->GetName());
		}
		else if (TWeaponManager::GetInstance())
			name = TWeaponManager::GetInstance()->GetWeaponNameTIDString(idx);
	}

	return name;
}
// Returns the equip type of a weapon in the level's weapon list, or 0 if the index is invalid.
int scripting::TScriptCharacter::Weapon_GetEquipType(int weaponIdx) // FUNCTION: SHH 0x105c3260
{
	if (TWeaponManager::GetInstance())
	{
		return TWeaponManager::GetInstance()->GetWeaponEquipType(weaponIdx);
	}
	return 0;
}
bool scripting::TScriptCharacter::Weapon_HasRangedComponent() // FUNCTION: SHH 0x105c3290
{
	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_HasRangedComponent();

	return false;
}
// Makes the character hold a carried item visibly. Returns false if it has no item with this name.
bool scripting::TScriptCharacter::Item_AttachToOwner(const char* itemName) // FUNCTION: SHH 0x105c3310
{
	IPickup* pItem = m_owner->Inventory()->FindByName(itemName);

	if (pItem)
	{
		pItem->BeHeld(m_owner, true);

		return true;
	}

	return false;
}
// Marks a carried weapon as upgraded by another carried item. Returns false if either is missing.
bool scripting::TScriptCharacter::Weapon_Upgrade(const char* source, const char* upgrade) // FUNCTION: SHH 0x105c33b0
{
	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(source));
	IPickup* pUpgrade = m_owner->Inventory()->FindByName(upgrade);

	if (pWeapon && pUpgrade)
	{
		pWeapon->m_pUpgrade = pUpgrade;
		pWeapon->m_bIsUpgraded = true;
		pWeapon->m_animHasPlayed = false;

		if (m_owner->Inventory()->HeldItem() == pWeapon)
		{

			pWeapon->Ghost();
			pWeapon->UnGhost();
		}

		return true;
	}

	return false;
}
// Changes a ranged weapon's clip size and allows two spare clips. Always returns false, even on success.
bool scripting::TScriptCharacter::Weapon_UpgradeClipSize(const char* weaponName, int newClipSize) // FUNCTION: SHH 0x105c3500
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon && pWeapon->Weapon_HasRangedComponent())
	{
		TArray<TWeaponComponentBase*> dComponentList;
		pWeapon->GetComponents(TWeaponComponentAmmo::XML_GetName(), dComponentList);

		if (dComponentList.Length() > 0)
		{
			TWeaponComponentAmmo* pAmmo = static_cast<TWeaponComponentAmmo*>(dComponentList.At(0));



			pAmmo->SetAmmoPerClip(newClipSize);
			if (pAmmo->GetCurrentAmmoInClip() > pAmmo->GetAmmoPerClip())


				pAmmo->SetCurrentAmmoInClip(newClipSize);
			pAmmo->SetAmmoToReload(newClipSize);
			pAmmo->SetMaxUnloadedAmmo(newClipSize * 2);
		}
	}
	return false;
}
bool scripting::TScriptCharacter::Weapon_AddAmmo(int amount, const char* weaponName) // FUNCTION: SHH 0x105c3640
{
	TString realWeaponName(weaponName);

	if (realWeaponName.IsEmpty() && m_owner->Inventory()->HeldItem())
		realWeaponName = m_owner->Inventory()->HeldItem()->GetName();

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_AddAmmo(amount);
		return true;
	}

	return false;
}
// Outputs the clip size and the most spare ammunition of a carried weapon. Returns false if not carried.
bool scripting::TScriptCharacter::Weapon_GetMaxAmmo(const char* weaponName, int& clipSize, int& maxAmmoUnloaded) // FUNCTION: SHH 0x105c3790
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_GetAmmoMaximums(clipSize, maxAmmoUnloaded);
		return true;
	}

	return false;
}
// Outputs the ammunition in the clip and in reserve of a carried weapon. Returns false if not carried.
bool scripting::TScriptCharacter::Weapon_GetCurrentAmmo(const char* weaponName, int& ammoInClip, int& ammoLeft) // FUNCTION: SHH 0x105c3850
{
	TString realWeaponName(weaponName);

	IWeapon* pWeapon = rtti_cast<IWeapon>(m_owner->Inventory()->FindByName(realWeaponName));

	if (pWeapon)
	{
		pWeapon->Weapon_GetAmmoAmount(ammoInClip, ammoLeft);
		return true;
	}

	return false;
}
// Returns true if the item in hand is a weapon that can fire automatically.
bool scripting::TScriptCharacter::Weapon_CanInHandAutoFire() // FUNCTION: SHH 0x105c3910
{


	if (m_owner->Inventory()->HeldItem())
		return m_owner->Inventory()->HeldItem()->Weapon_CanAutoFire();

	return false;
}
























































// Removes an item from the inventory by name and deletes it.
void scripting::TScriptCharacter::Inventory_Delete(const char* name) // FUNCTION: SHH 0x105c3990
{
	IPickup* pPickup = m_owner->Inventory()->FindByName(name);

	if (pPickup)
	{
		m_owner->Inventory()->Remove(pPickup);

		TGO::Object_Delete(pPickup);
	}
}
// Creates one or more items by name and puts them in the character's inventory or hand.
void scripting::TScriptCharacter::Inventory_Add(const char* name, bool bHold, int count, bool bDrop) // FUNCTION: SHH 0x105c3a40
{
	TString instanceName("I%s", name);

	TScriptDef* pDef = TInstanceManager::FindScriptDef(instanceName.GetBufPtr());

	ASSERTMSG(pDef, TErrorString("Can't create item %s.", name));

	while (count-- > 0)
		m_owner->LoadInventoryItem(pDef->GetTypeInfo(), bHold ? 2 : 0, bDrop);
}
// Loads a weapon's resources in advance.
void scripting::TScriptCharacter::Inventory_PreCacheWeapon(const char* weaponName) // FUNCTION: SHH 0x105c3b70
{
	TWeaponManager::GetInstance()->PreCache(weaponName);
}

// Always returns false. If the character holds an item, it also raises an assertion.
bool scripting::TScriptCharacter::Condition(int type) // FUNCTION: SHH 0x105c3b90
{

	IPickup* pPickup = m_owner->Inventory()->HeldItem();
	if (pPickup && pPickup->Condition(type))
		return true;
	else
		return false;

}
// Only plays the firing effect of the item in hand. It fires no shot, and the aim point is not used.
bool scripting::TScriptCharacter::Fire(int style) // FUNCTION: SHH 0x105c3bf0
{
	if (ScriptFunc_GetStreamMode())
		return false;

	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
		return false;

	IObject* pObj = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pChar = rtti_cast<ICharacter>(pObj);
	TVector objPos;
	if (pChar)
	{
		short bone = pChar->m_idTargetingBone;
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), bone, M);
		objPos = M.rl;
	}
	else if (pObj)
	{
		objPos = pObj->Mtx_GetWorld().rl;
	}
	else
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), 0, M);
		objPos = M.rl;
		objPos += (*m_owner->Mtx_GetWorld().Get_Matrix3()) * TVector(0.0f, 0.0f, 1000.0f);
	}

	pHeldItem->FireEvent(style, objPos);
	return true;
}


// Fires the weapon in hand in the given group and mode, where 0 leaves the choice to the weapon. It also works
// out a point at the target's aiming bone or 1000 units straight ahead, but nothing uses that point. Returns
// false with empty hands.
bool scripting::TScriptCharacter::Fire(int group, int mode, int style) // FUNCTION: SHH 0x105c3ea0
{
	if (ScriptFunc_GetStreamMode())
		return false;

	IPickup* pHeldItem = m_owner->Inventory()->HeldItem();
	if (!pHeldItem)
		return false;

	IObject* pObj = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pChar = rtti_cast<ICharacter>(pObj);
	TVector objPos;
	if (pChar)
	{
		short bone = pChar->m_idTargetingBone;
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pChar->m_pMesh->GetSkelInst(), bone, M);
		objPos = M.rl;
	}
	else if (pObj)
	{
		objPos = pObj->Mtx_GetWorld().rl;
	}
	else
	{
		TMatrix4 M;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), 0, M);
		objPos = M.rl;
		objPos += (*m_owner->Mtx_GetWorld().Get_Matrix3()) * TVector(0.0f, 0.0f, 1000.0f);
	}

	pHeldItem->FireEvent(group, mode, style, objPos);
	return true;
}




// Returns true if the given weapon can attack at range. The ID must belong to a pickup.
bool scripting::TScriptCharacter::Weapon_HasRangedComponent(int weaponID) // FUNCTION: SHH 0x105c4150
{
	IPickup* pWeapon = rtti_cast<IPickup>(TGO::GetObject(weaponID, false));
	ASSERT(pWeapon);
	return pWeapon->Weapon_HasRangedComponent();
}
// Returns true if the given weapon can make a melee attack. The ID must belong to a weapon.
bool scripting::TScriptCharacter::Weapon_HasMeleeComponent(int weaponID) // FUNCTION: SHH 0x105c41c0
{
	IWeapon* pWeapon = rtti_cast<IWeapon>(TGO::GetObject(weaponID, false));
	ASSERT(pWeapon);
	return pWeapon->HasActionAvailable(WEAPON_ACTION_MELEE, 0) > 0;
}
