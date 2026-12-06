#ifndef GPHYSICSINTERFACE_H
#define GPHYSICSINTERFACE_H

#include "GPhysicsData.h"
#include "StdRTTI.h"
#include "StdDynArray.h"

struct IObject;
struct ICharacter;
struct TBoundBox;
struct TVector;
struct TMatrix4;
struct TRotation;
namespace physics
{
struct TShape;
struct TPhantom;
struct TRigidBody;
struct TCollisionRep;

struct TShapeCreator : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TShapeCreator, TRTTI) // FUNCTION: SHH 0x10f9f530 // FUNCTION: SHH 0x10f9f560 // FUNCTION: SHH 0x10f9f600 // FUNCTION: SHH 0x10f9f630
	virtual ~TShapeCreator() {} // FUNCTION: SHH 0x10f9f650
	virtual void AddShape(const physics::TShape&, const TMatrix4&) = 0; // vtbl slot 5
}; // sizeof 0x4

TShapeCreator* BeginCustomShape();
TShape EndCustomShape(TShapeCreator* creator);

void InitPhysics(IObject* object, const physics::TObjectParams& params = physics::TObjectParams());

namespace collision
{
physics::TPhantom* CreatePhantom(IObject* object, const physics::TPhantomProps& props, const physics::TShape& shape);
physics::TRigidBody* CreateRigidBody(IObject* object, const physics::TRigidBodyProps& props, const physics::TShape& shape);
void DeletePhysicsEntity(physics::TCollisionRep* rep);
}

namespace sim
{
void ApplyLinearImpulse(IObject* object, const TVector& impulse);
void ApplyPointImpulse(IObject* object, const TVector& impulse, const TVector& point);
void SetupRagdoll(IObject* object);
void StartRagdoll(IObject* object, float elapsed);
bool GetCharacterProxyVelocity(IObject* object, TVector& velocity);
}

namespace tests
{
bool LineTrace(physics::tests::TWorldTraceOutput& output, const TVector& from, const TVector& to, unsigned int testAgainstClass, TArray<IObject*>* ignoreList = 0);
bool LineTrace(physics::tests::TWorldTraceOutput& output, IObject* testAgainst, const TVector& from, const TVector& to, unsigned int testAgainstClass, bool collideIfGhosted = false);
bool LineTrace(TArray<physics::tests::TWorldTraceOutput>& output, const TVector& from, const TVector& to, unsigned int testAgainstClass, TArray<IObject*>* ignoreList = 0);
}

namespace helpers
{
bool GetCharacterAABB(TBoundBox& bound, const ICharacter* character);
bool GetObjectAABB(TBoundBox& bound, const IObject* pObj); // gphysicsinterface.cpp:315
}
}

namespace physics
{
namespace sim
{
void ApplyAngularImpulse(IObject* object, const TRotation& impulse);
void ApplyForce(IObject* object, float elapsed, const TVector& force);
void ApplyForce(IObject* object, float elapsed, const TVector& force, const TVector& point);
void ApplyTorque(IObject* object, float elapsed, const TRotation& torque);
}
}
namespace physics { namespace system { void Init(); } }
namespace physics { namespace world { TVector GetGravity(); } }

#endif
