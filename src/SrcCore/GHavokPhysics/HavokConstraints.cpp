#include "HavokConstraints.h"
#include "HavokConstraintApi.h"
#include <HavokPhysicsManager.h>
#include "HavokWorldApi.h"
#include "HavokRigidBody.h"
#include "HavokWorld.h"
using namespace physics;
// include: c:\slayer\pc\srccore\ghavokphysics

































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

















TConstraint* physics::constraints::CreatePrismatic(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float minLinearLimit, float maxLinearLimit, float breakThreshold) // FUNCTION: SHH 0x10f83ce0
{
	TRigidBody* ra = GetRigidBody(bodyA);
	TRigidBody* rb = GetRigidBody(bodyB);
	return CreatePrismatic(ra, rb, transformA, transformB, pivot, axis, minLinearLimit, maxLinearLimit, breakThreshold);
}































































































































































TConstraint::TConstraint(TRigidBody* body1, TRigidBody* body2, hkpConstraintData* constraintData, hkpConstraintInstance* constraintInstance) // FUNCTION: SHH 0x10f858b0
	: m_enabled(false), m_body1(body1), m_body2(body2), m_data(constraintData), m_instance(constraintInstance)
{
	m_instance->setPriority(hkpConstraintInstance::PRIORITY_TOI);
}


TConstraint::~TConstraint() // STUB: SHH 0x10f85900 // Retail reserves additional stack space around constraint teardown.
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

void hkVector4::setSub4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f86760
{
	m_quad.m128_f32[0] = a.m_quad.m128_f32[0] - b.m_quad.m128_f32[0];
	m_quad.m128_f32[1] = a.m_quad.m128_f32[1] - b.m_quad.m128_f32[1];
	m_quad.m128_f32[2] = a.m_quad.m128_f32[2] - b.m_quad.m128_f32[2];
	m_quad.m128_f32[3] = a.m_quad.m128_f32[3] - b.m_quad.m128_f32[3];
}
