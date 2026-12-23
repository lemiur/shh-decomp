#include "HavokConstraints.h"
#include "HavokConstraintApi.h"
#include <HavokPhysicsManager.h>
#include "HavokWorldApi.h"
#include "HavokRigidBody.h"
#include "HavokWorld.h"
#include "HavokCharacterProxyApi.h"
// include: c:\slayer\pc\srccore\ghavokphysics
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "../GCore/GObjects/IObject.h"
#include "HavokCollisionSystem.h"
#include "StdDynArray.hpp"
using namespace physics; TRigidBody* physics::GetRigidBody(IObject* object) // FUNCTION: SHH 0x10f82cd0
{
	if (object && object->m_physicsRep)
	{
		const TArray<TRigidBody*>& bodies = object->m_physicsRep->GetRigidBodies();
		if (!bodies.IsEmpty())
			return bodies[0];
	}
	return TPhysicsManager::Instance()->GetWorld()->GetRigidBodies()[0];
}




TConstraint* physics::constraints::CreateBallAndSocket(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot) // FUNCTION: SHH 0x10f82d80
{
	ASSERTMSG(ra && rb, TString("Could not create constraint: Rigid bodies not found."));
	if (ra && rb)
	{
		hkpBallAndSocketConstraintData* data = factory::InstantiateHavokClass<hkpBallAndSocketConstraintData>();
		data->setInWorldSpace(ToHavokTransform(transformA), ToHavokTransform(transformB), ToHavokVector(pivot));
		TConstraint* constraint = new TConstraint(ra, rb, data);
		ra->AddConstraint(constraint);
		rb->AddConstraint(constraint);
		return constraint;
	}
	return 0;
}
TConstraint* physics::constraints::CreateBallAndSocket(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot) // FUNCTION: SHH 0x10f82fc0
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreateBallAndSocket(ra, rb, transformA, transformB, pivot);
}

TConstraint* physics::constraints::CreateHinge(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float breakThreshold) // FUNCTION: SHH 0x10f83010
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreateHinge(ra, rb, transformA, transformB, pivot, axis, breakThreshold);
}

TConstraint* physics::constraints::CreateHinge(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float breakThreshold) // FUNCTION: SHH 0x10f83060
{
	ASSERTMSG(ra && rb, TString("Could not create hinge constraint: Rigid bodies not found."));
	if (ra && rb)
	{
		hkpHingeConstraintData* hinge = factory::InstantiateHavokClass<hkpHingeConstraintData>();
		hkVector4 hingeAxis(axis.x, axis.y, axis.z, 0.0f);
		hingeAxis.normalize3();
		hinge->setInWorldSpace(ToHavokTransform(transformA), ToHavokTransform(transformB), ToHavokVector(pivot), hingeAxis);

		TConstraint* constraint = 0;

		if (breakThreshold > 0.0f)
		{
			hkpBreakableConstraintData* breakable = factory::InstantiateHavokClass<hkpBreakableConstraintData>(hinge);
			breakable->setThreshold(ToHavokUnits(breakThreshold));
			breakable->setRemoveWhenBroken(false);
			hinge->removeReference();
			constraint = new TConstraint(ra, rb, breakable);
		}
		else
			constraint = new TConstraint(ra, rb, hinge);
		ra->AddConstraint(constraint);
		rb->AddConstraint(constraint);
		return constraint;
	}
	return 0;
}

TConstraint* physics::constraints::CreateLimitedHinge(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TMatrix4& hingeTransform, float minAngularLimit, float maxAngularLimit, float torqueFriction, float breakThreshold) // FUNCTION: SHH 0x10f83420
{
	ASSERTMSG(ra && rb, TString("Could not create limited hinge constraint: Rigid bodies not found."));
	if (ra && rb)
	{
		hkpLimitedHingeConstraintData* hinge = factory::InstantiateHavokClass<hkpLimitedHingeConstraintData>();
		hkVector4 hingeAxis = CastVector(hingeTransform.rz);
		hingeAxis.normalize3();
		hkVector4 perpAxis = CastVector(hingeTransform.ry);
		perpAxis.normalize3();
		hkVector4 hingePosition = ToHavokVector(hingeTransform.rl);
		hkTransform ta = ToHavokTransform(transformA);
		hkTransform tb = ToHavokTransform(transformB);
		hkRotation rota = ToHavokRotation(transformA);
		hkRotation rotb = ToHavokRotation(transformB);
		hkVector4 pivotA;
		hkVector4 pivotB;
		hkVector4 hingeAxisA;
		hkVector4 hingeAxisB;
		hkVector4 perpAxisA;
		hkVector4 perpAxisB;
		pivotA.setTransformedInversePos(ta, hingePosition);
		pivotB.setTransformedInversePos(tb, hingePosition);
		hingeAxisA.setRotatedInverseDir(rota, hingeAxis);
		hingeAxisB.setRotatedInverseDir(rotb, hingeAxis);
		perpAxisA.setRotatedInverseDir(rota, perpAxis);
		perpAxisB.setRotatedInverseDir(rotb, perpAxis);
		hinge->setInBodySpace(pivotA, pivotB, hingeAxisA, hingeAxisB, perpAxisA, perpAxisB);
		hinge->setMinAngularLimit(minAngularLimit);
		hinge->setMaxAngularLimit(maxAngularLimit);
		hinge->setMaxFrictionTorque(torqueFriction);

		TConstraint* constraint = 0;
		if (breakThreshold > 0.0f)
		{
			hkpBreakableConstraintData* breaker = factory::InstantiateHavokClass<hkpBreakableConstraintData>(hinge);
			breaker->setThreshold(ToHavokUnits(breakThreshold));
			breaker->setRemoveWhenBroken(false);
			hinge->removeReference();
			constraint = new TConstraint(ra, rb, breaker);
		}
		else
		{
			constraint = new TConstraint(ra, rb, hinge);
		}
		ra->AddConstraint(constraint);
		rb->AddConstraint(constraint);
		return constraint;
	}
	return 0;
}

TConstraint* physics::constraints::CreateLimitedHinge(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TMatrix4& hingeTransform, float minAngularLimit, float maxAngularLimit, float torqueFriction, float breakThreshold) // FUNCTION: SHH 0x10f83970
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreateLimitedHinge(ra, rb, transformA, transformB, hingeTransform, minAngularLimit, maxAngularLimit, torqueFriction, breakThreshold);
}

TConstraint* physics::constraints::CreateStiffSpring(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivotA, const TVector& pivotB) // FUNCTION: SHH 0x10f839d0
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreateStiffSpring(ra, rb, transformA, transformB, pivotA, pivotB);
}

TConstraint* physics::constraints::CreateStiffSpring(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivotA, const TVector& pivotB) // FUNCTION: SHH 0x10f83a20
{
	ASSERTMSG(ra && rb, TString("Could not create stiff spring constraint: Rigid bodies not found."));
	if (ra && rb)
	{
		hkpStiffSpringConstraintData* spring = factory::InstantiateHavokClass<hkpStiffSpringConstraintData>();
		spring->setInWorldSpace(ToHavokTransform(transformA), ToHavokTransform(transformB), ToHavokVector(pivotA), ToHavokVector(pivotB));
		TConstraint* constraint = new TConstraint(ra, rb, spring);
		ra->AddConstraint(constraint);
		rb->AddConstraint(constraint);
		return constraint;
	}
	return 0;
}


TConstraint* physics::constraints::CreatePrismatic(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float minLinearLimit, float maxLinearLimit, float breakThreshold) // FUNCTION: SHH 0x10f83ce0
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreatePrismatic(ra, rb, transformA, transformB, pivot, axis, minLinearLimit, maxLinearLimit, breakThreshold);
}

TConstraint* physics::constraints::CreatePrismatic(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float minLinearLimit, float maxLinearLimit, float breakThreshold) // FUNCTION: SHH 0x10f83d40
{
	ASSERTMSG(ra && rb, TString("Could not create prismatic constraint: Rigid bodies not found."));
	if (ra && rb)
	{
		hkpPrismaticConstraintData* prismatic = factory::InstantiateHavokClass<hkpPrismaticConstraintData>();
		hkVector4 prismaticAxis(axis.x, axis.y, axis.z, 0.0f);
		prismaticAxis.normalize3();
		prismatic->setInWorldSpace(ToHavokTransform(transformA), ToHavokTransform(transformB), ToHavokVector(pivot), prismaticAxis);
		prismatic->setMaxLinearLimit(ToHavokUnits(maxLinearLimit));
		prismatic->setMinLinearLimit(ToHavokUnits(minLinearLimit));

		TConstraint* constraint = 0;

		if (breakThreshold > 0.0f)
		{
			hkpBreakableConstraintData* breakable = factory::InstantiateHavokClass<hkpBreakableConstraintData>(prismatic);
			breakable->setThreshold(ToHavokUnits(breakThreshold));
			breakable->setRemoveWhenBroken(false);
			prismatic->removeReference();
			constraint = new TConstraint(ra, rb, breakable);
		}
		else
			constraint = new TConstraint(ra, rb, prismatic);
		ra->AddConstraint(constraint);
		rb->AddConstraint(constraint);
		return constraint;
	}
	return 0;
}



TConstraint* physics::constraints::CreateConstraint(IObject* owner, const TMeshConstraintInfo::TBaseConstraint* constraintInfo) // FUNCTION: SHH 0x10f84170
{

	TArray<TRigidBody*> rigidBodies = owner->m_physicsRep->GetRigidBodies();

	unsigned int numRigids = rigidBodies.Length();
	TRigidBody* bodyA = 0;

	TRigidBody* bodyB = 0;
	for (int i = 0; i < numRigids; i++)
	{
		TRigidBody* body = rigidBodies[i];

		if (constraintInfo->m_rigidBodyA == TIDString(body->GetRigidBody()->getName()))
		{

			bodyA = body;
		}

		if (constraintInfo->m_rigidBodyB == TIDString(body->GetRigidBody()->getName()))
		{
			bodyB = body;
		}
	}

	ASSERTMSG(bodyA, TString("BodyA could not be found for this constraint"));
	ASSERTMSG(bodyB, TString("BodyB could not be found for this constraint"));


	switch (constraintInfo->GetType())
	{
	case TMeshConstraintInfo::MESHCONSTRAINT_BALL:
		{
			hkpBallAndSocketConstraintData* bs = factory::InstantiateHavokClass<hkpBallAndSocketConstraintData>();
			bs->setInBodySpace(ToHavokVector(constraintInfo->m_pivotA), ToHavokVector(constraintInfo->m_pivotB));
			TConstraint* constraint = new TConstraint(bodyA, bodyB, bs);
			bodyA->AddConstraint(constraint);
			bodyB->AddConstraint(constraint);
			return constraint;
		}
		break;
	case TMeshConstraintInfo::MESHCONSTRAINT_HINGE:
		{
			const TMeshConstraintInfo::THinge* hingeInfo = static_cast<const TMeshConstraintInfo::THinge*>(constraintInfo);
			hkpHingeConstraintData* hinge = factory::InstantiateHavokClass<hkpHingeConstraintData>();
			hinge->setInBodySpace(ToHavokVector(hingeInfo->m_pivotA), ToHavokVector(hingeInfo->m_pivotB),
				CastVector(hingeInfo->m_AxisA), CastVector(hingeInfo->m_AxisB));
			TConstraint* constraint = new TConstraint(bodyA, bodyB, hinge);
			bodyA->AddConstraint(constraint);
			bodyB->AddConstraint(constraint);
			return constraint;
		}
		break;
	case TMeshConstraintInfo::MESHCONSTRAINT_LIMITEDHINGE:
		{
			const TMeshConstraintInfo::TLimitedHinge* limitedHingeInfo = static_cast<const TMeshConstraintInfo::TLimitedHinge*>(constraintInfo);
			hkpLimitedHingeConstraintData* limitedHinge = factory::InstantiateHavokClass<hkpLimitedHingeConstraintData>();
			hkVector4 AxisA = CastVector(limitedHingeInfo->m_AxisA);
			TVector axisPerp(TVector::UNITY);
			if (limitedHingeInfo->m_AxisA == axisPerp)
				axisPerp = TVector::UNITZ;
			TVector crossVec = limitedHingeInfo->m_AxisA % axisPerp;
			hkVector4 perpAxisA = CastVector(crossVec);
			hkVector4 AxisB = CastVector(limitedHingeInfo->m_AxisB);
			axisPerp = TVector::UNITY;
			if (limitedHingeInfo->m_AxisB == axisPerp)
				axisPerp = TVector::UNITZ;
			crossVec = limitedHingeInfo->m_AxisB % axisPerp;
			hkVector4 perpAxisB = CastVector(crossVec);

			limitedHinge->setInBodySpace(ToHavokVector(limitedHingeInfo->m_pivotA), ToHavokVector(limitedHingeInfo->m_pivotB), AxisA, AxisB, perpAxisA, perpAxisB);
			limitedHinge->setAngularLimitsTauFactor(limitedHingeInfo->m_angularLimitsTau);
			limitedHinge->setMaxAngularLimit(limitedHingeInfo->m_maxAngle);
			limitedHinge->setMaxFrictionTorque(limitedHingeInfo->m_maxFrictionTorque);
			limitedHinge->setMinAngularLimit(limitedHingeInfo->m_minAngle);
			TConstraint* constraint = new TConstraint(bodyA, bodyB, limitedHinge);
			bodyA->AddConstraint(constraint);
			bodyB->AddConstraint(constraint);
			return constraint;
		}
		break;
	case TMeshConstraintInfo::MESHCONSTRAINT_RAGDOLL:
		{
			const TMeshConstraintInfo::TRagdollConstraint* ragdollInfo = static_cast<const TMeshConstraintInfo::TRagdollConstraint*>(constraintInfo);
			hkpRagdollConstraintData* ragdoll = factory::InstantiateHavokClass<hkpRagdollConstraintData>();
			ragdoll->setInBodySpace(ToHavokVector(ragdollInfo->m_pivotA), ToHavokVector(ragdollInfo->m_pivotB),
				CastVector(ragdollInfo->m_PlaneAxisA), CastVector(ragdollInfo->m_PlaneAxisB),
				CastVector(ragdollInfo->m_TwistAxisA), CastVector(ragdollInfo->m_TwistAxisB));
			ragdoll->setAngularLimitsTauFactor(ragdollInfo->m_AngularLimitsTauFactor);
			ragdoll->setConeAngularLimit(ragdollInfo->m_ConeAngularLimit);
			ragdoll->setMaxFrictionTorque(ragdollInfo->m_MaxTorqueFriction);
			ragdoll->setPlaneMaxAngularLimit(ragdollInfo->m_PlaneMax);
			ragdoll->setPlaneMinAngularLimit(ragdollInfo->m_PlaneMin);
			ragdoll->setTwistMaxAngularLimit(ragdollInfo->m_TwistMax);
			ragdoll->setTwistMinAngularLimit(ragdollInfo->m_TwistMin);
			TConstraint* constraint = new TConstraint(bodyA, bodyB, ragdoll);
			bodyA->AddConstraint(constraint);
			bodyB->AddConstraint(constraint);
			return constraint;
		}
		break;

	default:
		ASSERTMSG(FALSE, TString("Trying to create a type of constraint not implemented yet"));
		break;
	}


	return 0;
}

TConstraint::TConstraint(TRigidBody* body1, TRigidBody* body2, hkpConstraintData* constraintData) // FUNCTION: SHH 0x10f85740
	: m_enabled(false), m_body1(body1), m_body2(body2), m_data(constraintData)
{
	ASSERT(constraintData);
	hkpRigidBody* fixedBody = TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->getFixedRigidBody();
	hkpRigidBody* rbA = body1 ? body1->GetRigidBody() : fixedBody;
	hkpRigidBody* rbB = body2 ? body2->GetRigidBody() : fixedBody;
	m_instance = factory::InstantiateHavokClass<hkpConstraintInstance>(rbA, rbB, constraintData);
	m_instance->setPriority(hkpConstraintInstance::PRIORITY_TOI);
	if (body1 && body2 &&
		body1->IsEnabled() && body2->IsEnabled())
		Enable();
}

TConstraint::TConstraint(TRigidBody* body1, TRigidBody* body2, hkpConstraintData* constraintData, hkpConstraintInstance* constraintInstance) // FUNCTION: SHH 0x10f858b0
	: m_enabled(false), m_body1(body1), m_body2(body2), m_data(constraintData), m_instance(constraintInstance)
{
	m_instance->setPriority(hkpConstraintInstance::PRIORITY_TOI);
}


TConstraint::~TConstraint() // FUNCTION: SHH 0x10f85900
{
	Disable();
	if (m_data)
		m_data->removeReference();
	if (m_instance)
		m_instance->removeReference();
}

void TConstraint::RemoveReference(TRigidBody* body) // FUNCTION: SHH 0x10f85940
{
	if (m_body1 == body)
		m_body1 = 0;
	if (m_body2 == body)
		m_body2 = 0;
	Disable();
	if (!m_body1 && !m_body2)
		delete this;
}



void TConstraint::Enable() // FUNCTION: SHH 0x10f859e0
{
	if (!m_enabled && m_body1 && m_body2 && m_body1->IsEnabled() && m_body2->IsEnabled())
	{
		if (!m_instance->getOwner() && !TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->addConstraint(m_instance))
			m_enabled = false;
		else
			m_enabled = true;
	}
}




void TConstraint::Disable() // FUNCTION: SHH 0x10f85ad0
{
	if (m_enabled)
	{
		if (m_instance->getOwner())
			TPhysicsManager::Instance()->GetWorld()->GetHavokWorld()->removeConstraint(m_instance);
		m_enabled = false;
	}
}

// FUNCTION: SHH 0x10f86760 ?setSub4@hkVector4@@QAEXABV1@0@Z







// FUNCTION: SHH 0x10f86700 ??0hkVector4@@QAE@MMMM@Z
// FUNCTION: SHH 0x10f86890 ??$InstantiateHavokClass@VhkpBallAndSocketConstraintData@@@factory@physics@@YAPAVhkpBallAndSocketConstraintData@@XZ
// FUNCTION: SHH 0x10f86940 ??3hkpConstraintData@@SAXPAX@Z
// FUNCTION: SHH 0x10f86990 ??$InstantiateHavokClass@VhkpHingeConstraintData@@@factory@physics@@YAPAVhkpHingeConstraintData@@XZ
// FUNCTION: SHH 0x10f86a40 ??$InstantiateHavokClass@VhkpBreakableConstraintData@@PAVhkpHingeConstraintData@@@factory@physics@@YAPAVhkpBreakableConstraintData@@AAPAVhkpHingeConstraintData@@@Z
// FUNCTION: SHH 0x10f86af0 ??$InstantiateHavokClass@VhkpLimitedHingeConstraintData@@@factory@physics@@YAPAVhkpLimitedHingeConstraintData@@XZ
// FUNCTION: SHH 0x10f86ba0 ??$InstantiateHavokClass@VhkpBreakableConstraintData@@PAVhkpLimitedHingeConstraintData@@@factory@physics@@YAPAVhkpBreakableConstraintData@@AAPAVhkpLimitedHingeConstraintData@@@Z
// FUNCTION: SHH 0x10f86c50 ??$InstantiateHavokClass@VhkpStiffSpringConstraintData@@@factory@physics@@YAPAVhkpStiffSpringConstraintData@@XZ
// FUNCTION: SHH 0x10f86d00 ??$InstantiateHavokClass@VhkpPrismaticConstraintData@@@factory@physics@@YAPAVhkpPrismaticConstraintData@@XZ
// FUNCTION: SHH 0x10f86db0 ??$InstantiateHavokClass@VhkpBreakableConstraintData@@PAVhkpPrismaticConstraintData@@@factory@physics@@YAPAVhkpBreakableConstraintData@@AAPAVhkpPrismaticConstraintData@@@Z
// FUNCTION: SHH 0x10f86e60 ??$InstantiateHavokClass@VhkpRagdollConstraintData@@@factory@physics@@YAPAVhkpRagdollConstraintData@@XZ
template hkpRagdollConstraintData* physics::factory::InstantiateHavokClass<hkpRagdollConstraintData>();
// FUNCTION: SHH 0x10f86f10 ??$InstantiateHavokClass@VhkpConstraintInstance@@PAVhkpRigidBody@@PAV2@PAVhkpConstraintData@@@factory@physics@@YAPAVhkpConstraintInstance@@AAPAVhkpRigidBody@@0AAPAVhkpConstraintData@@@Z
// FUNCTION: SHH 0x10f86fe0 ??3hkpConstraintInstance@@SAXPAX@Z
