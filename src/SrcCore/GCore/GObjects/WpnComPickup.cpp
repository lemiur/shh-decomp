#include "WpnComPickup.h"
#include "TXMLPropertyFormatter.hpp"
#include "VariableOperationNames.h"
// GLOBAL: SHH 0x118e485c
const char* pickupActions[] =
{
	"equip",
	"pack",
	"equipandpack"

};

























// Starts with equip as the action on pickup and a pickup power of 0, though nothing uses either value.
TWeaponComponentPickup::TWeaponComponentPickup() : m_WeaponPickupPowerLevel(0), m_ePickupAction(PICKUP_ACTION_EQUIP), pickupAction(0) // FUNCTION: SHH 0x10466df0
{
	SetType(WEAPON_COMPONENT_PICKUP);
}
// Nothing to release beyond the members.
TWeaponComponentPickup::~TWeaponComponentPickup() // FUNCTION: SHH 0x10466e40
{
}


// Picks the weapon up: a weapon lying in the world becomes ready. Returns false if it is in any other state.
// Accepts other actions without doing anything.
bool TWeaponComponentPickup::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466e60
{
	if (actionToFulfill == WEAPON_ACTION_PICKUP)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_EXIST)
			return false;
		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		return true;
	}
	return true;





























}

// Puts a picked up weapon back into the world state, whichever action has ended. Always returns true.
bool TWeaponComponentPickup::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ec0
{
	if (GetInUse())
	{
		SetInUse(false);
		GetOwner()->ChangeState(WEAPONSTATE_EXIST);
	}
	return true;
}

// Has no effect: only looks up the weapon while the component is not in use.
void TWeaponComponentPickup::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10466f10
{
	bool inUse = GetInUse();
	if (!inUse)
		IWeapon* pOwner = GetOwner(); // NOTE: The PC bump handler reads the owner without using the result.

}

// Returns true for the pickup action only.
bool TWeaponComponentPickup::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466f40
{
	if (actionToFulfill == WEAPON_ACTION_PICKUP)
		return true;
	return false;

}

// Remembers the weapon that the component belongs to. Always returns true.
bool TWeaponComponentPickup::Init(IWeapon* owner) // FUNCTION: SHH 0x10466f60
{
	TWeaponComponentBase::Init(owner);
	return true;




}
// Does nothing; picking up needs no setup in the level.
void TWeaponComponentPickup::InitInLevel() // FUNCTION: SHH 0x10466f80
{
}

// Answers no questions; always returns false.
bool TWeaponComponentPickup::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10466f90
{
	return false;


}

// Has nothing to reset, and returns true.
bool TWeaponComponentPickup::ReInitialize() // FUNCTION: SHH 0x10466fa0
{
	return true;
}
// Has nothing to save or load, and returns true.
bool TWeaponComponentPickup::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10466fb0
{
	return true;

}











// Ignores the state that the weapon enters.
void TWeaponComponentPickup::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10466fc0
{
}

// Has no effect: only looks up the weapon while the component is in use.
void TWeaponComponentPickup::WeaponStateExiting() // FUNCTION: SHH 0x10466fd0
{
	bool inUse = GetInUse();
	if (inUse == true)
		IWeapon* pOwner = GetOwner(); // NOTE: The PC state-exit handler reads the owner without using the result.


}

// Transfers the pickup power and the action on pickup (equip, pack or both) to or from XML. Neither is used.
void TWeaponComponentPickup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10467000
{
	f.XML_Attr("PickupPower", m_WeaponPickupPowerLevel);
	f.XML_EnumAttr("OnPickup", pickupAction, pickupActions);
	if (f.XML_IsReading())
		m_ePickupAction = static_cast<ePickupAction>(pickupAction);
}
