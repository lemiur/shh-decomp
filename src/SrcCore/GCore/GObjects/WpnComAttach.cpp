#include "WpnComAttach.h"





























// TWeaponComponentAttach::TWeaponComponentAttach() // STUB: SHH 0x1045ac80 // Needs the retail control flow and member operations.
// {


// }

// TWeaponComponentAttach::~TWeaponComponentAttach() // STUB: SHH 0x1045ad30 // Needs the retail control flow and member operations.
// {
// }




// bool TWeaponComponentAttach::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1045ad90 // Needs the retail control flow and member operations.
// {


























// }


// bool TWeaponComponentAttach::EndAction(const int actionToFinish) // STUB: SHH 0x1045aed0 // Needs the retail control flow and member operations.
// {












// }


void TWeaponComponentAttach::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1045af70
{
}


bool TWeaponComponentAttach::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045af80 // Verify generated code against retail.
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;
	if (actionToFulfill == WEAPON_ACTION_UPDATEHOLD)
		return true;
	return false;


}


bool TWeaponComponentAttach::Init(IWeapon* owner) // FUNCTION: SHH 0x1045afb0 // Verify generated code against retail.
{
	TWeaponComponentBase::Init(owner);
	return true;



}

void TWeaponComponentAttach::InitInLevel() // FUNCTION: SHH 0x1045afd0
{
}

bool TWeaponComponentAttach::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045afe0
{
	return false;
}

bool TWeaponComponentAttach::ReInitialize() // FUNCTION: SHH 0x1045aff0
{
	return true;
}

bool TWeaponComponentAttach::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045b000
{
	return true;

}

// void TWeaponComponentAttach::Tick(const TGTickParams& params) // STUB: SHH 0x1045b010 // Needs the retail control flow and member operations.
// {





// }

// TMatrix4 TWeaponComponentAttach::UpdateHeldPosition() // STUB: SHH 0x1045b050 // Needs the retail control flow and member operations.
// {





























// }





void TWeaponComponentAttach::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045b330
{
}


void TWeaponComponentAttach::WeaponStateExiting() // FUNCTION: SHH 0x1045b340
{
}


void TWeaponComponentAttach::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045b350
{
}
