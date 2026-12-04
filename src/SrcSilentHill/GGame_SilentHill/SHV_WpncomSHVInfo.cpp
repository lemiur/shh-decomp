#include "SHV_WpncomSHVInfo.h"
#include "StdDynArray.hpp"
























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

void TWeaponComponentSHVInfo::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10ee6f80
{
	// Pending the XML attributes for the item's inventory and inspection settings.

















}

void TWeaponComponentSHVInfo::Tick(const TGTickParams& params) // STUB: SHH 0x10ee70c0
{
	// Pending the owner look-at and inspection state update.




}

bool TWeaponComponentSHVInfo::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x10ee7160
{
	// Pending dispatch of the inspection and head-tracking actions.
	return false;



















}

bool TWeaponComponentSHVInfo::EndAction(const int actionToFinish) // STUB: SHH 0x10ee7210
{
	// Pending cleanup of the inspection and head-tracking actions.
	return false;


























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

void TWeaponComponentAmmoSource::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10ee7660
{
	// Pending the reload weapon list XML field.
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
