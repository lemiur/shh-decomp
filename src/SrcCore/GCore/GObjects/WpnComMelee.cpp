// include: c:\slayer\PC
#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "WpnComMelee.h"
struct TAttackTable;
// FUNCTION: SHH 0x10465700 ?At@?$TArray@PAUTAttackTable@@@@QBEABQAUTAttackTable@@H@Z


#include "../../GHavokPhysics/HavokRigidBody.h"
#include "StdRtti.h"

// FUNCTION: SHH 0x10465410 ??$rtti_cast@UTRigidBody@physics@@@@YAPAUTRigidBody@physics@@PAUTRTTI@@@Z

#include "XMLDataLoader.hpp"
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "Slayer\standard\StdBitField.h"
// GLOBAL: SHH 0x118e4794
const char* damageTypeStrings[] = { "None", "Fire" };
static const float DEFAULT_CAPSULE_RADIUS_RATIO = 0.33f;

#include "../../GScriptCore/Scripting.h"
#include "ScriptCharacter.h"
#include "GAttackCollision.h"
#include "AttackTable.h"
#include "GameCharState.h"
#include "CharScriptImplement.h"
#include "AI.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#include "IFXHandleManager.h"
#include "../../GHavokPhysics/HavokCollisionTests.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokRigidBodyApi.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "./PC/StdMathMatrix_pc.hpp"

bool TWeaponComponentMelee::s_bUseOldCollisionMethod = false;





















// Starts with no damage type, all ratings and self damage at 0, and no swing in progress.
TWeaponComponentMelee::TWeaponComponentMelee() // FUNCTION: SHH 0x10460800
: m_DmgType(MELEE_DMG_TYPE_NONE), m_AttackTrample(0.0f), m_WeaponBlockThreshold(0.0f), m_WpnAtkHitSelfDamage(0.0f), m_WpnAtkMissSelfDamage(0.0f), m_WpnClassAtkPower(0), m_WpnClassBlkPower(0), m_MeleeHandedness(0), m_MeleeWpnRating(0), m_PowerLevel(0.0f), m_HitSomething(false), m_lastPosition(0.0f, 0.0f, 0.0f), m_bOnMoreTick(false), dmgType(0)
{
}
// Nothing to release beyond the members.
TWeaponComponentMelee::~TWeaponComponentMelee() // FUNCTION: SHH 0x10460950
{
}


// Starts a melee swing: forgets the objects hit by the last swing and puts the weapon in the use state. Returns
// false if the weapon isn't ready. Accepts other actions without doing anything.
bool TWeaponComponentMelee::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x104609b0
{
	if (actionToFulfill == WEAPON_ACTION_MELEE)
	{
		if (GetOwner()->m_currentState != WEAPONSTATE_READY)
		{
			Log(TString("Weapon wasn't ready"));
			return false;
		}
		m_lastPosition = GetOwner()->Mtx_GetWorld().rl;
		m_HitObjectIDs.Clear();
		SetInUse(true);
		GetOwner()->ChangeState(WEAPONSTATE_USE);
		return true;
	}
	return true;
}





















// Ends the melee swing and makes the weapon ready again. If a swing was in progress, one more tick still checks
// for hits. Always returns true.
bool TWeaponComponentMelee::EndAction(const int actionToFinish) // FUNCTION: SHH 0x10460af0
{
	if (actionToFinish == WEAPON_ACTION_MELEE)
	{
		if (GetInUse())
			m_bOnMoreTick = true;
		SetInUse(false);
		GetOwner()->ChangeState(WEAPONSTATE_READY);
		return true;
	}
	return true;
}













// Applies a hit during a swing. A capsule of another character gives that character its attack reaction, unless
// this swing already hit it. Another mesh takes the damage from the attacker's attack table. Both can damage
// the weapon itself. A bump without an object gets the plain object reaction. Outside a swing, does nothing.
void TWeaponComponentMelee::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10460b50
{
	if (m_bOnMoreTick || (GetInUse() && GetOwner()->m_currentState == WEAPONSTATE_USE))
	{

		if (params.m_pTouched)
		{
			if (ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pTouched))
				output.m_ignoreCollision = true;
			else if (ICharacterCapsules* pCapsules = rtti_cast<ICharacterCapsules>(params.m_pTouched))
			{

				if (pCapsules->m_pOwner->GetID() == GetOwner()->GetOwnerID())
				{
					output.m_ignoreCollision = true;
				}
				else
				{
					if (Ignores(pCapsules))
						return;

					TRegisterCapsule* pCollideCapsule = pCapsules->GetRegisterCapsule(params.m_otherRep);
					if (!pCollideCapsule)
						return;












					ICharacter* pCharacter = pCapsules->m_pOwner;
					ASSERTMSG(pCharacter, "Null character.");

					const TCapsuleDef& def = pCapsules->DefensiveCapsule(pCollideCapsule->index);

					if (pCollideCapsule->valid)
					{



















						pCharacter->DLG.m_lastItemHitBy = GetOwner()->GetID();




						if (!GetOwner()->GetAttackSequence())
							return;

						ICharacter* pOwner = GetOwner()->CharacterOwner();
						TAttackCollision data;

						data.m_pAttacker = GetOwner();

						data.m_pAttackerCharacter = pOwner;

						data.m_pDefender = pCharacter;

						data.m_pAttackSequence = GetOwner()->GetAttackSequence();

						data.m_attackerLabel = GetOwner()->GetAttackLabel();

						data.m_pSpecialReactionTable = GetOwner()->UseReactionTable();

						data.m_pUseWeaponTable = NULL;

						data.m_attackerWorldPoint = GetOwner()->Mtx_GetPosition();

						data.m_attackerWorldVelocity = params.m_incomingVelocity;


						if (data.m_pAttackerCharacter)
						{

							TVector input = data.m_attackerWorldVelocity;
							TVector attackLineZ = pCharacter->Mtx_GetPosition() - data.m_pAttackerCharacter->Mtx_GetPosition();
							attackLineZ.y = 0.0f;
							attackLineZ.Normalize();
							data.m_pAttackerCharacter->pScriptData->pState->GetForcedVelocityDir(data.m_attackerWorldVelocity, attackLineZ, input);
						}

						data.m_boneData.Set(NULL, pCollideCapsule);

						GetOwner()->ModifyAttackData(data);
						pCharacter->Reaction_Call(NULL, data, NULL);

						if (GetOwner()->GetAttackSequence() && data.m_pAttackerCharacter->pScriptData->pState->IsCategory(GetOwner()->GetAttackSequence(), _sqcat_onehit))
							GetOwner()->ClearAttackData();


						m_HitObjectIDs.Add(pCharacter->GetID());


						if (GetOwner()->GetEventProcessor() && GetOwner()->AllowFXImpact())
						{
							GetOwner()->GetEventProcessor()->ProcEvent(TFXEvent(PEM_IMPACT, 2, params.m_normal, params.m_contactPoint));
						}

						if (!pOwner || pOwner->GetAI()->Targets(pCharacter, false))
						{

							TGDamage damage;
							damage.vImpactVelocity = params.m_incomingVelocity;
							ASSERTMSG((damage.vImpactVelocity).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (damage.vImpactVelocity).x, (damage.vImpactVelocity).y, (damage.vImpactVelocity).z, __LINE__, __FILE__));

							damage.damage = m_WpnAtkHitSelfDamage;
							damage.pObject = GetOwner();
							damage.pObjectAttacker = GetOwner();
							damage.vImpactVelocity *= -1.0f;
							if (damage.damage > 0.0)
							{
								TGO::Object_Damage(GetOwner(), damage);
							}
						}
					}
				}
			}
			else if (params.m_pTouched)
			{

				if (Ignores(params.m_pTouched))
				{
					output.m_ignoreCollision = true;
					return;
				}

				if (IMesh* pMesh = rtti_cast<IMesh>(params.m_pTouched))
				{

					GetOwner()->Parent_Bump(params, output);


					ICharacter* pAtkChar = GetOwner()->CharacterOwner();

					if (!pAtkChar)
					{

						output.m_ignoreCollision = true;
						return;
					}


					TAttackInfo attackInfo;

					TAttackTable* pAttackTable = NULL;

					const scripting::TSequence* atkSeq = GetOwner()->GetAttackSequence();


					const scripting::TScriptCharacter* pScrAttacker = pAtkChar->m_script;

					int attackIndex = atkSeq ? pAtkChar->pState->pInterpreter->GetSequenceData(atkSeq->GetSeqIndex())->attackTableEntry : -1;




					int mode = atkSeq ? pAtkChar->pState->pInterpreter->GetSequenceData(atkSeq->GetSeqIndex())->tableIndex : 0;





					TString AttackLabel = GetOwner()->GetAttackLabel();
					if (!AttackLabel.IsEmpty())
					{
						for (int i = pScrAttacker->m_attackTable.Length() - 1; i >= 0; --i)
						{
							attackIndex = pScrAttacker->m_attackTable[i]->GetIndexOf(TIDStringLiteral(AttackLabel.GetBufPtr()));
							if (attackIndex != -1)
							{
								break;
							}
						}
					}



					if (attackIndex != -1)
					{
						pAttackTable = pScrAttacker->m_attackTable.At(mode);

						pAttackTable->Get(attackInfo, attackIndex);
					}


					m_HitObjectIDs.Add(params.m_pTouched->GetID());


					TGDamage damage;
					damage.vImpactVelocity = params.m_incomingVelocity;
					ASSERTMSG((damage.vImpactVelocity).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (damage.vImpactVelocity).x, (damage.vImpactVelocity).y, (damage.vImpactVelocity).z, __LINE__, __FILE__));

					damage.damage = attackInfo.damage;
					damage.pObject = params.m_pTouched;
					damage.pObjectAttacker = GetOwner();
					damage.vImpactVelocity *= -1.0f;
					if (damage.damage > 0.0)
					{
						TGO::Object_Damage(params.m_pTouched, damage);
					}

					damage.damage = m_WpnAtkHitSelfDamage;
					damage.pObject = GetOwner();
					damage.pObjectAttacker = GetOwner();
					damage.vImpactVelocity *= -1.0f;
					if (damage.damage > 0.0)
					{
						TGO::Object_Damage(GetOwner(), damage);
					}
					output.m_ignoreCollision = true;
				}
			}
		}
		else
			GetOwner()->Parent_Bump(params, output);
	}
}


// Returns true for the melee action only.
bool TWeaponComponentMelee::HasActionAvailable(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x10461d20
{
	if (actionToFulfill == WEAPON_ACTION_MELEE)
		return true;

	return false;
}

// Returns true if this swing already hit the object, or the character that these capsules belong to.
bool TWeaponComponentMelee::Ignores(const IObject* pObj) // FUNCTION: SHH 0x10461d40
{
	for (int i = 0; i < m_HitObjectIDs.Length(); ++i)
	{
		IObject* obj = TGO::GetObject(m_HitObjectIDs[i], false);
		if (!obj)
			continue;
		if (pObj == obj)
			return true;
		if (ICharacter* pChar = rtti_cast<ICharacter>(obj))
			if (pChar->pCapsules == pObj)
				return true;
	}
	return false;
}






// Remembers the weapon and prepares its attack capsule, which is built from the mesh unless that is turned off.
// Always returns true.
bool TWeaponComponentMelee::Init(IWeapon* owner) // FUNCTION: SHH 0x10461de0
{
	TWeaponComponentBase::Init(owner);

	m_AttackCapsule.Init(GetOwner());




	return true;
}

// Does nothing; melee needs no setup in the level.
void TWeaponComponentMelee::InitInLevel() // FUNCTION: SHH 0x10461e20
{
}

// Lowers damage by the block threshold, gives the melee rating, or confirms that this is a melee weapon.
bool TWeaponComponentMelee::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x10461e30
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_MODIFYDAMAGE:
		if (questionData)
		{
			float* pDamage = static_cast<float*>(questionData);
			if (pDamage)
				*pDamage -= m_WeaponBlockThreshold;
			return true;
		}
		break;
	case WEAPON_QUESTION_RANK_MELEE:
		if (questionData)
		{
			int* pRank = static_cast<int*>(questionData);
			if (pRank)
				*pRank = m_MeleeWpnRating;
			return true;
		}
	case WEAPON_QUESTION_MELEE:
		return true;
	}
	return false;
}











// Has nothing to reset, and returns true.
bool TWeaponComponentMelee::ReInitialize() // FUNCTION: SHH 0x10461ec0
{
	return true;
}
// Has nothing to save or load, and returns true.
bool TWeaponComponentMelee::SerializeSaveGame(TArchive& archive) // FUNCTION: SHH 0x10461ed0
{
	return true;
}
void TWeaponComponentMelee::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10461ee0
{

	if (m_bOnMoreTick || (GetInUse() && GetOwner()->m_currentState == WEAPONSTATE_USE))
	{
		const TMatrix4& weaponTransform = GetOwner()->Mtx_GetWorld();


		physics::tests::TWorldTraceOutput output;
		static TArray<IObject*> ignoreList;
		ICharacter* owningCharacter = static_cast<ICharacter*>(TGO::GetObject(GetOwner()->GetOwnerID()));
		ignoreList.Clear();
		ignoreList.Add(GetOwner());
		ignoreList.Add(owningCharacter);

		ignoreList.Add(owningCharacter->pCapsules);
		TVector face(owningCharacter->Mtx_GetWorld().rz);
		face.y = 0.0f;
		face.Normalize();



		TVector delta = m_AttackCapsule.m_endPoint - m_AttackCapsule.m_originOffset;

		TVector vEp1;
		TVector vEp2;

		if (s_bUseOldCollisionMethod)
		{

			vEp1 = *weaponTransform.Get_Matrix3() * m_AttackCapsule.m_originOffset;


			vEp2 = *weaponTransform.Get_Matrix3() * m_AttackCapsule.m_endPoint;


			if (m_AttackCapsule.m_scaleLengthOverride != 0.0f)
			{
				TVector vDelta = vEp2 - vEp1;

				vEp2 = vEp1 + vDelta * m_AttackCapsule.m_scaleLengthOverride;
			}
		}
		else
		{
			vEp1 = m_AttackCapsule.m_originOffset;


			vEp2 = vEp1 + face * (delta.Length() * ((m_AttackCapsule.m_scaleLengthOverride) != 0.0f ? m_AttackCapsule.m_scaleLengthOverride : 1.0f));
		}

		float fRadius = m_AttackCapsule.m_radius;





		if (m_AttackCapsule.m_scaleRadiusOverride != 0.0f)



			fRadius *= m_AttackCapsule.m_scaleRadiusOverride;

		if (physics::tests::CapsuleTrace(output, m_lastPosition, weaponTransform.rl, vEp1, vEp2, fRadius, (1 << PHYSICS_CLASS_SCENE) | (1 << PHYSICS_CLASS_KEYFRAMED) | (1 << PHYSICS_CLASS_DYNAMIC) | (1 << PHYSICS_CLASS_DEFENSIVECAPSULE) | (1 << PHYSICS_CLASS_RAGDOLL) | (1 << PHYSICS_CLASS_ALL_CHARACTERS_SOLID), &ignoreList))
		{
			TEventParams_Bump bumpParams;

			bumpParams.m_contactPoint = output.m_details.contactPoint;

			bumpParams.m_normal = output.m_details.normal;


			bumpParams.m_incomingVelocity = (m_lastPosition - weaponTransform.rl) / MMax(params.elapsed, 0.01f);


			bumpParams.m_rep = 0;

			bumpParams.m_otherRep = output.m_rep;

			bumpParams.m_time = output.m_details.t;

			bumpParams.m_pTouched = output.m_hitObject;

			bumpParams.m_surfaceMaterialId = output.m_details.m_surfaceMaterialId;





			TEventOutput_Bump bumpOutput;
			GetOwner()->Event_Bump(bumpParams, bumpOutput);

			TAttackInfo info;

			float powerLevel;
			if (owningCharacter->GetInfo(owningCharacter->pState->GetCurrentSequence(), info))
				powerLevel = (float)info.powerLevel;
			else
				powerLevel = 1.0f;
			TBitField<96> category = owningCharacter->pState->CurCategoryWithOverrides();
			TVector impulse;
			if (category.IsSet(_sqcat_leftAttack))
				impulse = owningCharacter->Mtx_GetWorld().rx * powerLevel * m_PowerLevel * -1.0f;
			else if (category.IsSet(_sqcat_rightAttack))
				impulse = owningCharacter->Mtx_GetWorld().rx * powerLevel * m_PowerLevel;
			else
				impulse = owningCharacter->Mtx_GetWorld().rz * powerLevel * m_PowerLevel;

			if (physics::TRigidBody* pRigidBody = rtti_cast<physics::TRigidBody>(output.m_rep))
				pRigidBody->ApplyLinearImpulse(impulse);
			else if (output.m_hitObject)
				physics::sim::ApplyPointImpulse(output.m_hitObject, impulse, output.m_details.contactPoint);
			else if (output.m_pRidigBody)
				output.m_pRidigBody->applyLinearImpulse(physics::ToHavokVector(impulse));
		}

		if (IStandard->base.pIF->pDynamicParams->drawPhysics)
		{
			TVector vEp1World(vEp1);
			TVector vEp2World(vEp2);
			TMatrix4 mCapsuleWorld;
			mCapsuleWorld.rl = m_lastPosition;
			mCapsuleWorld.ry = (vEp2World - vEp1World).Normal();
			mCapsuleWorld.rx = mCapsuleWorld.ry % TVector::UNITZ;
			mCapsuleWorld.rz = mCapsuleWorld.rx % mCapsuleWorld.ry;
			TRnd3DPrim::Cylinder(mCapsuleWorld, fRadius, (vEp2World - vEp1World).Length(), TRGBA(0.5f, 0.0f, 1.0f, 0.0f), 8, 8, false, true, -1);
			TRnd3DPrim::Sphere(vEp1World, fRadius, TRGBA(0.2f, 0.0f, 1.0f, 1.0f), 8, 8, false, true, -1);
			TRnd3DPrim::Sphere(vEp2World, fRadius, TRGBA(0.5f, 0.0f, 0.0f, 1.0f), 8, 8, false, true, -1);

			mCapsuleWorld.rl = weaponTransform.rl;
			TRnd3DPrim::Cylinder(mCapsuleWorld, fRadius, (vEp2World - vEp1World).Length(), TRGBA(0.5f, 0.0f, 0.5f, 0.0f), 8, 8, false, true, -1);
			TRnd3DPrim::Sphere(vEp1World, fRadius, TRGBA(0.2f, 0.0f, 0.5f, 0.5f), 8, 8, false, true, -1);
			TRnd3DPrim::Sphere(vEp2World, fRadius, TRGBA(0.5f, 0.0f, 0.0f, 0.5f), 8, 8, false, true, -1);
		}

		if (params.elapsed > 0.0f)
			m_lastPosition = weaponTransform.rl;
		m_bOnMoreTick = false;
	}
}






// Ignores the state that the weapon enters.
void TWeaponComponentMelee::WeaponStateEntering(const eWeaponStates) // FUNCTION: SHH 0x104637a0
{
}

// Damages the weapon as for a miss when a swing ends, or when the weapon changes state during one. A hit makes
// no difference, because nothing ever sets m_HitSomething.
void TWeaponComponentMelee::WeaponStateExiting() // FUNCTION: SHH 0x104637b0
{
	if (m_bOnMoreTick || (GetInUse() == true && GetOwner()->m_currentState == WEAPONSTATE_USE))
	{
		if (!m_HitSomething)
		{
			TGDamage damage;
			damage.damage = m_WpnAtkMissSelfDamage;
			damage.pObject = GetOwner();
			damage.pObjectAttacker = GetOwner();
			TGO::Object_Damage(GetOwner(), damage);
		}
		SetInUse(false);
	}
}




// Sets factors for the radius and the length of the attack capsule. A factor of 0 leaves that size unscaled.
void TWeaponComponentMelee::ScaleAttackRadius(float fScaleRadius, float fScaleLength) // FUNCTION: SHH 0x10463870
{
	m_AttackCapsule.m_scaleRadiusOverride = fScaleRadius;
	m_AttackCapsule.m_scaleLengthOverride = fScaleLength;
}



// Transfers the melee settings to or from XML: damage type, block threshold, the damage that the weapon takes
// from hits and misses, power and rating values, and the attack capsule.
void TWeaponComponentMelee::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x104638a0
{
	f.XML_EnumAttr("DamageType", dmgType, damageTypeStrings);
	if (f.XML_IsReading())
		m_DmgType = (eMeleeDamageType)dmgType;
	f.XML_Attr("TramplePercent", m_AttackTrample);
	f.XML_Attr("BlockThreshold", m_WeaponBlockThreshold);
	f.XML_Attr("HitSelfDamage", m_WpnAtkHitSelfDamage);
	f.XML_Attr("MissSelfDamage", m_WpnAtkMissSelfDamage);
	f.XML_Attr("AttackPower", m_WpnClassAtkPower);
	f.XML_Attr("BlockPower", m_WpnClassBlkPower);
	f.XML_Attr("MeleeHandedness", m_MeleeHandedness);
	f.XML_Attr("MeleeRating", m_MeleeWpnRating);
	f.XML_Attr("PowerLevel", m_PowerLevel);
	f.XML_Element("AttackCapsule", m_AttackCapsule);
}




// Starts with a size of zero, to be built from the weapon's mesh, and without scaling.
TWeaponAttackCapsule::TWeaponAttackCapsule() // FUNCTION: SHH 0x104639d0
: m_originOffset(0.0f, 0.0f, 0.0f), m_endPoint(0.0f, 0.0f, 0.0f), m_radius(0.0f), m_autoGen(true), m_scaleRadiusOverride(0.0f), m_scaleLengthOverride(0.0f)
{
}







// Builds the capsule from the bounding box of the weapon's mesh, unless m_autoGen is off. It runs from the
// lowest corner of the box along the longest side. If no radius is set, it becomes a third of the length.
void TWeaponAttackCapsule::Init(IWeapon* weapon) // FUNCTION: SHH 0x10463a80
{
	if (m_autoGen) {
		TGMMesh* mesh = weapon->Mesh();
		ASSERTMSG(mesh, TErrorString("Weapon '%s_%d' does not have a mesh, cannot create attack capsule.", weapon->GetName(), weapon->GetID()));
		const TBoundSphere* boundSphere = mesh->m_pModel->GetBoundingSphere();
		const TBoundBox* boundBox = mesh->m_pModel->GetBoundingBox();
		ASSERT(boundSphere && boundBox);
		TVector boxCenter = boundBox->GetCenter();
		m_originOffset = m_endPoint = boundBox->m_vMin;
		TVector dims = boundBox->m_vMax - boundBox->m_vMin;
		float radius = 0.0f;
		if (dims.y > dims.z && dims.y > dims.x)
		{
			m_endPoint.y += dims.y;
		}
		else if (dims.z > dims.y && dims.z > dims.x)
		{
			m_endPoint.z += dims.z;
		}
		else
		{
			m_endPoint.x += dims.x;
		}
		if (m_radius == 0.0)
		{
			float len = (m_originOffset - m_endPoint).Length();
			m_radius = len * DEFAULT_CAPSULE_RADIUS_RATIO;
		}
	}
}




// Transfers the capsule's end points, radius and scale factors to or from XML, and whether to build it from the
// mesh.
void TWeaponAttackCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10463fa0
{
	f.XML_Attr("OriginOffsetX", m_originOffset.x);
	f.XML_Attr("OriginOffsetY", m_originOffset.y);
	f.XML_Attr("OriginOffsetZ", m_originOffset.z);
	f.XML_Attr("EndPointX", m_endPoint.x);
	f.XML_Attr("EndPointY", m_endPoint.y);
	f.XML_Attr("EndPointZ", m_endPoint.z);
	f.XML_Attr("Radius", m_radius);
	f.XML_Attr("AutoGen", m_autoGen);
	f.XML_Attr("ScaleLengthOverride", m_scaleLengthOverride);
	f.XML_Attr("ScaleRadiusOverride", m_scaleRadiusOverride);
}

// FUNCTION: SHH 0x10465480 ??$XML_EnumAttr@H@TXMLPropertyFormatter@@QAE_NPBDAAHPBQBD@Z

// FUNCTION: SHH 0x104655c0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyFormatter@@QAEXPBDAAUTWeaponAttackCapsule@@00@Z

// FUNCTION: SHH 0x104657f0 ??$XML_EnumAttr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z

// FUNCTION: SHH 0x10465980 ??$XML_EnumAttr@H@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAHPBQBD@Z

// FUNCTION: SHH 0x10465ae0 ??$XML_Element@UTWeaponAttackCapsule@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTWeaponAttackCapsule@@11@Z

