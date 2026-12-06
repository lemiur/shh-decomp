#include "AIWeaponTools.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "GObjects/GO.h"
#include "GObjects/CharacterInventory.h"
#include "GObjects/IPickup.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "GObjects/IWeapon.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "GObjects/ICutscene.h"

#undef GetObject


















bool TAIWeaponTools::HasRangedWeapon(TAI* pAI, bool bHasAmmo) // FUNCTION: SHH 0x10619160
{


	if (!pAI || !pAI->m_pCharacter->Inventory())
	{
		return false;
	}



	const TArray<IPickup*>& items = pAI->m_pCharacter->Inventory()->Items();
	for (unsigned int n = 0; n < items.Length(); ++n)
	{
		IPickup* pItem = items.At(n);
		if (pItem && pItem->Weapon_HasRangedComponent())
		{
			if (bHasAmmo && !pItem->Weapon_HasAmmo() && !pItem->Weapon_IsAbleToReload())
			{
				return false;
			}

			return true;
		}
	}

	return false;
}









bool TAIWeaponTools::HasRangedWeaponDrawn(TAI* pAI, bool bHasAmmo) // FUNCTION: SHH 0x10619260
{


	if (!pAI || !pAI->m_pCharacter->Inventory())
	{
		return false;
	}



	IPickup* pItem = pAI->m_pCharacter->Inventory()->HeldItem();
	if (pItem && pItem->Weapon_HasRangedComponent())
	{
		if (bHasAmmo && !pItem->Weapon_HasAmmo() && !pItem->Weapon_IsAbleToReload())
		{
			return false;
		}

		return true;
	}

	return false;
}









bool TAIWeaponTools::HasMeleeWeapon(TAI* pAI) // FUNCTION: SHH 0x10619320
{


	if (!pAI || !pAI->m_pCharacter->Inventory())
	{
		return false;
	}



	const TArray<IPickup*>& items = pAI->m_pCharacter->Inventory()->Items();
	for (unsigned int n = 0; n < items.Length(); ++n)
	{
		IPickup* pItem = items.At(n);
		if (pItem && pItem->Weapon_HasMeleeComponent())
		{
			return true;
		}
	}

	return false;
}










bool TAIWeaponTools::HasMeleeWeaponDrawn(TAI* pAI) // FUNCTION: SHH 0x106193e0
{


	if (!pAI || !pAI->m_pCharacter->Inventory())
	{
		return false;
	}



	IPickup* pItem = pAI->m_pCharacter->Inventory()->HeldItem();
	if (pItem && pItem->Weapon_HasMeleeComponent())
	{
		return true;
	}

	return false;
}









bool TAIWeaponTools::HasAnyWeapon(TAI* pAI) // FUNCTION: SHH 0x10619470
{
	return HasRangedWeapon(pAI, false) || HasMeleeWeapon(pAI);
}

bool TAIWeaponTools::HasAnyWeaponDrawn(TAI* pAI) // FUNCTION: SHH 0x106194c0
{
	return HasRangedWeaponDrawn(pAI, false) || HasMeleeWeaponDrawn(pAI);
}









bool TAIWeaponTools::GetWeaponAmmo(TAI* pAI, int& nAmmo, int& nMaxAmmo, int& nAmmoPerShot) // FUNCTION: SHH 0x10619510
{
	if (!pAI)
		return false;



	IWeapon* pHeldWeapon = rtti_cast<IWeapon>(pAI->m_pCharacter->Inventory()->HeldItem());
	if (pHeldWeapon && pHeldWeapon->Weapon_HasRangedComponent())
	{
		TWeaponAmmoQuestionInfo questionInfo;
		int nPerShot = 0;
		unsigned short nFieldsRetrieved = 0;
		for (unsigned int iCmp = 0; iCmp < pHeldWeapon->m_components.Length(); ++iCmp)
		{
			if (pHeldWeapon->m_components[iCmp]->Question(WEAPON_QUESTION_AMMOAMOUNT, &questionInfo))
			{
				nAmmo = questionInfo.m_out_clip_ammo;
				++nFieldsRetrieved;
			}
			if (pHeldWeapon->m_components[iCmp]->Question(WEAPON_QUESTION_AMMOMAXIMUMS, &questionInfo))
			{
				nMaxAmmo = questionInfo.m_out_clip_ammo;
				++nFieldsRetrieved;
			}
			if (pHeldWeapon->m_components[iCmp]->Question(WEAPON_QUESTION_AMMOPERSHOT, &nPerShot))
			{
				nAmmoPerShot = nPerShot;
				++nFieldsRetrieved;
			}
		}

		return nFieldsRetrieved > 1;
	}

	return false;
}









bool TAIWeaponTools::IsWeaponFiring(TAI* pAI) // FUNCTION: SHH 0x106196c0
{
	if (!pAI)
		return false;
	return false; // R36: This build always reports that the weapon is idle.




}










bool TAIWeaponTools::CanShoot(TAI* pAI) // FUNCTION: SHH 0x106196e0
{
	if (!pAI)
		return false;




	if (!pAI->GetBrain()->Get_CanAttackRanged())

		return false;





	if (!pAI->GetAttributes()->Get_CanAttackRanged())

		return false;




	if (!HasRangedWeapon(pAI, false))

		return false;




	if (TGO::Cine_IsCutsceneRunning() && !ICutscene::IsCurrentAllowCombat())

		return false;


	return true;
}









bool TAIWeaponTools::CurrentWeaponHasAmmo(TAI* pAI) // FUNCTION: SHH 0x10619770
{
	return pAI->m_pCharacter->m_script->Weapon_HasAmmo();

}









bool TAIWeaponTools::AnyWeaponHasAmmo(TAI* pAI) // FUNCTION: SHH 0x106197a0
{
	ICharacter* pChar = pAI->m_pCharacter;
	const TArray<IPickup*>& dItems = pChar->Inventory()->Items();
	for (unsigned int iItem = 0; iItem < dItems.Length(); ++iItem)
	{
		if (dItems[iItem]->Weapon_HasAmmo() || dItems[iItem]->Weapon_IsAbleToReload())
		{
			return true;
		}
	}

	return false;
}









bool TAIWeaponTools::HasWeaponOfSameType(TAI* pAI, unsigned int hWeapon) // FUNCTION: SHH 0x10619860
{
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (pWeapon)
	{
		if (pAI->m_pCharacter->Inventory()->FindByName(pWeapon->GetName()))
		{
			return true;
		}
	}
	return false;
}










float TAIWeaponTools::GetWeaponRank(TAI* pAI, unsigned int hWeapon) // FUNCTION: SHH 0x10619910
{
	float fRank = 0.0f;
	IWeapon* pWeapon = static_cast<IWeapon*>(TGO::GetObject(hWeapon, false));
	if (pWeapon)
	{

		fRank = static_cast<float>(pWeapon->Weapon_GetRankingRanged());
		fRank += static_cast<float>(pWeapon->Weapon_GetRankingMelee());
	}



	return fRank;
}

float TAIWeaponTools::GetCurrentWeaponRank(TAI* pAI) // FUNCTION: SHH 0x10619990
{


	IPickup* pItem = pAI->m_pCharacter->Inventory()->HeldItem();
	if (pItem)
	{
		return GetWeaponRank(pAI, pItem->GetID());
	}

	return 0.0f;
}












TVector TAIWeaponTools::GetWeaponVisiblityPosition(TAI* pAI) // FUNCTION: SHH 0x106199f0
{
	TVector vResult;



	return TGO::GetChestLocation(pAI->m_pCharacter);
}









int TAIWeaponTools::CompareWeapons(TAI* pAI, unsigned int hWeapon1, unsigned int hWeapon2) // FUNCTION: SHH 0x10619a20
{
	float fRank1 = GetWeaponRank(pAI, hWeapon1);
	float fRank2 = GetWeaponRank(pAI, hWeapon2);
	if (fRank1 > fRank2)
		return -1;
	if (fRank2 > fRank1)
		return 1;
	return 0;
}
