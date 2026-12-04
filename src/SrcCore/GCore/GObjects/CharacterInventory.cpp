#include "StdDynArray.hpp"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "GameCharState.h"

#include "CharScriptImplement.h"
TCharScript_Navigation::TRule_PutAwayTakeOutRule* FindPutAwayTakeOutRule(ICharacter* pCharacter, IPickup* pPickup);

















TCharacterInventory::TCharacterInventory(ICharacter* pCharacter) : m_pCharacter(pCharacter), m_bIsLoading(false) // FUNCTION: SHH 0x1050df30
{
	Clear();
}

TCharacterInventory::~TCharacterInventory() // FUNCTION: SHH 0x1050dfb0
{
}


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

IPickup* TCharacterInventory::Find(TTypeInfoPrim nScriptID) // FUNCTION: SHH 0x1050e0b0
{
	for (int i = 0; i < m_dItems.Length(); ++i)
	{
		if (m_dItems[i]->GetTypeInfo() == nScriptID)
			return m_dItems[i];
	}
	return 0;
}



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




IPickup* TCharacterInventory::FindByName(const TString& name) // FUNCTION: SHH 0x1050e3e0
{
	for (int i = 0, nItems = m_dItems.Length(); i < nItems; i++)
	{
		if (TIDString(m_dItems[i]->GetName()) == TIDString(name))
			return m_dItems[i];
	}

	return NULL;
}





















bool TCharacterInventory::Contains(IPickup* pPickup) // FUNCTION: SHH 0x1050e6a0
{
	for (int i = 0, nItems = m_dItems.Length(); i < nItems; ++i)
	{
		if (m_dItems[i] == pPickup)
			return true;
	}
	return false;
}



void TCharacterInventory::Ghost() // FUNCTION: SHH 0x1050e700
{
	for (int i = 0; i < m_dItems.Length(); ++i)
		m_dItems[i]->Inventory_Ghost();
}

void TCharacterInventory::UnGhost() // FUNCTION: SHH 0x1050e760
{
	for (int i = 0; i < m_dItems.Length(); ++i)
		m_dItems[i]->Inventory_UnGhost();
}


void TCharacterInventory::Add(IPickup* pPickup) // FUNCTION: SHH 0x1050e7c0
{
	if (m_dItems.Contains(pPickup))
		return;
	m_dItems.Add(pPickup);
	pPickup->BePickedUp(m_pCharacter);

	ASSERTMSG(m_dItems.Length()< 100, TErrorString("It appears that the inventory is getting filled up with a huge amount of items ( more than 100 ). This is probably a bug."));
}


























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


bool TCharacterInventory::CanAdd(IPickup* pPickup) const // FUNCTION: SHH 0x1050eae0
{
	ASSERTMSG(pPickup, TErrorString("pPickup is NULL"));

	if (m_dItems.Contains(pPickup))
		return false;

	if (!pPickup->CanPickup(m_pCharacter))
		return false;

	return true;
}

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


bool TCharacterInventory::ToHand(IPickup* pPickup) // FUNCTION: SHH 0x1050ed10
{
	if (!pPickup->CanPack(m_pCharacter)
		|| (pPickup->CanEquip() && !pPickup->StraightToInventory(HeldItem())))
		return true;
	return false;
}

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

























































void TCharacterInventory::DeleteAll() // FUNCTION: SHH 0x1050f150
{
	m_bDroppingAll = true;

	for (int i = m_dItems.Length() - 1; i >= 0; --i)
	{
		TGO::Object_Delete(m_dItems[i]);
	}
	m_bDroppingAll = false;
}

void TCharacterInventory::DropAll() // FUNCTION: SHH 0x1050f1b0
{
	m_bDroppingAll = true;

	for (int i = m_dItems.Length() - 1; i >= 0; --i)
	{
		Drop(m_dItems[i]);
	}


	m_bDroppingAll = false;
}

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

void TCharacterInventory::StopPendingChanges() // FUNCTION: SHH 0x1050f330
{
	m_bufferItem = 0;
	CancelInteraction();
}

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


void TCharacterInventory::PackAll(bool bDropUnPackable) // STUB: SHH 0x1050f4d0 // Retail keeps a second held-item check and a 0x18-byte frame; ours is 0x14 with the Pack branch in another order.
{
	if (HeldItem())
	{

		if (bDropUnPackable || HeldItem()->CanPack(m_pCharacter))

			Pack(HeldItem());
	}
}






























































































































IPickup* TCharacterInventory::ToggleableItem() const // FUNCTION: SHH 0x1050fb40
{
	if (IPickup* pHeld = m_pHeldItem)
		return pHeld;






	IPickup* pLastHeld = (IPickup*)TGO::GetObject(m_lastHeldItem, false);
	if (pLastHeld && m_dItems.Contains(pLastHeld))
		return pLastHeld;




	return 0;
}



int TCharacterInventory::HeldHand() const // FUNCTION: SHH 0x1050fba0
{
	if (HeldItem()) return HeldItem()->GetHand();
	return -1;
}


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

bool TCharacterInventory::PreventEquip() // FUNCTION: SHH 0x1050fce0
{
	TCharState* unk1 = m_pCharacter->pState;
	if (unk1->IsCurCategory(33))
		return false;
	if (m_pCharacter->pState->IsCurCategory(9, 10, 7, 2, 1))
		return true;
	return false;

}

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

















































































void TCharacterInventory::FinishTakeOut() // FUNCTION: SHH 0x1050fff0
{
	if (m_pPendingItem)
		Equip(m_pPendingItem, true, false);
	m_pPendingItem = 0;
	if (m_bDoInteract)
		ExecuteInteract();
}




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
































void TCharacterInventory::FinishPutAway(bool bInTransition) // FUNCTION: SHH 0x105102c0
{
	if (HeldItem())
		Pack(HeldItem());
	if (m_pPendingItem)
		TakeOut(m_pPendingItem, bInTransition, false);
	else if (m_bDoInteract)
		ExecuteInteract();
}















































































































void TCharacterInventory::FadeControlled(bool bState) // FUNCTION: SHH 0x10510780
{
	m_bFadeExternalControlled = bState;
}



void TCharacterInventory::InitFadeDown() // FUNCTION: SHH 0x105107a0
{
	if (m_bFadeExternalControlled) return;


	m_pRestoreItem = HeldItem();

	if (!HeldItem()) return;


	HeldItem()->FadeDown(3.0f);


	if (HeldItem())
		HeldItem()->LockPosition(true);
}































void TCharacterInventory::SetOwner(ICharacter* pCharacter) // STUB: SHH 0x10510900 // Retail reads the array element through a reference temp (0x18-byte frame); ours has one temp (0x14).
{
	ASSERT(pCharacter);


	m_pCharacter = pCharacter;

	for (int i = 0; i < m_dItems.Length(); i++) m_dItems.At(i)->SetOwner(pCharacter);

}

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

template TArray<IPickup*>::TArray();
template void TArray<IPickup*>::Clear();
template bool TArray<IPickup*>::Remove(int);
template int TArray<IPickup*>::Idx(IPickup* const&)const ;
template IPickup*& TArray<IPickup*>::At(int);



// FUNCTION: SHH 0x10512110 ?At@?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@QAEAAUTRule_PutAwayTakeOutRule@TCharScript_Navigation@@H@Z
template TCharScript_Navigation::TRule_PutAwayTakeOutRule& TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::At(int);

// FUNCTION: SHH 0x10511d40 ??_GTCharacterInventory@@UAEPAXI@Z
