#include "WpnComPack.h"


























// TWeaponComponentPack::TWeaponComponentPack() // STUB: SHH 0x10466920 // Needs the retail control flow and member operations.
// {
// }

// TWeaponComponentPack::~TWeaponComponentPack() // STUB: SHH 0x10466970 // Needs the retail control flow and member operations.
// {
// }




// bool TWeaponComponentPack::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x10466990 // Needs the retail control flow and member operations.
// {






























// }


bool TWeaponComponentPack::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ab0
{
	return true;
}


void TWeaponComponentPack::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10466ac0
{

}


// bool TWeaponComponentPack::HasActionAvailable(const int actionToFulfill, void* actionData) // STUB: SHH 0x10466ad0 // Needs the retail control flow and member operations.
// {




// }


// bool TWeaponComponentPack::Init(IWeapon* owner) // STUB: SHH 0x10466af0 // Needs the retail control flow and member operations.
// {




// }

void TWeaponComponentPack::InitInLevel() // FUNCTION: SHH 0x10466b10
{
}


bool TWeaponComponentPack::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10466b20
{
	return false;
}


bool TWeaponComponentPack::ReInitialize() // FUNCTION: SHH 0x10466b30
{
	return true;
}

bool TWeaponComponentPack::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10466b40
{
	return true;

}

void TWeaponComponentPack::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10466b50
{

}





void TWeaponComponentPack::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10466b60
{
}


void TWeaponComponentPack::WeaponStateExiting() // FUNCTION: SHH 0x10466b70
{
}


// void TWeaponComponentPack::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10466b80 // Needs the retail control flow and member operations.
// {



// }
