#include "RenderAPI.h"
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "GO.h"
#include "WpnComShoot.h"
#include "TXMLPropertyFormatter.hpp"
#include "GOTypes.h"
#include "IFXHandleManager.h"
#include "ILightProjector.h"
#include "IFXGroup.h"
#include "ICharacter.h"
#include "AI.h"
#include "../AIAttributes.h"
#include "IProjectileManager.h"
#include "TWeaponProjectile.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#undef GetObject
#include "StdAssert.h"
#include "StdMathMatrix.h"
#include "../../GMesh/GMAttachment.h"
#include "../../GMesh/GMMesh.h"





















// Starts with one second between shots and without a muzzle flash light or a rate read from XML.
TWeaponComponentShoot::TWeaponComponentShoot() // FUNCTION: SHH 0x10467280
	: m_FiringRate(1.0f), m_ElapsedSinceLastFire(0.0f), m_reticuleType(0), m_pLightMuzzleFlashForward(0), m_bInitialized(false), RoundsPerSec(0)
{
	SetType(WEAPON_COMPONENT_SHOOT);
}
// Releases the muzzle effects. Leaves the light for the muzzle flash in the level.
TWeaponComponentShoot::~TWeaponComponentShoot() // FUNCTION: SHH 0x104673e0
{
	for (unsigned int i = 0; i < m_pMuzzleFireFX.Length(); ++i)
	{
		IFXHandleManager::ReleaseHandle(m_pMuzzleFireFX.At(i), true);
	}
	m_pMuzzleFireFX.Reset();
}


// Fires one shot with sound, muzzle flash and shell casing; an upgraded weapon uses those of the upgrade. In
// the use state, actionData is an accuracy factor (float), otherwise the fire group to use (int, 0 for any).
// The accuracy depends on the distance to the target. Returns false if the weapon can't fire now.
bool TWeaponComponentShoot::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10467530
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_SHOOT:
		{
			if (GetOwner()->m_currentState != WEAPONSTATE_READY && GetOwner()->m_currentState != WEAPONSTATE_USE)
				return false;

			float fAccuracyMod = 1.0f;
			if (GetOwner()->m_currentState != WEAPONSTATE_USE)
			{
				int fireGroup = 0;
				if (actionData)
					fireGroup = *static_cast<int*>(actionData);
				if (fireGroup && fireGroup != m_FireGroup)
					return false;

				SetInUse(true);
				GetOwner()->ChangeState(WEAPONSTATE_BUSY);
				if (!GetOwner()->Weapon_FireReady(m_FireGroup, 1))
					return false;
			}
			else
			{
				if (actionData)
					fAccuracyMod = *static_cast<float*>(actionData);
			}

			TAmmoFireInfo ammoInfo;
			ammoInfo.m_ammoID = m_AmmoUsedID;
			ammoInfo.m_ammoUsed = static_cast<int>(m_AmmoPerShot);

			ICharacter* pChar = GetOwner()->CharacterOwner();
			IObject* pTarget = TGO::GetObject(pChar->pScriptData->m_pTargetFinder->GetTarget(), false);
			ICharacter* pTargetChar = rtti_cast<ICharacter>(pTarget);
			TVector targetPos;
			if (pTargetChar)
				targetPos = pTargetChar->GetAimAtPosition();
			else
				targetPos = pTarget ? pTarget->Mtx_GetPosition() : pChar->Mtx_GetPosition();

			TVector vDiff = targetPos - pChar->Mtx_GetPosition();
			float fDistSq = vDiff.LengthSquared();
			int iRangeIndex = 0;
			bool bFound = false;
			for (; iRangeIndex < m_ShootRangeInformation.Length(); ++iRangeIndex)
			{
				if (m_ShootRangeInformation[iRangeIndex].m_RangeLimit * m_ShootRangeInformation[iRangeIndex].m_RangeLimit > fDistSq)
				{
					bFound = true;
					break;
				}
			}

			if (iRangeIndex >= 0 && iRangeIndex < m_ShootRangeInformation.Length())
			{
				ammoInfo.m_accuracy = m_ShootRangeInformation[iRangeIndex].m_AccuracyInRange * GetOwner()->m_accuracyMod.GetCur() * fAccuracyMod * pChar->GetAI()->GetAttributes()->Get_Accuracy();
			}
			else
			{
				ammoInfo.m_accuracy = pChar->GetAI()->GetAttributes()->Get_Accuracy();
			}

			pChar->SetAccuracy(ammoInfo.m_accuracy);

			if (!m_RumbleFire.IsEmpty() && pChar->inputId >= 0 && !pChar->IsAIControlled())
				pChar->Rumble(*m_RumbleFire, 0.0f, 0.0f, 0.0f, false, 0, 0.0f);

			GetOwner()->BeginAction(WEAPON_ACTION_FIREAMMO, &ammoInfo);

			if (GetOwner()->m_bIsUpgraded)
			{
				IWeapon* pUpgrade = rtti_cast<IWeapon>(GetOwner()->m_pUpgrade);
				if (pUpgrade)
				{
					TWeaponComponentShoot* pUpgradeShoot = rtti_cast<TWeaponComponentShoot>(pUpgrade->GetComponent(TWeaponComponentShoot::XML_GetName()));
					if (pUpgradeShoot)
					{
						if (pUpgradeShoot->m_SoundFire.IsValid())
						{
							int ownerID = GetOwner()->GetID();
							pUpgradeShoot->m_SoundFire.LinkToObject(ownerID);
							pUpgradeShoot->m_SoundFire.Play();
						}
						if (!pUpgradeShoot->m_pMuzzleFireFX.IsEmpty())
							pUpgradeShoot->m_pMuzzleFireFX[0]->ProcEvent(TFXEvent(PEM_TRIGGER));
						if (TGO::GetPlayer()->GetID() == GetOwner()->GetOwnerID() && pUpgradeShoot->m_pLightMuzzleFlashForward)
							pUpgradeShoot->m_pLightMuzzleFlashForward->Trigger();
						pUpgradeShoot->m_shellCasingFX.Trigger(GetOwner());
					}
				}
			}
			else
			{
				if (m_SoundFire.IsValid())
					m_SoundFire.Play();
				if (!m_pMuzzleFireFX.IsEmpty())
					m_pMuzzleFireFX[0]->ProcEvent(TFXEvent(PEM_TRIGGER));
				if (TGO::GetPlayer()->GetID() == GetOwner()->GetOwnerID() && m_pLightMuzzleFlashForward)
					m_pLightMuzzleFlashForward->Trigger();
				m_shellCasingFX.Trigger(GetOwner());
			}

			m_ElapsedSinceLastFire = 0.0f;
			GetOwner()->EndAction(WEAPON_ACTION_FIREAMMO);
			return true;
		}
	}
	return true;
}
































































// Ends the shot and makes the weapon ready again if this component was in use. Always returns true.
bool TWeaponComponentShoot::EndAction(const int actionFinished) // FUNCTION: SHH 0x10467f00
{
	switch (actionFinished)
	{
	case WEAPON_ACTION_SHOOT:
		if (GetInUse())
		{
			SetInUse(false);
			GetOwner()->ChangeState(WEAPONSTATE_READY);
		}
		return true;
	default:
		return true;
	}
}


// Does nothing when the weapon bumps into something.
void TWeaponComponentShoot::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10467f60
{
}

// Returns true for the shoot action, if actionData is null or names this component's fire group.
bool TWeaponComponentShoot::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10467f70
{
	if (actionToFulfill == WEAPON_ACTION_SHOOT)
	{
		if (actionData)
		{
			const int fireGroup = *static_cast<const int*>(actionData);
			if (fireGroup == m_FireGroup)
				return true;
			else
				return false;
		}
		return true;
	}
	return false;
}


// Creates a white light at the muzzle that flashes once per trigger. The Uzi and the Scorpion get none. Always
// returns true.
bool TWeaponComponentShoot::Init(IWeapon* owner) // FUNCTION: SHH 0x10467fb0
{
	TWeaponComponentBase::Init(owner);

	if (StrCmp(*GetOwner()->m_name, "Uzi") && StrCmp(*GetOwner()->m_name, "Scorpion"))
	{
		m_pLightMuzzleFlashForward = static_cast<ILightProjector*>(TGO::Object_Spawn(ILightProjector::GetClassScriptDef(), 0, m4Identity));
		TLightProjector* pProps = m_pLightMuzzleFlashForward->GetProperties();
		pProps->m_nType = 0;
		pProps->m_nAttenuation = 1;
		pProps->m_bIsShadowCaster = false;
		pProps->m_rgbColor = TRGB(1.0f, 1.0f, 1.0f);
		pProps->m_fFOV = 160.0f;
		pProps->m_fNearDistance = 1.0f;
		pProps->m_fFarDistance = 600.0f;
		pProps->m_fProjectionDepthBias = 0.03f;
		pProps->m_bUseCustomTexture = false;
		pProps->m_offset = TVector(0.0f, 0.0f, 40.0f);
		pProps->m_pAttachedTo = GetOwner();
		pProps->m_attachmentPointName = TString("att_fxgunmuzzle");
		pProps->m_bRandomFlicker = false;
		pProps->m_bFlashOnce = true;
	}
	else
	{
		m_pLightMuzzleFlashForward = 0;
	}
	return true;
}












































// Attaches the muzzle effect to the gun, prepares the shell casings and loads the firing sound. Only the first
// call does anything.
void TWeaponComponentShoot::InitInLevel() // FUNCTION: SHH 0x10468230
{
	if (m_bInitialized)
		return;

	if (!m_muzzleFireFXName.IsEmpty())
	{
		TFXHandle* pMuzzleFX = IFXHandleManager::SpawnHandle(m_muzzleFireFXName, GetOwner());
		if (pMuzzleFX)
		{
			pMuzzleFX->GetFXGroup()->Attach_Attachment(GetOwner()->GetID(), TIDStringLiteral("att_fxgunmuzzle"));
			m_pMuzzleFireFX.Add(pMuzzleFX);
		}
	}

	m_shellCasingFX.Init(GetOwner());

	if (m_SoundFire.Init(GetOwner()->GetScriptDef(), m_SoundFireFile))
	{
		int ownerID = GetOwner()->GetID();
		m_SoundFire.LinkToObject(ownerID);
		m_SoundFire.Set3D(true);
	}

	m_bInitialized = true;
}






























// Answers questions about accuracy, ammo per shot, range, muzzle velocity, ranking, reticule and readiness to
// fire. Fills in range and muzzle velocity but returns false for them. For a target beyond the last range
// entry, the accuracy answer reads past the end of the list.
bool TWeaponComponentShoot::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x104683f0
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_ACCURACY:
		if (questionData)
		{
			TWeaponAccuracyQuestionInfo* accuracyInfo = static_cast<TWeaponAccuracyQuestionInfo*>(questionData);
			if (accuracyInfo->group == GetFireGroup() && accuracyInfo->mode == 1)
			{
				int iRangeInc;
				for (iRangeInc = 0; iRangeInc < m_ShootRangeInformation.Length(); iRangeInc++)
				{
					if (accuracyInfo->distance < m_ShootRangeInformation[iRangeInc].m_RangeLimit)
						break;
				}
				ICharacter* pOwner = GetOwner()->CharacterOwner();
				accuracyInfo->accuracy = m_ShootRangeInformation[iRangeInc].m_AccuracyInRange * accuracyInfo->accuracy * pOwner->GetAI()->GetAttributes()->Get_Accuracy();
				return true;
			}
		}
		break;
	case WEAPON_QUESTION_AMMOPERSHOT:
		if (questionData)
		{
			int* ammoPerShot = static_cast<int*>(questionData);
			*ammoPerShot = static_cast<int>(m_AmmoPerShot);
			return true;
		}
		break;
	case WEAPON_QUESTION_MAXRANGE:
		if (questionData)
		{
			TWeaponMaxRangeQuestionInfo* rangeInfo = static_cast<TWeaponMaxRangeQuestionInfo*>(questionData);
			if (rangeInfo->fireGroup == GetFireGroup())
			{
				if (m_ShootRangeInformation.IsEmpty())
					rangeInfo->m_out_max_range = 0.0f;
				else
					rangeInfo->m_out_max_range = m_ShootRangeInformation.At(m_ShootRangeInformation.Length() - 1).m_RangeLimit;
			}
		}
		break;
	case WEAPON_QUESTION_MUZZLEVELOCITY:
		if (questionData)
		{
			TWeaponMuzzleVelocityQuestionInfo* muzzleInfo = static_cast<TWeaponMuzzleVelocityQuestionInfo*>(questionData);
			if (muzzleInfo->fireGroup == GetFireGroup())
			{
				TWeaponProjectileTemplate* pTemplate = static_cast<TWeaponProjectileTemplate*>(TProjectileManager::GetInstance()->GetTemplate(m_AmmoUsedID));

				ASSERT(pTemplate);
				muzzleInfo->m_out_velocity = pTemplate->m_MuzzleVelocity;
			}
		}
		break;
	case WEAPON_QUESTION_RANK_RANGED:
		if (questionData)
		{
			int* rangedRank = static_cast<int*>(questionData);
			if (rangedRank)
			{
				if (*rangedRank < m_Ranking)
				{
					*rangedRank = m_Ranking;
				}
				return true;
			}
		}
		break;
	case WEAPON_QUESTION_READYTOFIRE:
		if (questionData)
		{
			TWeaponFireQuestionInfo* fireInfo = static_cast<TWeaponFireQuestionInfo*>(questionData);
			if (fireInfo->fireGroup)
			{
				if (fireInfo->fireGroup != m_FireGroup)
				{
					return false;
				}
			}
			if (fireInfo->fireMode)
			{
				if (fireInfo->fireMode != 1)
				{
					return false;
				}
			}
		}
		if (!GetOwner()->Weapon_HasAmmo())
			return false;
		if (m_ElapsedSinceLastFire > m_FiringRate)
			return true;
		else
			return false;
	case WEAPON_QUESTION_RANGED:
		return true;
	case WEAPON_QUESTION_RETICULETYPE:
		{
			TWeaponReticuleTypeQuestionInfo* info = static_cast<TWeaponReticuleTypeQuestionInfo*>(questionData);
			info->m_out_reticuleType = m_reticuleType;
			return true;
		}
	case WEAPON_QUESTION_ISFIRING:
		if (m_ElapsedSinceLastFire < m_FiringRate)
			return true;
		else
			return false;

	}
	return false;
}








// Has nothing to reset, and returns true.
bool TWeaponComponentShoot::ReInitialize() // FUNCTION: SHH 0x10468780
{
	return true;
}
// Has nothing to save or load, and returns true.
bool TWeaponComponentShoot::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10468790
{
	return true;
}

// Counts the time since the last shot, which limits how fast the weapon can fire.
void TWeaponComponentShoot::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104687a0
{
	m_ElapsedSinceLastFire += params.elapsed;
}





// Ignores the state that the weapon enters.
void TWeaponComponentShoot::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x104687d0
{
}

// Has no effect: only looks up the weapon while the component is in use.
void TWeaponComponentShoot::WeaponStateExiting() // FUNCTION: SHH 0x104687e0
{
	bool bInUse = GetInUse();
	if (bInUse == true)
	{
		// NOTE: The original reads the owner without acting on it.
		IWeapon* pOwner = GetOwner(); // RULE-EXCEPTION: R17, the PC routine reads the owner and returns.
	}
}
void TWeaponComponentShoot::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10468810
{
	TString muzzleFX;
	f.XML_Attr("MuzzleFX", muzzleFX);
	IFXHandleManager::PreCacheEffect(TIDString(muzzleFX));
}







// Transfers the shooting settings to or from XML: fire group, rate, ammo, accuracy by range, effects, sounds,
// reticule, rumble and ranking. The file gives the rate in shots per second; reading turns it into the seconds
// between shots.
void TWeaponComponentShoot::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104688b0
{
	f.XML_Attr("FireGroup", m_FireGroup);
	f.XML_Attr("FiringRate", RoundsPerSec);

	if (f.XML_IsReading())
	{
		if (RoundsPerSec > 0)
		{
			m_FiringRate = 1.0 / (float)RoundsPerSec;
		}
		else
		{
			ASSERTMSG(FALSE, "No Firing Rate Specified in the shoot component");
		}
	}

	f.XML_Attr("AmmoIDUsed", m_AmmoUsedID);
	f.XML_Attr("AmmoPerShot", m_AmmoPerShot);
	f.XML_ElementList("ShootRangeInfo", m_ShootRangeInformation, 0x7fffffff);
	f.XML_Attr("MuzzleFX", m_muzzleFireFXName);
	f.XML_Attr("ShellCasingFX", m_shellCasingFX.m_shellCasingFXId);
	f.XML_Attr("FireSound", m_SoundFireFile);
	f.XML_Attr("FireNoAmmo", m_SoundNoAmmoFile);
	f.XML_Attr("ReticuleType", m_reticuleType);
	f.XML_Attr("Rumble", m_RumbleFire);
	f.XML_Attr("Ranking", m_Ranking);
}


// Transfers one range entry to or from XML: how far it reaches, the accuracy within it and the "to hit" speed.
void TShootRangeInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10468ab0
{
	f.XML_Attr("RangeLimit", m_RangeLimit);
	f.XML_Attr("AccuracyInRange", m_AccuracyInRange);
	f.XML_Attr("ToHitSpeed", m_ToHitSpeed);
}
// Sets which effect to show for ejected shell casings and the attachment point where it appears.
void TShellCasingsFX::Setup(const TIDString& shellCasingFXId, const TIDString& shellCasingAttachmentId) // FUNCTION: SHH 0x10468b00
{
	m_shellCasingFXId = shellCasingFXId;
	m_shellCasingAttachmentId = shellCasingAttachmentId;
}
// Loads the shell casing effect, if one is set. It appears at the weapon's origin, as no point is ever named.
void TShellCasingsFX::Init(IObject* owner) // FUNCTION: SHH 0x10468b30
{
	if (!m_shellCasingFXId.IsEmpty())
	{
		if (IFXHandleManager::PreCacheEffect(m_shellCasingFXId))
			m_shellCasingAttachmentPoint = owner->Attachment_Get(m_shellCasingAttachmentId, true);
	}
}
// Shows the shell casing effect at its attachment point, or at the weapon's origin if there is none.
void TShellCasingsFX::Trigger(const IObject* owner) // FUNCTION: SHH 0x10468ba0
{
	if (!m_shellCasingFXId.IsEmpty())
	{
		TFXHandle* pFX = IFXHandleManager::SpawnTransientEffect(m_shellCasingFXId);
		if (pFX)
		{
			TMatrix4 world(owner->Mtx_GetWorld());
			if (m_shellCasingAttachmentPoint)
				world = m_shellCasingAttachmentPoint->GetWorld();
			pFX->SetPosition(world);
			pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
		}
	}
}




struct TFXHandle;
struct TShootRangeInformation;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10469520 ??0?$TArray@PAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x104695a0 ?Reset@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x104699b0 ?At@?$TArray@PAUTFXHandle@@@@QAEAAPAUTFXHandle@@H@Z




// FUNCTION: SHH 0x104694a0 ??0?$TArray@UTShootRangeInformation@@@@QAE@XZ

// FUNCTION: SHH 0x104698c0 ?At@?$TArray@UTShootRangeInformation@@@@QAEAAUTShootRangeInformation@@H@Z

// FUNCTION: SHH 0x10469e80 ?SetLength@?$TArray@UTShootRangeInformation@@@@QAEXHABUTShootRangeInformation@@@Z

// FUNCTION: SHH 0x10469aa0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z

// FUNCTION: SHH 0x10469be0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z

// FUNCTION: SHH 0x10469cb0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z


#include "StdRtti.h"

// FUNCTION: SHH 0x10469650 ??$rtti_cast@UTWeaponComponentShoot@@@@YAPAUTWeaponComponentShoot@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x104696c0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
#include "XMLDataLoader.hpp"

