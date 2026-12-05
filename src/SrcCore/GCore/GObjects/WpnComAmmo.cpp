#include "WpnComAmmo.h"
#include "GO.h"
#include "ICharacter.h"
#include "IProjectileManager.h"
#include "TWeaponProjectile.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Standard/TXMLPropertyFormatter.h"

struct TWeaponFirePointQuestionInfo {
	TMatrix4 m_out_firePoint;
	TVector m_out_projectilePath;
	TVector m_out_projectileOffset;
};






































TWeaponComponentAmmo::TWeaponComponentAmmo() : m_projectileTemplateID(-1), m_CurrentAmmoInClip(0), m_AmmoPerClip(0), m_UnloadedAmmo(0), m_MaxUnloadedAmmo(0), m_AmmoToReload(0), m_LoseAmmoLeftInClipOnReload(false), m_debugDrawAmmo(false), m_stimulusGenTime(0.0f), m_pMuzzleAttachment(0) // FUNCTION: SHH 0x104563a0
{
}

TWeaponComponentAmmo::~TWeaponComponentAmmo() // FUNCTION: SHH 0x10456470
{
}

// void TWeaponComponentAmmo::GetFireFromPoint(TMatrix4& firePoint, TVector& projectilePath, TVector& projectileOffset) // STUB: SHH 0x104564e0 // Needs the retail control flow and member operations.
// {






















































































































// }




// bool TWeaponComponentAmmo::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x10456fd0 // Needs the retail control flow and member operations.
// {



























































































































































































































// }


bool TWeaponComponentAmmo::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10458110
{
	switch (actionToFinish)
	{
	case WEAPON_ACTION_RELOAD:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;

	case WEAPON_ACTION_FIREAMMO:
		if (GetInUse())
		{
			SetInUse(false);
		}
		return true;

	case WEAPON_ACTION_SETAMMO:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;

	case WEAPON_ACTION_DEBUG_CLIP_INFO:
		m_debugDrawAmmo = false;
		return true;
	}

	return true;
}


void TWeaponComponentAmmo::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10458210
{

}


bool TWeaponComponentAmmo::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10458220 // Verify generated code against retail.
{
	if (actionToFulfill == WEAPON_ACTION_RELOAD)
		return true;
	return false;

}


bool TWeaponComponentAmmo::Init(IWeapon* owner) // FUNCTION: SHH 0x10458240
{
	TWeaponComponentBase::Init(owner);
	m_CurrentAmmoInClip = m_AmmoPerClip;
	m_pMuzzleAttachment = GetOwner()->Attachment_Get(m_muzzleAttachmentPointName, true);
	return true;





}

void TWeaponComponentAmmo::InitInLevel() // FUNCTION: SHH 0x104582a0
{
}

bool TWeaponComponentAmmo::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x104582b0 // Needs inline ICharacter::GetUnlimitedAmmo() in ICharacter.h.
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_AMMOINCLIP:
		if (questionData)
		{
			int templateID = *static_cast<int*>(questionData);
			if (templateID != m_projectileTemplateID)
			{
				return false;
			}
		}
		if (m_CurrentAmmoInClip > 0)
			return true;
		else
			return false;

	case WEAPON_QUESTION_AMMOAMOUNT:
		if (questionData)
		{
			TWeaponAmmoQuestionInfo* info = static_cast<TWeaponAmmoQuestionInfo*>(questionData);
			info->m_out_clip_ammo = m_CurrentAmmoInClip;
			info->m_out_unloaded_ammo = m_UnloadedAmmo;
			return true;
		}
		return false;

	case WEAPON_QUESTION_AMMOMAXIMUMS:
		if (questionData)
		{
			TWeaponAmmoQuestionInfo* info = static_cast<TWeaponAmmoQuestionInfo*>(questionData);
			info->m_out_clip_ammo = m_AmmoPerClip;
			info->m_out_unloaded_ammo = m_MaxUnloadedAmmo;
			return true;
		}
		return false;

	case WEAPON_QUESTION_CANRELOAD:
		if (m_CurrentAmmoInClip < m_AmmoPerClip &&
			(m_UnloadedAmmo > 0 || (GetOwner()->CharacterOwner() && GetOwner()->CharacterOwner()->GetUnlimitedAmmo()) || TGO::GodMode()) &&
			GetOwner()->m_currentState == WEAPONSTATE_READY)
		{
			return true;
		}
		return false;

	case WEAPON_QUESTION_ACCURACY:
		if (questionData)
		{
			TWeaponAccuracyQuestionInfo* info = static_cast<TWeaponAccuracyQuestionInfo*>(questionData);
			TWeaponProjectileTemplate* pTemplate = static_cast<TWeaponProjectileTemplate*>(TProjectileManager::GetInstance()->GetTemplate(m_projectileTemplateID));
			if (pTemplate && pTemplate->m_SpreadEffect)
			{
				float accuracy = info->accuracy;
				float spread = 1.0 - accuracy;
				spread += pTemplate->m_MaxSpreadConeAngle;
				accuracy = 1.0 - spread;
				info->accuracy = accuracy;
			}
			return true;
		}
		break;

	case WEAPON_QUESTION_FIREPOINT:
		{
			TWeaponFirePointQuestionInfo* info = static_cast<TWeaponFirePointQuestionInfo*>(questionData);
			GetFireFromPoint(info->m_out_firePoint, info->m_out_projectilePath, info->m_out_projectileOffset);
			ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
			if (pPlayer->GetID() == GetOwner()->GetOwnerID())
			{
				TVector vec;
				vec = pPlayer->m_weaponTarget;
				info->m_out_projectilePath = vec - info->m_out_firePoint.rl;
			}
			return true;
		}
	}

	return false;
}

bool TWeaponComponentAmmo::ReInitialize() // FUNCTION: SHH 0x10458600
{
	return true;
}

bool TWeaponComponentAmmo::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10458610
{
	return true;

}

void TWeaponComponentAmmo::Tick(const TGTickParams& params) // STUB: SHH 0x10458620 // Needs inline TColor(uchar, uchar, uchar) in StdColor.h.
{
	if (m_debugDrawAmmo && IStandard->base.pIF->pDynamicParams->bDrawDebugWeapon && GetOwner()->GetOwnerID() == TGO::GetPlayer()->GetID())
	{
		TRndFont::DrawASCIIStringAbsolute(940.0f, 670.0f, *TString("%s - %i / %i", GetOwner()->GetName(), m_CurrentAmmoInClip, m_AmmoPerClip), TColor::White(), 0.75f, 0.75f, -1, -1);
	}
}





void TWeaponComponentAmmo::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10458780
{
}


void TWeaponComponentAmmo::WeaponStateExiting() // FUNCTION: SHH 0x10458790
{
}


void TWeaponComponentAmmo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104587a0
{
	f.XML_Attr("ProjectileName", ProjectileName);
	if (f.XML_IsReading())
	{
		m_projectileTemplateID = TProjectileManager::GetInstance()->GetTemplateId(ProjectileName);
		if (m_projectileTemplateID < 0)
		{
			Warning(WARNING_Scripting, TString("Weapon XML does not have a valid Projectile Name"));
		}
	}

	f.XML_Attr("AmmoPerClip", m_AmmoPerClip);
	f.XML_Attr("UnloadedAmmo", m_UnloadedAmmo);
	f.XML_Attr("MaxUnloadedAmmo", m_MaxUnloadedAmmo);
	f.XML_Attr("AmmoToReload", m_AmmoToReload);
	f.XML_Attr("LoseAmmoOnReload", m_LoseAmmoLeftInClipOnReload);
	f.XML_Attr("MuzzleAttachmentPointName", m_muzzleAttachmentPointName);
}
// STUB: SHH 0x10459430 ??0TProjectileInfo@@QAE@AAUTVector@@_N@Z // Needs the corresponding declaration, inline body or caller.
