#include "IExplosion.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "TInstRenderData.h"
#include "IFXHandleManager.h"
#include "ReactionSystem.h"
#include "StdFileName.h"
#include "GAttackCollision.h"
#include "StdMathInclude.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "../../GHavokPhysics/HavokPhantom.h"
#include "ICharacterCapsules.h"
#include "ChunkSystem.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"










TExplosionProperties::TExplosionProperties() // FUNCTION: SHH 0x10357c50
	: m_offset(0.0f, 0.0f, 0.0f), m_pParent(0), m_reactionName("EXPLOSION"), m_dealDamage(0),
	  m_fxRotationOffset(0.0f, 0.0f, 0.0f), m_startRadius(128.0f), m_endRadius(128.0f),
	  m_explosionForce(6250.0f), m_maxDamage(10.0f), m_minDamage(0.0f), m_lifetime(0.5f),
	  m_explodeOnce(true), m_hitReactingCharacters(true), m_attenuateDamage(false), m_attenuateForce(false)
{}
void TExplosionProperties::Init(IObject* pParent) // FUNCTION: SHH 0x10357db0
{
	m_pParent = pParent;
	TReactionTable::Cache("r_projectile", 0);
	if (!m_fxID.IsEmpty() && !IFXHandleManager::PreCacheEffect(m_fxID))
		m_fxID = TIDString();

	if (!mSound.IsValid())
	{
		mSound.Init();
		mSound.LinkToObject(pParent->GetID());
	}
}






void TExplosionProperties::PreCache(IObject* pParent) // FUNCTION: SHH 0x10357eb0
{
	TReactionTable::Cache("r_projectile", 0);
	if (!m_fxID.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_fxID);
}




void TExplosionProperties::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x10357f10
{
	pDef->Prop_AddBool("Attenuate Damage?", m_attenuateDamage, 0);
	pDef->Prop_AddBool("Attenuate Force?", m_attenuateForce, 0);
	pDef->Prop_AddFlt("Start Radius", m_startRadius, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("End Radius", m_endRadius, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Lifetime", m_lifetime, 0, 0.0f, 1e38f);
	pDef->Prop_AddFlt("Damage", m_maxDamage, 0, 0.0f, 1e38f);
	pDef->Prop_AddFlt("Min Damage", m_minDamage, 0, 0.0f, 1e38f);
	pDef->Prop_AddDrpIDStr("Explosion FX", m_fxID, 0, IFXHandleManager::GetStringTable()->GetIDList());
	pDef->Prop_AddFlt("X Offset", m_offset.x, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Y Offset", m_offset.y, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Z Offset", m_offset.z, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Pitch", m_fxRotationOffset.x, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Yaw", m_fxRotationOffset.y, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Roll", m_fxRotationOffset.z, 0, -1e38f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Explosion Force", m_explosionForce, 0, 0.0f, 1e38f)->nSlayEdPropType = 2;
	pDef->Prop_AddBool("Explode Once?", m_explodeOnce, 0)->SetHelpText("If FALSE, can be re-triggered more than once");

	pDef->Prop_AddGrp_("Sound", mSound, 0, __FILE__, __LINE__);
}

void TExplosionProperties::SlayEd_QueryDrawInfo(IObject* pParent, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10358220
{
	TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(m_offset, m_startRadius, TRGB(0.0f, 1.0f, 0.0f));
	pSphere->m_nFilter = RENDER_BOUND;
	dList.Add(pSphere);
	pSphere = new TInstRenderDataSphere(m_offset, m_endRadius, TRGB(1.0f, 0.0f, 0.0f));
	pSphere->m_nFilter = RENDER_BOUND;
	dList.Add(pSphere);
}











INSTANCE_IMPLEMENT(IExplosion, IEntity) // FUNCTION: SHH 0x10358460 // FUNCTION: SHH 0x10358470 // FUNCTION: SHH 0x10358480 // FUNCTION: SHH 0x10358490 // FUNCTION: SHH 0x103584a0


IExplosion::IExplosion() // FUNCTION: SHH 0x103584e0
	: m_active(false), m_deleteMe(false), m_elapsed(0.0f), m_radius(0.0f),
	  m_pReaction(0), m_pReactionTable(0), m_explosionHandle(0), m_pOnlyDamageThisObject(0)
{
	managerFlags |= MANAGERFLAG_UNK40;
}


IExplosion::~IExplosion() // FUNCTION: SHH 0x103585d0
{
	if (m_pReactionTable)
		TReactionTable::Uncache(m_pReactionTable, true);
	delete m_pReaction;
}



void IExplosion::Prop_Serialize() // FUNCTION: SHH 0x103586b0
{
	Parent::Prop_Serialize();
	m_props.Prop_Serialize(GetClassScriptDef());
}



void IExplosion::PreCache() // FUNCTION: SHH 0x103586e0
{
	IStandard->base.pIF->pRes->PreCache(IFXHandleManager::GetStringTable()->GetGroupFilePath(m_props.m_fxID), RESOURCETYPE_PARTICLE_GROUP, 0);

}


bool IExplosion::Init() // FUNCTION: SHH 0x10358760
{
	if (!IObject::Init())
		return false;

	m_enableGravity = false;
	m_scaleGravity = 0.0f;

	m_props.Init(this);

	m_pReactionTable = TReactionTable::Cache("r_projectile", 0);
	ASSERT(m_pReactionTable);
	m_pReactionTable->InitAfterLoad();

	m_pReaction = new TAttackCollision();
	m_pReaction->m_attackPowerLevel = 3;
	m_pReaction->m_forceReactionName.Set("EXPLOSION");
	m_pReaction->m_pAttacker = this;
	m_pReaction->m_pDefender = 0;
	m_pReaction->m_pAttackSequence = 0;
	m_pReaction->m_pUseWeaponTable = m_pReactionTable;
	m_pReaction->m_attackerWorldPoint = Mtx_GetPosition();
	m_pReaction->m_attackerWorldVelocity = TVector::ZERO;
	m_pReaction->m_boneData.Set(0, 0);

	Ghost();

	return true;
}


void IExplosion::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10358980
{









	if (m_active && m_elapsed < m_props.m_lifetime)
	{
		m_elapsed += params.elapsed;

		float ratio = MathRange(m_elapsed / m_props.m_lifetime, 0.0f, 1.0f);



		m_radius = TGO::Interpolate(m_props.m_startRadius, m_props.m_endRadius, ratio);




		Mtx_SetWorld(Mtx_GetWorld(), true);

		if (m_elapsed >= m_props.m_lifetime)
		{
			Extinguish();
		}
	}
}




void IExplosion::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10358b00 // Verify the debug flag load and inline color constructor.
{

	if (IStandard->base.pIF->pDynamicParams->drawProjectiles)
		if (m_active)
			TRnd3DPrim::Sphere(Mtx_GetWorld(), m_radius, TRGBA(0.3f, 1.0f, 0.0f, 0.0f), 12, 12, true, false, -1);

}

void IExplosion::OnlyCauseDamageTo(IObject* onlyDamageThisObject) // FUNCTION: SHH 0x10358b90
{
	m_pOnlyDamageThisObject = onlyDamageThisObject;
}


void IExplosion::Trigger() // FUNCTION: SHH 0x10358bb0 // Verify the matrix copy and translation helper.
{
	if (m_active)
		return;


	TMatrix4 world(Mtx_GetWorld());

	world.GetTranslation() += m_props.m_offset;

	Mtx_SetWorld(world, true);
	Explode();
}


void IExplosion::Explode() // FUNCTION: SHH 0x10358c20
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_active = true;
	m_elapsed = 0.0f;
	m_radius = m_props.m_endRadius;
	physics::InitPhysics(this);
	physics::TPhantomProps props;

	props.m_myClass = PHYSICS_CLASS_PROJECTILE;

	m_explosionHandle = physics::collision::CreatePhantom(this, props, physics::CreateShape(physics::TSphereProps(m_radius), physics::TShapeProps()));

	m_explosionHandle->Disable();



	if (!m_props.m_fxID.IsEmpty())
	{
		if (TFXHandle* pHandle = IFXHandleManager::SpawnTransientEffect(m_props.m_fxID))
		{
			TMatrix4 transform(Mtx_GetWorld());
			if (m_props.m_fxRotationOffset.IsNonZero())
			{
				TMatrix3 orientation;
				orientation.Identity();
				if (m_props.m_fxRotationOffset.y != 0.0f)
					orientation = TRotation(TVector::UNITY, m_props.m_fxRotationOffset.y).ToMatrix() * orientation;
				if (m_props.m_fxRotationOffset.x != 0.0f)
					orientation = TRotation(TVector::UNITX, m_props.m_fxRotationOffset.x).ToMatrix() * orientation;
				if (m_props.m_fxRotationOffset.z != 0.0f)
					orientation = TRotation(TVector::UNITZ, m_props.m_fxRotationOffset.z).ToMatrix() * orientation;
				transform.Set(orientation, Mtx_GetWorld().rl);
			}
			pHandle->SetPosition(transform);
			pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
		}
	}

	if (m_props.mSound.IsValid())
		m_props.mSound.Play();

	m_pReaction->m_attackerWorldPoint = Mtx_GetWorld().rl;

	UnGhost();
}

void IExplosion::RemoveFromVictimList(IObject* pObjToRemove) // FUNCTION: SHH 0x103593d0 // Verify the length reload in the loop condition.
{
	int victimID = pObjToRemove->GetID();
	for (int i = 0; i < m_victimList.Length(); ++i)
		if (victimID == m_victimList[i])
			m_victimList[i] = 0;
}



void IExplosion::Extinguish() // FUNCTION: SHH 0x10359460
{
	m_active = false;
	m_victimList.Clear();
	if (m_props.m_explodeOnce)
	{
		m_deleteMe = true;
		TGO::Object_Delete(this);
	}
	else
	{
		Ghost();
	}
}


void IExplosion::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x103594c0
{
	output.m_ignoreCollision = true;
}




void IExplosion::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x103594e0
{

	IObject* pObj = params.m_pObject;
	if (m_props.m_pParent == pObj)
		return;


	if (rtti_cast<IExplosion>(params.m_pObject))
		return;



	int id = pObj->GetID();
	for (int i = 0; i < m_victimList.Length(); i++)
		if (id == m_victimList[i])
			return;


	m_victimList.Add(id);

	if (ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(pObj))

		pObj = pCapsules->m_pOwner;


	if (ICharacter* pChar = rtti_cast<ICharacter>(pObj))

		if (!m_props.m_hitReactingCharacters && pChar->pState->IsCurCategory(_sqcat_reaction))
			return;


	if (!pObj || !pObj->Mesh())
		return;

	if (pObj && m_pOnlyDamageThisObject && m_pOnlyDamageThisObject != pObj)
		return;

	if (m_props.m_dealDamage)

		m_props.m_dealDamage(this, pObj, params);

	else
	{


		float damageAmount = m_props.m_maxDamage;

		TVector impactForce;

		if (rtti_cast<ChunkSystem::IChunkSystemManager>(pObj))

		{
			const TArray<physics::TRigidBody*>& rigidBodies = pObj->m_physicsRep->GetRigidBodies();
			for (int i = 0; i < rigidBodies.Length(); i++)
			{


				TMatrix4 chunkWTM = rigidBodies[i]->GetWorldTransform();
				TVector dir = chunkWTM.rl - Mtx_GetWorld().rl;
				float dist = dir.Length();
				TVector direction = dir * (1.0f / dist);



				float scale = MathRange(1.0f - dist / m_radius, 0.0f, 1.0f);
				if (m_radius == 0.0f)
					scale = 0.0f;
				if (scale <= 0.0f)
					return;
				if (m_props.m_attenuateDamage)
					damageAmount = TGO::Interpolate(m_props.m_maxDamage, m_props.m_minDamage, scale);
				float force = m_props.m_explosionForce;
				if (m_props.m_attenuateForce)
					force *= scale;
				impactForce = direction * force;
				rigidBodies[i]->ApplyLinearImpulse(impactForce);
			}
		}
		else
		{
			TVector dir = pObj->Mtx_GetWorld().rl - Mtx_GetWorld().rl;
			float dist = dir.Length();
			TVector direction = dir * (1.0f / dist);
			float scale = MathRange(1.0f - dist / m_radius, 0.0f, 1.0f);
			if (m_radius == 0.0f)
				scale = 0.0f;
			if (scale <= 0.0f)
				return;
			if (m_props.m_attenuateDamage)
				damageAmount = TGO::Interpolate(m_props.m_maxDamage, m_props.m_minDamage, scale);
			float force = m_props.m_explosionForce;
			if (m_props.m_attenuateForce)
				force *= scale;
			impactForce = direction * force;
			physics::sim::ApplyLinearImpulse(pObj, impactForce);
		}

		if (damageAmount > 0.0f && pObj && pObj->m_health.current > 0.0f)
		{
			if (ICharacter* pChar = rtti_cast<ICharacter>(pObj))
			{
				m_pReaction->m_attackPowerLevel = 3;
				m_pReaction->m_pDefender = pChar;
				m_pReaction->m_attackerWorldVelocity = impactForce;
				m_pReaction->m_boneData.Set(0, &pChar->pCapsules->m_dList[params.m_otherSubIndex]);
				m_pReaction->m_forceReactionName = m_props.m_reactionName;
				TEventParams_Bump bumpParams;
				MemSet(&bumpParams, 0, sizeof(bumpParams));
				TGO::EnvironmentalAttack(pChar, this, m_props.m_reactionName, Mtx_GetWorld().rl, 0, damageAmount, false, m_pReaction);
			}
			else
			{




				TGDamage damage;
				damage.damage = damageAmount;
				damage.pObject = pObj;
				damage.pObjectAttacker = this;
				damage.vImpactPoint = Mtx_GetWorld().rl;
				damage.vImpactVelocity = impactForce;
				TGO::Object_Damage(pObj, damage);
			}
		}
	}
}



void IExplosion::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x10359fa0
{
	*params.m_healthAfter = *params.m_healthBefore;
	params.m_bDestroyObject = false;
}

void IExplosion::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10359ff0
{
	dList.Add(new TInstRenderDataSprite("P_Fire", 32.0f));
	m_props.SlayEd_QueryDrawInfo(this, dList);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1035ab60 ??_GIExplosion@@UAEPAXI@Z
// FUNCTION: SHH 0x1035aba0 ??_GTAttackCollision@@QAEPAXI@Z
// FUNCTION: SHH 0x1035b270 ??_E?$TScriptDefTemplate@UIExplosion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1035aa40 ?GetTypeInfo@IExplosion@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035aa70 ?IsTypeOf@IExplosion@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1035ab00 ?GetParentTypeInfo@IExplosion@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035ab30 ?GetTypeName@IExplosion@@UAEPBDXZ
// FUNCTION: SHH 0x1035ab50 ?IsEditorType@IExplosion@@UBE_NXZ
// FUNCTION: SHH 0x1035af20 ?CreateInstance@?$TScriptDefTemplate@UIExplosion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1035b0a0 ?GetTypeInfo@?$TScriptDefTemplate@UIExplosion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035b0d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIExplosion@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x1035ac40 ??$rtti_cast@UIExplosion@@@@YAPAUIExplosion@@PAUTRTTI@@@Z
template IExplosion* rtti_cast<IExplosion>(TRTTI*);

// FUNCTION: SHH 0x1035acb0 ??$rtti_cast@UICharacterCapsules@@@@YAPAUICharacterCapsules@@PAUTRTTI@@@Z
template ICharacterCapsules* rtti_cast<ICharacterCapsules>(TRTTI*);

// FUNCTION: SHH 0x1035ad20 ??$rtti_cast@UIChunkSystemManager@ChunkSystem@@@@YAPAUIChunkSystemManager@ChunkSystem@@PAUTRTTI@@@Z
template ChunkSystem::IChunkSystemManager* rtti_cast<ChunkSystem::IChunkSystemManager>(TRTTI*);
// FUNCTION: SHH 0x1035ad90 ?At@?$TArray@UTRegisterCapsule@@@@QAEAAUTRegisterCapsule@@H@Z
template TRegisterCapsule& TArray<TRegisterCapsule>::At(int);
// FUNCTION: SHH 0x1035ae80 ??$Prop_AddGrp__@UGSound@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUGSound@@G0H@Z
