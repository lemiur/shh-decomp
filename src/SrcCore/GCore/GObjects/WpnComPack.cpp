#include "WpnComPack.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSimple.h"
#include "VariableOperationNames.h"






















// Starts with a limit of one packed weapon, the held one included, and no slot. Nothing checks these values.
TWeaponComponentPack::TWeaponComponentPack() : m_MaxNumberPacked(1), m_MaxPackedIncludesHeld(true), m_WeaponSlot(-1), m_WeaponsPerSlot(-1) // FUNCTION: SHH 0x10466920
{
}
// Nothing to release beyond the members.
TWeaponComponentPack::~TWeaponComponentPack() // FUNCTION: SHH 0x10466970
{
}


// Packs the weapon away: only takes it through the busy state and back to ready. Returns false if the weapon
// isn't ready. Accepts other actions without doing anything.
bool TWeaponComponentPack::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466990
{
	if (actionToFulfill == WEAPON_ACTION_PACK)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_READY)
		{
			Log(TString("Weapon wasn't ready"));
			return false;
		}

		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_BUSY);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		return true;
	}

	return true;













}

// }

// Accepts the end of every action and does nothing. The component stays in use after packing.
bool TWeaponComponentPack::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ab0
{
	return true;
}

// Does nothing when the weapon bumps into something.
void TWeaponComponentPack::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10466ac0
{

}

// Returns true for the pack action only.
bool TWeaponComponentPack::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466ad0
{
	if (actionToFulfill == WEAPON_ACTION_PACK)
		return true;
	return false;

}

// Remembers the weapon that the component belongs to. Always returns true.
bool TWeaponComponentPack::Init(IWeapon* owner) // FUNCTION: SHH 0x10466af0
{
	TWeaponComponentBase::Init(owner);
	return true;


}
// Does nothing; packing needs no setup in the level.
void TWeaponComponentPack::InitInLevel() // FUNCTION: SHH 0x10466b10
{
}

// Answers no questions; always returns false.
bool TWeaponComponentPack::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10466b20
{
	return false;
}

// Has nothing to reset, and returns true.
bool TWeaponComponentPack::ReInitialize() // FUNCTION: SHH 0x10466b30
{
	return true;
}
// Has nothing to save or load, and returns true.
bool TWeaponComponentPack::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10466b40
{
	return true;

}
// Does nothing; packing needs no update.
void TWeaponComponentPack::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10466b50
{

}




// Ignores the state that the weapon enters.
void TWeaponComponentPack::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10466b60
{
}

// Ignores that the weapon leaves its state.
void TWeaponComponentPack::WeaponStateExiting() // FUNCTION: SHH 0x10466b70
{
}

// Transfers the packing limit, whether it counts the held weapon, and the slot to or from XML. None is used.
void TWeaponComponentPack::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10466b80
{
	f.XML_Attr("MaxCanPack", m_MaxNumberPacked);
	f.XML_Attr("IncludesHeld", m_MaxPackedIncludesHeld);
	f.XML_Attr("WeaponSlot", m_WeaponSlot);
}
