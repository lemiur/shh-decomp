#include "WpnComAmmoPool.h"
#include "TXMLPropertyFormatter.hpp"






























TWeaponComponentAmmoPool::TWeaponComponentAmmoPool() : m_ammoPoolID(-1), m_playerOnlyPool(true) // FUNCTION: SHH 0x104595f0
{
}

TWeaponComponentAmmoPool::~TWeaponComponentAmmoPool() // FUNCTION: SHH 0x10459620
{
}




// bool TWeaponComponentAmmoPool::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x10459640 // Needs the owning type declarations and the retail body.
// {





























































































































































































// }


bool TWeaponComponentAmmoPool::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10459fe0
{
	return TWeaponComponentAmmo::EndAction(actionToFinish);
}











// void TWeaponComponentAmmoPool::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // STUB: SHH 0x1045a000 // Needs the owning type declarations and the retail body.
// {
























































// }


bool TWeaponComponentAmmoPool::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045a280
{
	if (actionToFulfill == WEAPON_ACTION_RELOAD)
		return true;
	return false;

}


bool TWeaponComponentAmmoPool::Init(IWeapon* owner) // FUNCTION: SHH 0x1045a2a0
{
	TWeaponComponentAmmo::Init(owner);
	return true;


}

void TWeaponComponentAmmoPool::InitInLevel() // FUNCTION: SHH 0x1045a2c0
{
}

// bool TWeaponComponentAmmoPool::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x1045a2d0 // Needs the owning type declarations and the retail body.
// {


























































// }

bool TWeaponComponentAmmoPool::ReInitialize() // FUNCTION: SHH 0x1045a510
{
	return true;
}

bool TWeaponComponentAmmoPool::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1045a520
{
	return true;

}

void TWeaponComponentAmmoPool::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045a530
{
	TWeaponComponentAmmo::Tick(params);
}






void TWeaponComponentAmmoPool::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x1045a550
{
}


void TWeaponComponentAmmoPool::WeaponStateExiting() // FUNCTION: SHH 0x1045a560
{
}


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
