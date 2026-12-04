#include "StdDynArray.hpp"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "GO.h"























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






























































































































































































int TCharacterInventory::HeldHand() const // FUNCTION: SHH 0x1050fba0
{
	if (HeldItem()) return HeldItem()->GetHand();
	return -1;
}










































































































































void TCharacterInventory::FinishTakeOut() // FUNCTION: SHH 0x1050fff0
{
	if (m_pPendingItem)
		Equip(m_pPendingItem, true, false);
	m_pPendingItem = 0;
	if (m_bDoInteract)
		ExecuteInteract();
}









































































































































































void TCharacterInventory::FadeControlled(bool bState) // FUNCTION: SHH 0x10510780
{
	m_bFadeExternalControlled = bState;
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

#include "CharScriptImplement.h"

// FUNCTION: SHH 0x10512110 ?At@?$TArray@UTRule_PutAwayTakeOutRule@TCharScript_Navigation@@@@QAEAAUTRule_PutAwayTakeOutRule@TCharScript_Navigation@@H@Z
template TCharScript_Navigation::TRule_PutAwayTakeOutRule& TArray<TCharScript_Navigation::TRule_PutAwayTakeOutRule>::At(int);

// FUNCTION: SHH 0x10511d40 ??_GTCharacterInventory@@UAEPAXI@Z
