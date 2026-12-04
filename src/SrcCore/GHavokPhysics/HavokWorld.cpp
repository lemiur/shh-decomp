#include "StdDynArray.hpp"
#include "HavokWorld.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdFileName.h"
#include "HavokWorldApi.h"
// include: c:\slayer\pc\srccore\ghavokphysics
#include <HavokPhysicsManager.h>
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include <d3d9.h>
#include "HavokRigidBody.h"







































































// STUB: SHH 0x10fa4da0 // physics::TCollisionFilter::TCollisionFilter(). Body reconstruction is open.






// STUB: SHH 0x10fa4e40 // hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const. Body reconstruction is open.





// STUB: SHH 0x10fa4e70 // hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const. Body reconstruction is open.





// STUB: SHH 0x10fa4eb0 // hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const. Body reconstruction is open.





// STUB: SHH 0x10fa4ef0 // hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const. Body reconstruction is open.






















// STUB: SHH 0x10fa3db0 // void physics::TBroadPhaseBorder::maxPositionExceededCallback(hkpEntity* body). Body reconstruction is open.



















































// STUB: SHH 0x10fa3ea0 // physics::TSectorShape::TSectorShape(const physics::TMeshProps& props). Body reconstruction is open.



































// STUB: SHH 0x10fa19b0 // void physics::debug::AssignSectorCollision(TArray<TRndImmGeometry *>& geoList, const float* dVertexComponent, int nVertexComponent, const unsigned short* dIndexComponent, int nIndexComponent). Body reconstruction is open.























































































































bool physics::debug::DrawWorldCollision() // FUNCTION: SHH 0x10fa23e0
{
	return TPhysicsManager::Instance()->GetWorld()->DrawWorldCollision(false);
}























// STUB: SHH 0x10fa2440 // physics::TWorld::TWorld(). Body reconstruction is open.





















































































































// STUB: SHH 0x10fa2a60 // physics::TWorld::~TWorld(). Body reconstruction is open.






























void physics::TWorld::PreCache(const TString& map) // STUB: SHH 0x10fa2bb0 // Retail uses a smaller TFileName frame and evaluates the resource manager after the arguments.
{
	TFileName filename(map, LOWERCASE);
	IStandard->base.pIF->Res()->PreCache(filename, RESOURCETYPE_HAVOK_COLLISION, 0);
}
void physics::TWorld::Cleanup() // FUNCTION: SHH 0x10fa2c20
{
	DeallocateWorldCollision();
}

// STUB: SHH 0x10fa2c40 // void physics::TWorld::Init(const TString& map). Body reconstruction is open.











































// STUB: SHH 0x10fa3220 // void physics::TWorld::SetWorldCollisionFilter(int PhysClass, unsigned int Value). Body reconstruction is open.







void physics::TWorld::Tick(float elapsed) // FUNCTION: SHH 0x10fa3340
{
	if (m_world)
		m_world->stepDeltaTime(elapsed);
}












































bool physics::TWorld::SnapshotWorld() // FUNCTION: SHH 0x10fa3370
{
	return false;
}









bool physics::TWorld::DrawWorldCollision(bool bWireframeOnly) // STUB: SHH 0x10fa3380
{
	AllocateWorldCollision();
	if (m_worldRenderGeo.Length() <= 0)
		return false;

	for (int i = 0; i < m_worldRenderGeo.Length(); ++i)
	{
		TRndImmGeometry* pGeom = m_worldRenderGeo.At(i);
		if (!bWireframeOnly || pGeom->GetPrimType() == D3DPT_LINELIST || pGeom->GetPrimType() == D3DPT_LINESTRIP)
		{
			pGeom->AddToRenderList(TRndScene::Get3DDebugList(), -1);
		}
	}

	return true;
}



void physics::TWorld::DeallocateWorldCollision() // FUNCTION: SHH 0x10fa3430
{
	for (int i = 0, count = m_worldRenderGeo.Length(); i < count; ++i)
	{
		m_worldRenderGeo[i]->MarkForDeletion();
	}

	m_worldRenderGeo.Clear();
	m_initializedDebugData = false;








	ClearAndDelete(m_bsp);
	ClearAndDelete(m_sectorShapes);
}
// STUB: SHH 0x10fa34c0 // void physics::TWorld::AllocateWorldCollision(). Body reconstruction is open.




































// Compiler-generated in this object:
// STUB: SHH 0x10fa3d00 ??_EhkpWorldCinfo@@UAEPAXI@Z
// STUB: SHH 0x10fa3e60 ??_ETBroadPhaseBorder@physics@@UAEPAXI@Z
// STUB: SHH 0x10fa41d0 ??1TMeshProps@physics@@QAE@XZ
// STUB: SHH 0x10fa4f20 ??_GTCollisionFilter@physics@@UAEPAXI@Z


// STUB: SHH 0x10fa5e00 ??_ETBroadPhaseBorder@physics@@WM@AEPAXI@Z
// STUB: SHH 0x10fa5e10 ??_ETCollisionFilter@physics@@W7AEPAXI@Z
// STUB: SHH 0x10fa5e20 ??_ETCollisionFilter@physics@@WM@AEPAXI@Z
// STUB: SHH 0x10fa5e30 ??_ETCollisionFilter@physics@@WBA@AEPAXI@Z
// STUB: SHH 0x10fa5e40 ??_ETCollisionFilter@physics@@WBE@AEPAXI@Z
// STUB: SHH 0x10fa5e50 ??_ETBroadPhaseBorder@physics@@W7AEPAXI@Z


namespace physics { struct TSectorShape; }
struct TRndImmGeometry;
namespace physics { struct TRigidBody; }

// FUNCTION: SHH 0x10fa4390 ??1?$TArray@PAUTSectorShape@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10fa4480 ?OnHeapSwitch@?$TArray@PAUTSectorShape@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10fa44c0 ?OnHeapReset@?$TArray@PAUTSectorShape@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4580 ?Add@?$TArray@PAUTSectorShape@physics@@@@QAEHABQAUTSectorShape@physics@@@Z
// FUNCTION: SHH 0x10fa47c0 ??1?$TArray@PAUTRndImmGeometry@@@@UAE@XZ
// FUNCTION: SHH 0x10fa48b0 ?Clear@?$TArray@PAUTRndImmGeometry@@@@QAEXXZ
// FUNCTION: SHH 0x10fa4930 ?OnHeapSwitch@?$TArray@PAUTRndImmGeometry@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4970 ?OnHeapReset@?$TArray@PAUTRndImmGeometry@@@@UAEXXZ
// FUNCTION: SHH 0x10fa4a30 ?Add@?$TArray@PAUTRndImmGeometry@@@@QAEHABQAUTRndImmGeometry@@@Z
// FUNCTION: SHH 0x10fa5180 ??_G?$TArray@PAUTRndImmGeometry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa51c0 ?Clear@?$TArray@PAUTSectorShape@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10fa5240 ?At@?$TArray@PAUTSectorShape@physics@@@@QAEAAPAUTSectorShape@physics@@H@Z
// FUNCTION: SHH 0x10fa5330 ?Expand@?$TArray@PAUTSectorShape@physics@@@@AAEXH@Z
// FUNCTION: SHH 0x10fa53d0 ?MoveToNewBuffer@?$TArray@PAUTSectorShape@physics@@@@AAEXXZ
// FUNCTION: SHH 0x10fa5480 ?Clear@?$TArray@PAUTRigidBody@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10fa5500 ?SetLength@?$TArray@PAUTRigidBody@physics@@@@QAEXHABQAUTRigidBody@physics@@@Z
// FUNCTION: SHH 0x10fa5600 ?At@?$TArray@PAUTRndImmGeometry@@@@QAEAAPAUTRndImmGeometry@@H@Z
// FUNCTION: SHH 0x10fa56f0 ?Expand@?$TArray@PAUTRndImmGeometry@@@@AAEXH@Z
// FUNCTION: SHH 0x10fa5790 ?MoveToNewBuffer@?$TArray@PAUTRndImmGeometry@@@@AAEXXZ
// FUNCTION: SHH 0x10fa5840 ?SetAllocLength@?$TArray@PAUTSectorShape@physics@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa59f0 ?Allocate@?$TArray@PAUTSectorShape@physics@@@@CAPAPAUTSectorShape@physics@@H@Z
// FUNCTION: SHH 0x10fa5a40 ?SetAllocLength@?$TArray@PAUTRndImmGeometry@@@@QAEXH@Z
// FUNCTION: SHH 0x10fa5bf0 ?Allocate@?$TArray@PAUTRndImmGeometry@@@@CAPAPAUTRndImmGeometry@@H@Z
// FUNCTION: SHH 0x10fa5c40 ?Erase@?$TArray@PAUTSectorShape@physics@@@@QAEXPAPAUTSectorShape@physics@@0@Z
// FUNCTION: SHH 0x10fa5d20 ?Erase@?$TArray@PAUTRndImmGeometry@@@@QAEXPAPAUTRndImmGeometry@@0@Z

template TArray<physics::TSectorShape*>::~TArray();
template void TArray<physics::TSectorShape*>::OnHeapSwitch();
template void TArray<physics::TSectorShape*>::OnHeapReset();
template int TArray<physics::TSectorShape*>::Add(physics::TSectorShape* const&);
template TArray<TRndImmGeometry*>::~TArray();
template void TArray<TRndImmGeometry*>::Clear();
template void TArray<TRndImmGeometry*>::OnHeapSwitch();
template void TArray<TRndImmGeometry*>::OnHeapReset();
template int TArray<TRndImmGeometry*>::Add(TRndImmGeometry* const&);
template void TArray<physics::TSectorShape*>::Clear();
template physics::TSectorShape*& TArray<physics::TSectorShape*>::At(int);
template void TArray<physics::TSectorShape*>::Expand(int);
template void TArray<physics::TSectorShape*>::MoveToNewBuffer();
template void TArray<physics::TRigidBody*>::Clear();
template void TArray<physics::TRigidBody*>::SetLength(int, physics::TRigidBody* const&);
template TRndImmGeometry*& TArray<TRndImmGeometry*>::At(int);
template void TArray<TRndImmGeometry*>::Expand(int);
template void TArray<TRndImmGeometry*>::MoveToNewBuffer();
template void TArray<physics::TSectorShape*>::SetAllocLength(int);
template physics::TSectorShape** TArray<physics::TSectorShape*>::Allocate(int);
template void TArray<TRndImmGeometry*>::SetAllocLength(int);
template TRndImmGeometry** TArray<TRndImmGeometry*>::Allocate(int);
template void TArray<physics::TSectorShape*>::Erase(physics::TSectorShape**, physics::TSectorShape**);
template void TArray<TRndImmGeometry*>::Erase(TRndImmGeometry**, TRndImmGeometry**);
// FUNCTION: SHH 0x10fa5140 ??_E?$TArray@PAUTSectorShape@physics@@@@UAEPAXI@Z
#include "HavokWorld.h"

namespace physics { struct TSectorShape; }

// STUB: SHH 0x10fa5020 ??$ClearAndDelete@U?$TArray@PAUTSectorShape@physics@@@@@@YAXAAU?$TArray@PAUTSectorShape@physics@@@@@Z
template void ClearAndDelete<TArray<physics::TSectorShape*> >(TArray<physics::TSectorShape*>&);

// STUB: SHH 0x10fa4230 ??C?$TResource@$$CBUTSectorCollisionData@physics@@@@QAEPBUTSectorCollisionData@physics@@XZ
template const physics::TSectorCollisionData* TResource<const physics::TSectorCollisionData>::operator->();
// FUNCTION: SHH 0x10fa46e0 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@H@Z
template TArray<physics::TRigidBody*>::TArray(int);
// STUB: SHH 0x10fa3cd0 ??1hkpWorldCinfo@@UAE@XZ // Requires the Havok world configuration or filter declaration and its original emitting caller.
// STUB: SHH 0x10fa3d60 ??3hkpBroadPhaseBorder@@SAXPAX@Z // Requires the Havok world configuration or filter declaration and its original emitting caller.
// STUB: SHH 0x10fa4b90 ??$InstantiateHavokClass@VhkpWorld@@VhkpWorldCinfo@@@factory@physics@@YAPAVhkpWorld@@AAVhkpWorldCinfo@@@Z // Requires the Havok world configuration or filter declaration and its original emitting caller.
// STUB: SHH 0x10fa4c50 ??3hkpWorld@@SAXPAX@Z // The world operation still needs reconstruction against the world-object, filter, or rigid-body interfaces.
// STUB: SHH 0x10fa4ca0 ??$InstantiateHavokClass@UTCollisionFilter@physics@@@factory@physics@@YAPAUTCollisionFilter@1@XZ // The world operation still needs reconstruction against the world-object, filter, or rigid-body interfaces.
// STUB: SHH 0x10fa4d50 ??3hkpCollisionFilter@@SAXPAX@Z // Requires the Havok world configuration or filter declaration and its original emitting caller.
// STUB: SHH 0x10fa4e10 ?numShapeKeyHitsLimitBreached@hkpCollisionFilter@@UBEHABUhkpCollisionInput@@ABVhkpCdBody@@1PBVhkpBvTreeShape@@AAVhkAabb@@PAIH@Z // Requires the Havok world configuration or filter declaration and its original emitting caller.
// STUB: SHH 0x10fa4e30 ?dummyUnused@hkpGroupFilter@@UAEHXZ // Requires the Havok world configuration or filter declaration and its original emitting caller.
// FUNCTION: SHH 0x10fa4f60 ??$ClearAndDelete@U?$TArray@PAUTRigidBody@physics@@@@@@YAXAAU?$TArray@PAUTRigidBody@physics@@@@@Z
