#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdGlobalResource.h"
#include "TWeaponProjectile.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripSupport.h"
#include "../../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "InstanceManager.h"
#include "IBreakable.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "ICharacterCapsules.h"
#include "../AIMgr.h"
#include "../AIStimulusMgr.h"
#include "TFXStripTracer.h"
#include "IFXHandleManager.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"

static const double DEGREES_TO_RADIANS = 0.017453292f;
// GLOBAL: SHH 0x118e4eec
const char* ExplosionTriggerTypeStrings[3] = { "contact", "timer", "proximity" };

#include "IWeapon.h"
#include "IProjectileManager.h"
#include "GAttackCollision.h"
#include "GameCharState.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "IExplosion.h"
#include "IScreenShake.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdTimer.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../AIDatabase.h"
#include "../AITools.h"
#include "AI.h"
#include "../AIBrain.h"
#include "GameDecalManager.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
#include "../../GHavokPhysics/HavokCharacterProxyApi.h"























TWeaponProjectileTemplate::TWeaponProjectileTemplate() // FUNCTION: SHH 0x104c2ec0
	: m_numRoundsPerShot(1), m_SpreadEffect(false), m_MaxSpreadConeAngle(0.0f),
	  m_MuzzleVelocity(1000.0f), coneAngle(0.0f)
{
	m_decalClassId = TIDStringLiteral("bullet");
}



TWeaponProjectileTemplate::~TWeaponProjectileTemplate() // FUNCTION: SHH 0x104c2fd0
{
}


bool TWeaponProjectileTemplate::PreCache() // FUNCTION: SHH 0x104c3050
{
	m_RoundInfo.PreCache();
	return true;
}






TProjectile* TWeaponProjectileTemplate::Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // FUNCTION: SHH 0x104c3070
{




	TWeaponProjectile* pProj = NULL;
	TProjectileInfo actualTarget(target);
	IWeapon* pWeapon = rtti_cast<IWeapon>(pobjOrigin);



	for (int i = 0; i < m_numRoundsPerShot; i++)
	{
		TVector dir;
		dir = target.vDirection;

		if (m_SpreadEffect)
		{
			if (pWeapon)
				pWeapon->ApplyAccuracy(dir, 1.0 - m_MaxSpreadConeAngle);
			actualTarget.vDirection = dir;
		}







		pProj = TProjectileManager::GetInstance()->GetNewProjectile();

		ASSERT(pProj);
		pProj->SetData(this, pobjOrigin, origin, pobjTarget, actualTarget, lFXType, pobjOwner);
	}
	return pProj;
}
void TWeaponProjectileTemplate::UpdateProjectile(TWeaponProjectile* proj, float elapsed) const // FUNCTION: SHH 0x104c3250
{
	m_RoundInfo.UpdateProjectile(proj, elapsed);
}
void TWeaponProjectileTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c3280
{




	f.XML_Attr("Name", m_strName);
	if (f.XML_IsReading())
		m_idsName = TIDString(m_strName);
	f.XML_Attr("RoundsPerShot", m_numRoundsPerShot);
	f.XML_Attr("Spread", m_SpreadEffect);
	f.XML_Attr("MaxSpreadConeAngle", coneAngle);
	if (f.XML_IsReading())
		m_MaxSpreadConeAngle = sin((float)(coneAngle * DEGREES_TO_RADIANS));
	f.XML_Element("RoundInformation", m_RoundInfo);
	f.XML_Attr("MuzzleVelocity", m_MuzzleVelocity);
	f.XML_Attr("DecalClassId", m_decalClassId);
}
TWeaponProjectile::TWeaponProjectile() // FUNCTION: SHH 0x104c3400
	: m_id(-1)
	, m_ownerID(0), m_characterOwnerID(0), m_health(0.0f)
	, m_homingTarget(0), m_stickID(0), m_currentlyStuck(false)
	, m_currentSpeed(0.0f), m_growElapsedTime(0.0f), m_numObjectsHit(0)
	, m_lifetimeElapsedTime(0.0f), m_lightFadeElapsedTime(0.0f), m_lightLifetimeElapsedTime(0.0f)
	, m_lightFadeUp(true), m_primaryBlastElapsedTime(0.0f), m_secondaryBlastElapsedTime(0.0f)
	, m_explosiveArmed(false), m_proximityArmed(false)
	, m_pFXEvent(0), m_trailDrawn(false), m_Mesh(0), m_collisionRep(0)
	, m_pLight(0), m_deleteLight(false), m_attackerSequence(0)
{
}


TWeaponProjectile::~TWeaponProjectile() // FUNCTION: SHH 0x104c35b0
{
	if (m_Mesh)
	{
		delete m_Mesh;
		m_Mesh = 0;
	}

	if (m_pLight)
	{
		m_pLight->MarkForDeletion();
		m_pLight = 0;
	}
}

void TWeaponProjectile::Reset() // FUNCTION: SHH 0x104c3680
{






	if (m_Mesh)
	{
		delete m_Mesh;
		m_Mesh = 0;
	}


	if (m_pFXEvent)
	{
		if (m_pFXEvent->IsActive())
			m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);
		m_pFXEvent = 0;
	}

	m_ownerID = 0;
	m_attackerSequence = 0;
	m_characterOwnerID = 0;
	m_lifetimeElapsedTime = 0.0f;
	m_explosiveArmed = false;
	m_homingTarget = 0;
	m_stickID = 0;
	m_currentlyStuck = false;
	m_currentSpeed = 0.0f;
	m_growElapsedTime = 0.0f;
	m_numObjectsHit = 0;
	m_lightFadeElapsedTime = 0.0f;
	m_lightLifetimeElapsedTime = 0.0f;
	m_primaryBlastElapsedTime = 0.0f;
	m_secondaryBlastElapsedTime = 0.0f;
	m_proximityArmed = false;
	m_trailDrawn = false;
	m_collisionRep = 0;
	m_deleteLight = false;
}

void TWeaponProjectile::BroadcastAILineEvent(const TVector& start, const TVector& end) // FUNCTION: SHH 0x104c3870
{



	unsigned int sourceID = m_ownerID;
	if (m_characterOwnerID)
		sourceID = m_characterOwnerID;
	TAIStimulusRecordCreateStruct dangerStruct(STIMTYPE_ProjectileVisible, start, m_ownerID);
	dangerStruct.m_eDangerType = DANGERTYPE_Bullet;
	dangerStruct.m_vStimulusPos2 = end;
	dangerStruct.m_hStimulusTarget = m_ownerID;
	dangerStruct.m_hStimulusSource = sourceID;



	TAIMgr::GetStimulusMgr()->RegisterStimulus(dangerStruct);
}




void TWeaponProjectile::Detonate() // FUNCTION: SHH 0x104c3930
{
	if (m_proximityArmed || m_explosiveArmed)
	{
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
	}
}





void TWeaponProjectile::DoImpactMesh(ICharacter* pChar, TRegisterCapsule* capsuleHit, const TVector& vPoint) // FUNCTION: SHH 0x104c3970
{

}

void TWeaponProjectile::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x104c3980
{
	if (m_bDeleteMe)
		return;




	if (Ignores(params.m_pTouched))
	{
		output.m_ignoreCollision = true;
		return;
	}


	if (m_explosiveArmed)
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);


	TRegisterCapsule* pCapsule = NULL;
	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched);
	if (pCapsules)
	{
		if (pCapsules->m_pOwner->GetID() == m_characterOwnerID)
		{
			output.m_ignoreCollision = true;
			return;
		}









		pCapsule = pCapsules->GetRegisterCapsule(params.m_otherRep);

		TMatrix4 boneWorldTM; // filled below and never read
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCapsules->m_pOwner->m_pMesh->GetSkelInst(), pCapsule->boneIndex, boneWorldTM);


		ExecuteHitCharacter(pCapsules->m_pOwner, pCapsule, NULL);
	}



	if (m_templateData->m_RoundInfo.m_lifeTime == 0.0)
	{


		if (!m_templateData->m_RoundInfo.m_explosiveBehavior)
			m_bDeleteMe = true;

		Detonate();
	}
}




void TWeaponProjectile::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x104c3b00
{
	if (m_proximityArmed || m_explosiveArmed)
	{
		m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
	}
}










void TWeaponProjectile::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104c3b40
{
	if (m_bDeleteMe)
		return;





	if (Ignores(params.m_pObject))
		return;



	TRegisterCapsule* pCapsule = NULL;
	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pObject);
	if (pCapsules && params.m_subIndex >= 0)
	{
		pCapsule = &pCapsules->m_dList[params.m_otherSubIndex]; // the capsule is looked up but never used
	}
}


















































void TWeaponProjectile::ExecuteHitCharacter(ICharacter* pCharacter, TRegisterCapsule* pCapsule, const char* pUseLabel) // FUNCTION: SHH 0x104c3bc0
{
	TAttackCollision data;

	int ownerID = 0;
	if (m_characterOwnerID)
		ownerID = m_characterOwnerID;
	else
		ownerID = m_ownerID;

	ICharacter* pAttacker = rtti_cast<ICharacter>(TGO::GetObject(ownerID, false));

	if (!pCharacter->pState->IsCurCategory(2))
	{
		data.m_pAttacker = TProjectileManager::GetInstance();
		TProjectileManager::GetInstance()->SetCollidingProjectile(this);
		TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(m_templateData);
		TProjectileManager::GetInstance()->SetCollidingObject(pCharacter);
		data.m_pAttackerCharacter = pAttacker;
		data.m_pDefender = pCharacter;
		data.m_pAttackSequence = m_attackerSequence;
		data.m_forceReactionName = m_templateData->m_strName;
		data.m_pSpecialReactionTable = TProjectileManager::GetInstance()->GetReactionTable();
		data.m_pUseWeaponTable = NULL;
		if (pUseLabel)
			data.m_attackerLabel = pUseLabel;
		data.m_attackerWorldPoint = m_position;
		data.m_attackPowerLevel = 0;
		data.m_attackRankFlags = 0;
		data.m_boneData.m_pAttackerCapsule = NULL;
		data.m_boneData.m_pDefenderCapsule = pCapsule;

		pCharacter->Reaction_Call(NULL, data, NULL);

		TProjectileManager::GetInstance()->SetCollidingProjectile(NULL);
		TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(NULL);
		TProjectileManager::GetInstance()->SetCollidingObject(NULL);
	}
}

void TWeaponProjectile::ExecuteHitObject(IObject* pObject) // FUNCTION: SHH 0x104c3e50
{
	IBreakable* pBreakable = rtti_cast<IBreakable>(pObject);
	if (pBreakable)
	{
		TGDamage damage;
		damage.pObject = pObject;
		damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
		if (damage.damage > 0.0f)
			TGO::Object_Damage(pObject, damage);
	}
}























void TWeaponProjectile::FadeLight() // FUNCTION: SHH 0x104c3ec0
{
	if (!m_pLight)
		return;

	if (m_lightFadeUp)
	{
		m_lightFadeUp = false;
		m_lightFadeElapsedTime = 0.0f;
	}
}



void TWeaponProjectile::Fizzle() // FUNCTION: SHH 0x104c3f10
{




}
ICharacter* TWeaponProjectile::GetAttackOwningCharacter() const // FUNCTION: SHH 0x104c3f20
{
	if (m_characterOwnerID)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_characterOwnerID, false));
		if (pCharacter)
			return pCharacter;
	}
	else
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
		if (pCharacter)
			return pCharacter;
	}
	return 0;
}


void TWeaponProjectile::HitTarget(const TMatrix4& collMat, const TVector& collNormal, IObject* pTarget, TRegisterCapsule* pCapsule, int SubIndex) // FUNCTION: SHH 0x104c3f90
{
























































































































































































}

void TWeaponProjectile::HitWall(const TVector& hitPoint, const TVector& hitNormal, const TVector& hitVelocity, const TIDString& materialType) // FUNCTION: SHH 0x104c3fa0
{











































































































}

void TWeaponProjectile::HitWater(const TVector& hitPoint, const TVector& hitNormal, int surfaceID) // FUNCTION: SHH 0x104c3fb0
{



























}
bool TWeaponProjectile::Ignores(IObject* pObject) // FUNCTION: SHH 0x104c3fc0
{




	if (!pObject)
		return false;


	if (pObject->GetID() == m_ownerID)
		return true;

	if (pObject->GetID() == m_characterOwnerID)
		return true;









	ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(pObject);


	if (pCapsules && pCapsules->m_pOwner->GetID() == m_ownerID)
		return true;
	if (pCapsules && pCapsules->m_pOwner->GetID() == m_characterOwnerID)
		return true;

	return false;
}

bool TWeaponProjectile::Init() // FUNCTION: SHH 0x104c4090
{
	m_health.Init();
	return true;
}




void TWeaponProjectile::InitImpact(const TEventParams_ProjImpact& params) // FUNCTION: SHH 0x104c40c0
{






















































}


bool TWeaponProjectile::IsLightOff() // FUNCTION: SHH 0x104c40d0
{
	if (!m_pLight)
		return true;
	return false;


}

bool TWeaponProjectile::IsTargeting(IObject* pTarget) // FUNCTION: SHH 0x104c40f0
{



	return false;
}

bool TWeaponProjectile::LineTrace(TCollision& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject *>* pdpIgnore) // FUNCTION: SHH 0x104c4100
{

	return false;
}

void TWeaponProjectile::UpdateTracerTrail(TVector& v1, TVector& v2) // FUNCTION: SHH 0x104c4110
{
	if (!m_trailDrawn)
	{
		m_trailDrawn = true;

		TResource<TFXStripTracerTemplate> props;
		props.Allocate(RESOURCETYPE_STRIPFX_TEMPLATE);
		if (props.IsPtrValid())
		{
			props->m_stripWidth = m_templateData->m_RoundInfo.m_tracerWidth;
			props->m_numSegments = (int)m_templateData->m_RoundInfo.m_tracerNumSegments;
			props->m_texLength.SetMaximum(m_templateData->m_RoundInfo.m_tracerTexLength);
			props->m_segLifetime = m_templateData->m_RoundInfo.m_tracerLifetime;
			props->m_baseAlpha.SetMaximum(m_templateData->m_RoundInfo.m_tracerBaseAlphaMax);
			props->m_baseAlpha.SetMinimum(m_templateData->m_RoundInfo.m_tracerBaseAlphaMin);
			props->m_useSimpleTextureNamingConventions = true;
			props->m_startPos = v1;
			props->m_endPos = v2;
			props->m_addMode = false;
			if (m_templateData->m_RoundInfo.m_tracerTexture.Length())
				props->m_texturePath = m_templateData->m_RoundInfo.m_tracerTexture;

			IBulletTracerStripFX* pTracer = (IBulletTracerStripFX*)TGO::Object_SpawnBegin(IBulletTracerStripFX::GetClassScriptDef());
			pTracer->m_props = props;
			if (TGO::Object_SpawnEnd(pTracer, NULL, m4Identity, true))
			{
				pTracer->Trigger();
				pTracer->MoveToNewPositions(v1, v2);
			}
		}
	}
}




















void TWeaponProjectile::OnHitSomething(TVector& v1, TVector& v2, physics::tests::TWorldTraceOutput& coll, IObject* pObject, TArray<IObject*>& dpIgnore, float rElapsed) // FUNCTION: SHH 0x104c4350
{	TTimerManager::PushTimer(__FILE__, __LINE__, "OnHitSomething");
	ICharacter* pChar = 0;
	ICharacterCapsules* pCaps = 0;
	if (m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
	{
		TVector location = v1 - m_spawnPosition;
		location = m_gunMuzzleMatrix.rl + m_gunMuzzleMatrix.rz * (location ^ m_gunMuzzleMatrix.rz);
		UpdateTracerTrail(location, coll.m_details.contactPoint);
	}
	if (pObject)
	{
		int rangeInc = -1;
		TVector distanceVec = coll.m_details.contactPoint - m_spawnPosition;
		for (int i = 0; i < m_templateData->m_RoundInfo.m_RoundRangeData.Length(); i++)
		{
			if (distanceVec.LengthSquared() < m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit * m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit)
			{
				rangeInc = i;
				break;
			}
		}
		float dmgToApply = 0.0f;
		if (rangeInc != -1)
			dmgToApply = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_DamageInRange;
		pCaps = rtti_cast<ICharacterCapsules>(pObject);
		if (pCaps)
			pChar = pCaps->m_pOwner;
		else
			pChar = rtti_cast<ICharacter>(pObject);
		int boundIndex = -1;
		float impulseForce = 0.0f;
		if (rangeInc != -1)
			impulseForce = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_ImpulseInRange;
		TVector impulse = (v2 - v1).Normal() * impulseForce;
		if (pCaps)
		{
			physics::tests::TWorldTraceOutput ragdollColl;
			physics::tests::LineTrace(ragdollColl, v1, v2, 1 << PHYSICS_CLASS_RAGDOLL, 0);
			physics::TRigidBody* rb = rtti_cast<physics::TRigidBody>(ragdollColl.m_rep);
			if (rb)
				rb->ApplyLinearImpulse(impulse);
			else
				physics::sim::ApplyPointImpulse(pObject, impulse, v2);
		}
		else
		{
			physics::TRigidBody* rb = rtti_cast<physics::TRigidBody>(coll.m_rep);
			if (rb)
				rb->ApplyLinearImpulse(impulse);
			else
				physics::sim::ApplyPointImpulse(pObject, impulse, v2);
			if (pChar)
			{
				if (!physics::tests::LineTrace(coll, v1, v2, 1 << PHYSICS_CLASS_DEFENSIVECAPSULE, 0))
				{






































					TTimerManager::PopTimer(__FILE__, __LINE__);
					return;
				}
			}
		}
		TTimerManager::PopTimer(__FILE__, __LINE__);

		TTimerManager::PushTimer(__FILE__, __LINE__, "OnHitSomething_SecondHalf");
		TProjectileManager::GetInstance()->SetCollidingObject(pObject);
		if (pChar)
		{
			TProjectileManager::GetInstance()->SetCollidingObject(pChar);
			IObject* pOwner = TGO::GetObject(m_ownerID, false);
			if (pChar->Health_Get() > 0.0f)
			{
				TAttackCollision data;
				data.m_pAttacker = pOwner;
				data.m_pDefender = pChar;
				ICharacter* pCharOwner = rtti_cast<ICharacter>(data.m_pAttacker);
				data.m_pAttackSequence = m_attackerSequence;
				data.m_pSpecialReactionTable = TProjectileManager::GetInstance()->GetReactionTable();
				data.m_pUseWeaponTable = 0;
				data.m_dReactionEntryNames.Add(m_templateData->m_strName);
				data.m_damageOverride = dmgToApply;
				data.m_attackerWorldPoint = coll.m_details.contactPoint;
				data.m_attackerWorldVelocity = m_direction;
				data.m_attackRankFlags = 0;
				data.m_attackPowerLevel = 0;
				TRegisterCapsule* cap = pChar->QueryCapsule(coll.m_rep);














				ASSERTMSG(!pCaps || cap, "Projectile hit capsules but could not retrieve hit capsule");
				data.m_boneData.Set(0, cap);
				pChar->Reaction_Call(0, data, 0);
			}
		}
		else
		{
			if (dmgToApply > 0.0f)
			{
				TGDamage damage;
				damage.pObject = pObject;
				damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
				damage.damage = dmgToApply;
				damage.vImpactPoint = coll.m_details.contactPoint;
				damage.vImpactVelocity = impulse;
				damage.m_physicsRep = coll.m_rep;
				TGO::Object_Damage(pObject, damage);
			}
			TEventParams_ProjImpact params;
			params.typeId = m_templateData->m_TypeId;
			params.impactNormal = coll.m_details.normal;
			params.impactLocation = coll.m_details.contactPoint;
			params.impactSurfaceMaterialId = coll.m_details.m_surfaceMaterialId;







			TTimerManager::PushTimer(__FILE__, __LINE__, "EventImpact");
			TProjectileManager::GetInstance()->Event_Impact(params);
			TTimerManager::PopTimer(__FILE__, __LINE__);
		}
		dpIgnore.Add(pObject);
	}
	else if (coll.m_pRidigBody)
	{
		int rangeInc = -1;
		TVector distanceVec = coll.m_details.contactPoint - m_spawnPosition;
		for (int i = 0; i < m_templateData->m_RoundInfo.m_RoundRangeData.Length(); i++)
		{
			if (distanceVec.LengthSquared() < m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit * m_templateData->m_RoundInfo.m_RoundRangeData[i].m_RangeLimit)
			{
				rangeInc = i;
				break;
			}
		}
		float dmgToApply = 0.0f;
		if (rangeInc != -1)
			dmgToApply = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_DamageInRange;
		pCaps = rtti_cast<ICharacterCapsules>(pObject);
		if (pCaps)
			pChar = pCaps->m_pOwner;
		else
			pChar = rtti_cast<ICharacter>(pObject);
		int boundIndex = -1;
		float impulseForce = 0.0f;
		if (rangeInc != -1)
			impulseForce = m_templateData->m_RoundInfo.m_RoundRangeData[rangeInc].m_ImpulseInRange;
		TVector impulse = (v2 - v1).Normal() * impulseForce;
		coll.m_pRidigBody->applyLinearImpulse(physics::ToHavokVector(impulse));
	}
	else
	{
		TEventParams_ProjImpact params;
		params.typeId = m_templateData->m_TypeId;
		params.impactNormal = coll.m_details.normal;
		params.impactLocation = coll.m_details.contactPoint;
		params.impactSurfaceMaterialId = coll.m_details.m_surfaceMaterialId;





















		TTimerManager::PushTimer(__FILE__, __LINE__, "EventImpact");
		TProjectileManager::GetInstance()->Event_Impact(params);
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	if (!pObject)
	{
		physics::TRigidBody* pRigidBody = rtti_cast<physics::TRigidBody>(coll.m_rep);
		if (pRigidBody && pRigidBody->GetProps().m_motionType == physics::TRigidBodyProps::Fixed)
		{
			if (!m_templateData->m_decalClassId.IsEmpty())
			{
				((IGameDecalManager*)IGameDecalManager::GetSingleton())->CreateDecal(
					m_templateData->m_decalClassId,
					coll.m_details.contactPoint,
					coll.m_details.normal,
					coll.m_details.m_surfaceMaterialId,
					0,
					TVector(0.0f, 0.0f, 0.0f));
			}
		}
	}
	Detonate();
	if (m_pFXEvent)
		m_pFXEvent->ProcEvent(TFXEvent(PEM_UNTRIGGER));
	if (pObject == TGO::GetPlayer())
	{
		TRGBA color(0.4f, 1.0f, 0.0f, 0.0f);
		int ticks_fadein = 4;
		int ticks_hold = 4;
		int ticks_fadeout = 4;
	}









	TTimerManager::PopTimer(__FILE__, __LINE__);
}

bool TWeaponProjectile::QueryAttackerClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104c5710 // Awaiting byte comparison for the classifier's array insertion.
{
	dList.Add(m_templateData->m_strName);
	return true;
}
bool TWeaponProjectile::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104c5740 // Awaiting byte comparison for the classifier's array insertion.
{
	dList.Add(m_templateData->m_strName);
	return true;
}
void TWeaponProjectile::Render_Debug() // FUNCTION: SHH 0x104c5770
{
}
void TWeaponProjectile::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104c5780
{
}
void GetRBBounds(TArray<TMeshBoundInfo::TBound const *>& dBound, const TMeshBoundInfo::TRigidBodySerialized* rigidBody) // FUNCTION: SHH 0x104c5790
{
	for (int i = 0; i < rigidBody->m_boundingBoxes.Length(); i++)
		dBound.Add(&rigidBody->m_boundingBoxes[i]);
	for (int i = 0; i < rigidBody->m_boundingCylinders.Length(); i++)
		dBound.Add(&rigidBody->m_boundingCylinders[i]);
	for (int i = 0; i < rigidBody->m_boundingCapsules.Length(); i++)
		dBound.Add(&rigidBody->m_boundingCapsules[i]);
	for (int i = 0; i < rigidBody->m_boundingSpheres.Length(); i++)
		dBound.Add(&rigidBody->m_boundingSpheres[i]);
	for (int i = 0; i < rigidBody->m_boundingMeshes.Length(); i++)
		dBound.Add(&rigidBody->m_boundingMeshes[i]);
	for (int i = 0; i < rigidBody->m_boundingHulls.Length(); i++)
		dBound.Add(&rigidBody->m_boundingHulls[i]);
}













void TWeaponProjectile::SetData(const TWeaponProjectileTemplate* data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner) // FUNCTION: SHH 0x104c5940
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "ProjectileSetData");

	TMatrix4 mOrigin;
	if (pobjOrigin)
	{
		TProjectileManager::GetOrigin(&mOrigin, pobjOrigin, origin);
	}
	else
	{
		mOrigin.Identity();
		mOrigin.rl = origin.offset;


		ASSERT(!origin.m_pAttach && !target.bAngledShot && !(target.bUseDirection && !target.m_bWorldDirection));
	}
	TVector vAxis;
	TProjectileManager::GetAxis(&vAxis, mOrigin, pobjTarget, target);
	m_templateData = data;
	m_spawnPosition = mOrigin.rl;
	m_ownerID = pobjOrigin ? pobjOrigin->GetID() : 0;
	m_characterOwnerID = pobjOwner ? pobjOwner->GetID() : 0;
	m_direction = vAxis;
	m_position = mOrigin.rl;
	m_trailDrawn = false;

	if (origin.m_pAttach)
		m_gunMuzzleMatrix = origin.m_pAttach->GetWorld();
	else
		m_gunMuzzleMatrix = mOrigin;

	ICharacter* pCharOwner = rtti_cast<ICharacter>(pobjOwner);
	m_attackerSequence = pCharOwner ? pCharOwner->pState->GetCurrentSequence() : 0;

	m_physClass = PHYSICS_CLASS_PROJECTILE;
	m_physClassTest = data->m_RoundInfo.m_collisionBehavior ? data->m_RoundInfo.m_collisionBehavior->m_testAgainstFlags : 0x451c;

	bool status = false;
	if (data->m_RoundInfo.m_MeshInfo.m_file.GetFileLen() > 0)
	{
		m_Mesh = new TGMMesh();
		status = m_Mesh->Load(data->m_RoundInfo.m_MeshInfo);
		if (status)
		{
			m_Mesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
			m_Mesh->Update_Base(mOrigin, 0.0f, 1.0f, TVector::ZERO);
		}
	}

	physics::TRigidBody* projectileBody = 0;
	if (data->m_RoundInfo.m_motionBehavior && data->m_RoundInfo.m_motionBehavior->m_Mass != 0.0f)
	{
		if (status)
		{
			TArray<physics::TCollisionRep*> repList;
			physics::TRigidBodyProps props(m_physClass);
			props.m_motionType = physics::TRigidBodyProps::Projectile;
			props.m_userData = this;
			if (m_Mesh->m_pCollisionFileData.IsPtrValid())
			{
				TProjectileManager::GetInstance()->GetPhysics()->LoadPhysicsData(props, m_Mesh->m_pCollisionFileData.GetPtr(), &repList);
			}
			for (int i = 0; i < repList.Length(); i++)
			{
				projectileBody = rtti_cast<physics::TRigidBody>(repList[i]);
				if (projectileBody)
					break;
			}
		}

		if (!projectileBody)
		{
			physics::TShapeCreator* customShape = physics::BeginCustomShape();
			customShape->AddShape(physics::CreateShape(physics::TSphereProps(2.0f), physics::TShapeProps()), TMatrix4::IDENTITY);
			physics::TRigidBodyProps props(m_physClass);
			props.m_motionType = physics::TRigidBodyProps::Projectile;
			projectileBody = physics::collision::CreateRigidBody(TProjectileManager::GetInstance(), props, physics::EndCustomShape(customShape));
		}
	}

	if (projectileBody)
	{
		projectileBody->Disable();
		projectileBody->SetWorldTransform(mOrigin);
		projectileBody->SetLinearVelocity(vAxis * data->m_MuzzleVelocity);
		projectileBody->Enable();
		m_collisionRep = projectileBody;
	}

	if (!data->m_RoundInfo.m_bulletTrailFXName.IsEmpty())
	{
		m_pFXEvent = IFXHandleManager::SpawnHandle(data->m_RoundInfo.m_bulletTrailFXName, 0);
		m_pFXEvent->ProcEvent(TFXEvent(PEM_TRIGGER));
	}

	if (data->m_RoundInfo.m_lightBehavior)
	{
		data->m_RoundInfo.m_lightBehavior->BeginUpdate(this);
	}




























	TTimerManager::PopTimer(__FILE__, __LINE__);
}










bool TWeaponProjectile::Tick(float elapsed) // STUB: SHH 0x104c6390 // X360 _d names; dpIgnore TArray<IObject*>::TArray() inlines (+44 B) where retail and X360 _d call it (/Ob1); all other 7326 B match // X360 _d calls all three array ctors (1609-1612); retail expands coll and dpObjectsHit and calls dpIgnore's
{
	if (m_pLight && !m_deleteLight)
		m_pLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
	if (elapsed == 0.0f)
		return true;
	m_templateData->UpdateProjectile(this, elapsed);
	TTimerManager::PushTimer(__FILE__, __LINE__, "Projectile_Tick");
	if (m_templateData->m_RoundInfo.m_lifeTime != 0.0f)
	{
		m_lifetimeElapsedTime += elapsed;
		if (m_lifetimeElapsedTime > m_templateData->m_RoundInfo.m_lifeTime)
		{
			if (m_templateData->m_RoundInfo.m_explosiveBehavior)
				m_templateData->m_RoundInfo.m_explosiveBehavior->BeginUpdate(this);
			m_bDeleteMe = true;







			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	int maxRangeInc = m_templateData->m_RoundInfo.m_RoundRangeData.Length();
	float maxDist = 0.0f;
	TMatrix4 worldMatrix;
	if (m_collisionRep)
	{
		worldMatrix = m_collisionRep->GetWorldTransform();
		m_position = worldMatrix.rl;
		m_direction = worldMatrix.rz;
	}
	else
	{
		worldMatrix.rz = m_direction;
		worldMatrix.rx = TVector::UNITY % m_direction;
		worldMatrix.rx.Normalize();
		worldMatrix.ry = worldMatrix.rz % worldMatrix.rx;
		worldMatrix.ry.Normalize();
		worldMatrix.rl = m_position;
	}
	TVector distanceVec;
	distanceVec = worldMatrix.rl - m_spawnPosition;
	if (maxRangeInc != 0)
	{
		--maxRangeInc;
		maxDist = m_templateData->m_RoundInfo.m_RoundRangeData[maxRangeInc].m_RangeLimit;
		if (distanceVec.LengthSquared() + 0.01f >= maxDist * maxDist)
		{
			m_bDeleteMe = true;
			Detonate();


















			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	else
	{
		Warning(WARNING_Programming, TString("Potential Error, no range information exists for %s", *m_templateData->m_strName));
		maxDist = 70.0f;
		if (distanceVec.LengthSquared() + 0.01f >= maxDist * maxDist)
		{
			m_bDeleteMe = true;
			Detonate();



			TTimerManager::PopTimer(__FILE__, __LINE__);
			return true;
		}
	}
	if (m_numObjectsHit >= m_templateData->m_RoundInfo.m_maxNumCanHit)
	{
		m_bDeleteMe = true;



		TTimerManager::PopTimer(__FILE__, __LINE__);
		return true;
	}
	TMatrix4 fxLocation;
	fxLocation = m_gunMuzzleMatrix;
	fxLocation.rl = fxLocation.rl + fxLocation.rz * (distanceVec ^ fxLocation.rz);
	if (m_pFXEvent && m_pFXEvent->IsActive())
		m_pFXEvent->UpdatePosition(fxLocation);
	if (m_pLight)
		m_pLight->SetMatrix(fxLocation);
	if (!m_templateData->m_RoundInfo.m_motionBehavior || m_templateData->m_RoundInfo.m_motionBehavior->m_Mass == 0.0f)
	{
		TVector origPosition = m_position;
		TArray<physics::tests::TWorldTraceOutput> coll;
		TArray<IObject*> dpObjectsHit;
		TVector v2;
		TArray<IObject*> dpIgnore;
		ICharacter* pChar = 0;
		TVector v1; v1 = m_position;
		if (m_templateData->m_MuzzleVelocity != 0.0f)
		{
			v2 = m_position + m_direction * m_templateData->m_MuzzleVelocity * elapsed;
		}
		else
		{
			v2 = m_spawnPosition + m_direction * (maxDist + 5.0f);
		}
		IObject* pOwner = TGO::GetObject(m_ownerID, false);
		if (m_characterOwnerID)
			pChar = rtti_cast<ICharacter>(TGO::GetObject(m_characterOwnerID, false));
		else
			pChar = rtti_cast<ICharacter>(pOwner);
		if (pChar)
		{
			dpIgnore.Add(pChar);
			dpIgnore.Add(pChar->pCapsules);
		}
		if (pOwner)
		{
			dpIgnore.Add(pOwner);
		}
		int maxCanHit = m_templateData->m_RoundInfo.m_maxNumCanHit;
		while (maxCanHit != 0)
		{
			int lSubHandleIndex = -1;
			bool bCollision = false;
			float radius = m_templateData->m_RoundInfo.m_collisionBehavior->m_collisionRadius;
			bCollision = TGO::ProjectileLineTrace(coll, v1, v2, radius, m_physClassTest, &dpObjectsHit, &dpIgnore);
			if (IStandard->base.pIF->pDynamicParams->drawPhysics)
			{
				TRnd3DPrim::Sphere(v1, radius, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 8, 8, true, false, -1);
				TRnd3DPrim::Sphere(v2, radius, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 8, 8, true, false, -1);
				TRnd3DPrim::Line(v1, v2, 1.0f, bCollision ? TRGBA(1.0f, 1.0f, 0.0f, 0.0f) : TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
			}
			if (bCollision)
			{
			}
			else
			{
				m_position = v2;
			}
			TAIDB_StimulusRecord* pDBGunshotStimulus = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(static_cast<EAIStimulusType>(2));
			float fExpirationTime = pDBGunshotStimulus ? pDBGunshotStimulus->fDuration : 2.0f;
			if (pChar && (TGO::GetPlayer() == pChar || (TAITools::GetElapsedTime() - fExpirationTime) > pChar->GetAI()->GetBrain()->Get_LastFireTime()))
			{
				if (bCollision)
					BroadcastAILineEvent(v1, coll[0].m_details.contactPoint);
				else
					BroadcastAILineEvent(v1, v2);
				pChar->GetAI()->GetBrain()->Set_LastFireTime(TAITools::GetElapsedTime());
			}
			if (bCollision)
			{
				IObject* pObject = 0;
				int i = 0;
				for (int numObjectsHit = coll.Length(); i < numObjectsHit; ++i)
				{
					if (coll[i].m_hitObject && StrICmp(coll[i].m_hitObject->GetTypeName(), "IWaterRippleTrigger") == 0)
					{
						TGDamage damage;
						damage.pObject = coll[i].m_hitObject;
						damage.pObjectAttacker = TGO::GetObject(m_ownerID, false);
						damage.damage = 0.0f;
						damage.vImpactPoint = coll[i].m_details.contactPoint;
						damage.vImpactVelocity = TVector(0.0f, 1.0f, 0.0f);
						damage.m_physicsRep = coll[i].m_rep;
						TGO::Object_Damage(coll[i].m_hitObject, damage);
					}
					else
					{
						pObject = coll[i].m_hitObject;
						break;
					}
				}
				if (i < coll.Length())
				{
					TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(m_templateData);
					m_collisionPoint = coll[i].m_details.contactPoint;
					OnHitSomething(v1, v2, coll[i], pObject, dpIgnore, elapsed);
					TProjectileManager::GetInstance()->SetCollidingProjectileTemplate(0);
					TProjectileManager::GetInstance()->SetCollidingObject(0);
					v1 = coll[i].m_details.contactPoint;
					--maxCanHit;
					++m_numObjectsHit;
				}
				else
				{
					m_position = v2;
					maxCanHit = 0;
					break;
				}
			}
			else
			{
				TVector location = v1 - m_spawnPosition;
				location = m_gunMuzzleMatrix.rl + m_gunMuzzleMatrix.rz * (location ^ m_gunMuzzleMatrix.rz);
				if (m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
					UpdateTracerTrail(location, v2);
				m_position = v2;
				maxCanHit = 0;
				break;
			}
		}
		m_position = v2;
		if (((m_characterOwnerID && TGO::GetObject(m_characterOwnerID, false) != TGO::GetPlayer()) || (!m_characterOwnerID && TGO::GetObject(m_ownerID, false) != TGO::GetPlayer())) && m_templateData->m_RoundInfo.m_TracerRate > 0.0f)
		{
			UpdateTracerTrail(m_gunMuzzleMatrix.rl, fxLocation.rl);
		}
	}
	if (m_Mesh)
	{
		m_Mesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
		m_Mesh->Update_Base(worldMatrix, elapsed, 1.0f, TVector::ZERO);
	}






























































































































	TTimerManager::PopTimer(__FILE__, __LINE__);
	return true;
}









TRoundTemplate::TRoundTemplate() // FUNCTION: SHH 0x104c8030
	: m_lifeTime(0.0f), m_maxNumCanHit(1), m_RoundDamageType(0), m_motionBehavior(0), m_bHasHoming(false), m_homingBehavior(0), m_bHasStick(false), m_stickBehavior(0), m_bHasExplosive(false), m_explosiveBehavior(0)
	, m_bHasCollision(false), m_collisionBehavior(0), m_bHasGrow(false), m_growBehavior(0), m_bHasLight(false), m_lightBehavior(0), m_TracerRate(0.0f), m_tracerWidth(1.0f), m_tracerLifetime(0.4f), m_tracerTexLength(30.0f)
	, m_tracerNumSegments(5.0f), m_tracerBaseAlphaMax(1.0f), m_tracerBaseAlphaMin(0.0f), m_traceFromActualPos(false)
{ m_MeshInfo.m_file.Set(""); }
TRoundTemplate::~TRoundTemplate() // FUNCTION: SHH 0x104c8210
{

	delete m_Mesh;
	m_Mesh = 0;

	delete m_motionBehavior;
	m_motionBehavior = 0;

	delete m_homingBehavior;
	m_homingBehavior = 0;

	delete m_stickBehavior;
	m_stickBehavior = 0;

	delete m_explosiveBehavior;
	m_explosiveBehavior = 0;

	delete m_collisionBehavior;
	m_collisionBehavior = 0;

	delete m_growBehavior;
	m_growBehavior = 0;

	delete m_lightBehavior;
	m_lightBehavior = 0;
}

bool TRoundTemplate::PreCache() // FUNCTION: SHH 0x104c8400
{
	if (m_MeshInfo.m_file.GetFileLen() > 0)
	{
		m_Mesh = new TGMMesh();
		m_Mesh->Load(m_MeshInfo);
	}
	if (!m_bulletTrailFXName.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_bulletTrailFXName);
	if (m_tracerTexture.Length())
	{
		TResource<TRndTexture> tex = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_tracerTexture, true);
		if (!tex.IsPtrValid())
		{
			Warning(WARNING_FXArt, TString("couldn't precache texture %s for bullet tracer effect", *m_tracerTexture));
		}
	}
	if (m_explosiveBehavior)
		m_explosiveBehavior->PreCache();
	return true;
}

void TRoundTemplate::UpdateProjectile(TWeaponProjectile* proj, float elapsed) const // FUNCTION: SHH 0x104c8620
{
















	if (m_motionBehavior)
		m_motionBehavior->UpdateProjectile(proj, elapsed);
	if (m_homingBehavior)
		m_homingBehavior->UpdateProjectile(proj, elapsed);
	if (m_stickBehavior)
		m_stickBehavior->UpdateProjectile(proj, elapsed);
	if (m_explosiveBehavior)
		m_explosiveBehavior->UpdateProjectile(proj, elapsed);
	if (m_collisionBehavior)
		m_collisionBehavior->UpdateProjectile(proj, elapsed);
	if (m_growBehavior)
		m_growBehavior->UpdateProjectile(proj, elapsed);
	if (m_lightBehavior)
		m_lightBehavior->UpdateProjectile(proj, elapsed);
}














void TRoundTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c8720
{
	f.XML_Attr("Mesh", meshFile);
	if (f.XML_IsReading())
	{
		m_MeshInfo.m_file.Set(meshFile);
	}

	f.XML_Attr("DamageType", m_RoundDamageType);
	f.XML_Attr("TracerRate", m_TracerRate);
	f.XML_Attr("TracerLifetime", m_tracerLifetime);
	f.XML_Attr("TracerTexture", m_tracerTexture);
	f.XML_Attr("TracerWidth", m_tracerWidth);
	f.XML_Attr("TracerTexLength", m_tracerTexLength);
	f.XML_Attr("TracerNumSegments", m_tracerNumSegments);
	f.XML_Attr("TracerBaseAlphaMax", m_tracerBaseAlphaMax);
	f.XML_Attr("TracerBaseAlphaMin", m_tracerBaseAlphaMin);
	f.XML_Attr("TraceFromActualPos", m_traceFromActualPos);
	f.XML_Attr("Lifetime", m_lifeTime);
	f.XML_ElementList("RangeInformation", m_RoundRangeData);
	f.XML_Attr("TrailFX", m_bulletTrailFXName);

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasMotion", m_bHasMotion);
			if (m_bHasMotion)
			{
				m_motionBehavior = new TRoundBehaviorMotion();
				f.XML_Element("MotionInfo", *m_motionBehavior);
			}
		}
		else if (f.XML_ChildValueExists("MotionInfo"))
		{
			f.XML_Attr("HasMotion", m_bHasMotion);
			m_bHasMotion = true;
			m_motionBehavior = new TRoundBehaviorMotion();
			f.XML_Element("MotionInfo", *m_motionBehavior);
		}
	}
	else
	{
		if (m_motionBehavior)
		{
			m_bHasMotion = true;
			f.XML_Attr("HasMotion", m_bHasMotion);
			m_motionBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasMotion = false;
			f.XML_Attr("HasMotion", m_bHasMotion);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasHoming", m_bHasHoming);
			if (m_bHasHoming)
			{
				m_homingBehavior = new TRoundBehaviorHoming();
				f.XML_Element("HomingInfo", *m_homingBehavior);
			}
		}
		else if (f.XML_ChildValueExists("HomingInfo"))
		{
			f.XML_Attr("HasHoming", m_bHasHoming);
			m_bHasHoming = true;
			m_homingBehavior = new TRoundBehaviorHoming();
			f.XML_Element("HomingInfo", *m_homingBehavior);
		}
	}
	else
	{
		if (m_homingBehavior)
		{
			m_bHasHoming = true;
			f.XML_Attr("HasHoming", m_bHasHoming);
			m_homingBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasHoming = false;
			f.XML_Attr("HasHoming", m_bHasHoming);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			if (m_bHasExplosive)
			{
				m_explosiveBehavior = new TRoundBehaviorExplosive();
				f.XML_Element("ExplosiveInfo", *m_explosiveBehavior);
			}
		}
		else if (f.XML_ChildValueExists("ExplosiveInfo"))
		{
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			m_bHasExplosive = true;
			m_explosiveBehavior = new TRoundBehaviorExplosive();
			f.XML_Element("ExplosiveInfo", *m_explosiveBehavior);
		}
	}
	else
	{
		if (m_explosiveBehavior)
		{
			m_bHasExplosive = true;
			f.XML_Attr("HasExplosive", m_bHasExplosive);
			m_explosiveBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasExplosive = false;
			f.XML_Attr("HasExplosive", m_bHasExplosive);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasCollision", m_bHasCollision);
			if (m_bHasCollision)
			{
				m_collisionBehavior = new TRoundBehaviorCollision();
				f.XML_Element("CollisionInfo", *m_collisionBehavior);
			}
		}
		else if (f.XML_ChildValueExists("CollisionInfo"))
		{
			f.XML_Attr("HasCollision", m_bHasCollision);
			m_bHasCollision = true;
			m_collisionBehavior = new TRoundBehaviorCollision();
			f.XML_Element("CollisionInfo", *m_collisionBehavior);
		}
	}
	else
	{
		if (m_collisionBehavior)
		{
			m_bHasCollision = true;
			f.XML_Attr("HasCollision", m_bHasCollision);
			m_collisionBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasCollision = false;
			f.XML_Attr("HasCollision", m_bHasCollision);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasGrow", m_bHasGrow);
			if (m_bHasGrow)
			{
				m_growBehavior = new TRoundBehaviorGrow();
				f.XML_Element("GrowInfo", *m_growBehavior);
			}
		}
		else if (f.XML_ChildValueExists("GrowInfo"))
		{
			f.XML_Attr("HasGrow", m_bHasGrow);
			m_bHasGrow = true;
			m_growBehavior = new TRoundBehaviorGrow();
			f.XML_Element("GrowInfo", *m_growBehavior);
		}
	}
	else
	{
		if (m_growBehavior)
		{
			m_bHasGrow = true;
			f.XML_Attr("HasGrow", m_bHasGrow);
			m_growBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasGrow = false;
			f.XML_Attr("HasGrow", m_bHasGrow);
		}
	}

	if (f.XML_IsReading())
	{
		if (f.XML_IsBinary())
		{
			f.XML_Attr("HasLight", m_bHasLight);
			if (m_bHasLight)
			{
				m_lightBehavior = new TRoundBehaviorLight;
				f.XML_Element("LightInfo", *m_lightBehavior);
			}
		}
		else if (f.XML_ChildValueExists("LightInfo"))
		{
			f.XML_Attr("HasLight", m_bHasLight);
			m_bHasLight = true;
			m_lightBehavior = new TRoundBehaviorLight;
			f.XML_Element("LightInfo", *m_lightBehavior);
		}
	}
	else
	{
		if (m_lightBehavior)
		{
			m_bHasLight = true;
			f.XML_Attr("HasLight", m_bHasLight);
			m_lightBehavior->XML_Serialize(f);
		}
		else
		{
			m_bHasLight = false;
			f.XML_Attr("HasLight", m_bHasLight);
		}
	}
}





















void TRoundRangeInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c96e0 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("RangeLimit", m_RangeLimit);
	f.XML_Attr("DamageInRange", m_DamageInRange);
	f.XML_Attr("ImpulseInRange", m_ImpulseInRange);
}







void TAreaInformation::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c9730 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("Damage", m_Damage);
	f.XML_Attr("DamageType", m_DamageType);
	f.XML_Attr("Radius", m_Radius);
	f.XML_Attr("RadiusFalloff", m_RadiusFalloff);
	f.XML_Attr("FalloffMinDamage", m_FalloffMinDamage);
	f.XML_Attr("Duration", m_Duration);
	f.XML_Attr("ExplosionFX", m_Explosion);
	f.XML_Attr("ShakeScreen", m_ShakeScreen);
	f.XML_Attr("Sound", m_SoundName);
	f.XML_Attr("Force", m_Force);
	f.XML_Attr("Opacity", m_Opacity);
}

void TRoundBehaviorLight::BeginUpdate(TWeaponProjectile* proj) // FUNCTION: SHH 0x104c9820
{
	if (!proj->GetLight())
	{
		proj->SetLight(new TRndPixelLight());
	}
	float fade = 1.0f;
	if (m_lightFadeInTime > 0.0f)
		fade = 0.0f;
	proj->GetLight()->SetColor(m_lightColor * m_lightIntensity * fade);
	proj->GetLight()->SetRange(m_lightRange);
}











void TRoundBehaviorLight::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104c9aa0
{
	if (proj->GetLightFadeUp())
	{
		if (proj->GetLightFadeElapsed() < m_lightFadeInTime)
		{
			proj->SetLightFadeElapsed(proj->GetLightFadeElapsed() + elapsed);
		}
		else if (proj->GetLightFadeElapsed() >= m_lightFadeInTime)
		{
			if (proj->GetLightLifetimeElapsed() < m_lightLifetime)
			{
				proj->SetLightLifetimeElapsed(proj->GetLightLifetimeElapsed() + elapsed);
			}
			else if (m_lightLifetime > 0.0f && proj->GetLightLifetimeElapsed() >= m_lightLifetime)
			{
				proj->SetLightFadeUp(false);
				proj->SetLightFadeElapsed(0.0f);
			}
		}
		float intensity = m_lightIntensity * MathMin(proj->GetLightFadeElapsed() / m_lightFadeInTime, 1.0f);
		if (proj->GetLight())
		{
			proj->GetLight()->SetColor(m_lightColor * intensity);
		}
	}
	else
	{
		if (proj->GetLightFadeElapsed() < m_lightFadeOutTime)
		{
			proj->SetLightFadeElapsed(proj->GetLightFadeElapsed() + elapsed);
			float intensity = m_lightIntensity * (1.0f - MathMin(proj->GetLightFadeElapsed() / m_lightFadeOutTime, 1.0f));
			if (proj->GetLight())
			{
				proj->GetLight()->SetColor(m_lightColor * intensity);
			}
		}
		else if (proj->GetLight())
		{
			if (!proj->GetDeleteLight())
			{
				proj->SetDeleteLight(true);
			}
			else
			{
				proj->GetLight()->MarkForDeletion();
				proj->SetLight(0);
			}
		}
	}
}








void TRoundBehaviorLight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104c9f80 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("Lifetime", m_lightLifetime);
	f.XML_Attr("Range", m_lightRange);
	f.XML_Attr("Intensity", m_lightIntensity);
	f.XML_Attr("FadeInTime", m_lightFadeInTime);
	f.XML_Attr("FadeOutTime", m_lightFadeOutTime);
	f.XML_Attr("ColorR", m_lightColor.r);
	f.XML_Attr("ColorG", m_lightColor.g);
	f.XML_Attr("ColorB", m_lightColor.b);
}








TRoundBehaviorExplosive::TRoundBehaviorExplosive() // FUNCTION: SHH 0x104ca030
	: triggertype(0)
{
}













void TRoundBehaviorExplosive::BeginUpdate(TWeaponProjectile* proj) // FUNCTION: SHH 0x104ca090
{
	if (proj->m_bDeleteMe)
		return;
	IExplosion* pExplosion = static_cast<IExplosion*>(TGO::Object_SpawnBegin(IExplosion::GetClassScriptDef()));
	if (pExplosion)
	{
		TExplosionProperties explosionProps;
		const TAreaInformation& blastInfo = proj->GetData()->m_RoundInfo.m_explosiveBehavior->m_PrimaryBlast;
		explosionProps.m_fxID = blastInfo.m_Explosion;
		explosionProps.mSound.Init(IExplosion::GetClassScriptDef(), *blastInfo.m_SoundName);
		explosionProps.m_startRadius = blastInfo.m_Radius;
		explosionProps.m_endRadius = blastInfo.m_RadiusFalloff + blastInfo.m_Radius;
		explosionProps.m_explosionForce = blastInfo.m_Force;
		explosionProps.m_maxDamage = blastInfo.m_Damage;
		explosionProps.m_minDamage = blastInfo.m_FalloffMinDamage;
		explosionProps.m_lifetime = blastInfo.m_Duration;
		explosionProps.m_explodeOnce = true;
		explosionProps.m_hitReactingCharacters = true;
		explosionProps.m_attenuateDamage = true;
		explosionProps.m_attenuateForce = false;
		pExplosion->m_props = explosionProps;
		pExplosion->OnlyCauseDamageTo(0);
		if (TGO::Object_SpawnEnd(pExplosion, 0, m4Identity, true))
		{
			TMatrix4 world(true);
			world.rl = proj->GetPosition();
			pExplosion->Mtx_SetWorld(world, true);
			pExplosion->Trigger();
			if (blastInfo.m_ShakeScreen)
			{
				IScreenShake* newShake = static_cast<IScreenShake*>(TGO::Object_Spawn(IScreenShake::GetClassScriptDef(), 0, world));
				if (newShake)
				{
					float dist = (TVector(world.rl) - TGO::GetCamera()->Mtx_GetPosition()).Length();
					if (dist <= 1000.0f)
					{
						newShake->m_fDuration = 0.3f;
						newShake->m_fMagnitude = (1.0f - dist / 1000.0f) * 9.0f;
						newShake->m_fRadius = 1200.0f;
						newShake->m_fFallOff = 0.5f;
						newShake->m_bSpawnedDynamically = true;
						newShake->m_bRumble = false;
						newShake->m_bUseDirectionBias = false;
						newShake->m_directionBias.Zero();
						newShake->m_directionMagnitude.Zero();
						newShake->m_directionBiasRotation = *world.Get_Matrix3();
					}
				}
			}
		}
	}
	proj->SetExplosiveArmed(false);
	proj->DeleteNextTick();
}













bool TRoundBehaviorExplosive::PreCache() // FUNCTION: SHH 0x104ca580
{
	if (!m_PrimaryBlast.m_Explosion.IsEmpty())

		IFXHandleManager::PreCacheEffect(m_PrimaryBlast.m_Explosion);


	if (!m_SecondaryBlast.m_Explosion.IsEmpty())

		IFXHandleManager::PreCacheEffect(m_SecondaryBlast.m_Explosion);

	return true;
}

void TRoundBehaviorExplosive::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104ca620
{
	TMatrix4 world(true);
	switch (m_ExplosionTriggerType)
	{
	case EXPLOSION_TRIGGER_CONTACT:
		if (!proj->GetExplosiveArmed())
		{
			TVector distVec = world.rl - proj->GetSpawnPosition();
			if (distVec.LengthSquared() > m_ExplosionTriggerParameter.m_ExplosionMinDistArmed)
				proj->SetExplosiveArmed(true);
		}
		break;
	case EXPLOSION_TRIGGER_TIMER:
		if (proj->GetLifeTimeElapsed() > m_ExplosionTriggerParameter.m_ExplosionFuseTime)
			BeginUpdate(proj);
		break;
	case EXPLOSION_TRIGGER_PROXIMITY:
		if (!proj->GetProximityArmed())
		{
			if (proj->GetLifeTimeElapsed() > m_placeDelayArmTime)
				proj->SetProximityArmed(true);
		}
		if (proj->GetProximityArmed())
		{
			TProximity proxy(world.rl, m_ExplosionTriggerParameter.m_ExplosionProximitySensorDistance);
			TArray<IObject*> listOObjects;
			TGO::List_GetNearObject(listOObjects, proxy, ICharacter::GetClassScriptDef(), true, -1, false);
			if (!listOObjects.IsEmpty())
				BeginUpdate(proj);
		}
		break;
	}
}






























void TRoundBehaviorExplosive::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104ca8d0
{




	f.XML_EnumAttr("ExplosionTriggerType", triggertype, ExplosionTriggerTypeStrings);
	if (f.XML_IsReading())
		m_ExplosionTriggerType = (eExplosionTriggerType)triggertype;
	f.XML_Attr("FuseTime", m_ExplosionTriggerParameter.m_ExplosionFuseTime);
	f.XML_Attr("MinDistanceArmed", m_ExplosionTriggerParameter.m_ExplosionMinDistArmed);
	f.XML_Attr("ProxySensorDist", m_ExplosionTriggerParameter.m_ExplosionProximitySensorDistance);
	f.XML_Attr("PlaceDelayArmTime", m_placeDelayArmTime);
	f.XML_Element("PrimaryBlast", m_PrimaryBlast);
	f.XML_Element("SecondaryBlast", m_SecondaryBlast);
	if (f.XML_IsReading())
	{
		if (f.XML_ChildValueExists("LightInfo"))
		{
			m_LightInfo = new TRoundBehaviorLight;
			f.XML_Element("LightInfo", *m_LightInfo);
		}
	}
	else if (m_LightInfo)
	{
		m_LightInfo->XML_Serialize(f);
	}
}










void TRoundBehaviorMotion::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104caaa0
{

}

void TRoundBehaviorMotion::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104caab0 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("GravityScale", m_GravityScale);
	f.XML_Attr("Mass", m_Mass);
	f.XML_Attr("CtrlAcceleration", m_controlAcceleration);
	f.XML_Attr("CtrlDeceleration", m_controlDeceleration);
	f.XML_Attr("CtrlMaxTurn", m_controlMaxTurn);
	f.XML_Attr("SelfPropelledAccel", m_SelfPropelledAcceleration);
	f.XML_Attr("MinSpeed", m_MinSpeed);
	f.XML_Attr("MaxSpeed", m_MaxSpeed);
	f.XML_Attr("StartSpeed", m_StartSpeed);
}







void TRoundBehaviorStick::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cab70
{

}

void TRoundBehaviorStick::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cab80
{
}







void TRoundBehaviorHoming::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cab90
{





}

void TRoundBehaviorHoming::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104caba0 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("MaxHomingAngle", m_MaxHomingAngle);
	f.XML_Attr("MaxTurningSpeed", m_MaxTurningSpeed);
	f.XML_Attr("MaxTrackDistance", m_MaxTrackDistance);
}







void TRoundBehaviorGrow::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cabf0
{



}

void TRoundBehaviorGrow::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cac00 // The XML attribute helpers reserve less stack space than retail.
{
	f.XML_Attr("GrowTime", m_growTime);
	f.XML_Attr("StartScale", m_startScale);
	f.XML_Attr("FinalScale", m_finalScale);
}











TRoundBehaviorCollision::TRoundBehaviorCollision() // FUNCTION: SHH 0x104cac50
	: hitObjects(false), hitScene(false), hitPickups(false)
	, hitProjectiles(false), hitCharacters(false), hitGenericBounds(false)
	, m_testAgainstFlags(1U << PHYSICS_CLASS_PROJECTILEBLOCKER), m_collisionRadius(0.0f)
{
}


void TRoundBehaviorCollision::UpdateProjectile(TWeaponProjectile* proj, float elapsed) // FUNCTION: SHH 0x104cacb0
{

}

void TRoundBehaviorCollision::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104cacc0
{















	f.XML_Attr("HitScene", hitScene);
	f.XML_Attr("HitObjects", hitObjects);
	f.XML_Attr("HitCharacters", hitCharacters);
	f.XML_Attr("HitPickups", hitPickups);
	f.XML_Attr("HitProjectiles", hitProjectiles);
	f.XML_Attr("Radius", m_collisionRadius);

	if (f.XML_IsReading())
	{
		if (hitScene)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_SCENE;
		if (hitCharacters)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_DEFENSIVECAPSULE;
		if (hitProjectiles)
			m_testAgainstFlags |= 1 << PHYSICS_CLASS_PROJECTILE;
		if (hitObjects)
			m_testAgainstFlags |= (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_DYNAMIC) | (1 << PHYSICS_CLASS_PROJECTILEBLOCKER) | (1 << PHYSICS_CLASS_RAGDOLL);
	}



	f.XML_Attr("HitOnlyPlayer", m_hitPlayerOnly);
	f.XML_Attr("HitReactingChar", m_hitReactingCharacters);
	f.XML_Attr("CauseReactOnReacting", m_causeReactionOnReactingCharacters);
}

INSTANCE_IMPLEMENT(IBulletTracerStripFX, IStripFX) // FUNCTION: SHH 0x104cae20 // FUNCTION: SHH 0x104cae30 // FUNCTION: SHH 0x104cae40 // FUNCTION: SHH 0x104cae50 // FUNCTION: SHH 0x104cae60
bool IBulletTracerStripFX::Init() // FUNCTION: SHH 0x104caea0
{
	m_pTemplate = (TResource<TFXStripTemplate>&)m_props;
	m_pInstance = m_props->CreateInstance(m_pTemplate);

	if (!IStripFX::Init())
		return false;
	return true;
}
void IBulletTracerStripFX::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104caf10
{
	IStripFX::Tick(params);
	if (!m_pInstance->IsActive())
	{
		TGO::Object_Delete(this);
	}
}
// FUNCTION: SHH 0x104d2e00 ??_GIBulletTracerStripFX@@UAEPAXI@Z
// FUNCTION: SHH 0x104cd590 ??1TRoundBehaviorExplosive@@QAE@XZ
// FUNCTION: SHH 0x104cd2b0 ??0TProjectileInfo@@QAE@ABU0@@Z


// FUNCTION: SHH 0x104ce080 ??1?$TArray@UTStripFXSineWave@@@@UAE@XZ
// FUNCTION: SHH 0x104ce190 ?OnHeapSwitch@?$TArray@UTStripFXSineWave@@@@UAEXXZ
// FUNCTION: SHH 0x104ce1d0 ?OnHeapReset@?$TArray@UTStripFXSineWave@@@@UAEXXZ
// FUNCTION: SHH 0x104ce2b0 ??1?$TArray@U?$TResource@UTRndTexture@@@@@@UAE@XZ
// FUNCTION: SHH 0x104ce3c0 ?OnHeapSwitch@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ
// FUNCTION: SHH 0x104ce400 ?OnHeapReset@?$TArray@U?$TResource@UTRndTexture@@@@@@UAEXXZ
// FUNCTION: SHH 0x104ceb00 ?Add@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEHABQBUTBound@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x104cec60 ??0?$TArray@PAUTCollisionRep@physics@@@@QAE@XZ
// FUNCTION: SHH 0x104cece0 ??1?$TArray@PAUTCollisionRep@physics@@@@UAE@XZ
// FUNCTION: SHH 0x104cedd0 ?OnHeapSwitch@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ
// FUNCTION: SHH 0x104cee10 ?OnHeapReset@?$TArray@PAUTCollisionRep@physics@@@@UAEXXZ
// FUNCTION: SHH 0x104cf990 ??_E?$TArray@UTStripFXSineWave@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104cf9d0 ??_E?$TArray@U?$TResource@UTRndTexture@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104cfad0 ?At@?$TArray@UTSphere@TMeshBoundInfo@@@@QBEABUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfbc0 ?At@?$TArray@UTCylinder@TMeshBoundInfo@@@@QBEABUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfcb0 ?At@?$TArray@UTBox@TMeshBoundInfo@@@@QBEABUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfda0 ?At@?$TArray@UTCapsule@TMeshBoundInfo@@@@QBEABUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cfe90 ?At@?$TArray@UTMesh@TMeshBoundInfo@@@@QBEABUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104cff90 ?At@?$TArray@UTHull@TMeshBoundInfo@@@@QBEABUTHull@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104d0410 ?Expand@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x104d04b0 ?MoveToNewBuffer@?$TArray@PBUTBound@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x104d0560 ?At@?$TArray@PAUTCollisionRep@physics@@@@QAEAAPAUTCollisionRep@physics@@H@Z
// FUNCTION: SHH 0x104d1e00 ?SetAllocLength@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x104d1fb0 ?Allocate@?$TArray@PBUTBound@TMeshBoundInfo@@@@CAPAPBUTBound@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x104d2650 ?Erase@?$TArray@PBUTBound@TMeshBoundInfo@@@@QAEXPAPBUTBound@TMeshBoundInfo@@0@Z

template TArray<TStripFXSineWave>::~TArray();
template void TArray<TStripFXSineWave>::OnHeapSwitch();
template void TArray<TStripFXSineWave>::OnHeapReset();
template TArray<TResource<TRndTexture> >::~TArray();
template void TArray<TResource<TRndTexture> >::OnHeapSwitch();
template void TArray<TResource<TRndTexture> >::OnHeapReset();
template int TArray<TMeshBoundInfo::TBound const*>::Add(TMeshBoundInfo::TBound const* const&);
template TArray<physics::TCollisionRep*>::TArray();
template TArray<physics::TCollisionRep*>::~TArray();
template void TArray<physics::TCollisionRep*>::OnHeapSwitch();
template void TArray<physics::TCollisionRep*>::OnHeapReset();
template TMeshBoundInfo::TSphere const& TArray<TMeshBoundInfo::TSphere>::At(int)const ;
template TMeshBoundInfo::TCylinder const& TArray<TMeshBoundInfo::TCylinder>::At(int)const ;
template TMeshBoundInfo::TBox const& TArray<TMeshBoundInfo::TBox>::At(int)const ;
template TMeshBoundInfo::TCapsule const& TArray<TMeshBoundInfo::TCapsule>::At(int)const ;
template TMeshBoundInfo::TMesh const& TArray<TMeshBoundInfo::TMesh>::At(int)const ;
template TMeshBoundInfo::THull const& TArray<TMeshBoundInfo::THull>::At(int)const ;
template void TArray<TMeshBoundInfo::TBound const*>::Expand(int);
template void TArray<TMeshBoundInfo::TBound const*>::MoveToNewBuffer();
template physics::TCollisionRep*& TArray<physics::TCollisionRep*>::At(int);
template void TArray<TMeshBoundInfo::TBound const*>::SetAllocLength(int);
template TMeshBoundInfo::TBound const** TArray<TMeshBoundInfo::TBound const*>::Allocate(int);
template void TArray<TMeshBoundInfo::TBound const*>::Erase(TMeshBoundInfo::TBound const**, TMeshBoundInfo::TBound const**);
// FUNCTION: SHH 0x104cfa90 ??_E?$TArray@PAUTCollisionRep@physics@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ce4e0 ??0?$TArray@UTRoundRangeInformation@@@@QAE@XZ
template TArray<TRoundRangeInformation>::TArray();
// FUNCTION: SHH 0x104ce560 ??1?$TArray@UTRoundRangeInformation@@@@UAE@XZ
template TArray<TRoundRangeInformation>::~TArray();
// FUNCTION: SHH 0x104ce670 ?OnHeapSwitch@?$TArray@UTRoundRangeInformation@@@@UAEXXZ
template void TArray<TRoundRangeInformation>::OnHeapSwitch();
// FUNCTION: SHH 0x104ce6b0 ?OnHeapReset@?$TArray@UTRoundRangeInformation@@@@UAEXXZ
template void TArray<TRoundRangeInformation>::OnHeapReset();
// FUNCTION: SHH 0x104d0080 ?At@?$TArray@UTRoundRangeInformation@@@@QBEABUTRoundRangeInformation@@H@Z
template TRoundRangeInformation const& TArray<TRoundRangeInformation>::At(int)const ;
// FUNCTION: SHH 0x104d0650 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
// blocked: TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation> at 49.8% (255 vs 287 bytes)
template void TXMLPropertyTextStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d07c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
// blocked: TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation> at 40.2% (160 vs 194 bytes)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d08c0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TRoundRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104d1cf0 ?SetLength@?$TArray@UTRoundRangeInformation@@@@QAEXHABUTRoundRangeInformation@@@Z
template void TArray<TRoundRangeInformation>::SetLength(int, TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2000 ?At@?$TArray@UTRoundRangeInformation@@@@QAEAAUTRoundRangeInformation@@H@Z
template TRoundRangeInformation& TArray<TRoundRangeInformation>::At(int);
// FUNCTION: SHH 0x104d20f0 ?Add@?$TArray@UTRoundRangeInformation@@@@QAEHABUTRoundRangeInformation@@@Z
template int TArray<TRoundRangeInformation>::Add(TRoundRangeInformation const&);
// FUNCTION: SHH 0x104d2260 ?Erase@?$TArray@UTRoundRangeInformation@@@@QAEXPAUTRoundRangeInformation@@0@Z
template void TArray<TRoundRangeInformation>::Erase(TRoundRangeInformation*, TRoundRangeInformation*);
// FUNCTION: SHH 0x104d2370 ?SetAllocLength@?$TArray@UTRoundRangeInformation@@@@QAEXH@Z
template void TArray<TRoundRangeInformation>::SetAllocLength(int);
// FUNCTION: SHH 0x104d25b0 ?Expand@?$TArray@UTRoundRangeInformation@@@@AAEXH@Z
template void TArray<TRoundRangeInformation>::Expand(int);
// FUNCTION: SHH 0x104d2730 ?Allocate@?$TArray@UTRoundRangeInformation@@@@CAPAUTRoundRangeInformation@@H@Z
template TRoundRangeInformation* TArray<TRoundRangeInformation>::Allocate(int);
// FUNCTION: SHH 0x104d2780 ?MoveToNewBuffer@?$TArray@UTRoundRangeInformation@@@@AAEXXZ
template void TArray<TRoundRangeInformation>::MoveToNewBuffer();
// FUNCTION: SHH 0x104cfa10 ??_G?$TArray@UTRoundRangeInformation@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104ce8d0 ??1?$TArray@UTWorldTraceOutput@tests@physics@@@@UAE@XZ

template TArray<physics::tests::TWorldTraceOutput>::~TArray();
// FUNCTION: SHH 0x104ce9e0 ?OnHeapSwitch@?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEXXZ

template void TArray<physics::tests::TWorldTraceOutput>::OnHeapSwitch();
// FUNCTION: SHH 0x104cea20 ?OnHeapReset@?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEXXZ

template void TArray<physics::tests::TWorldTraceOutput>::OnHeapReset();
// FUNCTION: SHH 0x104cfa50 ??_G?$TArray@UTWorldTraceOutput@tests@physics@@@@UAEPAXI@Z


// FUNCTION: SHH 0x104d2860 ?CreateInstance@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAEPAUIInstance@@XZ

template IInstance* TScriptDefTemplate<IBulletTracerStripFX>::CreateInstance();
// FUNCTION: SHH 0x104d29e0 ?GetTypeInfo@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAE?AUTTypeInfoPrim@@XZ

template TTypeInfoPrim TScriptDefTemplate<IBulletTracerStripFX>::GetTypeInfo();
// FUNCTION: SHH 0x104d2a10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIBulletTracerStripFX@@@@MAEPAUIInstance@@XZ

template IInstance* TScriptDefTemplate<IBulletTracerStripFX>::CreateDefaultInstance();
// FUNCTION: SHH 0x104d2db0 ??_G?$TScriptDefTemplate@UIBulletTracerStripFX@@@@UAEPAXI@Z

#include "TFXStripTracer.h"

// FUNCTION: SHH 0x104cd7d0 ??C?$TResource@UTFXStripTracerTemplate@@@@QAEPAUTFXStripTracerTemplate@@XZ
template TFXStripTracerTemplate* TResource<TFXStripTracerTemplate>::operator->();
// FUNCTION: SHH 0x104cd930 ?Allocate@?$TResource@UTFXStripTracerTemplate@@@@QAE_NW4RESOURCETYPE@@@Z
// FUNCTION: SHH 0x104cdb30 ?GetOptionsList@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb40 ?GetTemplateOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb50 ?GetEmitterOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb60 ?GetParticleOptions@TFXTemplate@@UAEXAAUTOptionsList@@@Z
// FUNCTION: SHH 0x104cdb70 ?GetStripID@TFXStripTemplate@@UBEPBDXZ
// FUNCTION: SHH 0x104cdb80 ?GetType@TFXStripTemplate@@UBE?AW4TFXType@@XZ
// FUNCTION: SHH 0x104cdba0 ?GetName@TFXStripTemplate@@UBEPBDXZ
// FUNCTION: SHH 0x104cdbc0 ?SetName@TFXStripTemplate@@UAEXPBD@Z
// FUNCTION: SHH 0x104cdbd0 ?IsNamed@TFXStripTemplate@@UBE_NPBD@Z
// FUNCTION: SHH 0x104cdc10 ?toString@TFXStripTemplate@@UBE?AUTString@@XZ
// FUNCTION: SHH 0x104cdc50 ?GetBindingCount@TFXStripTemplate@@UBEHXZ
// FUNCTION: SHH 0x104cdc60 ?GetBindingName@TFXStripTemplate@@UBEPBDH@Z
// FUNCTION: SHH 0x104cdc80 ?SetDefaultBinding@TFXStripTemplate@@UAE_NHABUTVector@@@Z
// FUNCTION: SHH 0x104cdca0 ?GetDefaultBinding@TFXStripTemplate@@UBE_NHAAUTVector@@@Z
// FUNCTION: SHH 0x104cdd70 ?IsTypeOf@TFXStripTemplate@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104cddf0 ?IsTypeOf@TFXTemplate@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104cdee0 ??_GTFXStripTracerTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x104cdf20 ??1TFXStripTemplate@@UAE@XZ
// FUNCTION: SHH 0x104ce020 ??1TFXModAttribute@@QAE@XZ
// FUNCTION: SHH 0x104ce030 ??1TFXModTexUVAttribute@@QAE@XZ
// FUNCTION: SHH 0x104ce040 ??1TFXTemplate@@UAE@XZ
// FUNCTION: SHH 0x104ce060 ??1TFXStripWaveDeformer@@QAE@XZ

// FUNCTION: SHH 0x104cd240 ??1TProjectileTemplate@@QAE@XZ
// FUNCTION: SHH 0x104cd3c0 ?Render@TProjectile@@UAEXXZ
// FUNCTION: SHH 0x104cd3d0 ?Render_Debug@TProjectile@@UAEXXZ
// FUNCTION: SHH 0x104cd460 ??1TProjectile@@UAE@XZ
// FUNCTION: SHH 0x104cd480 ??0TRigidBodyProps@physics@@QAE@W4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x104cd650 ??1TAreaInformation@@QAE@XZ
// FUNCTION: SHH 0x104cd6c0 ??0TAreaInformation@@QAE@XZ
// FUNCTION: SHH 0x104d2cb0 ?IsTypeOf@IStripFX@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x104cd3e0 ??_GTProjectile@@UAEPAXI@Z
// FUNCTION: SHH 0x104cd420 ??_GTWeaponProjectile@@UAEPAXI@Z
// FUNCTION: SHH 0x104ce790 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundTemplate@@00@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TRoundTemplate>(char const*, TRoundTemplate&, char const*, char const*);
// FUNCTION: SHH 0x104ceed0 ??$XML_ElementList@UTRoundRangeInformation@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTRoundRangeInformation@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TRoundRangeInformation>(char const*, TArray<TRoundRangeInformation>&, int);
// FUNCTION: SHH 0x104cf0d0 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorMotion@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorMotion>(char const*, TRoundBehaviorMotion&, char const*, char const*);
// FUNCTION: SHH 0x104cf210 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorHoming@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorHoming>(char const*, TRoundBehaviorHoming&, char const*, char const*);
// FUNCTION: SHH 0x104cf350 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorExplosive@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorExplosive>(char const*, TRoundBehaviorExplosive&, char const*, char const*);
// FUNCTION: SHH 0x104cf490 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorCollision@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorCollision>(char const*, TRoundBehaviorCollision&, char const*, char const*);
// FUNCTION: SHH 0x104cf5d0 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorGrow@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorGrow>(char const*, TRoundBehaviorGrow&, char const*, char const*);
// FUNCTION: SHH 0x104cf710 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyFormatter@@QAEXPBDAAUTRoundBehaviorLight@@00@Z
template void TXMLPropertyFormatter::XML_Element<TRoundBehaviorLight>(char const*, TRoundBehaviorLight&, char const*, char const*);
// FUNCTION: SHH 0x104cf850 ??$XML_Element@UTAreaInformation@@@TXMLPropertyFormatter@@QAEXPBDAAUTAreaInformation@@00@Z
template void TXMLPropertyFormatter::XML_Element<TAreaInformation>(char const*, TAreaInformation&, char const*, char const*);
// FUNCTION: SHH 0x104d0170 ??$XML_Element@UTRoundTemplate@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundTemplate@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundTemplate>(TXMLPropertyFormatter&, char const*, TRoundTemplate&, char const*, char const*);
// FUNCTION: SHH 0x104d0a90 ??$XML_Element@UTRoundBehaviorMotion@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorMotion@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorMotion>(TXMLPropertyFormatter&, char const*, TRoundBehaviorMotion&, char const*, char const*);
// FUNCTION: SHH 0x104d0d30 ??$XML_Element@UTRoundBehaviorHoming@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorHoming@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorHoming>(TXMLPropertyFormatter&, char const*, TRoundBehaviorHoming&, char const*, char const*);
// FUNCTION: SHH 0x104d0fd0 ??$XML_Element@UTRoundBehaviorExplosive@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorExplosive@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorExplosive>(TXMLPropertyFormatter&, char const*, TRoundBehaviorExplosive&, char const*, char const*);
// FUNCTION: SHH 0x104d1270 ??$XML_Element@UTRoundBehaviorCollision@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorCollision@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorCollision>(TXMLPropertyFormatter&, char const*, TRoundBehaviorCollision&, char const*, char const*);
// FUNCTION: SHH 0x104d1510 ??$XML_Element@UTRoundBehaviorGrow@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorGrow@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorGrow>(TXMLPropertyFormatter&, char const*, TRoundBehaviorGrow&, char const*, char const*);
// FUNCTION: SHH 0x104d17b0 ??$XML_Element@UTRoundBehaviorLight@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTRoundBehaviorLight@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TRoundBehaviorLight>(TXMLPropertyFormatter&, char const*, TRoundBehaviorLight&, char const*, char const*);
// FUNCTION: SHH 0x104d1a50 ??$XML_Element@UTAreaInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAreaInformation@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TAreaInformation>(TXMLPropertyFormatter&, char const*, TAreaInformation&, char const*, char const*);
