#include "HavokCollisionTests.h"
#include "HavokPhantom.h"
#include "StdDynArray.hpp"
#include "StdPlacementNew.h"
#include "StdTimer.h"

namespace physics
{
namespace tests
{
// GLOBAL: SHH 0x11df5044
TPhantom* sphereCaster;
// GLOBAL: SHH 0x11df504c
TPhantom* cylinderCaster;
// GLOBAL: SHH 0x11df5054
TPhantom* capsuleCaster;
}
}







// STUB: SHH 0x10f7d020 // Requires the Havok query and phantom interfaces.




























// STUB: SHH 0x10f7d200 // Requires the Havok query and phantom interfaces.


















// STUB: SHH 0x10f7d390 // Requires the Havok query and phantom interfaces.
















// STUB: SHH 0x10f7d570 // Requires the Havok query and phantom interfaces.


















// STUB: SHH 0x10f7d8e0 // Requires the Havok query and phantom interfaces.



















// STUB: SHH 0x10f7dc80 // Requires the Havok query and phantom interfaces.














































// STUB: SHH 0x10f7df40 // Requires the Havok query and phantom interfaces.











































// STUB: SHH 0x10f7e270 // Requires the Havok query and phantom interfaces.






















































// STUB: SHH 0x10f7eac0 // Requires the Havok query and phantom interfaces.



























































// STUB: SHH 0x10f7f130 // Requires the Havok query and phantom interfaces.











































// STUB: SHH 0x10f7f5c0 // Requires the Havok query and phantom interfaces.











































// STUB: SHH 0x10f7fac0 // Requires the Havok query and phantom interfaces.






































































// STUB: SHH 0x10f80250 // Requires the Havok query and phantom interfaces.




































bool physics::tests::SphereTrace(TWorldTraceOutput& output, const TVector& from, const TVector& to, float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f805e0
{
	TScopeTimer timer(__FILE__, __LINE__, "SphereTrace");
	ActivateSphereCaster(radius, testAgainstClass);
	bool hit = ShapeTrace(output, sphereCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}


bool physics::tests::SphereTrace(TArray<TWorldTraceOutput>& output, const TVector& from, const TVector& to, float radius, unsigned int testAgainstClass, TArray<IObject*>* ignoreList) // FUNCTION: SHH 0x10f806a0
{
	TScopeTimer timer(__FILE__, __LINE__, "SphereTrace");
	ActivateSphereCaster(radius, testAgainstClass);
	bool hit = ShapeTrace(output, sphereCaster->GetPhantom(), from, to, ignoreList);
	return hit;
}





// STUB: SHH 0x10f80760 // Requires the Havok query and phantom interfaces.



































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
// STUB: SHH 0x10f81e60 ??_GhkpRayHitCollector@@UAEPAXI@Z
// STUB: SHH 0x10f81f50 ??_EhkpAllRayHitCollector@@UAEPAXI@Z
// STUB: SHH 0x10f820c0 ??_GhkpClosestCdPointCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f82680 ??0TCollision@@QAE@ABU0@@Z



// FUNCTION: SHH 0x10f822a0 ?Clear@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXXZ
template void TArray<physics::tests::TWorldTraceOutput>::Clear();
// FUNCTION: SHH 0x10f823b0 ?Add@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEHABUTWorldTraceOutput@tests@physics@@@Z
template int TArray<physics::tests::TWorldTraceOutput>::Add(physics::tests::TWorldTraceOutput const&);
// FUNCTION: SHH 0x10f82780 ?Expand@?$TArray@UTWorldTraceOutput@tests@physics@@@@AAEXH@Z
template void TArray<physics::tests::TWorldTraceOutput>::Expand(int);
// FUNCTION: SHH 0x10f82820 ?MoveToNewBuffer@?$TArray@UTWorldTraceOutput@tests@physics@@@@AAEXXZ
template void TArray<physics::tests::TWorldTraceOutput>::MoveToNewBuffer();
// FUNCTION: SHH 0x10f828e0 ?SetAllocLength@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXH@Z
template void TArray<physics::tests::TWorldTraceOutput>::SetAllocLength(int);
// FUNCTION: SHH 0x10f82ac0 ?Allocate@?$TArray@UTWorldTraceOutput@tests@physics@@@@CAPAUTWorldTraceOutput@tests@physics@@H@Z
template physics::tests::TWorldTraceOutput* TArray<physics::tests::TWorldTraceOutput>::Allocate(int);
// FUNCTION: SHH 0x10f82b10 ?Erase@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEXPAUTWorldTraceOutput@tests@physics@@0@Z
template void TArray<physics::tests::TWorldTraceOutput>::Erase(physics::tests::TWorldTraceOutput*, physics::tests::TWorldTraceOutput*);

// FUNCTION: SHH 0x10f82c20 ??$placement_new@UTWorldTraceOutput@tests@physics@@U123@@@YAPAUTWorldTraceOutput@tests@physics@@PAXABU012@@Z
template physics::tests::TWorldTraceOutput* placement_new<physics::tests::TWorldTraceOutput, physics::tests::TWorldTraceOutput>(void*, const physics::tests::TWorldTraceOutput&);
// STUB: SHH 0x10f81cc0 ?IntersectLine@TPlane@@QAEXAAUTVector@@ABU2@1@Z // Requires the TPlane line-intersection helper used by ClampToBroadPhase.
// STUB: SHH 0x10f81e40 ??1hkpRayHitCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f81ea0 ??0hkpAllRayHitCollector@@QAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f81ff0 ??1hkpAllRayHitCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f82070 ?reset@hkpClosestCdPointCollector@@QAEXXZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f82130 ??1hkpClosestCdPointCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f82160 ??1hkpAllCdPointCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f821e0 ??0?$hkInplaceArray@UhkpWorldRayCastOutput@@$07@@QAE@H@Z // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f82340 ?releaseMemory@?$hkArray@UhkpWorldRayCastOutput@@@@IAEXXZ // Requires the Havok collector or inline array declaration and its original emitting caller.
