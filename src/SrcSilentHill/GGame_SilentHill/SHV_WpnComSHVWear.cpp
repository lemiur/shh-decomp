#include "SHV_WpnComSHVWear.h"















TWeaponComponentSHVWear::TWeaponComponentSHVWear() : m_attachBone(""), m_pAttachment(0) // FUNCTION: SHH 0x10ee80b0
{
}

bool TWeaponComponentSHVWear::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x10ee8120
{
	// Pending the equip action's attachment and visibility changes.
	return false;
































}

bool TWeaponComponentSHVWear::EndAction(const int actionToFinish) // STUB: SHH 0x10ee83b0
{
	// Pending the attachment cleanup at the end of equip.
	return false;
















}


bool TWeaponComponentSHVWear::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10ee8410
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;

	return false;
}

bool TWeaponComponentSHVWear::Init(IWeapon* owner) // FUNCTION: SHH 0x10ee8430
{
	Parent::Init(owner);

	return true;
}

void TWeaponComponentSHVWear::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ee8450
{
	if (GetInUse())
		UpdateHeldPosition();


}

TMatrix4 TWeaponComponentSHVWear::UpdateHeldPosition() // STUB: SHH 0x10ee8490
{
	// Pending the worn weapon's bone transform and fallback position.
	return TMatrix4();



























}


void TWeaponComponentSHVWear::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10ee8710
{
	// Pending the XML fields for the worn weapon's bone.
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee8b70 ??_ETWeaponComponentSHVWear@@UAEPAXI@Z
