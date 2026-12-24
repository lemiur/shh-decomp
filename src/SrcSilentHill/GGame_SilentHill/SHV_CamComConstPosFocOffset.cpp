#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComConstPosFocOffset.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"


// Starts with one second of smoothing for both changes, gun drawn and gun put away.
TCamComConstPosFocOffset::TCamComConstPosFocOffset() : m_smoothTimeGunOut(1.0f), m_smoothTimeGunAway(1.0f) // FUNCTION: SHH 0x10d228c0
{
}
// Nothing to release beyond the members.
TCamComConstPosFocOffset::~TCamComConstPosFocOffset() // FUNCTION: SHH 0x10d22900
{
}
// Reads or writes the camera offsets with and without a gun in hand, and the smoothing time for each change.
void TCamComConstPosFocOffset::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d22920
{
	f.XML_Element("CamRelOffsetGun", m_camRelOffsetGun, 0, "id");
	f.XML_Element("CamRelOffsetNoGun", m_camRelOffsetNoGun, 0, "id");
	f.XML_Attr("SmoothTimeGunOut", m_smoothTimeGunOut);
	f.XML_Attr("SmoothTimeGunAway", m_smoothTimeGunAway);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Returns true if the player holds a weapon that can shoot.
bool TCamComConstPosFocOffset::IsGunOut() // FUNCTION: SHH 0x10d22990
{
	bool bGunOut = false;
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer && pPlayer->Inventory())
	{
		IPickup* pItem = pPlayer->Inventory()->HeldItem();
		if (pItem)
		{
			IWeapon* pWeapon = rtti_cast<IWeapon>(pItem);
			if (pWeapon && pWeapon->Weapon_HasRangedComponent())
				bGunOut = true;
		}
	}




	return bGunOut;
}
void TCamComConstPosFocOffset::Trigger() // FUNCTION: SHH 0x10d22a30
{
	m_camRelOffsetVel.Zero();
	m_curCamRelOffset = IsGunOut() ? m_camRelOffsetGun : m_camRelOffsetNoGun;

}
// Shifts camera and focus together by the current offset, which glides over when a gun is drawn or put away.
void TCamComConstPosFocOffset::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d22ac0
{
	bool bGunOut = IsGunOut();
	m_curCamRelOffset = Smooth(m_curCamRelOffset, bGunOut ? m_camRelOffsetGun : m_camRelOffsetNoGun, m_camRelOffsetVel, bGunOut ? m_smoothTimeGunOut : m_smoothTimeGunAway, modified.m_elapsed);
	TVector vFwd = modified.m_foc - modified.m_pos;
	vFwd.Normalize();
	TVector vRight = vFwd % TVector::UNITY;
	TVector vUp(TVector::UNITY);
	TMatrix3 camMtx(vRight, vUp, vFwd);
	TVector vWorldOffset;
	Matrix3Transform(&vWorldOffset, &camMtx, &m_curCamRelOffset);
	modified.m_pos += vWorldOffset;
	modified.m_foc += vWorldOffset;
}
void TCamComConstPosFocOffset::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d22cc0
{
	dStrings.Add(TColorString(g_colorCyan, "    << CONSTPOSFOCOFFSET >>"));
	dStrings.Add(TColorString(g_colorWhite, TString("      Camera-relative offset (gun): <%.3f %.3f %.3f>", m_camRelOffsetGun.x, m_camRelOffsetGun.y, m_camRelOffsetGun.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      Camera-relative offset (no gun): <%.3f %.3f %.3f>", m_camRelOffsetNoGun.x, m_camRelOffsetNoGun.y, m_camRelOffsetNoGun.z)));
}// FUNCTION: SHH 0x10d233a0 ??_GTCamComConstPosFocOffset@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d22f50 static ValidateName
