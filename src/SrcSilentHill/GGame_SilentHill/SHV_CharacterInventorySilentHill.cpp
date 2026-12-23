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





void TCharacterInventorySilentHill::Equip(IPickup* pPickup, bool bSnapTween, bool UseSecondary) // FUNCTION: SHH 0x10dd6770
{
	TCharacterInventory::Equip(pPickup, bSnapTween, UseSecondary);
	if (pPickup && pPickup->IsHeld() && pPickup->m_pMesh && pPickup->m_pMesh->m_pModel.IsPtrValid())
	{
		pPickup->m_pMesh->m_pModel->EnableMotionBlur();
	}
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




void TCharacterInventorySilentHill::PackAll(bool bDropUnPackable) // FUNCTION: SHH 0x10dd6c30
{
	TCharacterInventory::PackAll(bDropUnPackable);
}


bool TCharacterInventorySilentHill::IsHeldItem_NeedRemove(IPickup* aboutToEquip) const // FUNCTION: SHH 0x10dd6c50
{
	bool doRemoveHeldItem = true;

	doRemoveHeldItem &= (doRemoveHeldItem && (HeldItem() != 0));
	doRemoveHeldItem &= (doRemoveHeldItem && ((HeldItem()->GetHand() == aboutToEquip->GetHand()) || (HeldItem()->GetHand() == 2)));

	return doRemoveHeldItem;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dd6eb0 ??_GTCharacterInventorySilentHill@@UAEPAXI@Z
