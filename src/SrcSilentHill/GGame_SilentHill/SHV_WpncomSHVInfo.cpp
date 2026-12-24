#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_WpncomSHVInfo.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdFileName.h"
#include "StdGlobalResource.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "SHV_ICharacterSilentHill.h"
#include "../../SrcCore/GCore/GObjects/IMesh.h"
#include "../../SrcCore/GCore/GObjects/ICharacterCapsules.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "StdString.h"




// GLOBAL: SHH 0x118ff468
const char* SHV_PICKUP_TYPES[] = { "item", "weapon", "photo", "clue", "none", 0 };




// Defaults: no pickup type, a stackable item that leaves the inventory when used, and the standard pickup text.
TWeaponComponentSHVInfo::TWeaponComponentSHVInfo() // FUNCTION: SHH 0x10ee6ad0
	: m_ePickupType(PICKUP_TYPE_NONE), m_inspectionDepth(20.0f), m_inspectionXRotation(0.0f), m_inspectionYRotation(0.0f), m_inspectionZRotation(0.0f),
	  m_bBeingInspected(false), m_bDeleteOnUse(false), m_bRemoveFromInventoryOnUse(true), m_bStackItem(true), m_bQuickInventoryItem(false), m_bAddedToCharacterLookAt(false), m_bStopped(false)
{
	m_pickupTextTag = TIDStringLiteral("IDS_PICKUP_DEFAULT"); }
TWeaponComponentSHVInfo::~TWeaponComponentSHVInfo() // FUNCTION: SHH 0x10ee6c50
{

}
// Loads the item's inventory icon ahead of time, if it has one.
void TWeaponComponentSHVInfo::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee6d00
{




	f.XML_Attr("SmallIconFileName", iconFileName);
	if (f.XML_IsReading() && iconFileName.Length())
		IStandard->base.pIF->pRes->PreCache(iconFileName, RESOURCETYPE_TEXTURE, 0);
}
// Locks the inventory icon in memory and starts with no inspection or head tracking active.
bool TWeaponComponentSHVInfo::Init(IWeapon* owner) // FUNCTION: SHH 0x10ee6db0
{
	Parent::Init(owner);

	if (m_smallIconFileName.Length())
	{
		IStandard->base.pIF->pRes->Lock(m_smallIconFileName, RESOURCETYPE_TEXTURE, 0);
		m_pSmallIconTexture = IStandard->base.pIF->pRes->GetResource(m_smallIconFileName, RESOURCETYPE_TEXTURE);
	}


	ReInitialize();

	return true;
}
// Forgets any inspection and head tracking, so that tracking can start afresh. Always returns true.
bool TWeaponComponentSHVInfo::ReInitialize() // FUNCTION: SHH 0x10ee6f00
{
	m_bAddedToCharacterLookAt = false;
	m_bBeingInspected = false;
	m_bStopped = false;
	return true;
}
// Answers whether the item is being inspected right now. All other questions get false.
bool TWeaponComponentSHVInfo::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10ee6f30
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_BEING_INSPECTED:
		return m_bBeingInspected;
	}
	return false;
}

// Gives the item's inventory icon, which is empty if the item has none.
void TWeaponComponentSHVInfo::GetSmallIconTexture(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x10ee6f60
{
	pTexture = m_pSmallIconTexture;
}
// Reads or writes the pickup type, icon, texts, use and pickup scripts, close-up view and inventory rules.
void TWeaponComponentSHVInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee6f80
{
	f.XML_EnumAttr("PickupType", reinterpret_cast<int&>(m_ePickupType), SHV_PICKUP_TYPES);
	f.XML_Attr("SmallIconFileName", m_smallIconFileName);

	f.XML_Attr("TitleTextTag", m_titleTextTag);
	f.XML_Attr("DescriptionTextTag", m_descriptionTextTag);
	f.XML_Attr("PickupTextTag", m_pickupTextTag);
	f.XML_Attr("ScriptFunctionWhenUsed", m_scriptFunctionWhenUsed);
	f.XML_Attr("ScriptFunctionWhenPickedUp", m_scriptFunctionWhenPickedUp);

	f.XML_Attr("InspectionDepth", m_inspectionDepth);
	f.XML_Attr("InspectionXRotation", m_inspectionXRotation);
	f.XML_Attr("InspectionYRotation", m_inspectionYRotation);
	f.XML_Attr("InspectionZRotation", m_inspectionZRotation);

	f.XML_Attr("DeleteOnUse", m_bDeleteOnUse);
	f.XML_Attr("RemoveFromInventoryOnUse", m_bRemoveFromInventoryOnUse);
	f.XML_Attr("StackItem", m_bStackItem);
	f.XML_Attr("QuickInventoryItem", m_bQuickInventoryItem);
}
// Makes the player look at the item once it lies loose in the world, unless tracking was stopped.
void TWeaponComponentSHVInfo::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10ee70c0
{
	if (m_bAddedToCharacterLookAt)
		return;

	if (!GetOwner()->IsHeld() && !m_bStopped && GetOwner()->CanBeDropped() && !GetOwner()->HasOwner())
		StartHeadTracking();
}
// Stops the player looking at the item once it is taken. Also turns head tracking on or off, or inspection on.
bool TWeaponComponentSHVInfo::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10ee7160
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_EQUIP:
	case WEAPON_ACTION_PICKUP:
		StopHeadTracking();
		break;

	case WEAPON_ACTION_STOP_HEAD_TRACKING:
		m_bStopped = true;
		StopHeadTracking();
		break;
	case WEAPON_ACTION_START_HEAD_TRACKING:
		m_bStopped = false;
		StartHeadTracking();
		break;

	case WEAPON_ACTION_INSPECT:
		m_bBeingInspected = true;
		break;
	}
	return Parent::BeginAction(actionToFulfill, actionData);
}
// Undoes a head-tracking or inspection request. Would also track a dropped item, but no drop is sent.
bool TWeaponComponentSHVInfo::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10ee7210
{
	switch (actionToFinish)
	{
	case WEAPON_ACTION_DROP:
		StartHeadTracking();
		break;
	case WEAPON_ACTION_EQUIP:
	case WEAPON_ACTION_PACK:
		StopHeadTracking();
		break;

	case WEAPON_ACTION_STOP_HEAD_TRACKING:
		m_bStopped = false;
		StartHeadTracking();
		break;
	case WEAPON_ACTION_START_HEAD_TRACKING:
		m_bStopped = true;
		StopHeadTracking();
		break;

	case WEAPON_ACTION_INSPECT:
		m_bBeingInspected = false;
		break;
	}




	return Parent::EndAction(actionToFinish);
}
// Takes the item off the list of things the player's head turns to. Tick will not put it back.
void TWeaponComponentSHVInfo::StopHeadTracking() // FUNCTION: SHH 0x10ee72c0
{
	if (!m_bAddedToCharacterLookAt)
		return;


	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		TrackingInfo.m_pTarget = rtti_cast<IObject>(GetOwner());
		TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(TrackingInfo.m_pTarget.GetPtr());
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = 0.0f;
		TrackingInfo.m_fTrackingDistSq = 21025.0f;
		TrackingInfo.m_fFOV = 115.0f;
		TrackingInfo.m_offset.y = 4.0f;

		pCharSHV->m_LookAtTracker.RemoveTrackable(TrackingInfo);
	}
}
// Lets the player's head turn to the item and highlights it, within a horizontal distance of 145 units.
void TWeaponComponentSHVInfo::StartHeadTracking() // FUNCTION: SHH 0x10ee7430
{
	m_bAddedToCharacterLookAt = true;


	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (pCharSHV)
	{
		TObjectTrackingInfo TrackingInfo;
		TrackingInfo.m_pTarget = rtti_cast<IObject>(GetOwner());
		TrackingInfo.m_pBlurTarget = rtti_cast<IMesh>(TrackingInfo.m_pTarget.GetPtr());
		TrackingInfo.m_bTrackGhosted = false;
		TrackingInfo.m_fDelayBeforeLook = 0.0f;
		TrackingInfo.m_fLookDuration = 0.0f;
		TrackingInfo.m_fTrackingDistSq = 21025.0f;
		TrackingInfo.m_fFOV = 115.0f;
		TrackingInfo.m_offset.y = 4.0f;

		pCharSHV->m_LookAtTracker.AddTrackable(TrackingInfo);
	}
}








// Starts with no weapon names, which means it refills any gun.
TWeaponComponentAmmoSource::TWeaponComponentAmmoSource() // FUNCTION: SHH 0x10ee75a0
{
}
// Nothing to release beyond the members.
TWeaponComponentAmmoSource::~TWeaponComponentAmmoSource() // FUNCTION: SHH 0x10ee7600
{
}
// Reads or writes the names of the weapons this ammo is for.
void TWeaponComponentAmmoSource::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee7660
{
	Parent::XML_Serialize(f);
	f.XML_ChildValueList("ReloadWeaponName", m_dReloadWeaponNames);
}
// When a character touches the ammo, reloads every matching gun they carry once and fills its reserve.
void TWeaponComponentAmmoSource::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10ee76b0
{
	Parent::Event_Bump(params, output);

	if (!params.m_pTouched)
		return;



	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched);
	ICharacter* pCharTouched = 0;
	if (pCapsules)
		pCharTouched = rtti_cast<ICharacter>(pCapsules->m_pOwner);
	else
		pCharTouched = rtti_cast<ICharacter>(params.m_pTouched);

	if (pCharTouched)
	{
		const TArray<IPickup*> dItems = pCharTouched->Inventory()->Items();
		for (unsigned int iItem = 0; iItem < dItems.Length(); ++iItem)
		{
			IWeapon* pWeapon = rtti_cast<IWeapon>(dItems[iItem]);
			if (pWeapon)
			{
				if (ShouldReloadWeapon(pWeapon))
				{
					int nMaxInClip;
					int nMaxUnloaded;
					pWeapon->Weapon_GetAmmoMaximums(nMaxInClip, nMaxUnloaded);
					pWeapon->Weapon_AddAmmo(nMaxUnloaded);
					pWeapon->Weapon_ReloadAmmo(false);
					pWeapon->Weapon_AddAmmo(nMaxUnloaded);
				}
			}
		}
	}
}
// Returns true if the weapon is on the list, or if the list is empty and the weapon is a gun.
bool TWeaponComponentAmmoSource::ShouldReloadWeapon(IWeapon* pWeapon) // FUNCTION: SHH 0x10ee7850
{



	if (m_dReloadWeaponNames.Length() == 0 && pWeapon->Weapon_HasRangedComponent())
	{
		return true;
	}

	for (unsigned int iName = 0; iName < m_dReloadWeaponNames.Length(); ++iName)
	{
		if (StrICmp(pWeapon->GetName(), m_dReloadWeaponNames.At(iName).GetBufPtr()) == 0)
		{
			return true;
		}
	}

	return false;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee7f10 ??_ETWeaponComponentSHVInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee8070 ??_ETWeaponComponentAmmoSource@@UAEPAXI@Z
