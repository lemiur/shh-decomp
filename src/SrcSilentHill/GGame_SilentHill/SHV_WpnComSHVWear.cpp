#include "SHV_WpnComSHVWear.h"
#include "TXMLPropertyFormatter.hpp"
#include "ICharacter.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "SceneBoneAnimAPI.h"
#include "StdAssert.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "VariableOperationNames.h"
#include "SHV_CharClassNames.h"






// Starts without a bone. The weapon's XML file names the one to use.
TWeaponComponentSHVWear::TWeaponComponentSHVWear() : m_attachBone(""), m_pAttachment(0) // FUNCTION: SHH 0x10ee80b0
{
}
// Attaches the item to its bone when equipped, unless it is busy. Also answers where the item is held.
bool TWeaponComponentSHVWear::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10ee8120
{

	if (actionToFulfill == WEAPON_ACTION_EQUIP)
	{

		if (GetOwner()->m_currentState != WEAPONSTATE_READY && GetOwner()->m_currentState != WEAPONSTATE_EXIST)
		{
			Log("Weapon was busy");
			return false;
		}

		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_READY);

		ASSERTMSG(GetOwner()->Owner(), "Can't detect owner.");

		GetOwner()->Attach(m_attachBone, m_attachBone);


		UpdateHeldPosition();
	}
	else if (actionToFulfill == WEAPON_ACTION_UPDATEHOLD)
	{
		if (actionData)
		{
			TMatrix4* heldMat = static_cast<TMatrix4*>(actionData);

			if (heldMat)
			{
				*heldMat = UpdateHeldPosition();
			}
		}
	}

	return true;
}
// Stops following the bone when the item is taken off or picked up.
bool TWeaponComponentSHVWear::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10ee83b0
{

	if (actionToFinish == WEAPON_ACTION_EQUIP)
	{
		if (GetInUse())
		{
			SetInUse(false);
		}
		return true;
	}
	else if (actionToFinish == WEAPON_ACTION_PICKUP)
	{
		if (GetInUse())
		{
			SetInUse(false);
		}
	}

	return true;
}

// Returns true only for equipping, the one action a worn item offers.
bool TWeaponComponentSHVWear::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10ee8410
{
	if (actionToFulfill == WEAPON_ACTION_EQUIP)
		return true;

	return false;
}
// Registers the component with its weapon.
bool TWeaponComponentSHVWear::Init(IWeapon* owner) // FUNCTION: SHH 0x10ee8430
{
	Parent::Init(owner);

	return true;
}
// Keeps the worn item on its bone while it is in use.
void TWeaponComponentSHVWear::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ee8450
{
	if (GetInUse())
		UpdateHeldPosition();


}
// Moves the item onto its bone and returns the new position. An item without an owner is dropped.
TMatrix4 TWeaponComponentSHVWear::UpdateHeldPosition() // FUNCTION: SHH 0x10ee8490
{
	TMatrix4 tmReturn = GetOwner()->Mtx_GetWorld();
	IObject* pOwner = GetOwner()->Owner();

	if (!pOwner)
	{
		GetOwner()->BeDropped();
	}

	ASSERTMSG(!m_attachBone.IsEmpty(), "Attachment bone not set!");

	ICharacter* pCharacter = GetOwner()->CharacterOwner();

	if (pCharacter)
	{


		int boneIndex = TAnimationAPI::Skel_GetBoneIndex(pCharacter->m_pMesh->GetSkelInst(), m_attachBone);

		if (boneIndex != -1)
		{
			TMatrix4 attachmentWorld;
			attachmentWorld = TAnimationAPI::Skel_GetWorldMatrices(pCharacter->m_pMesh->GetSkelInst())[boneIndex];
			attachmentWorld.Normalize();
			GetOwner()->Mtx_SetWorld(attachmentWorld, true);

			return attachmentWorld;
		}
	}

	return tmReturn;
}

// Reads or writes the name of the bone the item is worn on.
void TWeaponComponentSHVWear::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee8710
{
	f.XML_Attr("Bone", m_attachBone);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee8b70 ??_ETWeaponComponentSHVWear@@UAEPAXI@Z
