#ifndef HAVOKCONSTRAINTS_H
#define HAVOKCONSTRAINTS_H

#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

struct IObject;
struct TMatrix4;
struct TVector;
class hkpConstraintData;
class hkpConstraintInstance;

namespace physics
{
struct TRigidBody;

struct TConstraint
{
	TConstraint(TRigidBody* body1, TRigidBody* body2, hkpConstraintData* constraintData);
	TConstraint(TRigidBody* body1, TRigidBody* body2, hkpConstraintData* constraintData, hkpConstraintInstance* constraintInstance);
	~TConstraint();

	void Enable();
	void Disable();
	bool IsEnabled() const { return m_enabled; }
	void RemoveReference(TRigidBody* body);
	TRigidBody* GetRigidBodyA() const { return m_body1; }
	TRigidBody* GetRigidBodyB() const { return m_body2; }
	hkpConstraintData* GetConstraintData() const { return m_data; }
	hkpConstraintInstance* GetConstraintInstance() { return m_instance; }

private:
	bool m_enabled;
	TRigidBody* m_body1;
	TRigidBody* m_body2;
	hkpConstraintData* m_data;
	hkpConstraintInstance* m_instance;
};

TRigidBody* GetRigidBody(IObject* object);

namespace constraints
{
TConstraint* CreateBallAndSocket(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot);
TConstraint* CreateBallAndSocket(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot);
TConstraint* CreateHinge(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float breakThreshold);
TConstraint* CreateHinge(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float breakThreshold);
TConstraint* CreateLimitedHinge(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TMatrix4& hingeTransform, float minAngularLimit, float maxAngularLimit, float torqueFriction, float breakThreshold);
TConstraint* CreateLimitedHinge(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TMatrix4& hingeTransform, float minAngularLimit, float maxAngularLimit, float torqueFriction, float breakThreshold);
TConstraint* CreateStiffSpring(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivotA, const TVector& pivotB);
TConstraint* CreateStiffSpring(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivotA, const TVector& pivotB);
TConstraint* CreatePrismatic(TRigidBody* ra, TRigidBody* rb, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float minLinearLimit, float maxLinearLimit, float breakThreshold);
TConstraint* CreatePrismatic(IObject* bodyA, IObject* bodyB, const TMatrix4& transformA, const TMatrix4& transformB, const TVector& pivot, const TVector& axis, float minLinearLimit, float maxLinearLimit, float breakThreshold);
TConstraint* CreateConstraint(IObject* owner, const TMeshConstraintInfo::TBaseConstraint* constraintInfo);
}
}

#endif
