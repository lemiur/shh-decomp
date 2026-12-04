#include "WpnComPickup.h"




































TWeaponComponentPickup::TWeaponComponentPickup() : m_WeaponPickupPowerLevel(0), m_ePickupAction(PICKUP_ACTION_EQUIP), pickupAction(0) // FUNCTION: SHH 0x10466df0
{
	SetType(WEAPON_COMPONENT_PICKUP);
}

TWeaponComponentPickup::~TWeaponComponentPickup() // FUNCTION: SHH 0x10466e40
{
}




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


bool TWeaponComponentPickup::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ec0
{
	if (GetInUse())
	{
		SetInUse(false);
		GetOwner()->ChangeState(WEAPONSTATE_EXIST);
	}
	return true;
}


void TWeaponComponentPickup::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // STUB: SHH 0x10466f10 // Retail assigns different stack slots to the in-use result and unused owner pointer.
{
	if (!GetInUse())
	{
		IWeapon* pOwner = GetOwner(); // NOTE: The PC bump handler reads the owner without using the result.
	}
}


bool TWeaponComponentPickup::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466f40
{
	if (actionToFulfill == WEAPON_ACTION_PICKUP)
		return true;
	return false;

}


bool TWeaponComponentPickup::Init(IWeapon* owner) // FUNCTION: SHH 0x10466f60
{
	TWeaponComponentBase::Init(owner);
	return true;




}

void TWeaponComponentPickup::InitInLevel() // FUNCTION: SHH 0x10466f80
{
}


bool TWeaponComponentPickup::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10466f90
{
	return false;


}


bool TWeaponComponentPickup::ReInitialize() // FUNCTION: SHH 0x10466fa0
{
	return true;
}

bool TWeaponComponentPickup::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10466fb0
{
	return true;

}












void TWeaponComponentPickup::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10466fc0
{
}


void TWeaponComponentPickup::WeaponStateExiting() // STUB: SHH 0x10466fd0 // Retail assigns different stack slots to the in-use result and unused owner pointer.
{
	if (GetInUse() == true)
	{
		IWeapon* pOwner = GetOwner(); // NOTE: The PC state-exit handler reads the owner without using the result.
	}

}


// void TWeaponComponentPickup::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10467000 // Needs the retail control flow and member operations.
// {








// }
