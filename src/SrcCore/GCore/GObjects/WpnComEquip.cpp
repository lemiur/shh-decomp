#include "WpnComEquip.h"
#include "TXMLPropertyFormatter.hpp"




























TWeaponComponentEquip::TWeaponComponentEquip() : m_handedness(0), m_CharacterLocked(false), m_MainHandAttachment(0), m_UseSecondary(false), m_bHeldPositionUpdated(false) // FUNCTION: SHH 0x1045cb90
{
}

TWeaponComponentEquip::~TWeaponComponentEquip() // FUNCTION: SHH 0x1045cbe0
{
}




// bool TWeaponComponentEquip::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1045cc00 // Needs the retail control flow and member operations.
// {































































































































// }


// bool TWeaponComponentEquip::EndAction(const int actionToFinish) // STUB: SHH 0x1045d920 // Needs the retail control flow and member operations.
// {



















// }


void TWeaponComponentEquip::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // STUB: SHH 0x1045d9c0 // Retail assigns different stack slots to the in-use result and unused owner pointer.
{
	if (!GetInUse())
	{
		IWeapon* pOwner = GetOwner(); // NOTE: The PC bump handler reads the owner without using the result.
	}
}


bool TWeaponComponentEquip::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045d9f0
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;
	return false;

}


// bool TWeaponComponentEquip::Init(IWeapon* owner) // STUB: SHH 0x1045da10 // Needs the retail control flow and member operations.
// {




















// }

void TWeaponComponentEquip::InitInLevel() // FUNCTION: SHH 0x1045db70
{
}

bool TWeaponComponentEquip::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045db80
{
	return false;
}

bool TWeaponComponentEquip::ReInitialize() // FUNCTION: SHH 0x1045db90
{
	return true;
}

bool TWeaponComponentEquip::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045dba0
{
	return true;

}

void TWeaponComponentEquip::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045dbb0
{
	if (GetInUse() && !m_bHeldPositionUpdated)
		UpdateHeldPosition();

	m_bHeldPositionUpdated = false;


}

// TMatrix4 TWeaponComponentEquip::UpdateHeldPosition() // STUB: SHH 0x1045dc00 // Needs the retail control flow and member operations.
// {




























































// }





void TWeaponComponentEquip::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045e3f0
{
}


void TWeaponComponentEquip::WeaponStateExiting() // STUB: SHH 0x1045e400 // Retail assigns different stack slots to the in-use result and unused owner pointer.
{
	if (GetInUse() == true)
	{
		IWeapon* pOwner = GetOwner(); // NOTE: The PC state-exit handler reads the owner without using the result.
	}

}


void TWeaponComponentEquip::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045e430
{
	f.XML_Attr("Handedness", m_handedness);
	f.XML_Attr("LockCharacter", m_CharacterLocked);
}
// STUB: SHH 0x1045ec20 ?GetRightWeaponAttachment@ICharacter@@QAE?AUTIDString@@XZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x1045ecc0 ?GetLeftWeaponAttachment@ICharacter@@QAE?AUTIDString@@XZ // Needs the corresponding declaration, inline body or caller.
