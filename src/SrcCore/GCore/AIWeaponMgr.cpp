#include "AIWeaponMgr.h"
#include "AITools.h"
#include "StdAssert.h"
#include "AIWeaponTools.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "GObjects/CharacterInventory.h"
#include "GObjects/IPickup.h"
#include "GObjects/ICharacter.h"































TAIWeaponMgr::TAIWeaponMgr() // FUNCTION: SHH 0x10618ea0
{
	m_pAI = 0;
}

TAIWeaponMgr::~TAIWeaponMgr() // FUNCTION: SHH 0x10618ec0
{

}









bool TAIWeaponMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x10618ed0
{
	if (!pAI)
	{
		ASSERTMSG(0, "TAIWeaponMgr::Initialize(): Invalid AI pointer.");
		return false;
	}

	m_pAI = pAI;

	return true;
}









void TAIWeaponMgr::Update() // FUNCTION: SHH 0x10618f80
{
	float fElapsed = TAITools::GetElapsedTime(); // R36: The original reads the clock even though this build only refreshes weapon status.

	UpdateArmAndLoadStatus(m_pAI);



}










void TAIWeaponMgr::UpdateArmAndLoadStatus(TAI* pAI) // FUNCTION: SHH 0x10618fb0
{



	int nAmmoMax = 0; // R36: The original initializes the ammo counts before the weapon status checks.
	int nAmmoCount = 0; // R36: See nAmmoMax.
	int nAmmoPerShot = 0; // R36: See nAmmoMax.



	IPickup* pHeldItem = pAI->m_pCharacter->Inventory()->HeldItem();
	if (!pHeldItem || (!pHeldItem->Weapon_HasMeleeComponent() && !pHeldItem->Weapon_HasRangedComponent()))
	{
		pAI->GetWorldState()->SetWSProp(WSK_WeaponArmed, TAITools::GetAIObjectID(pAI), WST_Int, 0);
	}
	else
	{
		pAI->GetWorldState()->SetWSProp(WSK_WeaponArmed, TAITools::GetAIObjectID(pAI), WST_Int, 1);
	}



	if (!TAIWeaponTools::CurrentWeaponHasAmmo(pAI))
	{
		pAI->GetWorldState()->SetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(pAI), WST_Int, 0);
	}
	else
	{
		pAI->GetWorldState()->SetWSProp(WSK_WeaponLoaded, TAITools::GetAIObjectID(pAI), WST_Int, 1);
	}
}
