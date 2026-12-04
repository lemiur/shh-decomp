#include "WpnComShootBurst.h"
































// TWeaponComponentShootBurst::TWeaponComponentShootBurst() // STUB: SHH 0x1046abf0 // Needs the retail control flow and member operations.
// {
// }

TWeaponComponentShootBurst::~TWeaponComponentShootBurst() // FUNCTION: SHH 0x1046aca0
{
}




// bool TWeaponComponentShootBurst::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1046acc0 // Needs the retail control flow and member operations.
// {






























































// }


bool TWeaponComponentShootBurst::EndAction(const int actionFinished) // FUNCTION: SHH 0x1046af10
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT_BURST:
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


void TWeaponComponentShootBurst::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1046af80
{
}


// bool TWeaponComponentShootBurst::HasActionAvailable(const int actionToFulfill, void* actionData) // STUB: SHH 0x1046af90 // Needs the retail control flow and member operations.
// {














// }



bool TWeaponComponentShootBurst::Init(IWeapon* owner) // FUNCTION: SHH 0x1046aff0
{
	TWeaponComponentShoot::Init(owner);
	return true;




}

void TWeaponComponentShootBurst::InitInLevel() // FUNCTION: SHH 0x1046b010
{
	TWeaponComponentShoot::InitInLevel();
}

// bool TWeaponComponentShootBurst::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x1046b030 // Needs the retail control flow and member operations.
// {
























































// }

bool TWeaponComponentShootBurst::ReInitialize() // FUNCTION: SHH 0x1046b170
{
	return true;
}

bool TWeaponComponentShootBurst::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1046b180
{
	return true;

}

// void TWeaponComponentShootBurst::Tick(const TGTickParams& params) // STUB: SHH 0x1046b190 // Needs the retail control flow and member operations.
// {






































// }





void TWeaponComponentShootBurst::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1046b3b0
{
}


void TWeaponComponentShootBurst::WeaponStateExiting() // FUNCTION: SHH 0x1046b3c0
{
}


// void TWeaponComponentShootBurst::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1046b3d0 // Needs the retail control flow and member operations.
// {














// }
