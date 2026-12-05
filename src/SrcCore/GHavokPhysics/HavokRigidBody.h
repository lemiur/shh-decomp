#ifndef HAVOKRIGIDBODY_H
#define HAVOKRIGIDBODY_H

#include "../GCore/GOPhysics.h"
#include "../GCore/GObjects/GPhysicsData.h"
#include "StdDynArray.h"
#include "StdMathMatrix.h"

struct IObject;
class hkpRigidBody;
class hkpShape;
struct TBoundBox;
struct TVector;
struct TRotation;

namespace physics
{
struct TConstraint;

struct TRigidBody : public physics::TCollisionRep /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TRigidBody, physics::TCollisionRep) // FUNCTION: SHH 0x10f9db70 // FUNCTION: SHH 0x10f9dba0 // FUNCTION: SHH 0x10f9dc20 // FUNCTION: SHH 0x10f9dc50
	TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, hkpRigidBody* rb); // havokrigidbody.cpp:208
	TRigidBody(IObject* owner, const physics::TRigidBodyProps& props, const hkpShape* shape); // havokrigidbody.cpp:270
	virtual ~TRigidBody(); // override, havokrigidbody.cpp:300
	void Init(); // havokrigidbody.cpp:336
	void PreStep(float invElapsed); // havokrigidbody.cpp:346
	void PostStep(float elapsed); // havokrigidbody.cpp:351
	virtual void Enable(); // override, havokrigidbody.cpp:416
	void EnableConstraints(); // havokrigidbody.cpp:422
	virtual void Disable(); // override, havokrigidbody.cpp:428
	void DisableConstraints(); // havokrigidbody.cpp:434
	void Teleport(const TMatrix4& transform); // havokrigidbody.cpp:326
	void ApplyKeyframe(float invElapsed); // havokrigidbody.cpp:498
	void EnablePreStep(); // havokrigidbody.cpp:766
	void DisablePreStep(); // havokrigidbody.cpp:772
	void EnablePostStep(); // havokrigidbody.cpp:778
	void DisablePostStep(); // havokrigidbody.cpp:784
	void Deactivate();
	void GetAABB(TBoundBox& output); // havokrigidbody.cpp:478
	float GetMass() const; // havokrigidbody.cpp:331
	void CreateWorldTransform(TMatrix4& transform) const; // havokrigidbody.cpp:443
	void CreateRigidBodyTransform(TMatrix4& rigidBodyTransform, const TMatrix4& FromSlayerObject) const; // havokrigidbody.cpp:457
	void SetLinkedObject(IObject* object); // havokrigidbody.cpp:487
	void UpdateProps(const physics::TRigidBodyProps& props); // havokrigidbody.cpp:617
	void SetWorldTarget(const TMatrix4& world); // havokrigidbody.cpp:635
	TMatrix4 GetWorldTransform() const; // havokrigidbody.cpp:641
	TVector GetLinearVelocity() const; // havokrigidbody.cpp:646
	TVector GetAngularVelocity() const; // havokrigidbody.cpp:651
	void ApplyLinearImpulse(const TVector& impulse); // havokrigidbody.cpp:673
	void ApplyPointImpulse(const TVector& impulse, const TVector& point); // havokrigidbody.cpp:678
	void ApplyAngularImpulse(const TRotation& impulse); // havokrigidbody.cpp:683
	void ApplyForce(float elapsed, const TVector& force); // havokrigidbody.cpp:688
	void ApplyForce(float elapsed, const TVector& force, const TVector& point); // havokrigidbody.cpp:693
	void ApplyTorque(float elapsed, const TRotation& torque); // havokrigidbody.cpp:698
	void SetLinearVelocity(const TVector& velocity); // havokrigidbody.cpp:661
	void SetAngularVelocity(const TVector& velocity); // havokrigidbody.cpp:667
	void SetWorldTransform(const TMatrix4& world); // havokrigidbody.cpp:656
	physics::TRigidBodyProps::TMotionType GetMotionType(); // havokrigidbody.cpp:703
	void SetMotionType(physics::TRigidBodyProps::TMotionType eMotionType); // havokrigidbody.cpp:720
	const char* GetName() const; // havokrigidbody.cpp:493
	void AddConstraint(physics::TConstraint* constraint) { m_constraints.Add(constraint); } // havokrigidbody.h:67
	const TArray<physics::TConstraint *>& GetConstraints() { return m_constraints; }
	const physics::TRigidBodyProps& GetProps() const { return m_props; } // havokrigidbody.h:70
	virtual unsigned int GetPhysClass() const { return m_props.m_myClass; } // FUNCTION: SHH 0x10f9dc70
	virtual void* GetUserData() const { return m_props.m_userData; } // FUNCTION: SHH 0x10f9dc90
	hkpRigidBody* GetRigidBody() { return m_rigidBody; } // havokrigidbody.h:74
	const hkpRigidBody* GetRigidBody() const { return m_rigidBody; } // havokrigidbody.h:75
	unsigned int GetActualPhysClass() const; // havokrigidbody.cpp:756
	const hkpShape* GetShape() const { return m_shape; } // havokrigidbody.h:78
	bool IsFixedOrKeyframed() const; // havokrigidbody.cpp:600
	bool IsFixed() const; // havokrigidbody.cpp:605
	bool IsActive() const; // havokrigidbody.cpp:611
	TMatrix4 m_keyframeTarget; /* +0x020 */
	bool m_keyframeDirty; /* +0x060 */
	IObject* m_linkedObject; /* +0x064 */
	unsigned int m_meshRefIndex; /* +0x068 */
	void Event_AddedToWorld(); // havokrigidbody.cpp:390
	void Event_RemovedFromWorld(); // havokrigidbody.cpp:396
	void UpdateLists(); // havokrigidbody.cpp:357
	TEntityNode<physics::TRigidBody> m_PreStepNode; /* +0x06C */
	TEntityNode<physics::TRigidBody> m_PostStepNode; /* +0x078 */
private:
	void AddToWorld(); // havokrigidbody.cpp:402
	void RemoveFromWorld(); // havokrigidbody.cpp:409
	void UpdateLinkedObject(); // havokrigidbody.cpp:468
	void Construct(const hkpShape* shape, IObject* owner); // havokrigidbody.cpp:518
	physics::TRigidBodyProps m_props; /* +0x090 */
	bool m_identityTransform; /* +0x120 */
	TMatrix4 m_ToSlayerTransform; /* +0x130 */
	TMatrix4 m_InitialOffset; /* +0x170 */
	hkpRigidBody* m_rigidBody; /* +0x1B0 */
	const hkpShape* m_shape; /* +0x1B4 */
	TArray<physics::TConstraint *> m_constraints; /* +0x1B8 */
}; // sizeof 0x1E0
}

#endif
