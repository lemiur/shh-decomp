#include "StdDynArray.hpp"
#include "GOPhysics.h"
#include <HavokPhysicsManager.h>
#include "../GHavokPhysics/HavokWorld.h"
#include "../GHavokPhysics/HavokCollisionTests.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include <HavokCollisionSystem.h>
#include "IObject.h"
#include "StdMem_Track.h"
// include: c:\slayer\PC\SrcCore\GHavokPhysics
#include "../GHavokPhysics/HavokRigidBody.h"
#include "GObjects/GPhysicsInterface.h"
#include "../GHavokPhysics/HavokRigidBodyApi.h"














static bool SimpleSceneRayTrace(const TVector& from, const TVector& to) // FUNCTION: SHH 0x102233b0 static SimpleSceneRayTrace
{
	physics::tests::TWorldTraceOutput output;
	return physics::tests::LineTrace(output, from, to, 1 << PHYSICS_CLASS_SCENE, 0);
}



void physics::InitPhysics(IObject* object, const physics::TObjectParams& params) // FUNCTION: SHH 0x10223190
{
	if (!object->m_physicsRep)
	{
		object->m_physicsRep = new TObjectInterface(object, params);
	}
}

void physics::ReleasePhysics(IObject* object) // FUNCTION: SHH 0x10223220
{
	delete object->m_physicsRep;
	object->m_physicsRep = 0;
}



void physics::system::Init() // FUNCTION: SHH 0x10223280
{
	TPhysicsManager::Initialize();
}

void physics::system::UnInit() // FUNCTION: SHH 0x10223290
{
	TPhysicsManager::Uninitialize();
}

void physics::system::StartSimulation() // FUNCTION: SHH 0x102232a0
{
	TPhysicsManager::Instance()->StartSimulation();
}




void physics::world::PreCache(const TString& map) // FUNCTION: SHH 0x102232e0
{
	TPhysicsManager::Instance()->GetWorld()->PreCache(map);
}

void physics::world::Init(const TString& map) // FUNCTION: SHH 0x10223340
{
	TPhysicsManager::Instance()->GetWorld()->Init(map);
	TRndDeviceManager::SetRayTraceCallback(SimpleSceneRayTrace);
}


// STUB: SHH 0x10223400 // TVector physics::world::GetGravity(). Body reconstruction is open.







physics::TRigidBody* physics::collision::CreateRigidBody(IObject* object, const physics::TRigidBodyProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223470
{
	return object->m_physicsRep->CreateRigidBody(props, shape);
}
physics::TPhantom* physics::collision::CreatePhantom(IObject* object, const physics::TPhantomProps& props, const physics::TShape& shape) // FUNCTION: SHH 0x10223490
{
	return object->m_physicsRep->CreatePhantom(props, shape);
}


physics::TCharacterProxy* physics::collision::CreateCharacterProxy(IObject* object, const physics::TCharacterProxyProps& props) // FUNCTION: SHH 0x102234b0
{
	return object->m_physicsRep->CreateCharacterProxy(props);
}












void physics::collision::DeletePhysicsEntity(physics::TCollisionRep* rep) // FUNCTION: SHH 0x102234d0
{

	rep->GetOwner()->GetPhysics()->DeleteCollision(rep);
}



void physics::sim::AllowInterEntityCollision(IObject* object, bool allow) // FUNCTION: SHH 0x10223500
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->AllowInterEntityCollision(allow);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TVector& linearDelta) // STUB: SHH 0x10223540 // Retail reserves more frame space around the velocity setter call.
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostVelocityDelta(linearDelta);
}
void physics::sim::SetPostVelocityDelta(IObject* object, const TRotation& angularDelta) // FUNCTION: SHH 0x10223570
{
	if (!object || !object->m_physicsRep) return;
	object->m_physicsRep->SetPostAngularDelta(angularDelta);
}

void physics::sim::ApplyLinearImpulse(IObject* object, const TVector& impulse) { // FUNCTION: SHH 0x102235a0
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyLinearImpulse(impulse);
}

void physics::sim::ApplyPointImpulse(IObject* object, const TVector& impulse, const TVector& point) { // FUNCTION: SHH 0x10223610
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyPointImpulse(impulse, point);
}

void physics::sim::ApplyAngularImpulse(IObject* object, const TRotation& impulse) { // FUNCTION: SHH 0x10223690
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyAngularImpulse(impulse);
}

void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force) { // FUNCTION: SHH 0x10223700
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force);
}

void physics::sim::ApplyForce(IObject* object, float elapsed, const TVector& force, const TVector& point) { // FUNCTION: SHH 0x10223780
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyForce(elapsed, force, point);
}

void physics::sim::ApplyTorque(IObject* object, float elapsed, const TRotation& torque) { // FUNCTION: SHH 0x10223800
	if (!object || !object->m_physicsRep)
		return;
	const TArray<TRigidBody*>& rigidBodies = object->m_physicsRep->GetRigidBodies();
	for (int i = 0; i < rigidBodies.Length(); ++i)
		rigidBodies[i]->ApplyTorque(elapsed, torque);
}
// STUB: SHH 0x10223880 // void physics::sim::SetupRagdoll(IObject* object). Body reconstruction is open.















// STUB: SHH 0x10223920 // void physics::sim::StartRagdoll(IObject* object, float elapsed). Body reconstruction is open.
































































































// STUB: SHH 0x102239b0 // bool physics::sim::GetCharacterProxyVelocity(IObject* pObject, TVector& vVelocity). Body reconstruction is open.



















// STUB: SHH 0x10223a40 // bool physics::helpers::GetObjectAABB(TBoundBox& bound, const IObject* pObj). Body reconstruction is open.
































// STUB: SHH 0x10223cf0 // bool physics::helpers::GetCharacterAABB(TBoundBox& bound, const ICharacter* pCharacter). Body reconstruction is open.
















void physics::debug::RenderScene(int eRenderFlags) // FUNCTION: SHH 0x10223e20
{
	TPhysicsManager::Instance()->RenderDebug(eRenderFlags);
}
void physics::debug::DumpObjectsToLog() // FUNCTION: SHH 0x10223e70
{
	TPhysicsManager::Instance()->DumpObjectsToLog();
}
bool physics::debug::SnapshotWorld() // FUNCTION: SHH 0x10223eb0
{
	return TPhysicsManager::Instance()->GetWorld()->SnapshotWorld();
}



// STUB: SHH 0x102244a0 (no PDB evidence: ??0hkMatrix3@@QAE@XZ)

// STUB: SHH 0x102244c0 (no PDB evidence: ??4hkVector4@@QAEXABV0@@Z)

namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10224a40 ?At@?$TArray@PAUTRigidBody@physics@@@@QAEAAPAUTRigidBody@physics@@H@Z
// FUNCTION: SHH 0x10224b30 ?At@?$TArray@PAUTRigidBody@physics@@@@QBEABQAUTRigidBody@physics@@H@Z

template physics::TRigidBody*& TArray<physics::TRigidBody*>::At(int);
template physics::TRigidBody* const& TArray<physics::TRigidBody*>::At(int)const ;

// STUB: SHH 0x10224430 ?SetPostVelocityDelta@TObjectInterface@physics@@QAEXABUTVector@@@Z




// STUB: SHH 0x10224710 ??0hkTransform@@QAE@ABV0@@Z // Requires the original PC Havok vector and matrix helper bodies.

TVector physics::ToSlayerVector(const hkVector4& v) // FUNCTION: SHH 0x10224260
{
	static const float METER_TO_INCH = 39.37007874f;
	hkVector4 converted(v);
	converted.mul4(METER_TO_INCH);
	return CastVector(converted);
}

void hkVector4::mul4(float r) // FUNCTION: SHH 0x102242f0
{
	const float s = r;
	m_quad.m128_f32[0] *= s;
	m_quad.m128_f32[1] *= s;
	m_quad.m128_f32[2] *= s;
	m_quad.m128_f32[3] *= s;
}

TVector physics::CastVector(const hkVector4& v) // FUNCTION: SHH 0x102243a0
{
	return TVector(v(0), v(1), v(2));
}

void hkMatrix3::setIdentity() // STUB: SHH 0x10224510 // The diagonal writes agree. The retail frame includes the zeroing temporaries.
{
	setZero();
	const float one = 1.0f;
	(*this)(0, 0) = one;
	(*this)(1, 1) = one;
	(*this)(2, 2) = one;
}

inline void hkMatrix3::setZero() // FUNCTION: SHH 0x102245a0
{
	hkVector4 zero;
	zero.setZero4();
	getColumn(0) = zero;
	getColumn(1) = zero;
	getColumn(2) = zero;
}
