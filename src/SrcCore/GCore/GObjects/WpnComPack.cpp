#include "WpnComPack.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSimple.h"
#include "VariableOperationNames.h"























TWeaponComponentPack::TWeaponComponentPack() : m_MaxNumberPacked(1), m_MaxPackedIncludesHeld(true), m_WeaponSlot(-1), m_WeaponsPerSlot(-1) // FUNCTION: SHH 0x10466920
{
}

TWeaponComponentPack::~TWeaponComponentPack() // FUNCTION: SHH 0x10466970
{
}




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


bool TWeaponComponentPack::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10466ab0
{
	return true;
}


void TWeaponComponentPack::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10466ac0
{

}


bool TWeaponComponentPack::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10466ad0
{
	if (actionToFulfill == WEAPON_ACTION_PACK)
		return true;
	return false;

}


bool TWeaponComponentPack::Init(IWeapon* owner) // FUNCTION: SHH 0x10466af0
{
	TWeaponComponentBase::Init(owner);
	return true;


}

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


void TWeaponComponentPack::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10466b80
{
	f.XML_Attr("MaxCanPack", m_MaxNumberPacked);
	f.XML_Attr("IncludesHeld", m_MaxPackedIncludesHeld);
	f.XML_Attr("WeaponSlot", m_WeaponSlot);
}
