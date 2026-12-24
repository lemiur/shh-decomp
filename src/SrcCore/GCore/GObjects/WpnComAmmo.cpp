#include "RenderAPI.h"
#include "WpnComAmmo.h"
#undef GetObject
#include "GO.h"
#include "ICharacter.h"
#include "IProjectileManager.h"
#include "TWeaponProjectile.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "TXMLPropertyFormatter.h"
#include "AIMgr.h"
#include "../AIStimulusMgr.h"
#include "../AITools.h"
#include "TargetFinder.h"
#include "CharScriptImplement.h"
#include "../../../Slayer/Standard/StdMathTrig.h"
struct TWeaponFirePointQuestionInfo {
	TMatrix4 m_out_firePoint;
	TVector m_out_projectilePath;
	TVector m_out_projectileOffset;
};

#include "../../../Slayer/Standard/StdMathPlane.h"
#include "CharacterInventory.h"
#include "../../GMesh/GMAttachment.h"




























// Starts with no rounds and no projectile type; the weapon's XML supplies the real values.
TWeaponComponentAmmo::TWeaponComponentAmmo() : m_projectileTemplateID(-1), m_CurrentAmmoInClip(0), m_AmmoPerClip(0), m_UnloadedAmmo(0), m_MaxUnloadedAmmo(0), m_AmmoToReload(0), m_LoseAmmoLeftInClipOnReload(false), m_debugDrawAmmo(false), m_stimulusGenTime(0.0f), m_pMuzzleAttachment(0) // FUNCTION: SHH 0x104563a0
{
}
// Nothing to release beyond the members.
TWeaponComponentAmmo::~TWeaponComponentAmmo() // FUNCTION: SHH 0x10456470
{
}







// Works out where a shot starts and which way it goes. The player's shots follow the global shoot-from mode, by
// default 10 units in front of the camera; others start at the muzzle, or at the weapon itself without one.
// firePoint is in world space and projectileOffset relative to the weapon. The path is in world space for the
// muzzle, but relative to the weapon for the camera modes.
void TWeaponComponentAmmo::GetFireFromPoint(TMatrix4& firePoint, TVector& projectilePath, TVector& projectileOffset) // FUNCTION: SHH 0x104564e0
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	eShootFromMode mode = IWeapon::GetShootFromMode();
	float modeParam = IWeapon::GetShootFromModeParam();
	if (pPlayer->GetID() != GetOwner()->GetOwnerID())
		mode = SHOOTFROM_GUN;
	switch (mode)
	{
	case SHOOTFROM_GUN:
		{
			const TGMAttachment* pFirePoint = 0;
			if (m_pMuzzleAttachment)
				pFirePoint = m_pMuzzleAttachment;
			if (pFirePoint)
			{
				firePoint = pFirePoint->GetOffset();
				projectilePath = pFirePoint->GetWorld().rz;
			}
			else
			{
				firePoint.Identity();
				projectilePath = GetOwner()->Mtx_GetWorld().rz;
			}
		}
		break;
	case SHOOTFROM_CAMERA:
		{
			TMatrix4 camMat(TGO::GetCamera()->Mtx_GetWorld());
			TMatrix4 pickupMat(pPlayer->Inventory()->HeldItem()->Mtx_GetWorld());
			pickupMat.Normalize();
			camMat.Normalize();
			TMatrix4 invPickupMat;
			Matrix4Inverse(&invPickupMat, &pickupMat);
			firePoint = camMat * invPickupMat;
			firePoint.rl += firePoint.rz * 10.0;
			projectilePath = firePoint.rz;
		}
		break;
	case SHOOTFROM_CAMERAPOSONCHARPLANE:
		{
			TMatrix4 camMat(TGO::GetCamera()->Mtx_GetWorld());
			TPlane charPlane(pPlayer->Mtx_GetWorld().rz, pPlayer->Mtx_GetPosition());
			TVector camOnPlane(0.0f, 0.0f, 0.0f);
			charPlane.PointOnPlane(camOnPlane, camMat.rl);
			camMat.rl = camOnPlane;
			TMatrix4 pickupMat(pPlayer->Inventory()->HeldItem()->Mtx_GetWorld());
			pickupMat.Normalize();
			camMat.Normalize();
			TMatrix4 invPickupMat;
			Matrix4Inverse(&invPickupMat, &pickupMat);
			firePoint = camMat * invPickupMat;
			projectilePath = firePoint.rz;
		}
		break;
	case SHOOTFROM_CHARPOSONCAMERAVEC:
		{
			TMatrix4 camMat(TGO::GetCamera()->Mtx_GetWorld());
			TVector camFwd = camMat.rz;
			TVector toplayer = pPlayer->Mtx_GetPosition() - camMat.rl;
			TVector projectedPos = camMat.rl + camMat.rz * (toplayer ^ camFwd);
			camMat.rl = projectedPos;
			TMatrix4 pickupMat(pPlayer->Inventory()->HeldItem()->Mtx_GetWorld());
			pickupMat.Normalize();
			camMat.Normalize();
			TMatrix4 invPickupMat;
			Matrix4Inverse(&invPickupMat, &pickupMat);
			firePoint = camMat * invPickupMat;
			projectilePath = firePoint.rz;
		}
		break;
	case SHOOTFROM_INFRONTOFCAMERA:
		{
			TMatrix4 camMat(TGO::GetCamera()->Mtx_GetWorld());
			TMatrix4 pickupMat(pPlayer->Inventory()->HeldItem()->Mtx_GetWorld());
			pickupMat.Normalize();
			camMat.Normalize();
			camMat.rl += camMat.rz * modeParam;
			TMatrix4 invPickupMat;
			Matrix4Inverse(&invPickupMat, &pickupMat);
			firePoint = camMat * invPickupMat;
			projectilePath = firePoint.rz;
		}
		break;
	default:
		ASSERT(FALSE);
		break;
	}
	projectileOffset = firePoint.rl;
	TProjectileManager::GetOrigin(&firePoint, GetOwner(), TProjectileInfo(projectileOffset.x, projectileOffset.y, projectileOffset.z, 0));
}



















// }

// Adds or sets rounds, reloads, or fires a projectile at the owner's aim point. Firing alerts the AI to the
// sound, at most every half second. Returns false with too few rounds to fire, none left to reload (the weapon
// is still busy until EndAction()), or if it is not ready for a reload or a new ammo count.
bool TWeaponComponentAmmo::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10456fd0
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_ADDAMMO:
		{
			int ammoToAdd = 0;
			if (actionData)
				ammoToAdd = *static_cast<int*>(actionData);
			if (ammoToAdd > 0)
				m_UnloadedAmmo = MMin(m_UnloadedAmmo + ammoToAdd, m_MaxUnloadedAmmo);
			return true;
		}

	case WEAPON_ACTION_RELOAD:
		{
			bool unlimited = false;
			if (actionData)
				unlimited = *static_cast<bool*>(actionData);
			unlimited = unlimited || TGO::GodMode();
			if (GetOwner()->m_currentState != WEAPONSTATE_READY)
			{
				Log(TString("Weapon wasn't ready"));
				return false;
			}
			SetInUse(true);
			GetOwner()->ChangeState(WEAPONSTATE_BUSY);
			if (GetOwner()->CharacterOwner())
				unlimited |= GetOwner()->CharacterOwner()->GetUnlimitedAmmo();
			if (m_UnloadedAmmo == 0 && !unlimited)
				return false;
			int ammoToReload = m_AmmoToReload;
			if (m_CurrentAmmoInClip + ammoToReload > m_AmmoPerClip)
				ammoToReload = m_AmmoPerClip - m_CurrentAmmoInClip;
			if (m_UnloadedAmmo >= ammoToReload || unlimited)
			{
				m_CurrentAmmoInClip += ammoToReload;
				if (!unlimited)
					m_UnloadedAmmo -= ammoToReload;
			}
			else
			{
				m_CurrentAmmoInClip += m_UnloadedAmmo;
				m_UnloadedAmmo = 0;
			}
			return true;
		}

	case WEAPON_ACTION_FIREAMMO:
		{
			int ammoUsed = 1;
			float currentAccuracy = 1.0f;
			if (actionData)
			{
				TAmmoFireInfo ammoInfo = *static_cast<TAmmoFireInfo*>(actionData);
				if (ammoInfo.m_ammoID != m_projectileTemplateID)
					return true;
				ammoUsed = ammoInfo.m_ammoUsed;
				currentAccuracy = ammoInfo.m_accuracy;
			}
			if (m_CurrentAmmoInClip <= 0 || m_CurrentAmmoInClip < ammoUsed)
			{
				Log(TString("Gun was out of ammo"));
				return false;
			}
			m_CurrentAmmoInClip -= ammoUsed;
			ICharacter* pOwner = GetOwner()->CharacterOwner();
			IObject* pTarget = TGO::GetObject(pOwner->pScriptData->m_pTargetFinder->GetTarget(), false);
			ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
			TMatrix4 firePoint;
			TVector projectilePath;
			TVector projectileOffset;
			GetFireFromPoint(firePoint, projectilePath, projectileOffset);
			if (pOwner)
			{
				ICharacter* pCharTarget = rtti_cast<ICharacter>(pTarget);
				TVector vec;
				vec = pOwner->m_weaponTarget;
				projectilePath = vec - firePoint.rl;
				float dist = projectilePath.Normalize();
				GetOwner()->ApplyAccuracy(projectilePath, currentAccuracy);
				if (currentAccuracy <= 0.0 && pTarget)
				{
					TVector x = TVector(0.0f, 1.0f, 0.0f) % projectilePath;
					x.Normalize();
					TVector y = projectilePath % projectilePath; // R36: original crosses projectilePath with itself
					if (TGO::Rand(1.0f) < 0.5)
						projectilePath += x * (TGO::Rand(1.0f) * 0.25 + 0.25);
					else
						projectilePath -= x * (TGO::Rand(1.0f) * 0.25 + 0.25);
					if (TGO::Rand(1.0f) < 0.5)
						projectilePath += y * (TGO::Rand(1.0f) * 0.25 + 0.25);
					else
						projectilePath -= y * (TGO::Rand(1.0f) * 0.25 + 0.25);
				}
			}
			if (TAITools::GetElapsedTime() - m_stimulusGenTime > 0.5)
			{
				TAIStimulusRecordCreateStruct soundStruct(STIMTYPE_WeaponFireSound, firePoint.rl, GetOwner()->GetID());
				soundStruct.m_hStimulusTarget = GetOwner()->GetID();
				soundStruct.m_hStimulusSource = GetOwner()->GetOwnerID();
				TAIMgr::GetStimulusMgr()->RegisterStimulus(soundStruct);
				ICharacter* pOwnerChar = TAITools::FastCharacterCast(soundStruct.m_hStimulusSource);
				if (pOwnerChar)
					soundStruct.m_vStimulusPos = pOwnerChar->Mtx_GetPosition();
				m_stimulusGenTime = TAITools::GetElapsedTime();
			}
			{
				TProjectileInfo origin(projectileOffset.x, projectileOffset.y, projectileOffset.z, 0);
				origin.m_pAttach = m_pMuzzleAttachment;
				TProjectileManager::GetInstance()->Spawn(
					m_projectileTemplateID,
					GetOwner(),
					origin,
					pTarget,
					TProjectileInfo(projectilePath, false),
					2,
					pOwner,
					0);
			}
			return true;
		}

	case WEAPON_ACTION_SETAMMO:
		{
			int ammoInClip = 0;
			int ammoUnloaded = 0;
			if (actionData)
			{
				TAmmoSetInfo ammoAmnt = *static_cast<TAmmoSetInfo*>(actionData);
				ammoInClip = ammoAmnt.m_clipAmount;
				ammoUnloaded = ammoAmnt.m_unloadedAmount;
			}
			if (GetOwner()->m_currentState != WEAPONSTATE_READY)
			{
				Log(TString("Weapon wasn't ready"));
				return false;
			}
			SetInUse(true);
			GetOwner()->ChangeState(WEAPONSTATE_BUSY);
			m_CurrentAmmoInClip = ammoInClip;
			m_UnloadedAmmo = ammoUnloaded;
			return true;
		}

	case WEAPON_ACTION_DEBUG_CLIP_INFO:
		m_debugDrawAmmo = true;
		return true;
	}

	return true;
}

// Ends an ammo action. After a reload or a new ammo count, the weapon is ready again. Always returns true.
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

// Does nothing; ammunition doesn't react to bumps.
void TWeaponComponentAmmo::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10458210
{

}

// Returns true only for reloading, whether or not there are rounds left to load.
bool TWeaponComponentAmmo::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10458220 // Verify generated code against retail.
{
	if (actionToFulfill == WEAPON_ACTION_RELOAD)
		return true;
	return false;

}

// Fills the clip and finds the muzzle attachment, or adds it if it is missing. Always returns true.
bool TWeaponComponentAmmo::Init(IWeapon* owner) // FUNCTION: SHH 0x10458240
{
	TWeaponComponentBase::Init(owner);
	m_CurrentAmmoInClip = m_AmmoPerClip;
	m_pMuzzleAttachment = GetOwner()->Attachment_Get(m_muzzleAttachmentPointName, true);
	return true;





}
// Does nothing; Init() has already filled the clip.
void TWeaponComponentAmmo::InitInLevel() // FUNCTION: SHH 0x104582a0
{
}
// Answers questions about ammo counts, reloading, accuracy and the fire point. Returns false for all others.
bool TWeaponComponentAmmo::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x104582b0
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
// Does nothing and returns true; the ammo counts stay as they are.
bool TWeaponComponentAmmo::ReInitialize() // FUNCTION: SHH 0x10458600
{
	return true;
}
// Always returns true and stores nothing; the ammo counts are not saved here.
bool TWeaponComponentAmmo::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10458610
{
	return true;

}
// Shows the rounds in the player's equipped weapon on screen if the drawweapon debug variable is on.
void TWeaponComponentAmmo::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10458620
{
	if (m_debugDrawAmmo && IStandard->base.pIF->pDynamicParams->bDrawDebugWeapon && GetOwner()->GetOwnerID() == TGO::GetPlayer()->GetID())
	{
		TRndFont::DebugText(940.0f, 670.0f, TString("%s - %i / %i", GetOwner()->GetName(), m_CurrentAmmoInClip, m_AmmoPerClip).GetBufPtr(), TColor::White(), 0.75f);
	}
}




// Does nothing; the ammo doesn't depend on the weapon's state.
void TWeaponComponentAmmo::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10458780
{
}

// Does nothing; leaving a state doesn't change the ammo.
void TWeaponComponentAmmo::WeaponStateExiting() // FUNCTION: SHH 0x10458790
{
}

// Reads or writes the projectile, ammo counts and muzzle name. LoseAmmoOnReload is loaded but never used.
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
