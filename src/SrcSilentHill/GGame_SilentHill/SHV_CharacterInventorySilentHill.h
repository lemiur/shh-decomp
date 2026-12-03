#ifndef SHV_CHARACTERINVENTORYSILENTHILL_H
#define SHV_CHARACTERINVENTORYSILENTHILL_H

#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"

struct ICharacter;
struct IPickup;

struct TCharacterInventorySilentHill : public TCharacterInventory
{
	TCharacterInventorySilentHill(ICharacter* pCharacter);
	virtual ~TCharacterInventorySilentHill();
	virtual void Tick(float Time);
	virtual void Remove(IPickup* pPickup);
	virtual void Drop(IPickup* pPickup);
	bool Drop(int EntityId);
	virtual void Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary);
	virtual void TakeOut(IPickup* pPickup, bool bInTransition, bool bSuperFast);
	virtual void PutAway(IPickup* pPickup, bool bSuperFast, IPickup* pItemWeWillGrab);
	virtual void PackAll(bool bDropUnPackable);
	virtual bool IsHeld(IPickup* pPickup) const;
	virtual bool Pack(IPickup* pPickup);
	virtual bool IsHeldItem_NeedRemove(IPickup* aboutToEquip) const;
};

#endif
