// include: c:\slayer\PC
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
TCharScript_Navigation::TRule_PutAwayTakeOutRule* FindPutAwayTakeOutRule(ICharacter* pCharacter, IPickup* pPickup);
#include "ITriggerActivate.h"
#include "Slayer\standard\StdBitField.h"
#include "ScriptCharacter.h"












// Starts empty, for the given character.
TCharacterInventory::TCharacterInventory(ICharacter* pCharacter) : m_pCharacter(pCharacter), m_bIsLoading(false) // FUNCTION: SHH 0x1050df30
{
	Clear();
}
// Does not delete or drop the items that are still carried.
TCharacterInventory::~TCharacterInventory() // FUNCTION: SHH 0x1050dfb0
{
}

// Forgets all items and pending actions; the items themselves are neither dropped nor deleted.
void TCharacterInventory::Clear() // FUNCTION: SHH 0x1050e010
{
	m_dItems.Clear();
	m_pHeldItem = 0;
	m_lastHeldItem = 0;
	m_animState = 0;
	m_bDoInteract = false;
	m_pPickupSequence = 0;
	m_pPendingItem = 0;
	m_activeSequence = "";
	m_pRestoreItem = 0;
	m_pTriggerActivate = 0;
	m_bufferItem = 0;
	m_bActiveLayer = false;
	m_bFadeExternalControlled = false;
	m_bDroppingAll = false;
	m_bIsLoading = false;
}
// Returns the first carried item of exactly this class, or null.
IPickup* TCharacterInventory::Find(TTypeInfoPrim nScriptID) // FUNCTION: SHH 0x1050e0b0
{
	for (int i = 0; i < m_dItems.Length(); ++i)
	{
		if (m_dItems[i]->GetTypeInfo() == nScriptID)
			return m_dItems[i];
	}
	return 0;
}

// Returns the first carried item with this pickup id, or null. When a mesh name is given, the item must also
// use that mesh.
IPickup* TCharacterInventory::Find(const int PickupID, const char* pMeshName) // FUNCTION: SHH 0x1050e140
{
	for (int i = 0; i < m_dItems.Length(); ++i)
	{
		if (m_dItems[i]->GetPickupID() == PickupID)
		if (!pMeshName || m_dItems[i]->IsMeshNamed(pMeshName))
			return m_dItems[i];
	}

	return 0;
}

// Returns the first carried item with this script name and, if one is given, mesh name; else null.
IPickup* TCharacterInventory::Find(const TString& name, const char* pMeshName) // FUNCTION: SHH 0x1050e1f0
{
	for (int i = 0; i < m_dItems.Length(); ++i)
	{
		if (!StrICmp(m_dItems[i]->GetScriptName(), name.GetBufPtr()))
		if (!pMeshName || m_dItems[i]->IsMeshNamed(pMeshName))
			return m_dItems[i];
	}

	return 0;
}

// Returns the first other item with the same script name as pPickup, or null.
IPickup* TCharacterInventory::FindNextOfSameType(IPickup* pPickup) // FUNCTION: SHH 0x1050e2c0
{
	TString objectTypeName(pPickup->GetScriptName());

	for (int i = 0; i < m_dItems.Length(); ++i)
	{

		if (!StrICmp(m_dItems[i]->GetScriptName(), objectTypeName.GetBufPtr()) && m_dItems[i] != pPickup)

			return m_dItems[i];
	}


	return 0;
}



// Returns the first carried item with this name, or null.
IPickup* TCharacterInventory::FindByName(const TString& name) // FUNCTION: SHH 0x1050e3e0
{
	for (int i = 0, nItems = m_dItems.Length(); i < nItems; i++)
	{
		if (TIDString(m_dItems[i]->GetName()) == TIDString(name))
			return m_dItems[i];
	}

	return NULL;
}



// Counts the carried items with this name, such as the serums that the quick inventory shows.
int TCharacterInventory::FindItemCountByName(const TString& name) // FUNCTION: SHH 0x1050e540
{
	int ItemCount = 0;

	for (int i = 0, Count = m_dItems.Length(); i < Count; i++)
	{
		if (TIDString(m_dItems[i]->GetName()) == TIDString(name))
			ItemCount++;
	}

	return ItemCount;
}




// Returns whether this very item is carried, in the hand or packed.
bool TCharacterInventory::Contains(IPickup* pPickup) // FUNCTION: SHH 0x1050e6a0
{
	for (int i = 0, nItems = m_dItems.Length(); i < nItems; ++i)
	{
		if (m_dItems[i] == pPickup)
			return true;
	}
	return false;
}


// Ghosts every carried item along with the character.
void TCharacterInventory::Ghost() // FUNCTION: SHH 0x1050e700
{
	for (int i = 0; i < m_dItems.Length(); ++i)
		m_dItems[i]->Inventory_Ghost();
}
// Shows the items that Ghost hid; items that were hidden before, such as packed ones, stay hidden.
void TCharacterInventory::UnGhost() // FUNCTION: SHH 0x1050e760
{
	for (int i = 0; i < m_dItems.Length(); ++i)
		m_dItems[i]->Inventory_UnGhost();
}

// Adds an item to the list and tells it who picked it up. Does nothing if it is already carried.
void TCharacterInventory::Add(IPickup* pPickup) // FUNCTION: SHH 0x1050e7c0
{
	if (m_dItems.Contains(pPickup))
		return;
	m_dItems.Add(pPickup);
	pPickup->BePickedUp(m_pCharacter);

	ASSERTMSG(m_dItems.Length()< 100, TErrorString("It appears that the inventory is getting filled up with a huge amount of items ( more than 100 ). This is probably a bug."));
}
// Finds an item's put-away and take-out rule by hand or name, or null. After a hand match, any rule fits.
TCharScript_Navigation::TRule_PutAwayTakeOutRule* FindPutAwayTakeOutRule(ICharacter* pCharacter, IPickup* pPickup) // FUNCTION: SHH 0x1050e8b0
{
	int numRules = pCharacter->pScriptData->nav.dRule_PutAwayTakeOutRule.Length();
	bool bMatch = false;
	for (int i = 0; i < numRules; i++)
	{
		TCharScript_Navigation::TRule_PutAwayTakeOutRule& rule = pCharacter->pScriptData->nav.dRule_PutAwayTakeOutRule[i];

		if (!StrICmp(rule.m_pItemName, "LeftHand") && pPickup->GetHand() == 0)
			bMatch = true;
		if (!StrICmp(rule.m_pItemName, "RightHand") && pPickup->GetHand() == 1)
			bMatch = true;
		if (!StrICmp(rule.m_pItemName, "BothHands") && pPickup->GetHand() == 2)
			bMatch = true;

		if (bMatch || !StrICmp(rule.m_pItemName, pPickup->GetName()))
			if (rule.m_requiredCategory.IsZero() || pCharacter->pState->IsCurCategory(rule.m_requiredCategory))
			{
				return &rule;
			}
	}

	return NULL;
}
// Takes an item out of the list and out of the hand, without dropping it into the world.
void TCharacterInventory::Remove(IPickup* pPickup) // FUNCTION: SHH 0x1050ea60
{
	if (pPickup == m_pHeldItem)
		m_pHeldItem = 0;

	if (pPickup == m_pPendingItem)
		m_pPendingItem = 0;

	if (pPickup == m_pRestoreItem)
		m_pRestoreItem = 0;

	if (!m_dItems.Contains(pPickup))
		return;
	m_dItems.Remove(m_dItems.Idx(pPickup));
}

// Returns whether an item is not carried yet and lets the character pick it up.
bool TCharacterInventory::CanAdd(IPickup* pPickup) const // FUNCTION: SHH 0x1050eae0
{
	ASSERTMSG(pPickup, TErrorString("pPickup is NULL"));

	if (m_dItems.Contains(pPickup))
		return false;

	if (!pPickup->CanPickup(m_pCharacter))
		return false;

	return true;
}
// Picks an item up, and equips it if it belongs in a free hand. False when it was not taken.
bool TCharacterInventory::Grab(IPickup* pPickup, bool bMessages, bool UseSecondary) // FUNCTION: SHH 0x1050ebc0
{
	ASSERTMSG(pPickup, TErrorString("TCharacterInventory::Grab() - pPickup = NULL"));


	if (!CanAdd(pPickup))
		return false;

	bool bPacked = Pack(pPickup);

	pPickup->Event_Grabbed(m_pCharacter, bMessages);

	if (!bPacked)
		return false;

	if (ToHand(pPickup))
	{
		if (!HeldItem())
			Equip(pPickup, false, false);
		else if (UseSecondary)
			Equip(pPickup, false, true);
	}

	return true;
}

// Returns whether a picked-up item should go into the hand rather than straight into the pack.
bool TCharacterInventory::ToHand(IPickup* pPickup) // FUNCTION: SHH 0x1050ed10
{
	if (!pPickup->CanPack(m_pCharacter)
		|| (pPickup->CanEquip() && !pPickup->StraightToInventory(HeldItem())))
		return true;
	return false;
}
// Counts the carried items with the same name as pPickup, including pPickup itself if it is carried.
int TCharacterInventory::Count(const IPickup* pPickup) const // FUNCTION: SHH 0x1050ed80
{
	ASSERTMSG(pPickup, TErrorString("TCharacterInventory::Count() - pPickup is Null!"));

	int count = 0;
	for (int i = 0; i < m_dItems.Length(); i++)
	{
		const char* pickupName = pPickup->GetName();
		const char* itemName = m_dItems[i]->GetName();
		if (pPickup->GetName() == m_dItems[i]->GetName())
			count++;
	}

	return count;
}
bool TCharacterInventory::IsHeld(IPickup* pPickup) const // FUNCTION: SHH 0x1050eef0
{
	if (pPickup && m_pHeldItem == pPickup)
		return true;
	return false;
}

// Drops an item into the world, at the character's position unless it was worn. The player keeps an item marked
// as not droppable, except when it is in the hand while everything is being dropped.
void TCharacterInventory::Drop(IPickup* pPickup) // FUNCTION: SHH 0x1050ef20
{
	if (!pPickup)
		return;

	bool bWasWorn = pPickup->IsWorn();
	const ICharacter* pOwner = pPickup->CharacterOwner(); // NOTE: dead store preserved from original

	if (!pPickup->CanPlayerDrop() && m_pCharacter == TGO::GetPlayer())
	{

		if (pPickup->IsHeld() && !pPickup->IsWorn())
			pPickup->SetDroppable(true);

		if (!DroppingAll() || !pPickup->IsHeld() || pPickup->IsWorn())
			return;
	}

	Remove(pPickup);

	if (pPickup->Faded())
		pPickup->FadeUp(2.5f, 0);

	if (m_pHeldItem == pPickup)
	{
		m_pHeldItem = NULL;
	}
	else if (!bWasWorn)
	{



		TMatrix4 World(pPickup->Mtx_GetWorld());
		World.rl = m_pCharacter->Mtx_GetPosition();
		pPickup->Mtx_SetWorld(World, true);



		pPickup->SetVisible(true);
	}

	pPickup->BeDropped();




	if (pPickup == m_pRestoreItem)
	{
		m_pRestoreItem = NULL;
	}


	m_pCharacter->UpdateCarryRule(15, false);
	m_pCharacter->Event_HeldItemPutAway(pPickup);
}
// Deletes all carried items from the game.
void TCharacterInventory::DeleteAll() // FUNCTION: SHH 0x1050f150
{
	m_bDroppingAll = true;

	for (int i = m_dItems.Length() - 1; i >= 0; --i)
	{
		TGO::Object_Delete(m_dItems[i]);
	}
	m_bDroppingAll = false;
}
// Drops all carried items; items that the player may not drop can stay behind.
void TCharacterInventory::DropAll() // FUNCTION: SHH 0x1050f1b0
{
	m_bDroppingAll = true;

	for (int i = m_dItems.Length() - 1; i >= 0; --i)
	{
		Drop(m_dItems[i]);
	}


	m_bDroppingAll = false;
}
// Packs an item and shows it as an accessory that the character wears.
void TCharacterInventory::Wear(IPickup* pPickup, bool bSnapped) // FUNCTION: SHH 0x1050f220
{
	if (!Pack(pPickup))
		return;

	pPickup->SetWearingAcessory(true, bSnapped);
	pPickup->BeHeld(m_pCharacter, true);
}
void TCharacterInventory::QuickPack() // FUNCTION: SHH 0x1050f280
{
	// NOTE: The original reads the held item and returns without packing it.
	IPickup* pPickup = m_pHeldItem; // RULE-EXCEPTION: R17, the PC routine stores the held item and returns.
}

// Forgets an item that is being deleted, and cancels a pending action that needed it.
void TCharacterInventory::PickupDeleted(IPickup* pPickup) // FUNCTION: SHH 0x1050f2a0
{
	if (pPickup && m_pHeldItem == pPickup)
	{

		m_pHeldItem = 0;


		m_pCharacter->UpdateCarryRule(15, false);
	}
	if (m_pPendingItem == pPickup || m_pRestoreItem == pPickup)
		CancelInteraction();
	if (m_dItems.Contains(pPickup)) Remove(pPickup);
}
// Cancels a waiting take-out or put-away and any pending interaction.
void TCharacterInventory::StopPendingChanges() // FUNCTION: SHH 0x1050f330
{
	m_bufferItem = 0;
	CancelInteraction();
}
// Returns whether an item is being taken out or put away.
bool TCharacterInventory::IsPendingChanges() // FUNCTION: SHH 0x1050f350
{
	if (m_bActiveLayer || m_pPendingItem)
		return true;
	return false;
}
void TCharacterInventory::CancelInteraction() // FUNCTION: SHH 0x1050f380
{
	m_pPendingItem = 0;
	m_activeSequence = "";
	m_pRestoreItem = 0;
	m_bActiveLayer = false;
	m_bDoInteract = false;
}

// Puts the held item away, or takes the last held item out again. With bSnap the change is instant; without it,
// PlayAnim only records the change.
void TCharacterInventory::ToggleHeld(bool bSnap) // FUNCTION: SHH 0x1050f3c0
{


	m_pPendingItem = NULL;

	IPickup* pLastHeld = (IPickup*)TGO::GetObject(m_lastHeldItem, false);


	if (!HeldItem() && !pLastHeld)
		return;
	if (HeldItem())
	{
		if (bSnap)
			Pack(HeldItem());
		else
			PutAway(HeldItem(), false, NULL);
	}
	else if (pLastHeld && m_dItems.Contains(pLastHeld) && pLastHeld->CanEquip())
	{
		if (bSnap)
			Equip(pLastHeld, false, false);
		else
			TakeOut(pLastHeld, false, false);
	}

}

// Packs the held item. If it can't be packed, it is dropped or kept, depending on bDropUnPackable.
void TCharacterInventory::PackAll(bool bDropUnPackable) // FUNCTION: SHH 0x1050f4d0
{
	if (!HeldItem()) return;


	if (HeldItem() && (bDropUnPackable || HeldItem()->CanPack(m_pCharacter)))

		Pack(HeldItem());
}
// Stows an item, and drops an item that can't be packed. Returns false when it was not stowed.
bool TCharacterInventory::Pack(IPickup* pPickup) // FUNCTION: SHH 0x1050f550
{
	ASSERTMSG(pPickup, TErrorString("Null pickup."));



	IPickup* pHeldItem = m_pHeldItem;

	pPickup->SetFadePercent(0.0f);


	if (pHeldItem == pPickup && !pPickup->CanPack(m_pCharacter))
	{
		Drop(pPickup);
		return false;
	}

	if (pPickup->ExceedsMaximum(m_pCharacter))
	{
		if (pHeldItem == pPickup)
			Drop(pPickup);
		return false;
	}

	if (pPickup == pHeldItem && pPickup->MustStayInHand(m_pCharacter))
	{
		Drop(pPickup);
		return false;
	}

	if (pPickup->CanEquip())
	{
		if (pHeldItem && !pHeldItem->CanPack(m_pCharacter))
			Drop(pHeldItem);
	}
	else if (!pPickup->CanPack(m_pCharacter))
	{
		Drop(pPickup);
		return false;
	}

	if (!m_dItems.Contains(pPickup))
	{
		if (!CanAdd(pPickup))
			return false;

		pPickup->SetOwner(m_pCharacter);

		if (pHeldItem)
		{
			if (pHeldItem->HandlePickup(pPickup))
			{
				TGO::Object_Delete(pPickup);
				return false;
			}
		}

		for (int i = 0; i < m_dItems.Length(); ++i)
		{
			if (m_dItems[i]->HandlePickup(pPickup))
			{
				TGO::Object_Delete(pPickup);
				return false;
			}
		}

		Add(pPickup);
	}

	if (m_pHeldItem == pPickup)
		m_pHeldItem = NULL;

	if (pPickup->IsWearWhenPacked())
		pPickup->BeWorn();
	else
		pPickup->Pack();

	if (!m_lastHeldItem && pPickup->CanEquip())
		m_lastHeldItem = pPickup->GetID();

	if (m_pCharacter->Ghosted())
		pPickup->Inventory_Ghost();

	m_pCharacter->Event_HeldItemPutAway(pPickup);
	return true;
}

// Puts an item into the character's hand; packs or drops what was held, unless UseSecondary is set.
void TCharacterInventory::Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary) // FUNCTION: SHH 0x1050f910
{
	ASSERTMSG(pPickup, TErrorString("Null pickup."));

	if (IsHeld(pPickup)) return;

	if (!m_dItems.Contains(pPickup))
		if (!CanAdd(pPickup) || !Pack(pPickup)) return;

	if (!pPickup->IsWearingAcessory())
	{
		if (IsHeldItem_NeedRemove(pPickup) && !UseSecondary)
		{
			if (HeldItem()->CanPack(m_pCharacter))
				Pack(HeldItem());
			else
				Drop(HeldItem());
		}
		if (!HeldItem())
			m_pHeldItem = pPickup;
	}

	if (bSnapTween)
		pPickup->SnapTween();

	pPickup->BeHeld(m_pCharacter, true);

	if (m_pCharacter->Ghosted())
		pPickup->Inventory_Ghost();

	m_lastHeldItem = pPickup->GetID();
}


// Returns the item that ToggleHeld would put away or take out: the held one, or else the last held one if it is
// still carried. Null if there is neither.
IPickup* TCharacterInventory::ToggleableItem() const // FUNCTION: SHH 0x1050fb40
{
	if (IPickup* pHeld = m_pHeldItem)
		return pHeld;






	IPickup* pLastHeld = (IPickup*)TGO::GetObject(m_lastHeldItem, false);
	if (pLastHeld && m_dItems.Contains(pLastHeld))
		return pLastHeld;




	return 0;
}


// Returns the hand of the held item (0 left, 1 right, 2 both), or -1 when nothing is held.
int TCharacterInventory::HeldHand() const // FUNCTION: SHH 0x1050fba0
{
	if (HeldItem()) return HeldItem()->GetHand();
	return -1;
}

// Attaches a carried upgrade to a carried weapon, both given by pickup id; false if one is missing.
bool TCharacterInventory::AddUpgrade(int sourceID, int upgradeID) // FUNCTION: SHH 0x1050fbe0
{
	IPickup* pSource = Find(sourceID, NULL);
	IPickup* pUpgrade = Find(upgradeID, NULL);

	if (pSource && pUpgrade)
	{
		pUpgrade->Pack();

		ASSERTMSG(pSource->m_pUpgrade == NULL, "Overriding weapon upgrade! Is this what you want?");


		pSource->m_pUpgrade = pUpgrade;
		return true;
	}
	return false;
}
// Returns whether the current animation, such as an attack or a reaction, forbids changing items.
bool TCharacterInventory::PreventEquip() // FUNCTION: SHH 0x1050fce0
{
	TCharState* unk1 = m_pCharacter->pState;
	if (unk1->IsCurCategory(33))
		return false;
	if (m_pCharacter->pState->IsCurCategory(9, 10, 7, 2, 1))
		return true;
	return false;

}
// Records the take-out animation for an item, after LayeredPutAway has dealt with the held item.
void TCharacterInventory::LayeredTakeOut(IPickup* pPickup) // FUNCTION: SHH 0x1050fd40
{
	LayeredPutAway();

	TCharScript_Navigation::TRule_PutAwayTakeOutRule* unk1 = FindPutAwayTakeOutRule(m_pCharacter, pPickup);


	if (unk1)
	{ m_bActiveLayer = true;

		m_activeSequence = unk1->m_pTakeOutAnim;
	}








	else
	{ m_bActiveLayer = true;

		m_activeSequence = "Undefined";
	}
}
void TCharacterInventory::LayeredPutAway() // FUNCTION: SHH 0x1050fdb0
{
	if (HeldItem())
	{
		if (!HeldItem()->CanPack(m_pCharacter) || ItemMatchesWearAttachmentOfWornItem(HeldItem(), m_pPendingItem))
		{
			Drop(HeldItem());
			return;
		}

		TCharScript_Navigation::TRule_PutAwayTakeOutRule* pRule = FindPutAwayTakeOutRule(m_pCharacter, HeldItem());

		if (pRule)
		{ m_bActiveLayer = true;
			m_activeSequence = pRule->m_pPutAwayAnim;
		}
		else
		{ m_bActiveLayer = true;
			m_activeSequence = "Undefined";
		}
	}
}
void TCharacterInventory::TakeOut(IPickup* pPickup, bool bInTransition, bool bSuperFast) // FUNCTION: SHH 0x1050fe90
{
	if (!bInTransition && PreventEquip())
	{
		m_bufferItem = pPickup->GetID();
		m_bufferCommand = 2;
		return;
	}

	if (!pPickup->CanEquip()) return;

	m_pPendingItem = pPickup;

	if (HeldItem())
	{
		if (ItemMatchesWearAttachmentOfWornItem(HeldItem(), pPickup) || HeldItem()->MustStayInHand(m_pCharacter) || !HeldItem()->CanPack(m_pCharacter))
			Drop(HeldItem());

		if (!PlayAnim(pPickup, 2, bSuperFast, false))
			FinishTakeOut();
	}
	else
	{
		if (!PlayAnim(pPickup, 2, bSuperFast, false))
			FinishTakeOut();
	}
}



























// Equips the item that was being taken out, then starts the interaction that waited for it, if any.
void TCharacterInventory::FinishTakeOut() // FUNCTION: SHH 0x1050fff0
{
	if (m_pPendingItem)
		Equip(m_pPendingItem, true, false);
	m_pPendingItem = 0;
	if (m_bDoInteract)
		ExecuteInteract();
}


// Returns a carried item that is worn at the same place on the body as pPickup, or null. Skips pPickup itself
// and pIgnoreItem.
IPickup* TCharacterInventory::ItemMatchesWearAttachmentOfWornItem(IPickup* pPickup, IPickup* pIgnoreItem) // FUNCTION: SHH 0x10510040
{

	for (int i = 0; i < m_dItems.Length(); i++)
	{
		if (m_dItems[i] != pPickup &&
			m_dItems[i] != pIgnoreItem &&
			m_dItems[i]->UseSameWearAttachment(pPickup))
			return m_dItems[i];
	}

	return NULL;
}
// Drops the held item or only records its put-away; postpones this when the current animation forbids it.
void TCharacterInventory::PutAway(IPickup* pPickup, bool bSuperFast, IPickup* pItemWeWillGrab) // FUNCTION: SHH 0x10510100
{
	if (HeldItem())
	{
		if (PreventEquip())
		{
			m_bufferItem = HeldItem()->GetID();
			m_bufferCommand = 1;
			return;
		}
		if (HeldItem()->MustStayInHand(m_pCharacter) || !HeldItem()->CanPack(m_pCharacter))
		{
			Drop(HeldItem());
			FinishPutAway(false);
			return;
		}
		if (pItemWeWillGrab && ItemMatchesWearAttachmentOfWornItem(HeldItem(), NULL))
		{
			Drop(HeldItem());
			FinishPutAway(false);
			return;
		}
		if (HeldItem()->ExceedsMaximum(m_pCharacter))
		{
			Drop(HeldItem());
			FinishPutAway(false);
			return;
		}
		if (!PlayAnim(HeldItem(), 1, bSuperFast, false))
			FinishPutAway(false);
	}
}
void TCharacterInventory::FinishPutAway(bool bInTransition) // FUNCTION: SHH 0x105102c0
{
	if (HeldItem())
		Pack(HeldItem());
	if (m_pPendingItem)
		TakeOut(m_pPendingItem, bInTransition, false);
	else if (m_bDoInteract)
		ExecuteInteract();
}
// Starts using a trigger or pickup. If an item must first be taken out or put away, it only records that.
void TCharacterInventory::InitiateInteract(const scripting::TSequence* pSequence, IObject* pTarget, IPickup* pPickup, ITriggerActivate* pTriggerActivate) // FUNCTION: SHH 0x10510330
{
	if (m_bActiveLayer)
		return;

	if (!m_pCharacter)
		return;

	if (m_pCharacter->m_health.isDead)
		return;

	if (m_pCharacter->m_script->m_scriptData->pState->IsCurCategory(1))
		return;

	if (m_pCharacter->m_script->GetCurrentState()->GetScore() == 8)
		return;

	m_pRestoreItem = NULL;
	m_pPickupSequence = pSequence;
	m_pTriggerActivate = pTriggerActivate;

	IPickup* m_pRequireTakeOut = NULL;
	if (m_pTriggerActivate)
		m_pRequireTakeOut = m_pTriggerActivate->RequireTakeOut(m_pCharacter);

	if (m_pRequireTakeOut)
	{
		m_bDoInteract = true;
		if (m_pTriggerActivate && HeldItem())
		{
			if (HeldItem()->CanPack(m_pCharacter))
				m_pTriggerActivate->RestoreItem(HeldItem());
			else
				Drop(HeldItem());
		}
		TakeOut(m_pRequireTakeOut, false, false);
		return;
	}

	if (m_pTriggerActivate && !m_pTriggerActivate->FadeHeldItem(m_pCharacter))
	{
		ExecuteInteract();
		return;
	}

	if (HeldItem())
	{
		if (false) // NOTE: disabled branch preserved from retail
		{
			Drop(HeldItem());
			ExecuteInteract();
		}
		else
		{
			m_bDoInteract = true;

			if (!pPickup)
				m_pRestoreItem = HeldItem();

			if (!pPickup)
			{
				ExecuteInteract();
			}
			else if (ToHand(pPickup))
			{
				PutAway(HeldItem(), !pTriggerActivate && !pPickup, pPickup);
			}
			else if (pPickup->ExceedsMaximum(m_pCharacter) && pPickup->GetTypeInfo() == HeldItem()->GetTypeInfo())
			{
				PutAway(HeldItem(), !pTriggerActivate && !pPickup, pPickup);
			}
			else if (pPickup->ForceInstantPack(m_pCharacter))
			{
				Grab(pPickup, true, false);
				StopPendingChanges();
			}
			else
			{
				if (HeldItem()->CanInteractFade() &&
					(pPickup->GetHand() == 2 || HeldItem()->GetHand() == 2 || HeldItem()->GetHand() == pPickup->GetHand()))
				{
					InitFadeDown();
				}
				ExecuteInteract();
			}
		}
	}
	else
	{
		ExecuteInteract();
	}
}













// Turns outside control of the held item's fading on or off, for example during cutscenes. While it is on, the
// inventory does not start a fade for an interaction or fade the item back in after it.
void TCharacterInventory::FadeControlled(bool bState) // FUNCTION: SHH 0x10510780
{
	m_bFadeExternalControlled = bState;
}

// Fades the held item out for an interaction and remembers to bring it back. Does nothing while the fading is
// controlled from outside.
void TCharacterInventory::InitFadeDown() // FUNCTION: SHH 0x105107a0
{
	if (m_bFadeExternalControlled) return;


	m_pRestoreItem = HeldItem();

	if (!HeldItem()) return;


	HeldItem()->FadeDown(3.0f);


	if (HeldItem())
		HeldItem()->LockPosition(true);
}
// Starts the pending interaction: the trigger, or without one the pickup sequence.
void TCharacterInventory::ExecuteInteract() // FUNCTION: SHH 0x10510840
{
	m_bDoInteract = false;
	if (m_pTriggerActivate)
	{
		m_pTriggerActivate->Start(m_pCharacter);
	}
	else if (!m_pPickupSequence)
	{
		return;
	}
	else
	{
		m_pCharacter->TriggerToSequence((scripting::TSequence*)m_pPickupSequence, 6.0f, 0, false, 1.0f);
	}

	if (m_pRestoreItem)
	{
		m_activeSequence = m_pPickupSequence ? m_pPickupSequence->GetName() : "";
		m_animState = 2;
	}

	m_pPickupSequence = NULL;
}











// Hands the inventory and all its items over to another character.
void TCharacterInventory::SetOwner(ICharacter* pCharacter) // FUNCTION: SHH 0x10510900
{
	ASSERT(pCharacter);


	m_pCharacter = pCharacter;

	for (int i = 0; i < m_dItems.Length(); i++) m_dItems[i]->SetOwner(pCharacter);

}
// Carries out a take-out or put-away that was postponed because of the character's animation.
void TCharacterInventory::Tick(float deltaTime) // FUNCTION: SHH 0x105109a0
{
	IPickup* pPickup = (IPickup*)TGO::GetObject(m_bufferItem, false);

	if (pPickup)
	{
		m_bufferItem = 0;

		switch (m_bufferCommand)
		{
		case 2:
			TakeOut(pPickup, false, false);
			break;
		case 1:
			PutAway(pPickup, false, NULL);
			break;
		}
	}

	if (!m_activeSequence.IsEmpty())
	{
	}
}
void TCharacterInventory::InformLeavingSequence(const scripting::TSequence* pSequence) // FUNCTION: SHH 0x10510a50
{
	if (m_pCharacter->pState->IsCategory(pSequence, 7))
	{
		m_bDoInteract = false;
		m_activeSequence = "";
	}

	if (HeldItem())
		HeldItem()->Reset();

	if (StrICmp(pSequence->GetName(), m_activeSequence.GetBufPtr()) != 0)
		return;

	if (m_bActiveLayer)
		return;

	m_activeSequence = "";

	if (m_pCharacter->pState->IsCategory(m_pCharacter->pState->NextSequence(), 7))
		return;

	ProcessAnimState();
}




















// Finishes an item change: state 1 puts the held item away, state 2 takes out the pending item, or brings back
// an item that was hidden for an interaction. Only the last happens in practice: changes that PlayAnim records
// never get here, because they set m_bActiveLayer.
void TCharacterInventory::ProcessAnimState() // FUNCTION: SHH 0x10510b70
{
	switch (m_animState)
	{
	case 1:
		FinishPutAway(true);
		break;
	case 2:
		if (m_pRestoreItem)
		{
			if (m_pRestoreItem == HeldItem())
			{
				if (!m_bFadeExternalControlled)
					m_pRestoreItem->FadeUp(3.0f, 0);
				HeldItem()->LockPosition(false);
			}
			else if (m_dItems.Contains(m_pRestoreItem))
			{
				TakeOut(m_pRestoreItem, true, true);
			}
			else
			{
				if (HeldItem())
					Pack(HeldItem());
				m_pRestoreItem->SetOwner(NULL);
				Grab(m_pRestoreItem, false, false);
				Equip(m_pRestoreItem, false, false);
				m_pRestoreItem->FadeDown(-1.0f);
				m_pRestoreItem->FadeUp(1.0f, 0);
			}
			m_pRestoreItem = NULL;
		}
		else
		{
			FinishTakeOut();
		}
		break;
	default:
		ASSERT(FALSE);
		break;
	}
}


// Equips the pending item at once, if it is still carried.
void TCharacterInventory::Execute_TakeOut() // FUNCTION: SHH 0x10510d50
{
	if (!m_pPendingItem || !m_dItems.Contains(m_pPendingItem))
		return;

	Equip(m_pPendingItem, true, false);
	m_pPendingItem = 0;
}
void TCharacterInventory::Execute_PutAway() // FUNCTION: SHH 0x10510db0
{
	if (HeldItem())
		Pack(HeldItem());
}

// Records a take-out (type 2) or put-away (type 1), which nothing then completes. Always returns true.
bool TCharacterInventory::PlayAnim(IPickup* pPickup, int type, bool bSuperFast, bool bLayer) // FUNCTION: SHH 0x10510df0
{
	ASSERTMSG(pPickup, TErrorString("Pickup is NULL."));

	if (type == 2 && !m_dItems.Contains(pPickup))
	{
		pPickup->FadeUp(3.0f, 0);
		pPickup->SetOwner(NULL);
		Grab(pPickup, false, false);
		m_pPendingItem = NULL;
		return true;
	}

	m_animState = type;

	m_activeSequence = "";

	TCharScript_Navigation::TRule_PutAwayTakeOutRule* rule = FindPutAwayTakeOutRule(m_pCharacter, pPickup);











	switch (type)
	{
	case 2:
		pPickup->Event_TakeOut();
		break;
	case 1:
		pPickup->Event_PutAway();
		break;
	default:
		ASSERTMSG(FALSE, TErrorString("Internal Error - Tell Michel."));
		break;
	}

	int skipToFrame = 0; // NOTE: unused local preserved from original
	int tweenTime = 6; // NOTE: unused local preserved from original

	if (type == 2)
		LayeredTakeOut(pPickup);
	else
		LayeredPutAway();

	return true;
}












// Returns the carried item whose instance name matches the key, or null.
IPickup* TCharacterInventory::FindKey(const TIDString& strKey) // FUNCTION: SHH 0x10511010
{


	for (int i = 0, nItems = m_dItems.Length(); i < nItems; i++)
	{
		IPickup* pKey = m_dItems[i];
		ASSERT(pKey);

		if (pKey->m_instanceName == strKey)
			return pKey;
	}

	return NULL;
}
// Returns true when anything is held; the new item is not considered.
bool TCharacterInventory::IsHeldItem_NeedRemove(IPickup* aboutToEquip) const // FUNCTION: SHH 0x105110b0
{
	return HeldItem() != 0;
}

struct IPickup;

// FUNCTION: SHH 0x10511e50 ??0?$TArray@PAUIPickup@@@@QAE@XZ
// FUNCTION: SHH 0x10511ed0 ?Clear@?$TArray@PAUIPickup@@@@QAEXXZ
// FUNCTION: SHH 0x10511f50 ?Remove@?$TArray@PAUIPickup@@@@QAE_NH@Z
// FUNCTION: SHH 0x10511fc0 ?Idx@?$TArray@PAUIPickup@@@@QBEHABQAUIPickup@@@Z
// FUNCTION: SHH 0x10512020 ?At@?$TArray@PAUIPickup@@@@QAEAAPAUIPickup@@H@Z









// FUNCTION: SHH 0x10512110 ?At@?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@QAEAAUTRule_PutAwayTakeOutRule@TCharScript_Navigation@@H@Z


// FUNCTION: SHH 0x10511d40 ??_GTCharacterInventory@@UAEPAXI@Z
