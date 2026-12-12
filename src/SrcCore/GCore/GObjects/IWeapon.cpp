#include "StdDynArray.hpp"
#include "IWeapon.h"
#include "InstanceManager.h"
#include "WpnComShoot.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ICharacter.h"
#include "TWeaponManager.h"
#include "GO.h"
#include "WpnComAmmo.h"
#include "WpnComEquip.h"
#include "WpnComMelee.h"
#include "WpnComPack.h"
#include "WpnComPickup.h"
#include "WpnComShootAuto.h"
#include "WpnComShootBurst.h"
#include "../WpnComOmniLight.h"
#include "WpnComAttach.h"
INSTANCE_IMPLEMENT(IWeapon, IPickup) // FUNCTION: SHH 0x10439770 // FUNCTION: SHH 0x10439780 // FUNCTION: SHH 0x10439790 // FUNCTION: SHH 0x104397a0 // FUNCTION: SHH 0x104397b0
#include "IFXHandleManager.h"
// GLOBAL: SHH 0x118e453c
eShootFromMode IWeapon::sm_shootFromMode = SHOOTFROM_CAMERA;
// GLOBAL: SHH 0x11a98118
float IWeapon::sm_shootFromModeParam;
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "CharacterInventory.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "BreakProperties.h"
#include "XMLDataLoader.hpp"
struct TWeaponComponentController
{
	TWeaponComponentBase* operator()(TXMLPropertyFormatter& f, const char* name) const;
}; static inline TEInterface* IEngine() { return IStandard->base.pIF; } struct TWeaponFirePointQuestionInfo { TWeaponFirePointQuestionInfo() : m_out_firePoint(true), m_out_projectilePath(0.0f, 0.0f, 0.0f), m_out_projectileOffset(0.0f, 0.0f, 0.0f) {} TMatrix4 m_out_firePoint; TVector m_out_projectilePath; TVector m_out_projectileOffset; };
#include "../../../SrcOptionalLibs/TSaxParser/TSaxParser.h"
#include "StdRTTI.h"
#include "WpnComCasing.h"
#include "WpnComHighlight.h"
#include "../WpnComAmmoPool.h"
#include "../TGCoreInterface.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.h"


TWeaponComponentBase* TWeaponComponentController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10438270
{
	if (StrICmp(name, "WeaponComponentBase") == 0) { TWeaponComponentBase* p = new TWeaponComponentBase(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Melee") == 0) { TWeaponComponentMelee* p = new TWeaponComponentMelee(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Equip") == 0) { TWeaponComponentEquip* p = new TWeaponComponentEquip(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Pickup") == 0) { TWeaponComponentPickup* p = new TWeaponComponentPickup(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Pack") == 0) { TWeaponComponentPack* p = new TWeaponComponentPack(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Ammo") == 0) { TWeaponComponentAmmo* p = new TWeaponComponentAmmo(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AmmoPool") == 0) { TWeaponComponentAmmoPool* p = new TWeaponComponentAmmoPool(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Shoot") == 0) { TWeaponComponentShoot* p = new TWeaponComponentShoot(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ShootBurst") == 0) { TWeaponComponentShootBurst* p = new TWeaponComponentShootBurst(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ShootAuto") == 0) { TWeaponComponentShootAuto* p = new TWeaponComponentShootAuto(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "OmniLight") == 0) { TWeaponComponentOmniLight* p = new TWeaponComponentOmniLight(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Casing") == 0) { TWeaponComponentCasing* p = new TWeaponComponentCasing(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Attach") == 0) { TWeaponComponentAttach* p = new TWeaponComponentAttach(); p->XML_Serialize(f); return p; }
	if (StrICmp(name, "GlowSubMesh") == 0) { TWeaponComponentHighlight* p = new TWeaponComponentHighlight(); p->XML_Serialize(f); return p; }
	return TGCoreInterface::GetGCoreInterface()->ConstructCustomWeaponComponents(f, name);
}



TWeaponComponentBase* TWeaponComponentPrecacheController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10438a50
{
	if (StrICmp(name, "WeaponComponentBase") == 0) { TWeaponComponentBase* p = new TWeaponComponentBase(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Melee") == 0) { TWeaponComponentMelee* p = new TWeaponComponentMelee(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Equip") == 0) { TWeaponComponentEquip* p = new TWeaponComponentEquip(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Pickup") == 0) { TWeaponComponentPickup* p = new TWeaponComponentPickup(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Pack") == 0) { TWeaponComponentPack* p = new TWeaponComponentPack(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Ammo") == 0) { TWeaponComponentAmmo* p = new TWeaponComponentAmmo(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "AmmoPool") == 0) { TWeaponComponentAmmoPool* p = new TWeaponComponentAmmoPool(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Shoot") == 0) { TWeaponComponentShoot* p = new TWeaponComponentShoot(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "ShootBurst") == 0) { TWeaponComponentShootBurst* p = new TWeaponComponentShootBurst(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "ShootAuto") == 0) { TWeaponComponentShootAuto* p = new TWeaponComponentShootAuto(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "OmniLight") == 0) { TWeaponComponentOmniLight* p = new TWeaponComponentOmniLight(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Casing") == 0) { TWeaponComponentCasing* p = new TWeaponComponentCasing(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "Attach") == 0) { TWeaponComponentAttach* p = new TWeaponComponentAttach(); p->PreCache(f); delete p; return 0; }
	if (StrICmp(name, "GlowSubMesh") == 0) { TWeaponComponentHighlight* p = new TWeaponComponentHighlight(); p->PreCache(f); delete p; return 0; }
	return TGCoreInterface::GetGCoreInterface()->PrecacheCustomWeaponComponents(f, name);
}














































static const char* g_dInitPhysDesc[4] = { "Dynamic", "Fixed", "Keyframed", 0 };
// TWeaponComponentBase (home iweapon.h): the component base's own members, in IWeapon.obj.
TWeaponComponentBase::TWeaponComponentBase() // FUNCTION: SHH 0x10439640
	: m_type(0)
	, m_owner(0)
	, m_inUse(false)
{
}

TWeaponComponentBase::~TWeaponComponentBase() // FUNCTION: SHH 0x10439680
{
}

bool TWeaponComponentBase::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x104396a0
{
	return true;
}

bool TWeaponComponentBase::EndAction(const int actionToFinished) // FUNCTION: SHH 0x104396b0
{
	return true;
}

void TWeaponComponentBase::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104396c0
{
}

bool TWeaponComponentBase::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x104396d0
{
	return false;
}

bool TWeaponComponentBase::Init(IWeapon* owner) // FUNCTION: SHH 0x104396e0
{
	m_owner = owner;
	return true;
}

void TWeaponComponentBase::InitInLevel() // FUNCTION: SHH 0x10439700
{
}

bool TWeaponComponentBase::ReInitialize() // FUNCTION: SHH 0x10439710
{
	return true;
}

bool TWeaponComponentBase::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10439720
{
	return true;
}

void TWeaponComponentBase::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10439730
{
}

void TWeaponComponentBase::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x10439740
{
}

void TWeaponComponentBase::WeaponStateExiting() // FUNCTION: SHH 0x10439750
{
}

void TWeaponComponentBase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10439760
{
}

const char* TWeaponComponentBase::XML_GetInstName() const // FUNCTION: SHH 0x10440c00
{
	return "WeaponComponentBase";
}

void TWeaponComponentBase::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10440d40
{
}

bool TWeaponComponentBase::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10440d50
{
	return false;
}

// FUNCTION: SHH 0x10440d70 ??_GTWeaponComponentBase@@UAEPAXI@Z

IWeapon::IWeapon() // FUNCTION: SHH 0x104397f0 // The initializer list and inline smoother reset need byte comparison.
	: m_defaultFireGroup(0)
	, m_defaultFireMode(0)
	, m_EquipType(0)
	, m_ClaimedID(0)
	, m_breakFXHandle(0)
	, m_readyToBreak(false)
	, m_currentAnimElapsed(0.0f)
	, m_currentAnimLength(0.0f)
	, m_currentAnimTween(0.0f)
	, m_animTween(0.0f)
	, m_animCurrentlyPlaying(false)
	, m_animIsLooping(false)
	, m_animHasPlayed(false)
	, m_keepHeldWhenDead(false)
	, m_serializeWorldMatrix(false)
	, m_startingPhysics(WEAPON_KEYFRAMED)
	, m_bWpnPosUpdated(false)
	, m_WpnPos(true)
	, m_prevState(WEAPONSTATE_EXIST)
	, m_currentState(WEAPONSTATE_EXIST)
	, m_bHasRangedComponent(false)
	, m_bHasMeleeComponent(false)
	, m_bGlowDisabled(false)
{
	m_accuracyMod.SetSmoothTime(0.0f);
	m_accuracyMod.Reset(1.0f);
	m_AutoGenerateBounds = true;
	m_breakOffsetPos.Zero();
	m_ammoLastFrame = 0;
	m_physicsProps.m_options = 0;
}


IWeapon::~IWeapon() // STUB: SHH 0x10439b10 // code-exact (X360 _d names idx/count); frame 0x84 vs retail 0x80: ours reserves 4 more bytes above the first temporary (a declined At trial under the first loop; .At(i) there changes nothing) // /Ob1 probe: frame 0x84 vs retail 0x80; retail frame with a 16-store inline call first in the body (+16 IL charged before the first site) or one more inline site after the last one (one more later site)
{
	for (unsigned int i = 0; i < m_components.Length(); ++i)
	{
		delete m_components[i];
	}
	m_components.Reset();
	for (int idx = 0, count = m_animations.Length(); idx < count; ++idx)
	{
		if (m_animations[idx].m_animationHandle.IsPtrValid())
			IEngine()->Res()->Unlock(m_animations[idx].m_animationHandle.m_pResBase, false, false);
	}
}

IWeapon& IWeapon::operator=(IWeapon& srcWeapon) // STUB: SHH 0x10439da0 // R17 limit (owner ruling 2026-12-11): matched only with nine code-free statements (line 270) at X360 _d line 235; parked, since R17 allows one code-free statement per X360 code-less line // /Ob1 probe: frame 0xd4 vs retail 0xd8; retail frame with a 1-store inline call first in the body (+1 IL charged before the first site) or 1 more caller statements first in the body (+1 caller IL)
{
	m_name = srcWeapon.m_name;
	m_fileName = srcWeapon.m_fileName;
	m_EquipType = srcWeapon.m_EquipType;

	for (int i = 0; i < srcWeapon.m_components.Length(); ++i)
	{
		TWeaponComponentBase* componentToCopy = srcWeapon.m_components[i];
		TWeaponComponentBase* componentToCreate = 0;
		switch (componentToCopy->GetType())
		{
		case WEAPON_COMPONENT_AMMO:
			{
				TWeaponComponentAmmo* pComponent = (TWeaponComponentAmmo*)componentToCopy;
				componentToCreate = new TWeaponComponentAmmo(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_DROP:
			break;
		case WEAPON_COMPONENT_EQUIP:
			{
				TWeaponComponentEquip* pComponent = (TWeaponComponentEquip*)componentToCopy;
				componentToCreate = new TWeaponComponentEquip(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_MELEE:
			{
				TWeaponComponentMelee* pComponent = (TWeaponComponentMelee*)componentToCopy;
				componentToCreate = new TWeaponComponentMelee(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_PACK:
			{
				TWeaponComponentPack* pComponent = (TWeaponComponentPack*)componentToCopy;
				componentToCreate = new TWeaponComponentPack(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_PICKUP:
			{
				TWeaponComponentPickup* pComponent = (TWeaponComponentPickup*)componentToCopy;
				componentToCreate = new TWeaponComponentPickup(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_SCOPE:
			break;
		case WEAPON_COMPONENT_SHOOT:
			{
				TWeaponComponentShoot* pComponent = (TWeaponComponentShoot*)componentToCopy;
				componentToCreate = new TWeaponComponentShoot(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_SHOOTAUTO:
			{
				TWeaponComponentShootAuto* pComponent = (TWeaponComponentShootAuto*)componentToCopy;
				componentToCreate = new TWeaponComponentShootAuto(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_SHOOTBURST:
			{
				TWeaponComponentShootBurst* pComponent = (TWeaponComponentShootBurst*)componentToCopy;
				componentToCreate = new TWeaponComponentShootBurst(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_OMNILIGHT:
			{
				TWeaponComponentOmniLight* pComponent = (TWeaponComponentOmniLight*)componentToCopy;
				componentToCreate = new TWeaponComponentOmniLight(*pComponent);
			}
			break;
		case WEAPON_COMPONENT_ATTACH:
			{
				TWeaponComponentAttach* pComponent = (TWeaponComponentAttach*)componentToCopy;
				componentToCreate = new TWeaponComponentAttach(*pComponent);
			}
			break;
		default:
			Warning(WARNING_Programming, TString("Error Trying to copy a weapon component that doesn't exist in %s", *srcWeapon.m_fileName));
			break;
		}
		m_components.Add(componentToCreate);
	}
	return *this;
}
bool IWeapon::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1043a3a0 // Awaiting byte comparison for the component dispatch.
{
	bool bSucceeded = true;


	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (!m_components[i]->BeginAction(actionToFulfill, actionData))
			bSucceeded = false;
	}

	return bSucceeded;
}

void IWeapon::BeDropped() // FUNCTION: SHH 0x1043a420
{
	if (Disabled())
		return;
	if (m_keepHeldWhenDead)
		return;
	if (IStandard->base.pIF->pStaticParams->dumpData)
	{
		SetAttachment(0);
		SetAttachment2(0);
	}
	m_tieToSector = 0;
	m_cinematicAttachmentPoint = TIDString();
	m_fadePercent = 0.0f;
	m_bNoDamage = true;
	SetAttachment(0);
	SetAttachment2(0);
	m_bUseWearAttachment = false;
















	ASSERT(!Disabled());
	m_moveMode = 1;
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(false);
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		unsigned int numBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < numBodies; ++i)
			rigidBodies[i]->SetWorldTransform(Mtx_GetWorld());
		GetPhysics()->EnableAllCollision(true);
	}
	SetCollision(true, false, true, false);
	Sleep_Allow(true);
	if (!m_bDrop)
	{
		TGO::Object_Delete(this);
	}
	else
	{
		AddMotion(TVector(0.0f, 0.0f, 0.0f));
		m_moveMode = 0;
	}
	SetOwner(0);
	EndAction(WEAPON_ACTION_PICKUP);
	RemoveAllExclusions();
}




















void IWeapon::BeHeld(ICharacter* pCharacter, bool bShow) // FUNCTION: SHH 0x1043a740
{
	Sleep_Allow(false);
	m_fadePercent = 0.0f;
	UnGhost();
	m_bHoldPosition = false;


	ASSERT(!Disabled());
	SetCollision(false, false, true, false);
	m_attachInv.Identity();
	SetVelocity(TVector(0.0f, 0.0f, 0.0f));
	if (bShow)
		m_moveMode = 2;
	if (Owner() != pCharacter)
		BeOwned(pCharacter);
	BeginAction(WEAPON_ACTION_EQUIP, 0);
	if (m_pMesh)
		m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), TVector::ZERO);
	ReplicateObjectExclusions(pCharacter);
}





void IWeapon::BeOwned(ICharacter* pCharacter) // FUNCTION: SHH 0x1043a900
{
	ClearAttackData();

	SetOwner(pCharacter);
}

void IWeapon::BePickedUp(ICharacter* pCharacter) // FUNCTION: SHH 0x1043a930
{
	BeOwned(pCharacter);
	m_spinRotation.angle = 0.0f;
	Hier_SetParent(0);
	TArray<IInstancePtr<IObject> > dChildren;
	Hier_GetChildren(dChildren);
	for (int i = 0; i < dChildren.Length(); ++i)
		dChildren[i]->Hier_SetParent(0);
	if (pCharacter == TGO::GetPlayer() && m_pTriggerWhenPickedUp)
	{
		SendTrigger(m_pTriggerWhenPickedUp, false);
		if (m_bTriggerWhenPickedUpOnlyOnce)
			m_pTriggerWhenPickedUp = 0;
	}
	FadeUp(1.0f, 0);
	BeginAction(WEAPON_ACTION_PICKUP, 0);
	Weapon_ReloadAmmo(false);
	RemoveAllExclusions();
}






















int IWeapon::Break() // FUNCTION: SHH 0x1043ab00
{
	if (!m_readyToBreak)
	{
		m_readyToBreak = true;
		IPickup::Break();
		if (m_breakFXHandle)
		{
			m_breakFXHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
			TVector worldOffset = Mtx_GetWorld() * m_breakOffsetPos;
			TMatrix4 worldPos(Mtx_GetWorld());
			worldPos.rl = worldOffset;
			m_breakFXHandle->UpdatePosition(worldPos);
		}
		if (m_breakSound.IsValid())
			m_breakSound.Play();
		if (!m_destroyedWeapon.IsEmpty())
		{
			int weaponID = TWeaponManager::GetInstance()->GetWeaponID(*m_destroyedWeapon);
			ICharacter* pOwner = CharacterOwner();
			if (pOwner && pOwner->Inventory())
			{
				IWeapon* pWeapon = TWeaponManager::GetInstance()->GetWeaponClone(weaponID);
				pWeapon->Mtx_SetWorld(Mtx_GetWorld(), true);
				pWeapon->SetDroppable(true);
				pOwner->Inventory()->Equip(pWeapon, false, false);
			}
			return weaponID;
		}
	}
	return -1;
}











bool IWeapon::CanEquip() const // FUNCTION: SHH 0x1043ad90
{
	return true;
}

bool IWeapon::CanPack(ICharacter* pCharacter) const // FUNCTION: SHH 0x1043ada0
{
	return true;
}

void IWeapon::ChangeState(eWeaponStates newState) // FUNCTION: SHH 0x1043adb0
{


	if (newState == m_currentState)
		return;



	int unk1 = 0, unk2 = m_components.Length();
	for (; unk1 < unk2; ++unk1)
		m_components[unk1]->WeaponStateExiting();

	unk1 = 0;
	for (; unk1 < unk2; ++unk1)
		m_components[unk1]->WeaponStateEntering(newState);



	m_prevState = m_currentState;
	m_currentState = newState;
}






















bool IWeapon::DoesBallisticHitTarget(int targetID) // FUNCTION: SHH 0x1043ae90
{
	TVector dir = Mtx_GetWorld().rz;
	TWeaponMuzzleVelocityQuestionInfo info;
	TWeaponMaxRangeQuestionInfo range;
	info.fireGroup = m_defaultFireGroup;
	info.fireMode = m_defaultFireMode;
	range.fireGroup = m_defaultFireGroup;
	range.fireMode = m_defaultFireMode;
	for (int i = 0, count = m_components.Length(); i < count; ++i)
	{
		m_components[i]->Question(WEAPON_QUESTION_MUZZLEVELOCITY, &info);
		m_components[i]->Question(WEAPON_QUESTION_MAXRANGE, &range);
	}
	float dt = 0.0333f;
	float velocity = info.m_out_velocity;
	float maxRange = range.m_out_max_range;
	if (velocity == 0.0f)
	{
		velocity = 100000.0f;
		maxRange = 3000.0f;
	}
	float totalTime = maxRange / velocity;
	int numIter = (int)(totalTime / dt);
	if (numIter < 1)
		numIter = 1;
	TCollision coll;
	TArray<IObject*> ignoreList;
	ICharacter* pCharOwner = CharacterOwner();
	if (pCharOwner)
		ignoreList.Add((IObject*)pCharOwner->pCapsules);
	ignoreList.Add(Owner());
	TWeaponFirePointQuestionInfo fpinfo;
	for (int i = 0, count = m_components.Length(); i < count; ++i)
		m_components[i]->Question(WEAPON_QUESTION_FIREPOINT, &fpinfo);
	TVector startPos = fpinfo.m_out_firePoint.rl;
	TVector endPos = fpinfo.m_out_firePoint.rl;
	TVector vel = fpinfo.m_out_projectilePath.Normal() * velocity;
	IObject* pObjectHit = 0;
	for (int i = 0; i < numIter; ++i)
	{
		startPos = endPos;
		endPos = startPos + vel * dt;
		TCollision lineColl;
		if (TGO::TestCollision_LineTrace(lineColl, startPos, endPos, 0.0f, 0x451c, &pObjectHit, &ignoreList))
		{
			if (pObjectHit && pObjectHit->GetID() == targetID)
				return true;
		}
		vel += TVector(0.0f, -385.82678f, 0.0f) * dt;
	}
	return false;
}





bool IWeapon::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1043b790 // Awaiting byte comparison for the component dispatch.
{
	bool bSucceeded = true;


	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (!m_components[i]->EndAction(actionToFinish))
			bSucceeded = false;
	}

	return bSucceeded;
}

void IWeapon::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x1043b810
{
	BeginAction(WEAPON_ACTION_GLOW_OFF, 0);
	IMesh::Event_CineStart(pStrmCinMgr);
}

void IWeapon::Event_CineEnd() // FUNCTION: SHH 0x1043b840
{
	EndAction(WEAPON_ACTION_GLOW_OFF);
	IMesh::Event_CineEnd();
}

void IWeapon::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1043b870
{
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		m_components[i]->Event_Bump(params, output);
	}
	if (params.m_otherRep)
	{
		const IObject* pOther = params.m_otherRep->GetOwner();
		if (pOther && (pOther->m_timerGroup == 3 || pOther->m_timerGroup == 2))
			output.m_ignoreCollision = true;
		else
			output.m_ignoreCollision = false;
	}
}












void IWeapon::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x1043b920
{
	IPickup::Event_Die(params);
}

void IWeapon::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1043b940
{
	float damageTaken = params.m_pDamage->damage;
	if (params.m_pDamage->pObjectAttacker && params.m_pDamage->pObjectAttacker != this)
	{
		for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
		{
			m_components[i]->Question(WEAPON_QUESTION_MODIFYDAMAGE, &damageTaken);
		}
		if (damageTaken <= 0.0f)
		{
			params.m_healthAfter->current = params.m_healthBefore->current;
		}
		else
		{
			params.m_healthAfter->current += params.m_pDamage->damage - damageTaken;
		}
	}
	if (m_readyToBreak)
		IPickup::Event_TakeDamage(params);
	else
		params.m_bDestroyObject = false;
}





void IWeapon::FireEvent(int group, int mode, int style, const TVector& target) // FUNCTION: SHH 0x1043ba60
{
	IPickup::FireEvent(group, mode, style, target);
	switch (group)
	{
	case 0:
		switch (mode)
		{
		case 0:
			if (m_defaultFireMode == 1)
			{
				BeginAction(WEAPON_ACTION_SHOOT, &m_defaultFireGroup);
				EndAction(WEAPON_ACTION_SHOOT);
			}
			else if (m_defaultFireMode == 2)
			{
				BeginAction(WEAPON_ACTION_SHOOT_BURST, &m_defaultFireGroup);
			}
			else if (m_defaultFireMode == 3)
			{
				BeginAction(WEAPON_ACTION_SHOOT_AUTO, &m_defaultFireGroup);
				EndAction(WEAPON_ACTION_SHOOT_AUTO);
			}
			break;
		case 1:
			BeginAction(WEAPON_ACTION_SHOOT, &m_defaultFireGroup);
			EndAction(WEAPON_ACTION_SHOOT);
			break;
		case 2:
			BeginAction(WEAPON_ACTION_SHOOT_BURST, &m_defaultFireGroup);
			break;
		case 3:
			BeginAction(WEAPON_ACTION_SHOOT_AUTO, &m_defaultFireGroup);
			EndAction(WEAPON_ACTION_SHOOT_AUTO);
			break;
		}
		break;
	default:
		switch (mode)
		{
		case 0:
			if (HasActionAvailable(WEAPON_ACTION_SHOOT, &group))
			{
				BeginAction(WEAPON_ACTION_SHOOT, &group);
				EndAction(WEAPON_ACTION_SHOOT);
			}
			else if (HasActionAvailable(WEAPON_ACTION_SHOOT_BURST, &group))
			{
				BeginAction(WEAPON_ACTION_SHOOT_BURST, &group);
			}
			else if (HasActionAvailable(WEAPON_ACTION_SHOOT_AUTO, &group))
			{
				BeginAction(WEAPON_ACTION_SHOOT_AUTO, &group);
				EndAction(WEAPON_ACTION_SHOOT_AUTO);
			}
			break;
		case 1:
			BeginAction(WEAPON_ACTION_SHOOT, &group);
			EndAction(WEAPON_ACTION_SHOOT);
			break;
		case 2:
			BeginAction(WEAPON_ACTION_SHOOT_BURST, &group);
			break;
		case 3:
			BeginAction(WEAPON_ACTION_SHOOT_AUTO, &group);
			EndAction(WEAPON_ACTION_SHOOT_AUTO);
			break;
		}
		break;
	}
}















































eShootFromMode IWeapon::GetShootFromMode() // FUNCTION: SHH 0x1043bd40
{
	return sm_shootFromMode;
}

float IWeapon::GetShootFromModeParam() // FUNCTION: SHH 0x1043bd50
{
	return sm_shootFromModeParam;
}

int IWeapon::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1043bd60 // Awaiting byte comparison for the component count.
{
	int numAvailable = 0;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->HasActionAvailable(actionToFulfill, actionData))
			++numAvailable;
	}
	return numAvailable;
}


bool IWeapon::Init() // FUNCTION: SHH 0x1043bdf0
{
	Mem_PushCategory("Weapons", MEMORYGROUP_PROGRAMMING);
	TString path("gameinfo\\weapons\\%s", *m_fileName);
	TFileName file(path);
	file.SetExt(".xml");

	if (!TWeaponManager::GetInstance()->IsWeaponLoaded(m_fileName))
		Warning(WARNING_LevelDesign, TString("IWeapon %s is loading pickup %s, which is not registered with the pickup manager (not in \\engine\\gameinfo\\weapons\\_PickupLoadRules.xml).", *m_instanceName.ToString(), *m_fileName));

	if (!TXMLDataLoader::XML_Deserialize("Weapon", *this, file, true))
	{
		Warning(WARNING_Programming, TString("%s failed to load properly, Talk to Brandon", *m_fileName));
		Mem_PopCategory("Weapons");
		return false;
	}

	Mem_PushCategory("Mesh", MEMORYGROUP_CHARACTER_ART);
	bool bInitOkay = IPickup::Init();
	Mem_PopCategory("Mesh");
	if (!bInitOkay)
	{
		Mem_PopCategory("Weapons");
		return false;
	}

	if (!m_animations.IsEmpty())
	{
		for (int idx = 0, count = m_animations.Length(); idx < count; ++idx)
		{
			Mem_PushCategory("WeaponAnimation", MEMORYGROUP_SCRIPT_ANIMATION);
			IEngine()->Res()->GetResource(m_animations[idx].m_animationHandle, m_animations[idx].m_animationName, RESOURCETYPE_SKELETON_ANIM);
			IEngine()->Res()->Lock(m_animations[idx].m_animationHandle.m_pResBase, NULL);
			Mem_PopCategory("WeaponAnimation");

			if (!m_animations[idx].m_animationHandle.IsPtrValid())
				Warning(WARNING_Scripting, TString("Missing animation %s for Mesh %s.", *m_animations[idx].m_animationName.ToString(), m_pMesh->m_pModel->GetName()));
		}
	}

	m_useTickVelocities = false;
	bool fixedColl = false;
	bool dynamicColl = false;
	switch (m_startingPhysics)
	{
	case 0:
		dynamicColl = true;
		break;
	case 1:
		break;
	case 2:
		fixedColl = true;
		break;
	}

	if (GetPhysics())
	{
		GetPhysics()->EnableAllCollision(false);
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		unsigned int numRigidBodies = rigidBodies.Length();
		for (int i = 0; i < numRigidBodies; ++i)
		{
			if (!rigidBodies[i]->IsFixedOrKeyframed())
				rigidBodies[i]->SetMotionType(dynamicColl ? physics::TRigidBodyProps::Dynamic : (fixedColl ? physics::TRigidBodyProps::Fixed : physics::TRigidBodyProps::Keyframed));
			else
				Warning(WARNING_LevelDesign, TString("Trying to change the physics of %s from fixed to dynamic. Check the setup in Maya", *m_fileName));
		}

		if (!m_bHoldPosition)
			GetPhysics()->EnableAllCollision(true);
	}

	m_pickupID = TWeaponManager::GetInstance()->GetWeaponID(*m_name);

	if (!m_breakFX.IsEmpty())
		m_breakFXHandle = IFXHandleManager::SpawnHandle(m_breakFX, NULL);

	bool componentsInitSuccessful = true;
	for (int iComponent = 0, numComponents = m_components.Length(); iComponent < numComponents; ++iComponent)
	{
		if (m_defaultFireGroup == 0 && m_components[iComponent]->Question(WEAPON_QUESTION_RANGED, 0))
		{
			TWeaponComponentShoot* m_defaultShoot = static_cast<TWeaponComponentShoot*>(m_components[iComponent]);
			m_defaultFireGroup = m_defaultShoot->GetFireGroup();
			if (m_defaultShoot->HasActionAvailable(WEAPON_ACTION_SHOOT_AUTO, &m_defaultFireGroup))
				m_defaultFireMode = 3;
			else if (m_defaultShoot->HasActionAvailable(WEAPON_ACTION_SHOOT_BURST, &m_defaultFireGroup))
				m_defaultFireMode = 2;
			else if (m_defaultShoot->HasActionAvailable(WEAPON_ACTION_SHOOT, &m_defaultFireGroup))
				m_defaultFireMode = 1;
		}

		if (!m_components[iComponent]->Init(this))
		{
			Warning(WARNING_Programming, TString("%s's %i component failed to initialize properly, Talk to Brandon", *m_fileName, iComponent));
			componentsInitSuccessful = false;
		}
	}

	Mem_PopCategory("Weapons");
	return componentsInitSuccessful;
}

void IWeapon::InitInLevel() // FUNCTION: SHH 0x1043c9e0
{
	if (!m_breakSoundFile.IsEmpty())
	{
		if (m_breakSound.Init(GetScriptDef(), m_breakSoundFile))
		{
			int id = GetID();
			m_breakSound.LinkToObject(id);
			m_breakSound.Set3D(true);
		}
	}

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
		m_components[i]->InitInLevel();

	m_bHasRangedComponent = false;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_RANGED, 0))
		{
			m_bHasRangedComponent = true;
			break;
		}
	}

	// The original sets a local here, so m_bHasMeleeComponent keeps its constructor value.
	bool bHasMeleeComponent = false;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_MELEE, 0))
		{
			bHasMeleeComponent = true;
			break;
		}
	}
}










































































void IWeapon::Pack() // FUNCTION: SHH 0x1043cbc0
{
	EndAction(WEAPON_ACTION_EQUIP);
	Ghost();
}

void IWeapon::Parent_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1043cbf0
{
	IObject::Event_Bump(params, output);
}
void IWeapon::PlayAnimation(char* animName, bool loop, float speed, short skipTicks, float fTweenTime) // FUNCTION: SHH 0x1043cc10
{
	if (!m_pMesh)
	{
		TGO::UIMessage(TString("%s weapon has no mesh?!?!", *m_name), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return;
	}
	if (!animName)
	{
		Warning(WARNING_Scripting, TString("No animation name specified for %s", m_name));
		return;
	}
	TIDString animToFind(animName);
	for (int i = 0, numAnimations = m_animations.Length(); i < numAnimations; ++i)
	{
		if (m_animations[i].m_animationName == animToFind)
		{
			m_animIsLooping = loop;
			m_animCurrentlyPlaying = true;
			m_animHasPlayed = true;
			m_currentAnimTween = fTweenTime * TTickTime::m_tickTime;
			m_animTween = fTweenTime;
			m_currentAnimElapsed = TTickTime::TicksToTime(skipTicks);
			m_currentAnimLength = TAnimationAPI::Anim_GetLength(m_animations[i].m_animationHandle);
			m_pMesh->TweenToAnimation(0, m_animations[i].m_animationHandle, fTweenTime, (float)skipTicks, 0.0f, -1.0f, loop, speed);
		}
	}
}
void IWeapon::PreCache() // FUNCTION: SHH 0x1043cf90
{
	IMesh::PreCache();
	TWeaponManager::GetInstance()->PreCache(*m_fileName);
}
inline void TWeaponXMLPreCacher::TAnimation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1044b850
{
	f.XML_Attr("Name", m_strAnimName);
	if (f.XML_IsReading())
	{
		IStandard->base.pIF->pRes->PreCache(m_strAnimName, RESOURCETYPE_SKELETON_ANIM, 0);
	}
}
inline void TWeaponXMLPreCacher::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1044b450
{
	f.XML_Attr("Mesh", m_Mesh);
	f.XML_Attr("ChunkMesh", m_ChunkMesh);
	f.XML_Attr("BreakFX", m_idsBreakFX);
	if (f.XML_IsReading())
	{
		IStandard->base.pIF->pRes->PreCache(IFXHandleManager::GetStringTable()->GetGroupFilePath(m_idsBreakFX), RESOURCETYPE_PARTICLE_GROUP, 0);
	}
	f.XML_ElementList("Animation", m_animations, INT_MAX);
	f.XML_ElementInstanceList(TWeaponComponentPrecacheController(), m_dummy, INT_MAX);
	f.XML_Attr("DestroyedWeapon", m_destroyedWeaponName);
	if (f.XML_IsReading() && !m_destroyedWeaponName.IsEmpty())
		TWeaponManager::GetInstance()->PreCache(m_destroyedWeaponName.GetBufPtr());
}
inline void TWeaponXMLPreCacher::Precache() // FUNCTION: SHH 0x10442db0
{
	if (!m_Mesh.IsEmpty())
	{
		IStandard->base.pIF->pRes->PreCache(m_Mesh, RESOURCETYPE_MODEL, 0);
		TFileName gatFile(m_Mesh, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(gatFile, RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(gatFile, RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(m_Mesh, RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(gatFile, RESOURCETYPE_GAT, 0);
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_Mesh, RESOURCETYPE_SKELETON_MODEL))
			IStandard->base.pIF->pRes->PreCache(m_Mesh, RESOURCETYPE_SKELETON_MODEL, 0);
	}
	if (!m_ChunkMesh.IsEmpty())
	{
		IStandard->base.pIF->pRes->PreCache(m_ChunkMesh, RESOURCETYPE_MODEL, 0);
		TFileName gatFile(m_ChunkMesh, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(gatFile, RESOURCETYPE_BINARY_GAT))
			IStandard->base.pIF->pRes->PreCache(gatFile, RESOURCETYPE_BINARY_GAT, 0);
		else if (IStandard->base.pIF->pRes->QueryResourceExists(gatFile, RESOURCETYPE_GAT))
			IStandard->base.pIF->pRes->PreCache(gatFile, RESOURCETYPE_GAT, 0);
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_ChunkMesh, RESOURCETYPE_SKELETON_MODEL))
			IStandard->base.pIF->pRes->PreCache(m_ChunkMesh, RESOURCETYPE_SKELETON_MODEL, 0);
	}
}
void IWeapon::PreCache(const char* weaponName) // FUNCTION: SHH 0x1043cfd0
{
	if (!IStandard->base.pIF->pRes->IsPackMode())
	{
		TString strPath("gameinfo\\weapons\\%s", weaponName);
		TFileName XMLFile(strPath, LOWERCASE);
		IStandard->base.pIF->pRes->PreCache(weaponName, RESOURCETYPE_XML, 0);
		XMLFile.SetExt(".xml");
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(XMLFile, RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(XMLFile, RESOURCETYPE_BINARY_XML, 0);
			if (!IStandard->base.pIF->pRes->IsPackMode())
			{
				TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(weaponName, RESOURCETYPE_XML);
				pRes->m_flags |= RESOURCEFLAG_DEAD;
			}
		}
		TWeaponXMLPreCacher preCacher;
		TXMLDataLoader::XML_Deserialize("Weapon", preCacher, XMLFile, false);
		preCacher.Precache();
	}
}











void IWeapon::PreCache(const TString& weaponName) // FUNCTION: SHH 0x1043d210
{
	PreCache(*weaponName);
}

void IWeapon::Prop_Serialize() // FUNCTION: SHH 0x1043d230
{
	IPickup::Prop_Serialize();
	TScriptDef* pScriptDef = GetScriptDef();
	pScriptDef->Prop_AddRes("Weapon", ".", "gameinfo\\weapons", ".xml", m_fileName, 0)->nSlayEdPropType = 3;
	pScriptDef->Prop_AddDrp("Initial Physics", m_startingPhysics, 0, g_dInitPhysDesc, 3)->SetHelpText("The difference between Fixed and Keyframed is that characters cannot move through fixed");
	pScriptDef = GetClassScriptDef();
	TProperty* pProperty = pScriptDef->Prop_AddBool("Glow Disabled", m_bGlowDisabled, 0);
	pProperty->SetHelpText("Is the glow permanently disabled on this particular pickup.\nIPickupGlowControl can override this value temporarily.");
	GetClassScriptDef()->Prop_AddBool("Serialize World Matrix", m_serializeWorldMatrix, 0)->SetHelpText("Should this weapon serialize it's world matrix at checkpoints.  For most weapons this should be false.");
}

bool IWeapon::ReInitialize() // FUNCTION: SHH 0x1043d330
{
	bool bSucceeded = true;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (!m_components[i]->ReInitialize())
		{
			Warning(WARNING_Programming, TString("%s's %i component failed to reinitialize properly, Talk to Brandon", *m_fileName, i));
			bSucceeded = false;
		}
	}
	return bSucceeded;
}




void IWeapon::SetShootFromMode(eShootFromMode shootFromMode, float param) // FUNCTION: SHH 0x1043d480
{
	sm_shootFromMode = shootFromMode;
	sm_shootFromModeParam = param;
}

bool IWeapon::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x1043d4a0
{
	bool bSucceeded = true;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (!m_components[i]->SerializeSaveGame(archive))
		{
			Warning(WARNING_Programming, TString("%s's %i component failed to serialize properly, Talk to Brandon", *m_fileName, i));
			bSucceeded = false;
		}
	}
	return bSucceeded;
}

bool IWeapon::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1043d5f0
{
	IObject::SerializePersistentData(aArchive);
	if (m_serializeWorldMatrix)
	{
		if (aArchive.IsReading())
		{
			TMatrix4 matrix;
			matrix.Serialize(aArchive);
			if (matrix.rx.IsZero())
				matrix.Identity();
			Mtx_SetWorld(matrix, true);
		}
		else
		{
			TMatrix4 matrix = Mtx_GetWorld();
			matrix.Serialize(aArchive);
		}
	}
	return aArchive.errorMessage == 0;
}























void IWeapon::SlayEd_Init() // FUNCTION: SHH 0x1043d710
{
	IMesh::SlayEd_Init();
	if (!m_fileName.IsEmpty())
	{
		TXMLPropertyArchiveHandler handler;
		TSaxParserInterface* pParser = TSaxParser::CreateParser(SAX_PARSIFAL);
		ASSERTMSG(&handler, "XML Property system has not been initialized!");
		ASSERTMSG(pParser, "XML sax parser has not been initialized!");
		TXMLTextReaderParams readerParams;
		TFileName xmlFile(m_fileName);
		xmlFile.SetExt(".xml");
		TTextReader textReader(xmlFile.GetFullFilePath(), readerParams);
		if (!handler.XML_DeserializeText("Weapon", *this, textReader, pParser))
		{
			Warning(WARNING_Programming, TString("%s failed to load properly, Talk to Brandon", *m_fileName));
		}
	}
}







































































































void IWeapon::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1043da90
{
	IPickup::SlayEd_QueryDrawInfo(dList);





}

void IWeapon::StopAnimation() // FUNCTION: SHH 0x1043dab0
{
	if (!m_pMesh)
	{
		TGO::UIMessage(TString("%s weapon has no mesh?!?!", *m_name), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		return;
	}
	m_animCurrentlyPlaying = false;
	m_animIsLooping = false;
}









void IWeapon::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1043db90
{
	if (params.elapsed <= 0.0f)
		return;
	if (!m_pMesh || (m_pMesh && !m_pMesh->m_pModel.IsResourceValid()))
	{
		m_bWpnPosUpdated = false;
		return;
	}
	if (Weapon_GeneralComponentQuestion(WEAPON_QUESTION_BEING_INSPECTED, 0))
	{
		m_bWpnPosUpdated = false;
		return;
	}
	IMesh::Tick(params);
	if (!IsHeld())
	{
		TBoundSphere sphere;
		m_pMesh->m_pModel->GetBoundSphere(sphere);
		if (!TGO::InViewFrustum(sphere.m_center, sphere.m_radius))
		{
			m_bWpnPosUpdated = false;
			return;
		}
	}
	m_accuracyMod.Update(params.elapsed);
	if (m_pMesh)
	{
		if (m_animCurrentlyPlaying)
		{
			m_currentAnimElapsed += params.elapsed;
			if (m_currentAnimElapsed >= m_currentAnimLength)
			{
				if (m_animIsLooping)
					m_currentAnimElapsed -= m_currentAnimLength;
				else
				{
					m_currentAnimElapsed = 0.0f;
					m_animCurrentlyPlaying = false;
				}
			}
			float fTweenWeight = 1.0f;
			if (m_currentAnimTween > 0.0f)
			{
				m_currentAnimTween -= params.elapsed;
				fTweenWeight = MClamp(1.0f - (m_currentAnimTween / (m_animTween * TTickTime::m_tickTime)), 0.0f, 1.0f);
			}
			m_pMesh->UpdateSlotAnimTime(0, m_currentAnimElapsed * (float)TTickTime::m_tps, fTweenWeight != 1.0f, fTweenWeight, params.elapsed);
		}
		else if (m_animHasPlayed)
		{
			m_pMesh->UpdateSlotAnimTime(0, m_currentAnimLength * (float)TTickTime::m_tps, false, 1.0f, params.elapsed);
			m_animHasPlayed = false;
		}
	}
	TickFade(params);
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		m_components[i]->Tick(params);
	}
	m_bWpnPosUpdated = false;
}












































void IWeapon::Ghost() // FUNCTION: SHH 0x1043e0a0
{
	BeginAction(WEAPON_ACTION_GHOSTED, 0);
	IPickup::Ghost();

	BeginAction(WEAPON_ACTION_GLOW_OFF, 0);

	EndAction(WEAPON_ACTION_GHOSTED);
}


void IWeapon::UnGhost() // FUNCTION: SHH 0x1043e0f0
{
	BeginAction(WEAPON_ACTION_UNGHOSTED, 0);
	IPickup::UnGhost();

	BeginAction(WEAPON_ACTION_GLOW_OFF, 0);

	EndAction(WEAPON_ACTION_UNGHOSTED);
}

TMatrix4 IWeapon::UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix) // FUNCTION: SHH 0x1043e140
{
	if (m_bWpnPosUpdated)
		return m_WpnPos;

	m_bWpnPosUpdated = true;
	TMatrix4 wpnPos(true);
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
		m_components[i]->BeginAction(WEAPON_ACTION_UPDATEHOLD, &wpnPos);
	return wpnPos;
}
















bool IWeapon::Weapon_AddAmmo(int amount) // FUNCTION: SHH 0x1043e210
{

	BeginAction(WEAPON_ACTION_ADDAMMO, &amount);

	EndAction(WEAPON_ACTION_ADDAMMO);
	return true;
}

bool IWeapon::Weapon_CanAutoFire() // FUNCTION: SHH 0x1043e250
{
	return HasActionAvailable(WEAPON_ACTION_SHOOT_AUTO, 0) > 0;
}

bool IWeapon::Weapon_CanBurstFire() // FUNCTION: SHH 0x1043e280
{
	return HasActionAvailable(WEAPON_ACTION_SHOOT_BURST, 0) > 0;
}

bool IWeapon::Weapon_CanFastFire() // FUNCTION: SHH 0x1043e2b0 // Awaiting byte comparison for the component dispatch.
{
	bool bCan = false;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_FASTFIRE, 0))
		{
			bCan = true;
			break;
		}
	}
	return bCan;
}

bool IWeapon::Weapon_CanFastReload() // FUNCTION: SHH 0x1043e330 // Awaiting byte comparison for the component dispatch.
{
	bool bCan = false;
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_FASTRELOAD, 0))
		{
			bCan = true;
			break;
		}
	}
	return bCan;
}

bool IWeapon::Weapon_FireReady(int group, int mode) // FUNCTION: SHH 0x1043e3b0
{
	TWeaponFireQuestionInfo fireInfo;
	bool unk3 = false;
	fireInfo.fireGroup = group;
	fireInfo.fireMode = mode;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_READYTOFIRE, &fireInfo))
		{
			unk3 = true;
			break;
		}
	}

	return unk3;
}

void IWeapon::Weapon_GetAmmoAmount(int& ammoInClip, int& ammoLeft) // FUNCTION: SHH 0x1043e440 // Awaiting byte comparison for the component query.
{
	TWeaponAmmoQuestionInfo ammoInfo;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		m_components[i]->Question(WEAPON_QUESTION_AMMOAMOUNT, &ammoInfo);
	}
	ammoInClip = ammoInfo.m_out_clip_ammo;
	ammoLeft = ammoInfo.m_out_unloaded_ammo;
}
void IWeapon::Weapon_GetAmmoMaximums(int& clipSize, int& maxAmmoUnloaded) // FUNCTION: SHH 0x1043e4d0 // Awaiting byte comparison for the component query.
{
	TWeaponAmmoQuestionInfo ammoInfo;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		m_components[i]->Question(WEAPON_QUESTION_AMMOMAXIMUMS, &ammoInfo);
	}
	clipSize = ammoInfo.m_out_clip_ammo;
	maxAmmoUnloaded = ammoInfo.m_out_unloaded_ammo;
}
void IWeapon::Weapon_GetAmmoPerShot(int& ammoPerShot) // FUNCTION: SHH 0x1043e560 // Awaiting byte comparison for the component query.
{
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_AMMOPERSHOT, &ammoPerShot))
			break;
	}
}

int IWeapon::Weapon_GetReticuleType(int group, int mode) // FUNCTION: SHH 0x1043e5d0
{


	TWeaponReticuleTypeQuestionInfo reticuleTypeInfo;
	reticuleTypeInfo.fireGroup = group;
	reticuleTypeInfo.fireMode = mode;
	reticuleTypeInfo.m_out_reticuleType = -1;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_RETICULETYPE, &reticuleTypeInfo))
		{
			break;
		}
	}
	return reticuleTypeInfo.m_out_reticuleType;
}

float IWeapon::Weapon_GetAccuracy(int group, int mode, float distance) // FUNCTION: SHH 0x1043e670
{
	TWeaponAccuracyQuestionInfo accuracyInfo;
	accuracyInfo.accuracy = *m_accuracyMod.GetCurPtr();
	accuracyInfo.distance = distance;

	if (group == 0)
	{
		accuracyInfo.group = m_defaultFireGroup;
		accuracyInfo.mode = m_defaultFireMode;
	}
	else
	{
		accuracyInfo.group = group;
		accuracyInfo.mode = mode;
	}

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		m_components[i]->Question(WEAPON_QUESTION_ACCURACY, &accuracyInfo);
	}
	return accuracyInfo.accuracy;
}
int IWeapon::Weapon_GetRankingMelee() // FUNCTION: SHH 0x1043e720 // Awaiting byte comparison for the component query.
{
	int meleeRank = 0;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_RANK_MELEE, &meleeRank))
			break;
	}

	return meleeRank;
}

int IWeapon::Weapon_GetRankingRanged() // FUNCTION: SHH 0x1043e7a0 // Awaiting byte comparison for the component query.
{
	int rangedRank = 0;

	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_RANK_RANGED, &rangedRank))
			break;
	}

	return rangedRank;
}

void IWeapon::Weapon_GetUpgradeLevel(int& level) // FUNCTION: SHH 0x1043e820 // Awaiting byte comparison for the component query.
{
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_UPGRADELEVEL, &level))
			break;
	}
}



bool IWeapon::Weapon_HasAmmo() // FUNCTION: SHH 0x1043e890 // Awaiting byte comparison for the component dispatch.
{
	bool bCan = false;


	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_AMMOINCLIP, 0))
		{
			bCan = true;
			break;
		}
	}
	return bCan;
}

bool IWeapon::Weapon_IsAbleToReload() // FUNCTION: SHH 0x1043e910 // Awaiting byte comparison for the component dispatch.
{
	bool bCan = false;


	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_CANRELOAD, 0))
		{
			bCan = true;
			break;
		}
	}
	return bCan;
}

bool IWeapon::Weapon_IsFiring() // FUNCTION: SHH 0x1043e990 // Awaiting byte comparison for the component dispatch.
{
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(WEAPON_QUESTION_ISFIRING, 0))
		{
			return true;
		}
	}
	return false;
}

bool IWeapon::Weapon_GeneralComponentQuestion(int eQuestion, void* pData) // FUNCTION: SHH 0x1043ea00 // Awaiting byte comparison for the component dispatch.
{
	for (int i = 0, numComponents = m_components.Length(); i < numComponents; ++i)
	{
		if (m_components[i]->Question(static_cast<eWeaponQuestions>(eQuestion), pData))
		{
			return true;
		}
	}
	return false;
}

void IWeapon::Weapon_ReloadAmmo(bool bUnlimited) // FUNCTION: SHH 0x1043ea80 // Awaiting byte comparison for the component dispatch.
{

	BeginAction(WEAPON_ACTION_RELOAD, &bUnlimited);

	EndAction(WEAPON_ACTION_RELOAD);
}

void IWeapon::Weapon_SetAmmoAmount(int ammoInClip, int ammoUnloaded) // FUNCTION: SHH 0x1043eac0 // Awaiting byte comparison for the component dispatch.
{
	TAmmoSetInfo ammoSet;
	ammoSet.m_clipAmount = ammoInClip;
	ammoSet.m_unloadedAmount = ammoUnloaded;

	BeginAction(WEAPON_ACTION_SETAMMO, &ammoSet);

	EndAction(WEAPON_ACTION_SETAMMO);
}

void IWeapon::GetComponents(const char* componentName, TArray<TWeaponComponentBase*>& dComponentList) const // FUNCTION: SHH 0x1043eb10 // Awaiting byte comparison for the component dispatch.
{

	for (int numComponents = m_components.Length(), i = 0; i < numComponents; ++i)
	{
		if (StrICmp(m_components[i]->XML_GetInstName(), componentName) == 0)
		{
			dComponentList.Add(m_components[i]);
		}
	}
}

TWeaponComponentBase* IWeapon::GetComponent(const char* componentName) const // FUNCTION: SHH 0x1043eba0 // Awaiting byte comparison for the component dispatch.
{
	const int numComponents = m_components.Length();

	for (int i = 0; i < numComponents; ++i)
	{
		if (StrICmp(m_components[i]->XML_GetInstName(), componentName) == 0)
		{
			return m_components[i];
		}
	}

	return 0;
}

void IWeapon::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1043ec30
{
	f.XML_Attr("instanceName", instanceName);
	if (f.XML_IsReading() && !instanceName.IsEmpty())
		m_instanceName = TIDString(instanceName);
	f.XML_Attr("Name", m_name);
	f.XML_Attr("EquipType", m_EquipType);
	f.XML_Attr("Mesh", fileName);
	if (f.XML_IsReading())
		mesh.m_file.Set(fileName);
	f.XML_Attr("ChunkMesh", chunkName);
	if (f.XML_IsReading() && !chunkName.IsEmpty())
	{
		m_breakController.SetTrait(ChunkSystem::TBreakTrait::TYPE_Chunk);
		ChunkSystem::TBreakChunkTrait* pChunkTrait = rtti_cast<ChunkSystem::TBreakChunkTrait>(m_breakController.GetData());
		if (pChunkTrait)
			pChunkTrait->AddMeshTemplate(chunkName);
	}
	f.XML_Attr("DestroyedWeapon", m_destroyedWeapon);
	f.XML_Attr("BreakFX", m_breakFX);
	f.XML_Attr("Effects", m_strFXEventKey);
	f.XML_Element("BreakFXOffset", m_breakOffsetPos);
	f.XML_Attr("BreakSound", m_breakSoundFile);
	f.XML_Attr("CurrentHealth", m_health.current);
	f.XML_Attr("MaxHealth", m_health.max);
	f.XML_ElementList("Animation", m_animations, INT_MAX);
	f.XML_ElementInstanceList(TWeaponComponentController(), m_components, INT_MAX);
}

#include "CameraTools.h"
#include "BreakProperties.h"
#include "StdRTTI.h"

// FUNCTION: SHH 0x10443410 ??1?$TSmoother@M@@QAE@XZ
template TSmoother<float>::~TSmoother();
// FUNCTION: SHH 0x104461d0 ??$rtti_cast@UTBreakChunkTrait@ChunkSystem@@@@YAPAUTBreakChunkTrait@ChunkSystem@@PAUTRTTI@@@Z
template ChunkSystem::TBreakChunkTrait* rtti_cast<ChunkSystem::TBreakChunkTrait>(TRTTI*);
// FUNCTION: SHH 0x1044cf20 ??$Serialize@UIWeapon@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUIWeapon@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<IWeapon>(TXMLPropertyFormatter&, char const*, IWeapon&, TArchive&);
// FUNCTION: SHH 0x1044d250 ??$Serialize@UTWeaponXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTWeaponXMLPreCacher@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TWeaponXMLPreCacher>(TXMLPropertyFormatter&, char const*, TWeaponXMLPreCacher&, TArchive&);


// FUNCTION: SHH 0x10448fa0 ??1TWeaponAnimationData@@QAE@XZ
// FUNCTION: SHH 0x1044b000 ??1TAnimation@TWeaponXMLPreCacher@@QAE@XZ
// FUNCTION: SHH 0x1044c900 ??$Move@PAUTWeaponAnimationData@@PAU1@@opt@@YAXPAUTWeaponAnimationData@@00@Z
// FUNCTION: SHH 0x1044d190 ??$UninitializedCopy@PAUTAnimation@TWeaponXMLPreCacher@@PAU12@@opt@@YAXPAUTAnimation@TWeaponXMLPreCacher@@00@Z
// FUNCTION: SHH 0x1044d590 ??$MoveOpt@PAUTAnimation@TWeaponXMLPreCacher@@PAU12@@detail@opt@@YAXPAUTAnimation@TWeaponXMLPreCacher@@00U?$IsPODTag@$0A@@01@@Z

void TWeaponAnimationData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10439610
{
	f.XML_Attr("Name", m_animationName);
}
// FUNCTION: SHH 0x1044b650 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// FUNCTION: SHH 0x1044b920 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentPrecacheController@@@TXMLPropertyFormatter@@QAEXABUTWeaponComponentPrecacheController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x1044bf10 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentPrecacheController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentPrecacheController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x1044c000 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentPrecacheController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentPrecacheController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x1044c120 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentPrecacheController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentPrecacheController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x1044c320 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentPrecacheController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentPrecacheController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x1044d9b0 ??_G?$TScriptDefTemplate@UIWeapon@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104410f0 ??0TWeaponComponentAmmo@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10441380 ??0TWeaponComponentEquip@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10441560 ??0TWeaponComponentMelee@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104418b0 ??0TWeaponComponentPack@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10441a70 ??0TWeaponComponentPickup@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10441c80 ??0TWeaponComponentShoot@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442050 ??0TWeaponComponentShootAuto@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104422f0 ??0TWeaponComponentShootBurst@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442510 ??0TWeaponComponentOmniLight@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442780 ??_GTWeaponComponentAmmo@@UAEPAXI@Z
// FUNCTION: SHH 0x104427c0 ??0TWeaponComponentBase@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442820 ??_GTWeaponComponentEquip@@UAEPAXI@Z
// FUNCTION: SHH 0x10442860 ??_GTWeaponComponentMelee@@UAEPAXI@Z
// FUNCTION: SHH 0x104428a0 ??0TWeaponAttackCapsule@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442960 ??_GTWeaponComponentPack@@UAEPAXI@Z
// FUNCTION: SHH 0x104429a0 ??_GTWeaponComponentPickup@@UAEPAXI@Z
// FUNCTION: SHH 0x104429e0 ??_GTWeaponComponentShoot@@UAEPAXI@Z
// FUNCTION: SHH 0x10442a20 ??1TShellCasingsFX@@QAE@XZ
// FUNCTION: SHH 0x10442a80 ??0GSound@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10442bb0 ??_GTWeaponComponentShootAuto@@UAEPAXI@Z
// FUNCTION: SHH 0x10442bf0 ??_GTWeaponComponentShootBurst@@UAEPAXI@Z
// FUNCTION: SHH 0x10442c30 ??_GTWeaponComponentOmniLight@@UAEPAXI@Z
// FUNCTION: SHH 0x10442c70 ??_GTWeaponComponentAttach@@UAEPAXI@Z
// FUNCTION: SHH 0x10442cb0 ??_GGSound@@UAEPAXI@Z
// FUNCTION: SHH 0x104460e0 ??$XML_DeserializeText@UIWeapon@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIWeapon@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
#include "XMLDataLoader.hpp"
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IWeapon>(char const*, IWeapon&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10446240 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TWeaponAnimationData>(char const*, TArray<TWeaponAnimationData>&, int);
// FUNCTION: SHH 0x10446e60 ??$Res_DeserializeBinary@UIWeapon@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<IWeapon>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10447370 ??$Res_DeserializeText@UIWeapon@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<IWeapon>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10447900 ??$Res_DeserializeBinary@UTWeaponXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TWeaponXMLPreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10447e10 ??$Res_DeserializeText@UTWeaponXMLPreCacher@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TWeaponXMLPreCacher>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10448340 ??$Deserialize@UIWeapon@@@TXMLPropertyFormatter@@AAEXPBDAAUIWeapon@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<IWeapon>(char const*, IWeapon&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10449440 ??$XML_DeserializeBinary@UIWeapon@@@TXMLPropertyArchiveHandler@@QAE_NAAUIWeapon@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<IWeapon>(IWeapon&, TArchive&);
// FUNCTION: SHH 0x10449690 ??$XML_DeserializeText@UIWeapon@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUIWeapon@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<IWeapon>(char const*, IWeapon&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x104497c0 ??$XML_SerializeBinary@UIWeapon@@@TXMLPropertyArchiveHandler@@QAE_NAAUIWeapon@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<IWeapon>(IWeapon&, TArchive&);
// FUNCTION: SHH 0x104499a0 ??$XML_DeserializeBinary@UTWeaponXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTWeaponXMLPreCacher@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TWeaponXMLPreCacher>(TWeaponXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x10449c10 ??$XML_DeserializeText@UTWeaponXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTWeaponXMLPreCacher@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TWeaponXMLPreCacher>(char const*, TWeaponXMLPreCacher&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10449d40 ??$XML_SerializeBinary@UTWeaponXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NAAUTWeaponXMLPreCacher@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TWeaponXMLPreCacher>(TWeaponXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x1044abb0 ??$Serialize@UIWeapon@@@TXMLPropertyFormatter@@AAEXPBDAAUIWeapon@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<IWeapon>(char const*, IWeapon&, TArchive&);
// FUNCTION: SHH 0x1044b310 ??$Serialize@UTWeaponXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTWeaponXMLPreCacher@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TWeaponXMLPreCacher>(char const*, TWeaponXMLPreCacher&, TArchive&);
// FUNCTION: SHH 0x1044c690 ??$XML_DeserializeText@UTWeaponXMLPreCacher@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTWeaponXMLPreCacher@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TWeaponXMLPreCacher>(char const*, TWeaponXMLPreCacher&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1044d3b0 ??$Deserialize@UTWeaponXMLPreCacher@@@TXMLPropertyFormatter@@AAEXPBDAAUTWeaponXMLPreCacher@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TWeaponXMLPreCacher>(char const*, TWeaponXMLPreCacher&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x104442d0 ??$XML_Deserialize@UIWeapon@@@TXMLDataLoader@@SA_NPBDAAUIWeapon@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<IWeapon>(const char*, IWeapon&, const TFileName&, bool);
// FUNCTION: SHH 0x10447000 ??$XML_DeserializeDelegate@UIWeapon@@@TXMLDataLoader@@SA_NPBDAAUIWeapon@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<IWeapon>(const char*, IWeapon&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10447530 ??$XML_SerializeBinaryOnlyIfNeeded@UIWeapon@@@TXMLDataLoader@@SAXAAUIWeapon@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<IWeapon>(IWeapon&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x10445320 ??$XML_Deserialize@UTWeaponXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTWeaponXMLPreCacher@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TWeaponXMLPreCacher>(const char*, TWeaponXMLPreCacher&, const TFileName&, bool);
// FUNCTION: SHH 0x10447aa0 ??$XML_DeserializeDelegate@UTWeaponXMLPreCacher@@@TXMLDataLoader@@SA_NPBDAAUTWeaponXMLPreCacher@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TWeaponXMLPreCacher>(const char*, TWeaponXMLPreCacher&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10447fd0 ??$XML_SerializeBinaryOnlyIfNeeded@UTWeaponXMLPreCacher@@@TXMLDataLoader@@SAXAAUTWeaponXMLPreCacher@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TWeaponXMLPreCacher>(TWeaponXMLPreCacher&, const TFileName&, unsigned int);

// FUNCTION: SHH 0x104434a0 ??0?$TArray@I@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10443600 ??0?$TArray@PAUTWeaponComponentBase@@@@QAE@XZ
// FUNCTION: SHH 0x10443680 ??1?$TArray@PAUTWeaponComponentBase@@@@UAE@XZ
// FUNCTION: SHH 0x10443770 ?Reset@?$TArray@PAUTWeaponComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x10443820 ?OnHeapSwitch@?$TArray@PAUTWeaponComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10443860 ?OnHeapReset@?$TArray@PAUTWeaponComponentBase@@@@UAEXXZ
// FUNCTION: SHH 0x10443920 ?Add@?$TArray@PAUTWeaponComponentBase@@@@QAEHABQAUTWeaponComponentBase@@@Z
// FUNCTION: SHH 0x10443d10 ??0?$TArray@PAUTFXHandle@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10443de0 ??1?$TArray@PAUTFXHandle@@@@UAE@XZ
// FUNCTION: SHH 0x10443ed0 ?OnHeapSwitch@?$TArray@PAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x10443f10 ?OnHeapReset@?$TArray@PAUTFXHandle@@@@UAEXXZ
// FUNCTION: SHH 0x10446740 ??_G?$TArray@PAUTWeaponComponentBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104467c0 ??_E?$TArray@PAUTFXHandle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10446880 ??$Add@PBI@?$TArray@I@@QAEXPBI0@Z
// FUNCTION: SHH 0x104468c0 ?At@?$TArray@PAUTWeaponComponentBase@@@@QAEAAPAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x104469b0 ?At@?$TArray@PAUTWeaponComponentBase@@@@QBEABQAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x10446aa0 ?Expand@?$TArray@PAUTWeaponComponentBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10446b40 ?MoveToNewBuffer@?$TArray@PAUTWeaponComponentBase@@@@AAEXXZ
// FUNCTION: SHH 0x104490a0 ?SetAllocLength@?$TArray@PAUTWeaponComponentBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10449250 ?Allocate@?$TArray@PAUTWeaponComponentBase@@@@CAPAPAUTWeaponComponentBase@@H@Z
// FUNCTION: SHH 0x104493c0 ??$Add@PBQAUTFXHandle@@@?$TArray@PAUTFXHandle@@@@QAEXPBQAUTFXHandle@@0@Z
// FUNCTION: SHH 0x10449ee0 ?Erase@?$TArray@PAUTWeaponComponentBase@@@@QAEXPAPAUTWeaponComponentBase@@0@Z
// FUNCTION: SHH 0x1044a4f0 ?Add@?$TArray@PAUTFXHandle@@@@QAEHABQAUTFXHandle@@@Z
// FUNCTION: SHH 0x1044a650 ?SetAllocLength@?$TArray@PAUTFXHandle@@@@QAEXH@Z
// FUNCTION: SHH 0x1044c780 ??$Add@PBQAUTWeaponComponentBase@@@?$TArray@PAUTWeaponComponentBase@@@@QAEXPBQAUTWeaponComponentBase@@0@Z
// FUNCTION: SHH 0x1044c9c0 ?Erase@?$TArray@PAUTFXHandle@@@@QAEXPAPAUTFXHandle@@0@Z
// FUNCTION: SHH 0x1044caa0 ?Expand@?$TArray@PAUTFXHandle@@@@AAEXH@Z
// FUNCTION: SHH 0x1044cb40 ?Allocate@?$TArray@PAUTFXHandle@@@@CAPAPAUTFXHandle@@H@Z
// FUNCTION: SHH 0x1044cb90 ?MoveToNewBuffer@?$TArray@PAUTFXHandle@@@@AAEXXZ
// FUNCTION: SHH 0x1044d7e0 ?GetTypeInfo@?$TScriptDefTemplate@UIWeapon@@@@UAE?AUTTypeInfoPrim@@XZ

template TArray<unsigned int>::TArray(TArray<unsigned int> const&);
template TArray<TWeaponComponentBase*>::TArray();
template TArray<TWeaponComponentBase*>::~TArray();
template void TArray<TWeaponComponentBase*>::Reset();
template void TArray<TWeaponComponentBase*>::OnHeapSwitch();
template void TArray<TWeaponComponentBase*>::OnHeapReset();
template int TArray<TWeaponComponentBase*>::Add(TWeaponComponentBase* const&);
template TArray<TFXHandle*>::TArray(TArray<TFXHandle*> const&);
template TArray<TFXHandle*>::~TArray();
template void TArray<TFXHandle*>::OnHeapSwitch();
template void TArray<TFXHandle*>::OnHeapReset();
template void TArray<unsigned int>::Add<unsigned int const*>(unsigned int const*, unsigned int const*);
template TWeaponComponentBase*& TArray<TWeaponComponentBase*>::At(int);
template TWeaponComponentBase* const& TArray<TWeaponComponentBase*>::At(int)const ;
template void TArray<TWeaponComponentBase*>::Expand(int);
template void TArray<TWeaponComponentBase*>::MoveToNewBuffer();
template void TArray<TWeaponComponentBase*>::SetAllocLength(int);
template TWeaponComponentBase** TArray<TWeaponComponentBase*>::Allocate(int);
template void TArray<TFXHandle*>::Add<TFXHandle* const*>(TFXHandle* const*, TFXHandle* const*);
template void TArray<TWeaponComponentBase*>::Erase(TWeaponComponentBase**, TWeaponComponentBase**);
template int TArray<TFXHandle*>::Add(TFXHandle* const&);
template void TArray<TFXHandle*>::SetAllocLength(int);
template void TArray<TWeaponComponentBase*>::Add<TWeaponComponentBase* const*>(TWeaponComponentBase* const*, TWeaponComponentBase* const*);
template void TArray<TFXHandle*>::Erase(TFXHandle**, TFXHandle**);
template void TArray<TFXHandle*>::Expand(int);
template TFXHandle** TArray<TFXHandle*>::Allocate(int);
template void TArray<TFXHandle*>::MoveToNewBuffer();
template TTypeInfoPrim TScriptDefTemplate<IWeapon>::GetTypeInfo();
// FUNCTION: SHH 0x10443a80 ??0?$TArray@UTWeaponAnimationData@@@@QAE@XZ
template TArray<TWeaponAnimationData>::TArray();
// FUNCTION: SHH 0x10443b00 ??1?$TArray@UTWeaponAnimationData@@@@UAE@XZ
template TArray<TWeaponAnimationData>::~TArray();
// FUNCTION: SHH 0x10443c00 ?OnHeapSwitch@?$TArray@UTWeaponAnimationData@@@@UAEXXZ
template void TArray<TWeaponAnimationData>::OnHeapSwitch();
// FUNCTION: SHH 0x10443c40 ?OnHeapReset@?$TArray@UTWeaponAnimationData@@@@UAEXXZ
template void TArray<TWeaponAnimationData>::OnHeapReset();
// FUNCTION: SHH 0x10443fd0 ??0?$TArray@UTShootRangeInformation@@@@QAE@ABU0@@Z
template TArray<TShootRangeInformation>::TArray(TArray<TShootRangeInformation> const&);
// FUNCTION: SHH 0x104440a0 ??1?$TArray@UTShootRangeInformation@@@@UAE@XZ
template TArray<TShootRangeInformation>::~TArray();
// FUNCTION: SHH 0x104441b0 ?OnHeapSwitch@?$TArray@UTShootRangeInformation@@@@UAEXXZ
template void TArray<TShootRangeInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x104441f0 ?OnHeapReset@?$TArray@UTShootRangeInformation@@@@UAEXXZ
template void TArray<TShootRangeInformation>::OnHeapReset();
// FUNCTION: SHH 0x10446bf0 ?At@?$TArray@UTWeaponAnimationData@@@@QAEAAUTWeaponAnimationData@@H@Z
template TWeaponAnimationData& TArray<TWeaponAnimationData>::At(int);
// FUNCTION: SHH 0x10446ce0 ??$Destroy@PAUTWeaponAnimationData@@@opt@@YAXPAUTWeaponAnimationData@@0@Z
template void opt::Destroy<TWeaponAnimationData*>(TWeaponAnimationData*, TWeaponAnimationData*);
// FUNCTION: SHH 0x104492a0 ?SetLength@?$TArray@UTWeaponAnimationData@@@@QAEXHABUTWeaponAnimationData@@@Z
template void TArray<TWeaponAnimationData>::SetLength(int, TWeaponAnimationData const&);
// FUNCTION: SHH 0x10449400 ??$Add@PBUTShootRangeInformation@@@?$TArray@UTShootRangeInformation@@@@QAEXPBUTShootRangeInformation@@0@Z
template void TArray<TShootRangeInformation>::Add<TShootRangeInformation const*>(TShootRangeInformation const*, TShootRangeInformation const*);
// FUNCTION: SHH 0x10449fc0 ?Add@?$TArray@UTWeaponAnimationData@@@@QAEHABUTWeaponAnimationData@@@Z
template int TArray<TWeaponAnimationData>::Add(TWeaponAnimationData const&);
// FUNCTION: SHH 0x1044a180 ?Erase@?$TArray@UTWeaponAnimationData@@@@QAEXPAUTWeaponAnimationData@@0@Z
template void TArray<TWeaponAnimationData>::Erase(TWeaponAnimationData*, TWeaponAnimationData*);
// FUNCTION: SHH 0x1044a270 ?SetAllocLength@?$TArray@UTWeaponAnimationData@@@@QAEXH@Z
template void TArray<TWeaponAnimationData>::SetAllocLength(int);
// FUNCTION: SHH 0x1044a450 ?Expand@?$TArray@UTWeaponAnimationData@@@@AAEXH@Z
template void TArray<TWeaponAnimationData>::Expand(int);
// FUNCTION: SHH 0x1044a800 ?Add@?$TArray@UTShootRangeInformation@@@@QAEHABUTShootRangeInformation@@@Z
template int TArray<TShootRangeInformation>::Add(TShootRangeInformation const&);
// FUNCTION: SHH 0x1044a970 ?SetAllocLength@?$TArray@UTShootRangeInformation@@@@QAEXH@Z
template void TArray<TShootRangeInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x1044c7c0 ?Allocate@?$TArray@UTWeaponAnimationData@@@@CAPAUTWeaponAnimationData@@H@Z
template TWeaponAnimationData* TArray<TWeaponAnimationData>::Allocate(int);
// FUNCTION: SHH 0x1044c810 ?MoveToNewBuffer@?$TArray@UTWeaponAnimationData@@@@AAEXXZ
template void TArray<TWeaponAnimationData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1044cc40 ?Erase@?$TArray@UTShootRangeInformation@@@@QAEXPAUTShootRangeInformation@@0@Z
template void TArray<TShootRangeInformation>::Erase(TShootRangeInformation*, TShootRangeInformation*);
// FUNCTION: SHH 0x1044cd50 ?Expand@?$TArray@UTShootRangeInformation@@@@AAEXH@Z
template void TArray<TShootRangeInformation>::Expand(int);
// FUNCTION: SHH 0x1044cdf0 ?Allocate@?$TArray@UTShootRangeInformation@@@@CAPAUTShootRangeInformation@@H@Z
template TShootRangeInformation* TArray<TShootRangeInformation>::Allocate(int);
// FUNCTION: SHH 0x1044ce40 ?MoveToNewBuffer@?$TArray@UTShootRangeInformation@@@@AAEXXZ
template void TArray<TShootRangeInformation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10446780 ??_G?$TArray@UTWeaponAnimationData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10446800 ??_E?$TArray@UTShootRangeInformation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10443570 ?Add@?$TArray@I@@QAEXABU1@@Z
template void TArray<unsigned int>::Add(TArray<unsigned int> const&);
// FUNCTION: SHH 0x10446d40 ?Add@?$TArray@PAUTFXHandle@@@@QAEXABU1@@Z
template void TArray<TFXHandle*>::Add(TArray<TFXHandle*> const&);
// FUNCTION: SHH 0x10446dd0 ?Add@?$TArray@UTShootRangeInformation@@@@QAEXABU1@@Z
template void TArray<TShootRangeInformation>::Add(TArray<TShootRangeInformation> const&);
// FUNCTION: SHH 0x10449e50 ?Add@?$TArray@PAUTWeaponComponentBase@@@@QAEXABU1@@Z
template void TArray<TWeaponComponentBase*>::Add(TArray<TWeaponComponentBase*> const&);
// FUNCTION: SHH 0x10448fc0 ??4?$TArray@PAUTWeaponComponentBase@@@@QAEAAU0@ABU0@@Z
template TArray<TWeaponComponentBase*>& TArray<TWeaponComponentBase*>::operator=(TArray<TWeaponComponentBase*> const&);
// FUNCTION: SHH 0x10448520 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);
// FUNCTION: SHH 0x104486c0 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);
// FUNCTION: SHH 0x104487f0 ??$XML_ElementList@UTWeaponAnimationData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponAnimationData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponAnimationData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponAnimationData>&, int);

// FUNCTION: SHH 0x10445090 ??0?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAE@XZ
template TArray<TWeaponXMLPreCacher::TAnimation>::TArray();
// FUNCTION: SHH 0x10445110 ??1?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAE@XZ
template TArray<TWeaponXMLPreCacher::TAnimation>::~TArray();
// FUNCTION: SHH 0x10445210 ?OnHeapSwitch@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::OnHeapSwitch();
// FUNCTION: SHH 0x10445250 ?OnHeapReset@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::OnHeapReset();
// FUNCTION: SHH 0x104478a0 ??$Destroy@PAUTAnimation@TWeaponXMLPreCacher@@@opt@@YAXPAUTAnimation@TWeaponXMLPreCacher@@0@Z
template void opt::Destroy<TWeaponXMLPreCacher::TAnimation*>(TWeaponXMLPreCacher::TAnimation*, TWeaponXMLPreCacher::TAnimation*);
// FUNCTION: SHH 0x104498c0 ??4?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEAAU0@ABU0@@Z
template TArray<TWeaponXMLPreCacher::TAnimation>& TArray<TWeaponXMLPreCacher::TAnimation>::operator=(TArray<TWeaponXMLPreCacher::TAnimation> const&);
// FUNCTION: SHH 0x1044ace0 ?Reset@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::Reset();
// FUNCTION: SHH 0x1044ada0 ?Add@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXABU1@@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Add(TArray<TWeaponXMLPreCacher::TAnimation> const&);
// FUNCTION: SHH 0x1044ae30 ?Add@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEHABUTAnimation@TWeaponXMLPreCacher@@@Z
template int TArray<TWeaponXMLPreCacher::TAnimation>::Add(TWeaponXMLPreCacher::TAnimation const&);
// FUNCTION: SHH 0x1044b020 ?Erase@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXPAUTAnimation@TWeaponXMLPreCacher@@0@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Erase(TWeaponXMLPreCacher::TAnimation*, TWeaponXMLPreCacher::TAnimation*);
// FUNCTION: SHH 0x1044b100 ?SetAllocLength@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXH@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::SetAllocLength(int);
// FUNCTION: SHH 0x1044b270 ?Expand@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@AAEXH@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Expand(int);
// FUNCTION: SHH 0x1044ba80 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TAnimation> at 10.8% (315/333 bytes), codegen differs
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// FUNCTION: SHH 0x1044bc20 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TAnimation> at 96.4%, one codegen difference
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// FUNCTION: SHH 0x1044bd40 ??$XML_ElementList@UTAnimation@TWeaponXMLPreCacher@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@H@Z
// blocked: TXMLPropertyTextStreamWriter::XML_ElementList<TAnimation> at 97.0%, one codegen difference
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponXMLPreCacher::TAnimation>(TXMLPropertyFormatter&, char const*, TArray<TWeaponXMLPreCacher::TAnimation>&, int);
// FUNCTION: SHH 0x1044c450 ?SetLength@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXHABUTAnimation@TWeaponXMLPreCacher@@@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::SetLength(int, TWeaponXMLPreCacher::TAnimation const&);
// FUNCTION: SHH 0x1044c5a0 ?At@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEAAUTAnimation@TWeaponXMLPreCacher@@H@Z
template TWeaponXMLPreCacher::TAnimation& TArray<TWeaponXMLPreCacher::TAnimation>::At(int);
// FUNCTION: SHH 0x1044d080 ?Allocate@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@CAPAUTAnimation@TWeaponXMLPreCacher@@H@Z
template TWeaponXMLPreCacher::TAnimation* TArray<TWeaponXMLPreCacher::TAnimation>::Allocate(int);
// FUNCTION: SHH 0x1044d0d0 ?MoveToNewBuffer@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@AAEXXZ
template void TArray<TWeaponXMLPreCacher::TAnimation>::MoveToNewBuffer();
// FUNCTION: SHH 0x1044d150 ??$Add@PBUTAnimation@TWeaponXMLPreCacher@@@?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@QAEXPBUTAnimation@TWeaponXMLPreCacher@@0@Z
template void TArray<TWeaponXMLPreCacher::TAnimation>::Add<TWeaponXMLPreCacher::TAnimation const*>(TWeaponXMLPreCacher::TAnimation const*, TWeaponXMLPreCacher::TAnimation const*);
// FUNCTION: SHH 0x1044d660 ?CreateInstance@?$TScriptDefTemplate@UIWeapon@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWeapon>::CreateInstance();
// FUNCTION: SHH 0x1044d810 ?CreateDefaultInstance@?$TScriptDefTemplate@UIWeapon@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IWeapon>::CreateDefaultInstance();
// FUNCTION: SHH 0x10446840 ??_G?$TArray@UTAnimation@TWeaponXMLPreCacher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104432b0 ??0TWeaponXMLPreCacher@@QAE@XZ
// FUNCTION: SHH 0x10443360 ??1TWeaponXMLPreCacher@@QAE@XZ
// FUNCTION: SHH 0x10448f00 ??4TWeaponXMLPreCacher@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10442cf0 ??0TWeaponFirePointQuestionInfo@@QAE@XZ
// FUNCTION: SHH 0x10446440 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentController@@@TXMLPropertyFormatter@@QAEXABUTWeaponComponentController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x104489c0 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x10448ab0 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x10448bd0 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x10448dd0 ??$XML_ElementInstanceList@UTWeaponComponentBase@@UTWeaponComponentController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTWeaponComponentController@@AAU?$TArray@PAUTWeaponComponentBase@@@@H@Z
// FUNCTION: SHH 0x10443420 ?Update@?$TSmoother@M@@QAEXM@Z
// FUNCTION: SHH 0x104465a0 ??$Smooth@M@@YAMABM0AAMMM@Z
