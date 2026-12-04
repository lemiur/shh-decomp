#include "WpnComShootAuto.h"































// TWeaponComponentShootAuto::TWeaponComponentShootAuto() // STUB: SHH 0x10469f90 // Needs the retail control flow and member operations.
// {
// }

// TWeaponComponentShootAuto::~TWeaponComponentShootAuto() // STUB: SHH 0x1046a0a0 // Needs the retail control flow and member operations.
// {
// }




// bool TWeaponComponentShootAuto::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1046a110 // Needs the retail control flow and member operations.
// {

























































// }


bool TWeaponComponentShootAuto::EndAction(const int actionFinished) // FUNCTION: SHH 0x1046a3b0
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT_AUTO:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;
	default:
		return TWeaponComponentShoot::EndAction(actionFinished);
	}

}


void TWeaponComponentShootAuto::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1046a420
{
}


// bool TWeaponComponentShootAuto::HasActionAvailable(const int actionToFulfill, void* actionData) // STUB: SHH 0x1046a430 // Needs the retail control flow and member operations.
// {














// }



bool TWeaponComponentShootAuto::Init(IWeapon* owner) // FUNCTION: SHH 0x1046a490
{
	TWeaponComponentShoot::Init(owner);
	return true;




}

void TWeaponComponentShootAuto::InitInLevel() // FUNCTION: SHH 0x1046a4b0
{
	TWeaponComponentShoot::InitInLevel();
}

// bool TWeaponComponentShootAuto::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x1046a4d0 // Needs the retail control flow and member operations.
// {


























































// }

bool TWeaponComponentShootAuto::ReInitialize() // FUNCTION: SHH 0x1046a630
{
	return true;
}

bool TWeaponComponentShootAuto::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1046a640
{
	return true;

}

// void TWeaponComponentShootAuto::Tick(const TGTickParams& params) // STUB: SHH 0x1046a650 // Needs the retail control flow and member operations.
// {













// }






void TWeaponComponentShootAuto::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1046a730
{
}


void TWeaponComponentShootAuto::WeaponStateExiting() // FUNCTION: SHH 0x1046a740
{
}

void TWeaponComponentShootAuto::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1046a750
{
	TWeaponComponentShoot::PreCache(f);
}



// void TWeaponComponentShootAuto::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1046a770 // Needs the retail control flow and member operations.
// {














// }
