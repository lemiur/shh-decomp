#include "AIWeaponMgr.h"
#include "AITools.h"
#include "StdAssert.h"
#include "AIWeaponTools.h"
#include "AIWorldState.h"
#include "AI.h"
#include "GObjects/CharacterInventory.h"
#include "GObjects/IPickup.h"
#include "ICharacter.h"






























// Starts without an owner; Initialize() supplies the AI.
TAIWeaponMgr::TAIWeaponMgr() // FUNCTION: SHH 0x10618ea0
{
	m_pAI = 0;
}
// Nothing to release: the AI is not owned.
TAIWeaponMgr::~TAIWeaponMgr() // FUNCTION: SHH 0x10618ec0
{

}








// Remembers which AI this manager works for. Asserts and returns false if the pointer is null.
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








// Refreshes the AI's "weapon armed" and "weapon loaded" world state.
void TAIWeaponMgr::Update() // FUNCTION: SHH 0x10618f80
{
	float fElapsed = TAITools::GetElapsedTime(); // R36: The original reads the clock even though this build only refreshes weapon status.

	UpdateArmAndLoadStatus(m_pAI);



}








// Records in the AI's world state whether it holds a melee or ranged weapon, and whether the held item has
// ammo.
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
