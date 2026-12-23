#include "XMLHeader.h"
#include "ICharacterCapsules.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdMemory.h"
#include "StdTime.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"
#include "ScriptCharacter.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdTimer.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "SceneBoneAnimAPI.h"
#include "../../GHavokPhysics/HavokCollisionTests.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ILevelProperties.h"
#include "SrcCore\GHavokPhysics\HavokPhysicsManager.h"
#include "../../GHavokPhysics/HavokWorld.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
// include: c:\slayer\PC
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "AttackTable.h"
#include "GAttackCollision.h"
#include "AIDebugStateNames.h"






















// Starts as an invalid capsule that is tied to no bone and can neither hit nor be hit.
TRegisterCapsule::TRegisterCapsule() // FUNCTION: SHH 0x1055eca0
	: index(-1), valid(false), boneIndex(-1), enabledOffensive(false), enabledDefensive(false), pCreatedFrom(0), m_scriptDef(0)
{
}

INSTANCE_IMPLEMENT(ICharacterCapsules, IObject) // FUNCTION: SHH 0x1055ecf0 // FUNCTION: SHH 0x1055ed00 // FUNCTION: SHH 0x1055ed10 // FUNCTION: SHH 0x1055ed20 // FUNCTION: SHH 0x1055ed30
ICharacterCapsules::ICharacterCapsules() : m_offensiveEnabled(0), m_defensiveEnabled(0), m_homingEnabled(0) // FUNCTION: SHH 0x1055ed70
{
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK40;
	m_canDeleteIfStatic = true;
	managerSortOrder = 2;
	m_timerGroup = 2;
	m_enableGravity = false;
	Sleep_Allow(false);
}
// Nothing to release here; the capsules' physics bodies belong to the base object's physics data.
ICharacterCapsules::~ICharacterCapsules() // FUNCTION: SHH 0x1055ee90
{







}

// Builds an offensive and a defensive hit capsule for each mesh capsule that the character's script lists, and
// enables the defensive ones. Fails in levels marked as having no action.
bool ICharacterCapsules::Init() // FUNCTION: SHH 0x1055ef70
{
	if (!IObject::Init())
		return false;


	if (m_defensiveCapsules.Length() && Mem_DataIsInGlobalHeap(this))
		return true;

	if (ILevelProperties::GetGlobalInstance() && ILevelProperties::GetGlobalInstance()->m_noActionLevel)
		return false;

	const TArray<const TMeshCapsuleInfo::TCapsule*>& meshCapsules = m_pOwner->m_pMesh->GetMeshCapsules();
	TArray<const TMeshCapsuleInfo::TCapsule*> loadedCapsules;
	loadedCapsules.Clear();
	loadedCapsules.Reserve(meshCapsules.Length());
	const TArray<scripting::TCollisionDef>& collisionList = m_pOwner->m_script->GetCapsuleCollisionList();
	for (int i = 0; i < collisionList.Length(); i++)
	{
		for (int j = 0; j < meshCapsules.Length(); j++)
		{
			if (meshCapsules[j]->m_name == collisionList[i].m_name)
			{
				loadedCapsules.Add(meshCapsules.At(j));
				break;
			}
		}
	}



	int count = loadedCapsules.Length();
	if (count)
	{
		float scale = m_pOwner->Render_GetScale();




		Mem_PushCategory("Character capsules", MEMORYGROUP_PROGRAMMING);
		m_dList.SetLength(count, TRegisterCapsule());
		m_offensiveCapsuleDefs.SetLength(count, TCapsuleDef());
		m_defensiveCapsuleDefs.SetLength(count, TCapsuleDef());
		Mem_PopCategory("Character capsules");

		for (int i = 0; i < count; i++)
		{
			const TMeshCapsuleInfo::TCapsule* capsule = loadedCapsules.At(i);

			TRegisterCapsule& capReg = m_dList[i];
			TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs[i];
			TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs[i];

			capReg.pCreatedFrom = capsule;
			capReg.radiusScale = 1.0f;
			capReg.lengthScale = 1.0f;
			capReg.boneIndex = -1;
			capReg.m_bhomingTarget = false;
			capReg.m_scriptDef = m_pOwner->m_script->FindCollisionDef(capsule->m_name);
			capReg.m_stickyDef = m_pOwner->m_script->FindStickyCapDef(capsule->m_name);
			offensiveDef.m_endPoint1 = capsule->m_endPoint1;
			offensiveDef.m_endPoint2 = capsule->m_endPoint2;
			defensiveDef.m_endPoint1 = capsule->m_endPoint1;
			defensiveDef.m_endPoint2 = capsule->m_endPoint2;


			ASSERTMSG(capReg.m_scriptDef, "Unknown capsule loading error! Tell Dave.");

			capReg.enabledOffensive = false;
			capReg.enabledDefensive = false;
			capReg.index = i;

			capReg.boneIndex = TAnimationAPI::Skel_GetBoneIndex(m_pOwner->m_pMesh->GetSkelInst(), capsule->m_boneName);
			capReg.valid = capReg.boneIndex != -1;

			offensiveDef.m_radius = defensiveDef.m_radius = capsule->m_radius * scale;
			offensiveDef.m_enabled = false;
			defensiveDef.m_enabled = false;
		}
	}
	else
	{
		Warning(WARNING_Scripting, TErrorString("Character '%s' has not loaded any capsules.", m_pOwner->GetScriptName()));
	}


	physics::TObjectParams params;
	params.m_updateOwnerPosition = false;
	physics::InitPhysics(this, params);

	physics::TRigidBodyProps capsuleProps;
	capsuleProps.m_motionType = physics::TRigidBodyProps::Keyframed;
	capsuleProps.m_data.m_options = physics::TRigidBodyData::CalculateMass;

	m_offensiveCapsules.Reserve(m_offensiveCapsuleDefs.Length());
	for (int i = 0; i < m_offensiveCapsuleDefs.Length(); i++)
	{
		const TCapsuleDef& def = m_offensiveCapsuleDefs[i];
		TOffensiveCapsuleState capState;


		capState.m_radius = def.m_radius;
		capState.m_length = (def.m_endPoint1 - def.m_endPoint2).Length() + def.m_radius * 2.0f;
		m_offensiveCapsules.Add(capState);
	}

	capsuleProps.m_myClass = PHYSICS_CLASS_DEFENSIVECAPSULE; // The group filter replaces this initial class value.
	const int systemGroup = physics::TPhysicsManager::Instance()->GetWorld()->GetWorldCollisionFilter()->getNewSystemGroup();
	capsuleProps.m_myClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::calcFilterInfo(PHYSICS_CLASS_DEFENSIVECAPSULE, systemGroup));
	capsuleProps.m_debugColor.r = 1.0f;
	capsuleProps.m_debugColor.g = 1.0f;
	capsuleProps.m_debugColor.b = 2.0f;
	capsuleProps.m_debugColor.a = 0.5f;

	m_defensiveCapsules.Reserve(m_defensiveCapsuleDefs.Length());
	for (int i = 0; i < m_defensiveCapsuleDefs.Length(); i++)
	{
		const TCapsuleDef& def = m_defensiveCapsuleDefs[i];
		const TRegisterCapsule& capReg = m_dList[i];
		if (capReg.valid)
		{
			physics::TCapsuleProps cap(def.m_endPoint1, def.m_endPoint2, def.m_radius);
			capsuleProps.m_userData = &m_dList[i];
			physics::TRigidBody* rep = physics::collision::CreateRigidBody(this, capsuleProps, physics::CreateShape(cap));
			m_defensiveCapsules.Add(rep);
		}
		else
		{
			m_defensiveCapsules.Add(0);
		}
	}


	for (int i = 0; i < m_dList.Length(); i++)
	{
		const TRegisterCapsule& capReg = m_dList[i];
		TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs[i];
		TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs[i];
		// Retail retrieves the offensive state before placing the defensive body.
		const TOffensiveCapsuleState& capState = m_offensiveCapsules[i];
		physics::TRigidBody* rep = m_defensiveCapsules.At(i);
		if (rep)
		{
			TMatrix4 transform;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pOwner->m_pMesh->GetSkelInst(), capReg.boneIndex, transform);
			defensiveDef.m_transform = transform;
			offensiveDef.m_transform = transform;
			rep->SetWorldTarget(transform);
		}
	}

	Cap_DefenseStatusAll(true);

	return true;
}


// Ghosts the capsules along with their character and disables the defensive bodies, so that attacks pass
// through.
void ICharacterCapsules::Ghost() // FUNCTION: SHH 0x1055ff80
{
	Parent::Ghost();

	for (int i = 0, iEnd = m_defensiveCapsules.Length(); i < iEnd; i++)
	{
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
			body->Disable();
	}
}

// Moves the capsules back onto their bones and enables all defensive bodies, even any that were switched off.
void ICharacterCapsules::UnGhost() // FUNCTION: SHH 0x1055fff0
{
	Parent::UnGhost();



	TGTickParams params;
	params.elapsed = TTickTime::m_tickTime;
	UpdateCapsules(params, false);

	for (int i = 0, iEnd = m_defensiveCapsules.Length(); i < iEnd; i++)
	{
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
			body->Enable();
	}
}

// Follows the bones and tests active attack capsules for hits, unless the owner is asleep or its tick is off.
void ICharacterCapsules::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10560090
{
	if (m_pOwner->IsHordeManaged()) return;
	if (m_pOwner->m_sleepData.Asleep()) return;
	if (m_pOwner->m_bTickDisabledViaCinematics) return;
	TTimerManager::PushTimer(__FILE__, __LINE__, "ICharacterCapsules");
	UpdateCapsules(params, true);

	TMatrix4 world;
	m_pOwner->Mtx_GetCapsuleMatrix(world);
	Mtx_SetWorld(world, false);

	TDebugDrawOptions drawOptions;

	Render_Debug(drawOptions);
	TTimerManager::PopTimer(__FILE__, __LINE__);
}


// Moves the capsules to the current bone positions and updates the radius of the active attack capsules. With
// bUpdateOffensive it also tests those for hits. Does nothing while the owner is disabled.
void ICharacterCapsules::UpdateCapsules(const TGTickParams& params, bool bUpdateOffensive) // FUNCTION: SHH 0x10560190
{
	if (m_pOwner->Disabled())
		return;

	TMatrix4 world;
	m_pOwner->Mtx_GetCapsuleMatrix(world);
	TMatrix4 ownerInverse;
	Matrix4Inverse(&ownerInverse, &world);

	float scale = m_pOwner->Render_GetScale();

	int boneCount = TAnimationAPI::Skel_GetBoneCount(m_pOwner->m_pMesh->GetSkelInst());

	for (int i = 0; i < m_dList.Length(); i++)
	{
		TRegisterCapsule& capsule = m_dList.At(i);
		TCapsuleDef& defensiveDef = m_defensiveCapsuleDefs.At(i);
		TOffensiveCapsuleState& offensive = m_offensiveCapsules.At(i);

		TCapsuleDef& offensiveDef = m_offensiveCapsuleDefs.At(i);
		physics::TRigidBody* body = m_defensiveCapsules.At(i);
		if (body)
		{
			TMatrix4 transform;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pOwner->m_pMesh->GetSkelInst(), capsule.boneIndex, transform);
			defensiveDef.m_transform = transform;
			offensiveDef.m_transform = transform;
			body->SetWorldTarget(transform);

			offensive.m_lastPosition = offensive.m_position;
			offensive.m_position = transform.rl;
			offensive.m_dirty = true;

			if (offensive.m_enabled)
				offensive.m_radius = MathMax(defensiveDef.m_radius * capsule.radiusScale, offensive.m_length * capsule.lengthScale * 0.5f);
		}
	}

	if (bUpdateOffensive)
		UpdateOffensive(params);
}
void ICharacterCapsules::UpdateOffensive(const TGTickParams& params) // FUNCTION: SHH 0x105604c0
{
	for (int i = 0; i < m_offensiveCapsules.Length(); i++)
	{
		TOffensiveCapsuleState& state = m_offensiveCapsules.At(i);
		TCapsuleDef& def = m_offensiveCapsuleDefs.At(i);

		if (state.m_enabled && state.m_dirty)
		{
			state.m_dirty = false;

			physics::tests::TWorldTraceOutput output;
			static TArray<IObject*> ignoreList;
			ignoreList.Clear();
			ignoreList.Add(this);

			TVector vEp1 = *def.m_transform.Get_Matrix3() * def.m_endPoint1;
			TVector vEp2 = *def.m_transform.Get_Matrix3() * def.m_endPoint2;

			int hits = 0;
			unsigned int testAgainstClass = (1 << PHYSICS_CLASS_SCENE) | (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_DYNAMIC) | (1 << PHYSICS_CLASS_DEFENSIVECAPSULE) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_SOLID) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_INVISIBLE);
			while (hits < 3)
			{
				if (physics::tests::CapsuleTrace(output, state.m_lastPosition, state.m_position, vEp1, vEp2, state.m_radius, testAgainstClass, &ignoreList))
				{
					TEventParams_Bump params;
					params.m_contactPoint = output.m_details.contactPoint;
					params.m_normal = output.m_details.normal;
					params.m_incomingVelocity = TVector(0.0f, 0.0f, 0.0f);
					params.m_rep = 0;
					params.m_otherRep = output.m_rep;
					params.m_time = output.m_details.t;
					params.m_pTouched = output.m_hitObject;
					params.m_surfaceMaterialId = output.m_details.m_surfaceMaterialId;
					TRegisterCapsule& capsule = m_dList.At(i);
					Event_HitDefensiveCapsule(&capsule, params);
					if (output.m_hitObject)
						ignoreList.Add(output.m_hitObject);
					else
						testAgainstClass &= ~(1 << PHYSICS_CLASS_SCENE);
					hits++;
				}
				else
				{
					break;
				}
			}
		}
	}
}





// Draws the active attack capsules when physics drawing is switched on: their last position in faint yellow and
// their current one in red.
void ICharacterCapsules::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x105608f0
{
	TMatrix4 mWorld(true);
	if (IStandard->base.pIF->pDynamicParams->drawPhysics)
	{
		for (int i = 0; i < m_offensiveCapsules.Length(); i++)
		{
			TOffensiveCapsuleState& state = m_offensiveCapsules[i];
			if (state.m_enabled)
			{
				physics::TRigidBody*& body = m_defensiveCapsules[i];
				if (!body)
					continue;

				TCapsuleDef& def = m_offensiveCapsuleDefs[i];
				TVector vEp1World = def.m_transform * def.m_endPoint1;
				TVector vEp2World = def.m_transform * def.m_endPoint2;

				TMatrix4 mCapsuleWorld;
				mCapsuleWorld.ry = (vEp2World - vEp1World).Normal();
				mCapsuleWorld.rx = mCapsuleWorld.ry % TVector::UNITZ;
				mCapsuleWorld.rz = mCapsuleWorld.rx % mCapsuleWorld.ry;

				mCapsuleWorld.rl = state.m_lastPosition;
				TRnd3DPrim::Cylinder(mCapsuleWorld, state.m_radius, state.m_length, TRGBA(0.1f, 1.0f, 1.0f, 0.0f), 8, 8, false, true, -1);

				mCapsuleWorld.rl = state.m_position;
				TRnd3DPrim::Cylinder(mCapsuleWorld, state.m_radius, state.m_length, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 8, 8, false, true, -1);

				TRnd3DPrim::Sphere(vEp1World, state.m_radius, TRGBA(0.2f, 1.0f, 1.0f, 0.0f), 8, 8, false, true, -1);
				TRnd3DPrim::Sphere(vEp2World, state.m_radius, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), 8, 8, false, true, -1);
			}
		}
	}
}



// Called when one of this character's attack capsules touches something. A breakable object takes the attack's
// damage. Another character gets a reaction to the attack, unless the current sequence may not hit it (again),
// has no valid attack data, or is a grab aimed at someone else.
void ICharacterCapsules::Event_HitDefensiveCapsule(TRegisterCapsule* attacker, const TEventParams_Bump& params) // FUNCTION: SHH 0x10560d80
{
	ICharacterCapsules* other = rtti_cast<ICharacterCapsules>(params.m_pTouched);

	TGTargetProspect aProspect;
	aProspect.type = GTARGETTYPE_NONE;


	if (params.m_pTouched)
	{
		TGTargeterTransform aTransform;

		aTransform.invRotation = TMatrix3::IDENTITY;
		aTransform.pos = TVector::ZERO;

		params.m_pTouched->GetAsTarget(aProspect, m_pOwner, aTransform);
	}

	if (aProspect.type == GTARGETTYPE_BREAKABLE)
	{
		if (m_pOwner->pScriptData->pState->SeqCollision_CanHit(params.m_pTouched))
		{
			TAttackInfo attackInfo;
			bool bExitEarly = false;
			scripting::TScrSequenceInstanceData* pSequenceData = m_pOwner->m_script->GetSequenceData(m_pOwner->m_script->GetPrimarySequence()->GetSeqIndex());



			if (pSequenceData->attackTableEntry == -1 && pSequenceData->tableIndex == 0)
			{



				bExitEarly = true;
			}
			int nAttackIndex = pSequenceData->attackTableEntry;
			const scripting::TScriptCharacter* pScrAttacker = m_pOwner->m_script;



			if (!pScrAttacker->m_attackTable[pSequenceData->tableIndex]->Get(attackInfo, nAttackIndex))
			{



				bExitEarly = true;
			}
			// The breakable branch computes bExitEarly and never reads it (R36).
			m_pOwner->pScriptData->pState->SeqCollision_MarkForDisable(params.m_pTouched);
			TGDamage damage;
			damage.damage = attackInfo.damage;
			damage.pObject = params.m_pTouched;
			damage.pObjectAttacker = m_pOwner;
			damage.vImpactPoint = params.m_contactPoint;
			damage.vImpactVelocity = params.m_incomingVelocity;
			TGO::Object_Damage(params.m_pTouched, damage);
		}
		return;
	}

	if (!other)
		return;

	int defSubIndex = -1;
	for (int i = 0; i < other->m_defensiveCapsules.Length(); i++)
		if (other->m_defensiveCapsules[i] == params.m_otherRep)
			defSubIndex = i;

	if (defSubIndex != -1)
	{
		if (m_pOwner->pScriptData->pState->SeqCollision_CanHit(other->m_pOwner))
		{
			TAttackInfo attackInfo;
			bool bExitEarly = false;
			scripting::TScrSequenceInstanceData* pSequenceData = m_pOwner->m_script->GetSequenceData(m_pOwner->m_script->GetPrimarySequence()->GetSeqIndex());



			if (pSequenceData->attackTableEntry == -1 && pSequenceData->tableIndex == 0)
			{


				bExitEarly = true;
			}
			int nAttackIndex = pSequenceData->attackTableEntry;
			const scripting::TScriptCharacter* pScrAttacker = m_pOwner->m_script;



			if (!pScrAttacker->m_attackTable[pSequenceData->tableIndex]->Get(attackInfo, nAttackIndex))
			{


				bExitEarly = true;
			}

			m_pOwner->pScriptData->pState->SeqCollision_MarkForDisable(other->m_pOwner);
			if (bExitEarly)
			{
				m_pOwner->pScriptData->pState->SeqCollision_ClearDisable();
				return;
			}

			ICharacter* defender = other->m_pOwner;
			TRegisterCapsule* defenderCapsule = &other->m_dList.At(defSubIndex);



			// pCap is never read (R36).
			const TMeshCapsuleInfo::TCapsule* pCap = defenderCapsule->pCreatedFrom;

			if (!(attackInfo.flags & 1) || m_pOwner->pScriptData->m_pTargetFinder->GetTarget() == defender->GetID())
			{
				scripting::TSequence* attackSequenceToReactFrom = m_pOwner->pState->GetCurrentSequence();
				TAttackCollision data;
				data.m_pAttacker = m_pOwner;
				data.m_pDefender = defender;
				data.m_attackerLabel = m_pOwner->pState->m_label;
				data.m_pAttackSequence = attackSequenceToReactFrom;
				data.m_pUseWeaponTable = NULL;
				data.m_pUseGrappleTable = m_pOwner->pScriptData->interact.pGrappleTable;


				data.m_attackerWorldPoint = params.m_contactPoint;

				TVector attackLineZ = defender->Mtx_GetPosition() - m_pOwner->Mtx_GetPosition();
				attackLineZ.y = 0.0f;
				attackLineZ.Normalize();
				m_pOwner->pScriptData->pState->GetForcedVelocityDir(data.m_attackerWorldVelocity, attackLineZ, attackLineZ);
				data.m_boneData.m_pAttackerCapsule = attacker; data.m_boneData.m_pDefenderCapsule = defenderCapsule;

				m_pOwner->Event_PreHitReactingCharacter(params, data, defender);

				defender->pScriptData->Activate();
				defender->Reaction_Call(&params, data, NULL);
				m_pOwner->pScriptData->Activate();

				m_pOwner->Event_HitReactingCharacter(params, data, defender);
			}
		}
	}
}
// Turns one defensive capsule on or off. The character can only be hit through enabled ones.
void ICharacterCapsules::Cap_DefenseStatus(int index, bool enabled) // FUNCTION: SHH 0x105616e0
{
	Mem_PushCategory("ICharacterCapsules::Cap_DefenseStatus", MEMORYGROUP_PROGRAMMING);

	TCapsuleDef& def = m_defensiveCapsuleDefs.At(index);

	if (def.m_enabled != enabled)
		m_defensiveEnabled += enabled ? 1 : -1;
	def.m_enabled = enabled;


	physics::TRigidBody* body = m_defensiveCapsules.At(index);
	if (body)
	{
		body->SetWorldTransform(def.m_transform);
		if (enabled)
			body->Enable();
		else
			body->Disable();
	}

	Mem_PopCategory("ICharacterCapsules::Cap_DefenseStatus");
}
// Turns one offensive capsule on or off. Only enabled ones are tested for hits on others.
void ICharacterCapsules::Cap_OffenseStatus(int index, bool enabled) // FUNCTION: SHH 0x105617b0
{
	if (m_offensiveCapsuleDefs[index].m_enabled != enabled)
		m_offensiveEnabled += enabled ? 1 : -1;
	m_offensiveCapsuleDefs.At(index).m_enabled = enabled;
	m_offensiveCapsules.At(index).m_enabled = enabled;
}
// Turns all defensive capsules on or off, which decides whether the character can be hit at all.
void ICharacterCapsules::Cap_DefenseStatusAll(bool enabled) // FUNCTION: SHH 0x10561840
{
	for (int i = 0; i < m_defensiveCapsules.Length(); i++)
		Cap_DefenseStatus(i, enabled);
}
// Turns all offensive capsules on or off, for example off when a sequence ends.
void ICharacterCapsules::Cap_OffenseStatusAll(bool enabled) // FUNCTION: SHH 0x10561890
{
	for (int i = 0; i < m_offensiveCapsules.Length(); i++)
		Cap_OffenseStatus(i, enabled);
}
// Does nothing and is never called.
void ICharacterCapsules::Cap_SetPermanent(TRegisterCapsule* capsule, bool enabled) // FUNCTION: SHH 0x105618e0
{

}
// Does nothing, although it is called for the bones of a material group that is switched on.
void ICharacterCapsules::Cap_EnablePermanent(TRegisterCapsule* capsule) // FUNCTION: SHH 0x105618f0
{

}
// Does nothing, although it is called for the bones of a material group that is switched off.
void ICharacterCapsules::Cap_DisablePermanent(TRegisterCapsule* capsule) // FUNCTION: SHH 0x10561900
{

}
// Returns the capsule stored with a defensive physics body, or 0 if the object is not a rigid body.
TRegisterCapsule* ICharacterCapsules::GetRegisterCapsule(const physics::TCollisionRep* rep) // FUNCTION: SHH 0x10561910 // Open. Confirm the property reference and cast with match.exe.
{
	const physics::TRigidBody* body = rtti_cast<const physics::TRigidBody>(rep);
	if (body)
	{
		const physics::TRigidBodyProps& props = body->GetProps();
		return static_cast<TRegisterCapsule*>(props.m_userData);
	}
	return 0;
}
void ICharacterCapsules::Cap_HomingState(int index, bool enabled) // FUNCTION: SHH 0x10561950
{
	if (m_dList[index].m_bhomingTarget != enabled)
	{
		m_homingEnabled += enabled ? 1 : -1;
		m_dList.At(index).m_bhomingTarget = enabled;

		int found = -1;
		for (int i = 0; i < m_homingCapsules.Length(); i++)
		{
			if (m_homingCapsules[i] == &m_dList[index])
			{
				found = index;
				break;
			}
		}

		if (found != -1)
		{
			if (enabled)
				m_homingCapsules.Add(&m_dList.At(found));
			else
				m_homingCapsules.Remove(found);
		}
	}
}
// Meant to find the nearest homing capsule in range. The list is never filled, so the result is always -1.
int ICharacterCapsules::GetHomingCapsule(const TVector& v, const TAITrans& trans) const // FUNCTION: SHH 0x10561a80
{
	if (m_homingCapsules.Length() == 0)
		return -1;
	if (m_homingCapsules.Length() == 1)
		return m_homingCapsules[0]->index;

	float bestDistanceSquared = 1.0e38f;
	int bestIndex = -1;
	float minRangeSquared = trans.minRange * trans.minRange;
	float maxRangeSquared = trans.maxRange * trans.maxRange;

	for (int i = 0; i < m_homingCapsules.Length(); ++i)
	{
		const TRegisterCapsule* capsule = m_homingCapsules[i];
		TVector delta = GetCapsuleCenter(i) - v;
		float distanceSquared = delta.LengthSquared();
		float height = Mtx_GetWorld().rl.y - v.y;
		delta.y = 0.0f;
		float horizontalDistanceSquared = delta.LengthSquared();
		if (distanceSquared < bestDistanceSquared && horizontalDistanceSquared > minRangeSquared && horizontalDistanceSquared < maxRangeSquared
			&& height > trans.minVertRange && height < trans.maxVertRange)
		{
			bestIndex = i; // The multi-capsule search returns the list position.
			bestDistanceSquared = distanceSquared;
		}
	}
	return bestIndex;
}
int ICharacterCapsules::GetCapsuleIndex(const physics::TCollisionRep* rep) // FUNCTION: SHH 0x10561c70
{
	void* userData = rep->GetUserData();


	if (userData)
	{
		TRegisterCapsule* reg = (TRegisterCapsule*)userData;
		return reg->index;
	}
	return -1;
}
// Returns the index of the first capsule attached to this bone, or -1 if there is none.
int ICharacterCapsules::GetCapsuleIndex(short BoneIndex) // FUNCTION: SHH 0x10561cb0
{
	for (unsigned int i = 0, iEnd = m_dList.Length(); i < iEnd; i++)
	{
		if (m_dList[i].boneIndex == BoneIndex)
			return i;
	}
	return -1;
}
// Returns a defensive capsule's physics body; 0 for a bad index or a capsule whose bone was not found.
physics::TRigidBody* ICharacterCapsules::GetCapsuleRigidBody(int capsuleIndex) // FUNCTION: SHH 0x10561d20
{
	if (capsuleIndex > -1 && capsuleIndex < m_defensiveCapsules.Length())
		return m_defensiveCapsules.At(capsuleIndex);
	return 0;
}
// Returns the world position halfway between the end points of a defensive capsule.
TVector ICharacterCapsules::GetCapsuleCenter(int index) const // FUNCTION: SHH 0x10561d70
{
	const TCapsuleDef& cap = m_defensiveCapsuleDefs.At(index);

	TVector ep1 = cap.m_transform * cap.m_endPoint1;
	TVector ep2 = cap.m_transform * cap.m_endPoint2;
	return (ep1 + ep2) * 0.5f;
}


// Template instances and compiler-generated functions in this object:
// FUNCTION: SHH 0x10562bc0 ??_EICharacterCapsules@@UAEPAXI@Z
// FUNCTION: SHH 0x10562cf0 ??0?$TArray@UTRegisterCapsule@@@@QAE@XZ
// FUNCTION: SHH 0x10562d70 ??1?$TArray@UTRegisterCapsule@@@@UAE@XZ
// FUNCTION: SHH 0x10562e80 ?OnHeapSwitch@?$TArray@UTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10562ec0 ?OnHeapReset@?$TArray@UTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10562fa0 ?SetLength@?$TArray@UTRegisterCapsule@@@@QAEXHABUTRegisterCapsule@@@Z
// FUNCTION: SHH 0x105630b0 ??0?$TArray@UTCapsuleDef@@@@QAE@XZ
// FUNCTION: SHH 0x10563130 ??1?$TArray@UTCapsuleDef@@@@UAE@XZ
// FUNCTION: SHH 0x10563240 ?OnHeapSwitch@?$TArray@UTCapsuleDef@@@@UAEXXZ
// FUNCTION: SHH 0x10563280 ?OnHeapReset@?$TArray@UTCapsuleDef@@@@UAEXXZ
// FUNCTION: SHH 0x10563360 ?SetLength@?$TArray@UTCapsuleDef@@@@QAEXHABUTCapsuleDef@@@Z
// FUNCTION: SHH 0x105634f0 ??0?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAE@XZ
// FUNCTION: SHH 0x10563570 ??1?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAE@XZ
// FUNCTION: SHH 0x10563680 ?OnHeapSwitch@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEXXZ
// FUNCTION: SHH 0x105636c0 ?OnHeapReset@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEXXZ
// FUNCTION: SHH 0x105637a0 ?Add@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEHABUTOffensiveCapsuleState@ICharacterCapsules@@@Z
// FUNCTION: SHH 0x10563990 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10563a10 ??0?$TArray@PAUTRegisterCapsule@@@@QAE@XZ
// FUNCTION: SHH 0x10563a90 ??1?$TArray@PAUTRegisterCapsule@@@@UAE@XZ
// FUNCTION: SHH 0x10563b80 ?OnHeapSwitch@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10563bc0 ?OnHeapReset@?$TArray@PAUTRegisterCapsule@@@@UAEXXZ
// FUNCTION: SHH 0x10563c80 ?Add@?$TArray@PAUTRegisterCapsule@@@@QAEHABQAUTRegisterCapsule@@@Z
// FUNCTION: SHH 0x10563de0 ?Remove@?$TArray@PAUTRegisterCapsule@@@@QAE_NH@Z
// FUNCTION: SHH 0x10563e50 ??1?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10563f40 ?Clear@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10563fc0 ?OnHeapSwitch@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10564000 ?OnHeapReset@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEXXZ
// FUNCTION: SHH 0x105640c0 ?Add@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEHABQBUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH 0x10564220 ??$rtti_cast@$$CBUTRigidBody@physics@@@@YAPBUTRigidBody@physics@@PBUTRTTI@@@Z
// FUNCTION: SHH 0x10564290 ??_E?$TArray@UTRegisterCapsule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105642d0 ??_E?$TArray@UTCapsuleDef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10564310 ??0TCapsuleDef@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10564610 ??_G?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10564650 ??0TOffensiveCapsuleState@ICharacterCapsules@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10564730 ??_G?$TArray@PAUTRegisterCapsule@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10564770 ??_G?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x105647b0 ?At@?$TArray@UTCollisionDef@scripting@@@@QBEABUTCollisionDef@scripting@@H@Z
// FUNCTION: SHH 0x105648a0 ?Erase@?$TArray@UTRegisterCapsule@@@@QAEXPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH 0x105649a0 ?Expand@?$TArray@UTRegisterCapsule@@@@AAEXH@Z
// FUNCTION: SHH 0x10564a40 ?At@?$TArray@UTCapsuleDef@@@@QAEAAUTCapsuleDef@@H@Z
// FUNCTION: SHH 0x10564b40 ?Erase@?$TArray@UTCapsuleDef@@@@QAEXPAUTCapsuleDef@@0@Z
// FUNCTION: SHH 0x10564c60 ?Expand@?$TArray@UTCapsuleDef@@@@AAEXH@Z
// FUNCTION: SHH 0x10564d00 ?At@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEAAUTOffensiveCapsuleState@ICharacterCapsules@@H@Z
// FUNCTION: SHH 0x10564df0 ?SetAllocLength@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEXH@Z
// FUNCTION: SHH 0x10564f50 ?Expand@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@AAEXH@Z
// FUNCTION: SHH 0x10564ff0 ?MoveToNewBuffer@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@AAEXXZ
// FUNCTION: SHH 0x10565070 ?At@?$TArray@PAUTRegisterCapsule@@@@QAEAAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10565160 ?At@?$TArray@PAUTRegisterCapsule@@@@QBEABQAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10565250 ?Erase@?$TArray@PAUTRegisterCapsule@@@@QAEXPAPAUTRegisterCapsule@@0@Z
// FUNCTION: SHH 0x10565330 ?Expand@?$TArray@PAUTRegisterCapsule@@@@AAEXH@Z
// FUNCTION: SHH 0x105653d0 ?MoveToNewBuffer@?$TArray@PAUTRegisterCapsule@@@@AAEXXZ
// FUNCTION: SHH 0x10565480 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEAAPBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10565570 ?At@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QBEABQBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10565660 ?SetAllocLength@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10565810 ?Expand@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x105658b0 ?MoveToNewBuffer@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10565960 ?SetAllocLength@?$TArray@UTRegisterCapsule@@@@QAEXH@Z
// FUNCTION: SHH 0x10565b90 ?SetAllocLength@?$TArray@UTCapsuleDef@@@@QAEXH@Z
// FUNCTION: SHH 0x10565d40 ?Erase@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@QAEXPAUTOffensiveCapsuleState@ICharacterCapsules@@0@Z
// FUNCTION: SHH 0x10565e50 ?Allocate@?$TArray@UTOffensiveCapsuleState@ICharacterCapsules@@@@CAPAUTOffensiveCapsuleState@ICharacterCapsules@@H@Z
// FUNCTION: SHH 0x10565ea0 ??$UninitializedCopy@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00@Z
// FUNCTION: SHH 0x10565f60 ??$Move@PAUTOffensiveCapsuleState@ICharacterCapsules@@PAU12@@opt@@YAXPAUTOffensiveCapsuleState@ICharacterCapsules@@00@Z
// FUNCTION: SHH 0x10566020 ?SetAllocLength@?$TArray@PAUTRegisterCapsule@@@@QAEXH@Z
// FUNCTION: SHH 0x105661d0 ?Allocate@?$TArray@PAUTRegisterCapsule@@@@CAPAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x10566220 ?Erase@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@QAEXPAPBUTCapsule@TMeshCapsuleInfo@@0@Z
// FUNCTION: SHH 0x10566300 ?Allocate@?$TArray@PBUTCapsule@TMeshCapsuleInfo@@@@CAPAPBUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10566350 ?Allocate@?$TArray@UTRegisterCapsule@@@@CAPAUTRegisterCapsule@@H@Z
// FUNCTION: SHH 0x105663a0 ?Allocate@?$TArray@UTCapsuleDef@@@@CAPAUTCapsuleDef@@H@Z
// FUNCTION: SHH 0x105663f0 ??$UninitializedCopy@PAUTCapsuleDef@@PAU1@@opt@@YAXPAUTCapsuleDef@@00@Z
// FUNCTION: SHH 0x105664f0 ??$Move@PAUTCapsuleDef@@PAU1@@opt@@YAXPAUTCapsuleDef@@00@Z
// FUNCTION: SHH 0x105665f0 ?CreateInstance@?$TScriptDefTemplate@UICharacterCapsules@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10566770 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterCapsules@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x105667a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterCapsules@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10566940 ??_G?$TScriptDefTemplate@UICharacterCapsules@@@@UAEPAXI@Z


















