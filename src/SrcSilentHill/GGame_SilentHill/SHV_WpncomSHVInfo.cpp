#include "SHV_WpncomSHVInfo.h"
#include "StdDynArray.hpp"

















// GLOBAL: SHH 0x118ff468
const char* SHV_PICKUP_TYPES[] = { "item", "weapon", "photo", "clue", "none", 0 };





TWeaponComponentSHVInfo::TWeaponComponentSHVInfo() // FUNCTION: SHH 0x10ee6ad0
	: m_ePickupType(PICKUP_TYPE_NONE), m_inspectionDepth(20.0f), m_inspectionXRotation(0.0f), m_inspectionYRotation(0.0f), m_inspectionZRotation(0.0f),
	  m_bBeingInspected(false), m_bDeleteOnUse(false), m_bRemoveFromInventoryOnUse(true), m_bStackItem(true), m_bQuickInventoryItem(false), m_bAddedToCharacterLookAt(false), m_bStopped(false)
{
	m_pickupTextTag = TIDStringLiteral("IDS_PICKUP_DEFAULT"); }
TWeaponComponentSHVInfo::~TWeaponComponentSHVInfo() // FUNCTION: SHH 0x10ee6c50
{

}

void TWeaponComponentSHVInfo::PreCache(TXMLPropertyFormatter& f) // STUB: SHH 0x10ee6d00
{
	// Pending icon resource precaching and base serialization.






}

bool TWeaponComponentSHVInfo::Init(IWeapon* owner) // STUB: SHH 0x10ee6db0
{
	// Pending the icon load and owner initialization.
	return false;









}

bool TWeaponComponentSHVInfo::ReInitialize() // FUNCTION: SHH 0x10ee6f00
{
	m_bAddedToCharacterLookAt = false;
	m_bBeingInspected = false;
	m_bStopped = false;
	return true;
}

bool TWeaponComponentSHVInfo::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10ee6f30
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_BEING_INSPECTED:
		return m_bBeingInspected;
	}
	return false;
}


void TWeaponComponentSHVInfo::GetSmallIconTexture(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x10ee6f60
{
	pTexture = m_pSmallIconTexture;
}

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

void TWeaponComponentSHVInfo::Tick(const TGTickParams& params) // STUB: SHH 0x10ee70c0
{
	// Pending the owner look-at and inspection state update.




}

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

void TWeaponComponentSHVInfo::StopHeadTracking() // STUB: SHH 0x10ee72c0
{
	// Pending removal of the weapon from its owner's head tracker.


















}

void TWeaponComponentSHVInfo::StartHeadTracking() // STUB: SHH 0x10ee7430
{
	// Pending creation of the weapon's tracking record.

















}









TWeaponComponentAmmoSource::TWeaponComponentAmmoSource() // FUNCTION: SHH 0x10ee75a0
{
}

TWeaponComponentAmmoSource::~TWeaponComponentAmmoSource() // FUNCTION: SHH 0x10ee7600
{
}

void TWeaponComponentAmmoSource::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10ee7660 // Needs the inline TXMLPropertyFormatter::XML_ChildValueList body; retail reserves its locals (frame 0x88).
{
	Parent::XML_Serialize(f);
	f.XML_ChildValueList("ReloadWeaponName", m_dReloadWeaponNames);
}

void TWeaponComponentAmmoSource::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // STUB: SHH 0x10ee76b0
{
	// Pending ammo delivery to a bumped character and their weapon.



































}

bool TWeaponComponentAmmoSource::ShouldReloadWeapon(IWeapon* pWeapon) // STUB: SHH 0x10ee7850
{
	// Pending the reload name and weapon state checks.
	return false;















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee7f10 ??_ETWeaponComponentSHVInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee8070 ??_ETWeaponComponentAmmoSource@@UAEPAXI@Z
