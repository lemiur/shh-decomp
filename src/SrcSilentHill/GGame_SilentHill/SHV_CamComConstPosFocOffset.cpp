#include <TXMLPropertyFormatter.h>
// include: c:\slayer\PC\Slayer\standard
#include "SHV_CamComConstPosFocOffset.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include <limits.h>
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "../../SrcCore/GCore/GObjects/CharacterInventory.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"



TCamComConstPosFocOffset::TCamComConstPosFocOffset() : m_smoothTimeGunOut(1.0f), m_smoothTimeGunAway(1.0f) // FUNCTION: SHH 0x10d228c0
{
}

TCamComConstPosFocOffset::~TCamComConstPosFocOffset() // FUNCTION: SHH 0x10d22900
{
}

void TCamComConstPosFocOffset::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d22920 // XML helper locals, stack layout or inline boundaries differ from retail.
{
	f.XML_Element("CamRelOffsetGun", m_camRelOffsetGun, 0, "id");
	f.XML_Element("CamRelOffsetNoGun", m_camRelOffsetNoGun, 0, "id");
	f.XML_Attr("SmoothTimeGunOut", m_smoothTimeGunOut);
	f.XML_Attr("SmoothTimeGunAway", m_smoothTimeGunAway);
}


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

// STUB: SHH 0x10d22ac0 ?ModifyCameraData@TCamComConstPosFocOffset@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.



















// STUB: SHH 0x10d22cc0 ?GetDebugStrings@TCamComConstPosFocOffset@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.










// FUNCTION: SHH 0x10d233a0 ??_GTCamComConstPosFocOffset@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d22f50 static ValidateName
