#include "WpnComAmmoPool.h"
#include "TXMLPropertyFormatter.hpp"
#include "GObjects/ICharacterCapsules.h"
#include "ICharacter.h"
#include "GObjects/GO.h"
#include "GObjects/GOTypes.h"
#include "GObjects/CharacterInventory.h"






















// Takes the weapon's spare ammo from a pool that its character carries, instead of from the weapon itself.
// Characters only have empty stand-ins for these pools, so the pool always holds 0 and never changes. Unless
// set otherwise, only the player's weapons use a pool.
TWeaponComponentAmmoPool::TWeaponComponentAmmoPool() : m_ammoPoolID(-1), m_playerOnlyPool(true) // FUNCTION: SHH 0x104595f0
{
}
// Nothing to release beyond the members.
TWeaponComponentAmmoPool::~TWeaponComponentAmmoPool() // FUNCTION: SHH 0x10459620
{
}

// Adds, picks up, reloads or sets ammo, with the character's pool as the spare ammo; a pickup empties the clip
// into it. Without a pool, except when adding ammo, or for others if the pool is player-only, the weapon's own
// ammo is used. Returns false if a reload finds no ammo or the weapon is too busy to set it.
bool TWeaponComponentAmmoPool::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10459640
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_ADDAMMO:
	{
		int ammoToAdd = 0;
		if (actionData)
			ammoToAdd = *static_cast<int*>(actionData);
		if (ammoToAdd > 0)
		{
			if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
				GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, ammoToAdd);
			else
				return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
		}
		return true;
	}

	case WEAPON_ACTION_PICKUP:
	{
		if (m_ammoPoolID != -1)
		{
			if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
			{
				int currentAmmoPool = GetOwner()->CharacterOwner()->GetCurrentAmmoPoolAmount(m_ammoPoolID);
				int maxAmmoPool = GetOwner()->CharacterOwner()->GetMaxAmmoPoolAmount(m_ammoPoolID);
				int ammoToLoad = maxAmmoPool - currentAmmoPool;
				if (GetCurrentAmmoInClip() > 0)
				{
					if (ammoToLoad > GetCurrentAmmoInClip())
						GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, GetCurrentAmmoInClip());
					else
						GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, ammoToLoad);
					SetCurrentAmmoInClip(0);
				}
				else
				{
					SetCurrentAmmoInClip(0);
				}
			}
			else
			{
				return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
			}
		}
		else
		{
			return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
		}
		break;
	}

	case WEAPON_ACTION_RELOAD:
	{
		bool unlimited = false;
		if (actionData)
			unlimited = *static_cast<bool*>(actionData);
		if (m_ammoPoolID != -1)
		{
			if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
			{
				SetInUse(true);
				GetOwner()->ChangeState(WEAPONSTATE_BUSY);
				int currentAmmo = GetOwner()->CharacterOwner()->GetCurrentAmmoPoolAmount(m_ammoPoolID);
				unlimited |= GetOwner()->CharacterOwner()->GetUnlimitedAmmo();
				if (currentAmmo > 0 || unlimited)
				{
					int ammoToReload = GetAmmoToReload();
					int ammoInClip = GetCurrentAmmoInClip();
					if (ammoInClip + ammoToReload > GetAmmoPerClip())
						ammoToReload = GetAmmoPerClip() - ammoInClip;
					if (currentAmmo >= ammoToReload || unlimited)
					{
						ammoInClip += ammoToReload;
						SetCurrentAmmoInClip(ammoInClip);
						if (!unlimited)
							GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, -ammoToReload);
					}
					else
					{
						int ammoInClip = GetCurrentAmmoInClip();
						ammoInClip += currentAmmo;
						SetCurrentAmmoInClip(ammoInClip);
						GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, -currentAmmo);
					}
				}
				else
				{
					return false;
				}
			}
			else
			{
				return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
			}
		}
		else
		{
			return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
		}
		return true;
	}

	case WEAPON_ACTION_SETAMMO:
	{
		int ammoInClip = 0;
		int ammoUnloaded = 0;
		if (actionData)
		{
			TAmmoSetInfo ammoAmnt = *static_cast<TAmmoSetInfo*>(actionData);
			ammoInClip = ammoAmnt.m_clipAmount;
			ammoUnloaded = ammoAmnt.m_unloadedAmount;
		}
		if (GetOwner()->m_currentState != WEAPONSTATE_READY)
		{
			Log(TString("Weapon wasn't ready"));
			return false;
		}
		if (m_ammoPoolID != -1)
		{
			if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
			{
				SetInUse(true);
				GetOwner()->ChangeState(WEAPONSTATE_BUSY);
				int currentAmount = GetOwner()->CharacterOwner()->GetCurrentAmmoPoolAmount(m_ammoPoolID);
				int amountToAdd = ammoUnloaded - currentAmount;
				SetCurrentAmmoInClip(ammoInClip);
				GetOwner()->CharacterOwner()->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, amountToAdd);
			}
			else
			{
				return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
			}
		}
		else
		{
			return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
		}
		return true;
	}

	default:
		return TWeaponComponentAmmo::BeginAction(actionToFulfill, actionData);
	}

	return true;
}














































// Ends an action in the same way as the plain ammo component. After a reload the weapon is ready again.
bool TWeaponComponentAmmoPool::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10459fe0
{
	return TWeaponComponentAmmo::EndAction(actionToFinish);
}








// Meant to give the player ammo for walking into a weapon that nobody owns: its rounds, or a fifth of a clip if
// it is empty, once per weapon and only if the pool is for the player only. The clip is emptied, but the pool
// is a stand-in, so nothing is gained. The weapon is removed if the player already has one with the same name.
void TWeaponComponentAmmoPool::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1045a000
{
	if (!params.m_pTouched || GetOwner()->GetOwnerID() != 0)
		return;

	ICharacterCapsules* pCaps = rtti_cast<ICharacterCapsules>(params.m_pTouched);
	ICharacter* pChar = 0;
	if (pCaps)
		pChar = rtti_cast<ICharacter>(pCaps->m_pOwner);
	else
		pChar = rtti_cast<ICharacter>(params.m_pTouched);

	if (m_playerOnlyPool && pChar == TGO::GetPlayer())
	{
		if (GetOwner()->GetOwnerID() != 0)
			return;

		int currentAmmoPool = pChar->GetCurrentAmmoPoolAmount(m_ammoPoolID);
		int maxAmmoPool = pChar->GetMaxAmmoPoolAmount(m_ammoPoolID);
		int ammoToLoad = maxAmmoPool - currentAmmoPool;

		int ammoInClip = GetCurrentAmmoInClip();
		if (ammoInClip == 0)
		{
			ammoInClip = static_cast<int>(static_cast<float>(GetAmmoPerClip()) * 0.2f);
			SetCurrentAmmoInClip(-1);
		}

		if (ammoInClip > 0)
		{
			if (ammoToLoad > ammoInClip)
				pChar->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, ammoInClip);
			else
				pChar->ChangeCurrentAmmoPoolAmount(m_ammoPoolID, ammoToLoad);
			SetCurrentAmmoInClip(-1);
		}

		if (pChar && pChar->Inventory() && pChar->Inventory()->FindByName(GetOwner()->GetName()) != 0)
			TGO::Object_Delete(GetOwner());
	}

















}

// Returns true only for reloading.
bool TWeaponComponentAmmoPool::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045a280
{
	if (actionToFulfill == WEAPON_ACTION_RELOAD)
		return true;
	return false;

}

// Sets up the clip and the muzzle in the same way as the plain ammo component. Always returns true.
bool TWeaponComponentAmmoPool::Init(IWeapon* owner) // FUNCTION: SHH 0x1045a2a0
{
	TWeaponComponentAmmo::Init(owner);
	return true;


}
// Has nothing to set up in the level.
void TWeaponComponentAmmoPool::InitInLevel() // FUNCTION: SHH 0x1045a2c0
{
}
// Tells how much ammo there is, with the pool as the spare ammo, and whether the weapon can be reloaded.
bool TWeaponComponentAmmoPool::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045a2d0
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_AMMOAMOUNT:
		if (questionData)
		{
			TWeaponAmmoQuestionInfo* info = static_cast<TWeaponAmmoQuestionInfo*>(questionData);
			info->m_out_clip_ammo = GetCurrentAmmoInClip();
			if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
				info->m_out_unloaded_ammo = GetOwner()->CharacterOwner()->GetCurrentAmmoPoolAmount(m_ammoPoolID);
			else
				info->m_out_unloaded_ammo = GetUnloadedAmmo();
			return true;
		}
		return false;

	case WEAPON_QUESTION_CANRELOAD:
		if (GetCurrentAmmoInClip() < GetAmmoPerClip())
		{
			if (m_ammoPoolID != -1)
			{
				if (!m_playerOnlyPool || (m_playerOnlyPool && GetOwner()->Owner() == TGO::GetPlayer()))
				{
					if (GetOwner()->CharacterOwner()->GetCurrentAmmoPoolAmount(m_ammoPoolID) > 0 ||
						(GetOwner()->CharacterOwner() && GetOwner()->CharacterOwner()->GetUnlimitedAmmo()))
					{
						if (GetOwner()->m_currentState == WEAPONSTATE_READY)
							return true;
					}
				}
			}
			else
			{
				return TWeaponComponentAmmo::Question(questionAsked, questionData);
			}
		}
		return false;
	}

	return TWeaponComponentAmmo::Question(questionAsked, questionData);


















}
// Has nothing to reset, and returns true.
bool TWeaponComponentAmmoPool::ReInitialize() // FUNCTION: SHH 0x1045a510
{
	return true;
}
// Saves nothing, not even the rounds in the clip, and returns true.
bool TWeaponComponentAmmoPool::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045a520
{
	return true;

}
// Updates the debug display of the clip, as the plain ammo component does.
void TWeaponComponentAmmoPool::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045a530
{
	TWeaponComponentAmmo::Tick(params);
}





// Ignores the state that the weapon enters.
void TWeaponComponentAmmoPool::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045a550
{
}

// Ignores that the weapon leaves its state.
void TWeaponComponentAmmoPool::WeaponStateExiting() // FUNCTION: SHH 0x1045a560
{
}

// Reads or writes the ammo settings, the number of the pool and whether only the player uses it.
void TWeaponComponentAmmoPool::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045a570
{
	TWeaponComponentAmmo::XML_Serialize(f);
	f.XML_Attr("AmmoPoolID", m_ammoPoolID);
	f.XML_Attr("PlayerOnly", m_playerOnlyPool);

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1045ac40 ??_ETWeaponComponentAmmoPool@@UAEPAXI@Z
// FUNCTION: SHH 0x1045ab20 ?XML_GetInstName@TWeaponComponentAmmoPool@@UBEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045ab40 ?GetTypeInfo@TWeaponComponentAmmoPool@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045ab70 ?IsTypeOf@TWeaponComponentAmmoPool@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045abf0 ?GetParentTypeInfo@TWeaponComponentAmmoPool@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x1045ac20 ?GetTypeName@TWeaponComponentAmmoPool@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
