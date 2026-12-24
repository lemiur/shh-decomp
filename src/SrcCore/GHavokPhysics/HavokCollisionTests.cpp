#include "HavokCollisionTests.h"
#include "HavokPhantom.h"
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "HavokShapes.h"
#include "HavokUtilities.h"
#include "HavokCharacterProxyApi.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "../../Slayer/Tools/HavokTools/HavokMaterial.h"
#include "../GCore/GObjects/ICollisionPrimitive.h"
#include "../GCore/GObjects/IMesh.h"
#include "StdDynArray.hpp"
#include "StdPlacementNew.h"
#include "StdTimer.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdMathPlane.h"
namespace physics { namespace tests {
// GLOBAL: SHH 0x11df5044
TPhantom* sphereCaster; // GLOBAL: SHH 0x11df5048
hkpSphereShape* sphereShape = 0; // GLOBAL: SHH 0x11df504c
TPhantom* cylinderCaster = 0; // GLOBAL: SHH 0x11df5050
hkpCylinderShape* cylinderShape = 0; // GLOBAL: SHH 0x11df5054
TPhantom* capsuleCaster = 0; // GLOBAL: SHH 0x11df5058
hkpCapsuleShape* capsuleShape = 0; } }
void physics::tests::OnMapUnload() // FUNCTION: SHH 0x10f7d020
{

	if (sphereCaster && !Mem_DataIsInGlobalHeap(sphereCaster))
	{
		ASSERT(sphereShape->m_referenceCount == 1);
		delete sphereCaster;
		sphereCaster = 0;
		sphereShape = 0;
	}

	if (cylinderCaster && !Mem_DataIsInGlobalHeap(cylinderCaster))
	{
		ASSERT(cylinderShape->m_referenceCount == 1);
		delete cylinderCaster;
		cylinderCaster = 0;
		cylinderShape = 0;
	}

	if (capsuleCaster && !Mem_DataIsInGlobalHeap(capsuleCaster))
	{
		ASSERT(capsuleShape->m_referenceCount == 1);
		delete capsuleCaster;
		capsuleCaster = 0;
		capsuleShape = 0;
	}
}

// Deletes the three shared phantoms that the shape traces use.
void physics::tests::Shutdown() // FUNCTION: SHH 0x10f7d200
{
	ASSERT(!sphereShape || sphereShape->m_referenceCount == 1);
	ASSERT(!cylinderShape || cylinderShape->m_referenceCount == 1);
	ASSERT(!capsuleShape || capsuleShape->m_referenceCount == 1);

	delete sphereCaster;
	delete cylinderCaster;
	delete capsuleCaster;

	sphereCaster = 0;
	sphereShape = 0;
	cylinderCaster = 0;
	cylinderShape = 0;
	capsuleCaster = 0;
	capsuleShape = 0;
}
// Prepares the shared sphere phantom for a trace that only hits the given classes (a bit mask).
void physics::tests::ActivateSphereCaster(float radius, unsigned int testAgainstClass) // FUNCTION: SHH 0x10f7d390
{
	Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	TPhantomProps props;
	props.m_myClass = PHYSICS_CLASS_TEST;

	if (!sphereCaster)
	{
		sphereShape = static_cast<hkpSphereShape*>(CreateShape(TSphereProps(radius)).GetShape());
		sphereCaster = new TPhantom(0, props, sphereShape);
	}
	ASSERT(sphereCaster);
	sphereCaster->UpdateProps(props);
	sphereShape->setRadius(ToHavokUnits(radius));
}
// Prepares the shared capsule phantom for a trace that only hits the given classes (a bit mask).
void physics::tests::ActivateCapsuleCaster(const TVector& endPoint1, const TVector& endPoint2, float radius, unsigned int testAgainstClass) // FUNCTION: SHH 0x10f7d570
{
	Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	TPhantomProps props;
	props.m_myClass = PHYSICS_CLASS_TEST;

	if (!capsuleCaster)
	{
		capsuleShape = static_cast<hkpCapsuleShape*>(CreateShape(TCapsuleProps(endPoint1, endPoint2, radius)).GetShape());
		capsuleCaster = new TPhantom(0, props, capsuleShape);
	}
	ASSERT(capsuleCaster);
	capsuleCaster->UpdateProps(props);
	capsuleShape->setVertex(0, ToHavokVector(endPoint1));
	capsuleShape->setVertex(1, ToHavokVector(endPoint2));
	capsuleShape->setRadius(ToHavokUnits(radius));
}
// Prepares the shared upright cylinder phantom for a trace that only hits the given classes (a bit mask).
void physics::tests::ActivateCylinderCaster(float radius, float height, unsigned int testAgainstClass) // FUNCTION: SHH 0x10f7d8e0
{
	Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	TPhantomProps props;
	props.m_myClass = PHYSICS_CLASS_TEST;

	if (!cylinderCaster)
	{
		cylinderShape = static_cast<hkpCylinderShape*>(CreateShape(TCylinderProps(radius, height)).GetShape());
		cylinderCaster = new TPhantom(0, props, cylinderShape);
	}
	ASSERT(cylinderCaster);
	cylinderCaster->UpdateProps(props);

	cylinderShape->setRadius(0.0f);
	cylinderShape->setCylinderRadius(ToHavokUnits(radius));
	cylinderShape->setVertex(0, hkVector4(0.0f, 0.0f, 0.0f, 0.0f));
	cylinderShape->setVertex(1, hkVector4(0.0f, ToHavokUnits(height), 0.0f, 0.0f));
}
namespace physics { namespace tests {
void FillInfo(TWorldTraceOutput& info, const hkpWorldRayCastOutput& result, const TVector& from, const TVector& to) // FUNCTION: SHH 0x10f7dc80
{
	info.m_details.t = result.m_hitFraction;
	info.m_details.normal = TVector(result.m_normal(0), result.m_normal(1), result.m_normal(2));
	info.m_details.contactPoint = from * float(1.0 - result.m_hitFraction) + to * result.m_hitFraction;
	info.m_details.boundPoint = info.m_details.contactPoint;
	info.m_details.detected = true;

	info.m_hitObject = GetOwner(result.m_rootCollidable);
	info.m_rep = GetRep(result.m_rootCollidable);
	if (!info.m_rep)
		info.m_pRidigBody = hkGetRigidBody(result.m_rootCollidable);

	const TBaseProperty* pMat = GetSurfaceMaterial(result.m_rootCollidable, GetLastShapeKeyFromHierarchy(result.m_shapeKeys));
	if (!pMat && info.m_hitObject)
	{
		if (info.m_rep && info.m_rep->m_pSurfaceMaterial)
		{
			pMat = info.m_rep->m_pSurfaceMaterial;
		}
		else if (info.m_hitObject->IsTypeOf(ICollisionPrimitive::GetRTTI()))
		{
			ICollisionPrimitive* pPrim = static_cast<ICollisionPrimitive*>(info.m_hitObject);
			pMat = pPrim->GetSurfaceMaterial();
		}
		else if (info.m_hitObject->IsTypeOf(IMesh::GetRTTI()))
		{
			IMesh* pMesh = static_cast<IMesh*>(info.m_hitObject);
			pMat = pMesh->GetSurfaceMaterial();
		}
	}
	info.m_details.m_surfaceMaterialId = reinterpret_cast<unsigned int>(pMat);
}
void FillInfo(TWorldTraceOutput& info, const hkpRootCdPoint& result, const TVector& from, const TVector& to) // FUNCTION: SHH 0x10f7df40
{
	info.m_details.t = result.m_contact.getDistance();
	info.m_details.normal = CastVector(result.m_contact.getNormal());
	info.m_details.contactPoint = ToSlayerVector(result.m_contact.getPosition());
	info.m_details.boundPoint = from * float(1.0 - info.m_details.t) + to * info.m_details.t;
	const hkpShape* shape = result.m_rootCollidableB->getShape();
	info.m_details.detected = true;
	TCollisionRep* rep = GetRep(result.m_rootCollidableB);
	info.m_hitObject = GetOwner(result.m_rootCollidableB);
	info.m_rep = GetRep(result.m_rootCollidableB);

	const TBaseProperty* pMat = GetSurfaceMaterial(result.m_rootCollidableB, result.m_shapeKeyB);
	if (!pMat && info.m_hitObject)
	{
		if (info.m_rep && info.m_rep->m_pSurfaceMaterial)
		{
			pMat = info.m_rep->m_pSurfaceMaterial;
		}
		else if (info.m_hitObject->IsTypeOf(ICollisionPrimitive::GetRTTI()))
		{
			ICollisionPrimitive* pPrim = static_cast<ICollisionPrimitive*>(info.m_hitObject);
			pMat = pPrim->GetSurfaceMaterial();
		}
		else if (info.m_hitObject->IsTypeOf(IMesh::GetRTTI()))
		{
			IMesh* pMesh = static_cast<IMesh*>(info.m_hitObject);
			pMat = pMesh->GetSurfaceMaterial();
		}
	}
	info.m_details.m_surfaceMaterialId = reinterpret_cast<unsigned int>(pMat);
}
bool ClampToBroadPhase(hkpWorld* world, TVector& from, TVector& to) // FUNCTION: SHH 0x10f7e270
{
	TVector bpMin = ToSlayerVector(world->m_broadPhaseExtents[0]) * 0.996f;
	TVector bpMax = ToSlayerVector(world->m_broadPhaseExtents[1]) * 0.996f;

	if ((from.x > bpMax.x && to.x > bpMax.x) ||
		(from.y > bpMax.y && to.y > bpMax.y) ||
		(from.z > bpMax.z && to.z > bpMax.z) ||
		(from.x < bpMin.x && to.x < bpMin.x) ||
		(from.y < bpMin.y && to.y < bpMin.y) ||
		(from.z < bpMin.z && to.z < bpMin.z))
	{
		return false;
	}

	TPlane planeMaxX(TVector(-1.0f, 0.0f, 0.0f), bpMax.x);
	TPlane planeMaxY(TVector(0.0f, -1.0f, 0.0f), bpMax.y);
	TPlane planeMaxZ(TVector(0.0f, 0.0f, 1.0f), bpMax.z);
	TPlane planeMinX(TVector(1.0f, 0.0f, 0.0f), bpMin.x);
	TPlane planeMinY(TVector(0.0f, 1.0f, 0.0f), bpMin.y);
	TPlane planeMinZ(TVector(0.0f, 0.0f, -1.0f), bpMin.z);

	TVector dir = to - from;
	if (to.x > bpMax.x) planeMaxX.IntersectLine(to, dir, from);
	if (to.y > bpMax.y) planeMaxY.IntersectLine(to, dir, from);
	if (to.z > bpMax.z) planeMaxZ.IntersectLine(to, dir, from);
	if (to.x < bpMin.x) planeMinX.IntersectLine(to, dir, from);
	if (to.y < bpMin.y) planeMinY.IntersectLine(to, dir, from);
	if (to.z < bpMin.z) planeMinZ.IntersectLine(to, dir, from);

	dir = from - to;
	if (from.x > bpMax.x) planeMaxX.IntersectLine(from, dir, to);
	if (from.y > bpMax.y) planeMaxY.IntersectLine(from, dir, to);
	if (from.z > bpMax.z) planeMaxZ.IntersectLine(from, dir, to);
	if (from.x < bpMin.x) planeMinX.IntersectLine(from, dir, to);
	if (from.y < bpMin.y) planeMinY.IntersectLine(from, dir, to);
	if (from.z < bpMin.z) planeMinZ.IntersectLine(from, dir, to);

	return true;
}
} }




































// Finds the nearest thing on a line that belongs to one of the given classes (a bit mask) and is not owned by
// an object in ignoreList. A line that leaves the physics world is first cut off at its edge, and the hit
// fraction is measured on the shortened line. Past the +X, +Y and -Z edges the cut uses a plane on the wrong
// side of the origin.
bool physics::tests::LineTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f7eac0
{	TScopeTimer timer(__FILE__, __LINE__, "LineTrace");
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();
	TVector clampedFrom(from);
	TVector clampedTo(to);
	if (!ClampToBroadPhase(world, clampedFrom, clampedTo))
		return false;

	Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	hkpWorldRayCastInput input;
	input.m_from = ToHavokVector(clampedFrom);
	input.m_to = ToHavokVector(clampedTo);
	input.m_enableShapeCollectionFilter = true;
	input.m_filterInfo = PHYSICS_CLASS_TEST;

	output.m_details.detected = false;

	if (!ignoreList)
	{


		TScopeTimer timer(__FILE__, __LINE__, "LineTrace_NoIgnoreList");

		hkpWorldRayCastOutput result;
		world->castRay(input, result);
		if (!result.hasHit())
			return false;
		FillInfo(output, result, clampedFrom, clampedTo);
		return true;
	}
	else
	{



		TScopeTimer timer(__FILE__, __LINE__, "LineTrace_IgnoreList");

		hkpAllRayHitCollector collector;
		world->castRay(input, collector);
		collector.sortHits();
		const hkArray<hkpWorldRayCastOutput>& hits = collector.getHits();
		for (int i = 0; i < hits.getSize(); ++i)
		{
			const hkpWorldRayCastOutput& hit = hits[i];
			IObject* owner = GetOwner(hit.m_rootCollidable);
			if (!owner || !ignoreList->Contains(owner))
			{	FillInfo(output, hit, clampedFrom, clampedTo);
				return true;
			}
		}
	}
	return false;
}




// Collects all hits on a line, nearest first, except those on objects in ignoreList. Without an ignoreList only
// things that have no owner are reported, so pass an empty list to get everything.
bool physics::tests::LineTrace(TArray<TWorldTraceOutput>& output, const TVector& from, const TVector& to, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f7f130
{	TScopeTimer timer(__FILE__, __LINE__, "LineTrace");
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();
	TVector clampedFrom(from);
	TVector clampedTo(to);
	if (!ClampToBroadPhase(world, clampedFrom, clampedTo))
		return false;

	TPhysicsManager::Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	hkpWorldRayCastInput input;
	input.m_from = ToHavokVector(clampedFrom);
	input.m_to = ToHavokVector(clampedTo);
	input.m_enableShapeCollectionFilter = true;
	input.m_filterInfo = PHYSICS_CLASS_TEST;

	hkpAllRayHitCollector collector;
	world->castRay(input, collector);
	collector.sortHits();
	const hkArray<hkpWorldRayCastOutput>& hits = collector.getHits();
	output.Clear();
	bool hitSomething = false;
	for (int i = 0; i < hits.getSize(); ++i)
	{
		const hkpWorldRayCastOutput& hit = hits[i];
		IObject* owner = GetOwner(hit.m_rootCollidable);
		if (!owner || (ignoreList && !ignoreList->Contains(owner)))
		{
			output.Add(TWorldTraceOutput());
			TWorldTraceOutput& out = output.At(output.Length() - 1);
			FillInfo(out, hit, clampedFrom, clampedTo);
			hitSomething = true;
		}
	}
	return hitSomething;
}






// Finds where a line first hits one particular object, even if something else is in front of it. A ghosted
// object is only tested if collideIfGhosted is set.
bool physics::tests::LineTrace(TWorldTraceOutput& output, IObject* testAgainst, const TVector& from, const TVector& to, unsigned int testAgainstClass, bool collideIfGhosted) // FUNCTION: SHH 0x10f7f5c0
{	TScopeTimer timer(__FILE__, __LINE__, "LineTrace_Against");
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();

	ASSERT(testAgainst->m_physicsRep);
	if (!collideIfGhosted && testAgainst->Ghosted())
		return false;
	TVector clampedFrom(from);
	TVector clampedTo(to);
	if (!ClampToBroadPhase(world, clampedFrom, clampedTo))
		return false;

	TPhysicsManager::Instance()->GetWorld()->SetWorldCollisionFilter(PHYSICS_CLASS_TEST, testAgainstClass);

	hkpWorldRayCastInput input;
	input.m_from = ToHavokVector(clampedFrom);
	input.m_to = ToHavokVector(clampedTo);
	input.m_enableShapeCollectionFilter = true;
	input.m_filterInfo = PHYSICS_CLASS_TEST;
	output.m_details.detected = false;

	hkpAllRayHitCollector collector;
	world->castRay(input, collector);
	collector.sortHits();
	const hkArray<hkpWorldRayCastOutput>& hits = collector.getHits();
	for (int i = 0; i < hits.getSize(); ++i)
	{
		const hkpWorldRayCastOutput& hit = hits[i];
		if (testAgainst == GetOwner(hit.m_rootCollidable))
		{
			FillInfo(output, hit, clampedFrom, clampedTo);
			return true;
		}
	}
	return false;
}


// Moves a phantom's shape from one point to another and reports the nearest hit that is not on an object in
// ignoreList. If the shape already touches something at the start, that is reported instead.
bool physics::tests::ShapeTrace(TWorldTraceOutput& output, hkpShapePhantom* phantom, const TVector& from, const TVector& to, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f7fac0
{
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();
	hkpLinearCastInput input;
	TVector clampedFrom(from);
	TVector clampedTo(to);
	if (!ClampToBroadPhase(world, clampedFrom, clampedTo))
		return false;

	input.m_to = ToHavokVector(clampedTo);
	if (!ignoreList)
	{
		hkpClosestCdPointCollector startCollector;
		hkpClosestCdPointCollector castCollector;
		phantom->setPosition(ToHavokVector(clampedFrom), 0.0f);
		world->linearCast(phantom->getCollidable(), input, castCollector, &startCollector);
		if (startCollector.hasHit())
		{
			FillInfo(output, startCollector.getHit(), clampedFrom, clampedTo);
			return true;
		}
		if (castCollector.hasHit())
		{
			FillInfo(output, castCollector.getHit(), clampedFrom, clampedTo);
			return true;
		}
	}
	else
	{
		hkpAllCdPointCollector startCollector;
		hkpAllCdPointCollector castCollector;
		phantom->setPosition(ToHavokVector(clampedFrom), 0.0f);
		world->linearCast(phantom->getCollidable(), input, castCollector, &startCollector);
		startCollector.sortHits();
		const hkArray<hkpRootCdPoint>& startHits = startCollector.getHits();
		for (int i = 0; i < startHits.getSize(); ++i)
		{
			const hkpRootCdPoint& hit = startHits[i];
			IObject* owner = GetOwner(hit.m_rootCollidableB);
			if (!owner || !ignoreList->Contains(owner))
			{	FillInfo(output, hit, clampedFrom, clampedTo);
				return true;
			}
		}
		castCollector.sortHits();
		const hkArray<hkpRootCdPoint>& castHits = castCollector.getHits();
		for (int i = 0; i < castHits.getSize(); ++i)
		{
			const hkpRootCdPoint& hit = castHits[i];
			IObject* owner = GetOwner(hit.m_rootCollidableB);
			if (!owner || !ignoreList->Contains(owner))
			{	FillInfo(output, hit, clampedFrom, clampedTo);
				return true;
			}
		}
	}
	return false;
}


// Moves a phantom's shape from one point to another and collects all hits, nearest first. Contacts at the start
// are not looked up separately. Without an ignoreList only things that have no owner are reported.
bool physics::tests::ShapeTrace(TArray<TWorldTraceOutput>& output, hkpShapePhantom* phantom, const TVector& from, const TVector& to, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f80250
{
	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();
	hkpLinearCastInput input;
	TVector clampedFrom(from);
	TVector clampedTo(to);
	if (!ClampToBroadPhase(world, clampedFrom, clampedTo))
		return false;

	input.m_to = ToHavokVector(clampedTo);
	hkpAllCdPointCollector castCollector;
	phantom->setPosition(ToHavokVector(clampedFrom), 0.0f);
	world->linearCast(phantom->getCollidable(), input, castCollector, 0);
	castCollector.sortHits();
	const hkArray<hkpRootCdPoint>& castHits = castCollector.getHits();
	output.Clear();
	bool hitSomething = false;
	for (int i = 0; i < castHits.getSize(); ++i)
	{
		const hkpRootCdPoint& hit = castHits[i];
		IObject* owner = GetOwner(hit.m_rootCollidableB);
		if (!owner || (ignoreList && !ignoreList->Contains(owner)))
		{
			output.Add(TWorldTraceOutput());
			TWorldTraceOutput& out = output.At(output.Length() - 1);
			FillInfo(out, hit, clampedFrom, clampedTo);
			hitSomething = true;
		}
	}
	return hitSomething;
}

















// Moves a sphere along a line and reports the nearest hit with one of the given classes (a bit mask). Returns
// false if the way is clear.
bool physics::tests::SphereTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f805e0
{
	TScopeTimer timer(__FILE__, __LINE__, "SphereTrace");
	ActivateSphereCaster(radius, testAgainstClass);
	bool hit = ShapeTrace(output, sphereCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}

// Moves a sphere along a line and collects all hits. With a null ignoreList, owned objects are left out.
bool physics::tests::SphereTrace(TArray<TWorldTraceOutput>& output, const TVector& from, const TVector& to, float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f806a0
{
	TScopeTimer timer(__FILE__, __LINE__, "SphereTrace");
	ActivateSphereCaster(radius, testAgainstClass);
	bool hit = ShapeTrace(output, sphereCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}

// Finds where a moving sphere first hits one particular object, whatever else is in the way. Returns false if
// the object has no physics (and logs that), or if it is ghosted and collideIfGhosted is not set.
bool physics::tests::SphereTrace(TWorldTraceOutput& output, IObject* testAgainst, const TVector& from, const TVector& to, float radius, unsigned int testAgainstClass, bool collideIfGhosted) // FUNCTION: SHH 0x10f80760
{	TScopeTimer timer(__FILE__, __LINE__, "SphereTrace_Against");
	if (!testAgainst->m_physicsRep)
	{
		Log(TString("Trying to do a test against %s - %i which doesn't have any physics!", testAgainst->GetScriptName(), testAgainst->GetID()));
		return false;
	}
	if (!collideIfGhosted && testAgainst->Ghosted())
		return false;

	hkpWorld* world = Instance()->GetWorld()->GetHavokWorld();
	ActivateSphereCaster(radius, testAgainstClass);

	hkpLinearCastInput input;
	input.m_to = ToHavokVector(to);

	hkpAllCdPointCollector castCollector;
	sphereCaster->GetPhantom()->setPosition(ToHavokVector(from), 0.0f);
	world->linearCast(sphereCaster->GetPhantom()->getCollidable(), input, castCollector, 0);
	castCollector.sortHits();
	const hkArray<hkpRootCdPoint>& castHits = castCollector.getHits();
	for (int i = 0; i < castHits.getSize(); ++i)
	{
		const hkpRootCdPoint& hit = castHits[i];
		if (testAgainst == GetOwner(hit.m_rootCollidableB))
		{
			FillInfo(output, hit, from, to);
			return true;
		}
	}
	return false;
}




// Moves a capsule along a line and reports the nearest hit with one of the given classes (a bit mask). The end
// points give the capsule's shape relative to the moving point.
bool physics::tests::CapsuleTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, const TVector& endPoint1, const TVector& endPoint2, float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f80bf0
{
	TScopeTimer timer(__FILE__, __LINE__, "CapsuleTrace");
	ActivateCapsuleCaster(endPoint1, endPoint2, radius, testAgainstClass);
	bool hit = ShapeTrace(output, capsuleCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}
bool physics::tests::CylinderTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, float radius, float height, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f80cb0
{
	TScopeTimer timer(__FILE__, __LINE__, "CylinderTrace");
	ActivateCylinderCaster(radius, height, testAgainstClass);
	bool hit = ShapeTrace(output, cylinderCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}







// Compiler-generated in this object:
// FUNCTION: SHH 0x10f81e60 ??_GhkpRayHitCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f81f50 ??_EhkpAllRayHitCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f820c0 ??_GhkpClosestCdPointCollector@@UAEPAXI@Z // 81/81 (91.4%); frame size 0x8 vs 0x14 from failed inline of deallocateChunkConstSize.
// FUNCTION: SHH 0x10f82680 ??0TCollision@@QAE@ABU0@@Z



// FUNCTION: SHH 0x10f822a0 ?Clear@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f823b0 ?Add@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEHABUTWorldTraceOutput@tests@physics@@@Z

// FUNCTION: SHH 0x10f82780 ?Expand@?$TArray@UTWorldTraceOutput@tests@physics@@@@AAEXH@Z

// FUNCTION: SHH 0x10f82820 ?MoveToNewBuffer@?$TArray@UTWorldTraceOutput@tests@physics@@@@AAEXXZ

// FUNCTION: SHH 0x10f828e0 ?SetAllocLength@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXH@Z

// FUNCTION: SHH 0x10f82ac0 ?Allocate@?$TArray@UTWorldTraceOutput@tests@physics@@@@CAPAUTWorldTraceOutput@tests@physics@@H@Z

// FUNCTION: SHH 0x10f82b10 ?Erase@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXPAUTWorldTraceOutput@tests@physics@@0@Z


// FUNCTION: SHH 0x10f82c20 ??$placement_new@UTWorldTraceOutput@tests@physics@@U123@@@YAPAUTWorldTraceOutput@tests@physics@@PAXABU012@@Z

// FUNCTION: SHH 0x10f81cc0 ?IntersectLine@TPlane@@QAEXAAUTVector@@ABU2@1@Z
// FUNCTION: SHH 0x10f81e40 ??1hkpRayHitCollector@@UAE@XZ
// FUNCTION: SHH 0x10f81ea0 ??0hkpAllRayHitCollector@@QAE@XZ
// FUNCTION: SHH 0x10f81ff0 ??1hkpAllRayHitCollector@@UAE@XZ
// FUNCTION: SHH 0x10f82070 ?reset@hkpClosestCdPointCollector@@QAEXXZ
// FUNCTION: SHH 0x10f82130 ??1hkpClosestCdPointCollector@@UAE@XZ
// FUNCTION: SHH 0x10f82160 ??1hkpAllCdPointCollector@@UAE@XZ
// FUNCTION: SHH 0x10f821e0 ??0?$hkInplaceArray@UhkpWorldRayCastOutput@@$07@@QAE@H@Z
// FUNCTION: SHH 0x10f82340 ?releaseMemory@?$hkArray@UhkpWorldRayCastOutput@@@@IAEXXZ
