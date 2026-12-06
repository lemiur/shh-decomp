#ifndef HAVOKCOLLISIONTESTS_H
#define HAVOKCOLLISIONTESTS_H

#include "../GCore/GObjects/GPhysicsData.h"
#include "StdDynArray.h"

class hkpShapePhantom;

namespace physics
{
namespace tests
{
void OnMapUnload();
void Shutdown();
void ActivateSphereCaster(float radius, unsigned int testAgainstClass);
void ActivateCapsuleCaster(const TVector& endPoint1, const TVector& endPoint2,
	float radius, unsigned int testAgainstClass);
void ActivateCylinderCaster(float radius, float height, unsigned int testAgainstClass);
bool LineTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to,
	unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
bool LineTrace(TArray<TWorldTraceOutput>& output, const TVector& from, const TVector& to,
	unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
bool LineTrace(TWorldTraceOutput& output, IObject* testAgainst, const TVector& from,
	const TVector& to, unsigned int testAgainstClass, bool collideIfGhosted);
bool ShapeTrace(TWorldTraceOutput& output, hkpShapePhantom* phantom, const TVector& from,
	const TVector& to, TArray<IObject*>* ignoreList);
bool ShapeTrace(TArray<TWorldTraceOutput>& output, hkpShapePhantom* phantom, const TVector& from,
	const TVector& to, TArray<IObject*>* ignoreList);
bool SphereTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, float radius,
	unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
bool SphereTrace(TArray<TWorldTraceOutput>& output, const TVector& from, const TVector& to,
	float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
bool SphereTrace(TWorldTraceOutput& output, IObject* testAgainst, const TVector& from,
	const TVector& to, float radius, unsigned int testAgainstClass, bool collideIfGhosted);
bool CapsuleTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to,
	const TVector& endPoint1, const TVector& endPoint2, float radius,
	unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
bool CylinderTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to,
	float radius, float height, unsigned int testAgainstClass, TArray<IObject*>* ignoreList);
}
}

#endif
