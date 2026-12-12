#include "StdDynArray.hpp"
#include <StdGlobalResource.h>
#include "HavokWorld.h"
#include <EGInterface.h>
#include "StdFileName.h"
#include "HavokWorldApi.h"
// include: c:\slayer\pc\srccore\ghavokphysics
// include: c:\slayer\pc\slayer\stdglobal
#include <HavokPhysicsManager.h>
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include <d3d9.h>
#include "HavokRigidBody.h"
#include "HavokCollisionProcessor.h"
#include "HavokCharacterProxyApi.h"
#include "../GCore/GObjects/ICharacterCapsules.h"
#include "../GCore/GObjects/ICharacter.h"
#include "../GCore/GObjects/GO.h"
#include "../GCore/GObjects/ILevelProperties.h"
#include <EGlobalPhysicsClasses.h>
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "StdMem_Track.h"
#include "HavokShapeClasses.h"
namespace physics
{ namespace import {
const TResource<TSectorCollisionData> ImportSceneSector(const TString& name);
}

namespace debug
{
static inline float ToSlayerScalar(float meters) { static const float METER_TO_INCH = 39.37007874f; return meters * METER_TO_INCH; }
void AssignSectorCollision(TArray<TRndImmGeometry*>& geoList, const float* dVertexComponent, int nVertexComponent, const unsigned short* dIndexComponent, int nIndexComponent);
}

namespace factory
{
template <class T>
T* InstantiateHavokClass()
{
	return new T();
}
template <class T, class A1>
T* InstantiateHavokClass(A1& a1)
{
	return new T(a1);
}
}

struct TCollisionFilter : public hkpGroupFilter
{
	TCollisionFilter();
	virtual hkBool isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const;
	virtual hkBool isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const;
	virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const;
	virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const;
};

struct TBroadPhaseBorder : public hkpBroadPhaseBorder
{
	TBroadPhaseBorder(hkpWorld* world, hkpWorldCinfo::BroadPhaseBorderBehaviour type) : hkpBroadPhaseBorder(world, type) {}
	virtual void maxPositionExceededCallback(hkpEntity* body);
};
}

inline physics::TCollisionFilter::TCollisionFilter() // FUNCTION: SHH 0x10fa4da0
{
	int i = 1;
}

hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpCollidable& a, const hkpCollidable& b) const // FUNCTION: SHH 0x10fa4e40
{
	return hkpGroupFilter::isCollisionEnabled(a, b);
}

hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpCollisionInput& input, const hkpCdBody& a, const hkpCdBody& b, const hkpShapeContainer& bContainer, unsigned int bKey) const // FUNCTION: SHH 0x10fa4e70
{
	return hkpGroupFilter::isCollisionEnabled(input, a, b, bContainer, bKey);
}

hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpShapeRayCastInput& aInput, const hkpShape& bShape, const hkpShapeContainer& bContainer, unsigned int bKey) const // FUNCTION: SHH 0x10fa4eb0
{
	return hkpGroupFilter::isCollisionEnabled(aInput, bShape, bContainer, bKey);
}

hkBool physics::TCollisionFilter::isCollisionEnabled(const hkpWorldRayCastInput& a, const hkpCollidable& collidableB) const // FUNCTION: SHH 0x10fa4ef0
{
	return hkpGroupFilter::isCollisionEnabled(a, collidableB);
}

void physics::TBroadPhaseBorder::maxPositionExceededCallback(hkpEntity* body) // FUNCTION: SHH 0x10fa3db0
{
	TCollisionRep* rep = reinterpret_cast<TCollisionRep*>(body->getUserData());
	if (rep)
	{
		IObject* owner = rep->GetOwner();
		if (owner)
		{
			ICharacterCapsules* capsules = rtti_cast<ICharacterCapsules>(owner);
			if (capsules)
			{
				IObject* charOwner = capsules->m_pOwner;
				TGO::Object_Destroy(charOwner, 0, TGDamage(), false);
			}
		}
	}
	hkpBroadPhaseBorder::maxPositionExceededCallback(body);
}

physics::TSectorShape::TSectorShape(const TMeshProps& props) // FUNCTION: SHH 0x10fa3ea0
	: m_moppShape(0), m_sector(0)
{
	m_sector = reinterpret_cast<const TResource<const TSectorCollisionData>&>(import::ImportSceneSector(props.GetMeshPath())); // TResource has no conversion to its const instantiation: the X360 _d build calls none here
	if (m_sector.IsPtrValid())
	{
		m_moppShape = m_sector->m_moppShape;
		m_vertexBuffer = m_sector->m_vertexBuffer;
		m_indexBuffer = m_sector->m_indexBuffer;
		Log(TString("Successfully loaded sector collision data '%s'", props.GetMeshPath().GetBufPtr()));
	}
	else
	{
		Warning(static_cast<TWarningCategory>(8), TString("Could not load sector collision data '%s'", props.GetMeshPath().GetBufPtr()));
	}
}



































void physics::debug::AssignSectorCollision(TArray<TRndImmGeometry*>& geoList, const float* dVertexComponent, int nVertexComponent, const unsigned short* dIndexComponent, int nIndexComponent) // FUNCTION: SHH 0x10fa19b0
{
	TResource<TRndTexture> pTexture;
	IStandard->base.pIF->pRes->GetResource(pTexture, "White", RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->pRes->Lock(pTexture);
	if (!pTexture.IsPtrValid())
		return;

	Mem_PushCategory("DebugPhysicsRender", MEMORYGROUP_FIXED_OVERHEAD);

	int numIndices = nIndexComponent;
	const unsigned short* indexData = dIndexComponent;
	while (numIndices)
	{
		int nIndicesThisTime = numIndices;
		if (nIndicesThisTime > 64000)
			nIndicesThisTime = 64000;

		TRndImmGeometry* pRender = TRndImmGeometry::Create(0, nIndicesThisTime, 2, 3, static_cast<eRndCoordSystem>(0));
		if (pRender)
		{
			pRender->SetMaterial(pTexture, 0, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
			TRndImmStream& vtx = pRender->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				float r, g, b;
				for (int i = 0; i < nIndicesThisTime; ++i)
				{
					if (i % 3 == 0)
					{
						r = TGO::Rand(1.0f) * 0.05f + 0.05f;
						g = TGO::Rand(1.0f) * 0.1f + 0.9f;
						b = TGO::Rand(1.0f) * 0.05f + 0.05f;
					}
					float x = ToSlayerScalar(dVertexComponent[indexData[i] * 3]);
					float y = ToSlayerScalar(dVertexComponent[indexData[i] * 3 + 1]);
					float z = ToSlayerScalar(dVertexComponent[indexData[i] * 3 + 2]);
					vtx.SetPosition(x, y, z);
					vtx.SetColor(TRGBA(1.0f, r, g, b));
					vtx.SetUV(0.0f, 0.0f);
					vtx.Next();
				}
				vtx.Unlock();
				geoList.Add(pRender);
			}
		}

		indexData += nIndicesThisTime;
		numIndices -= nIndicesThisTime;
	}

	while (nIndexComponent)
	{
		int nIndicesThisTime = nIndexComponent;
		if (nIndicesThisTime > 9000)
			nIndicesThisTime = 9000;

		TRndImmGeometry* pRender = TRndImmGeometry::Create(2, nIndicesThisTime * 6, 2, 3, static_cast<eRndCoordSystem>(0));
		if (pRender)
		{
			pRender->SetMaterial(pTexture, 0, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
			TRndImmStream& vtx = pRender->GetStream(IMMSTREAM_VERTEX);
			if (vtx.Lock(0, -1))
			{
				TRGBA color(1.0f, 0.0f, 0.0f, 1.0f);
				for (int i = 0; i < nIndicesThisTime; i += 3)
				{
					TVector vec1[3];
					TVector vec2[3];
					TVectorP* dVector = (TVectorP*)dVertexComponent;
					for (int j = 0; j < 3; ++j)
					{
						vec1[j].x = ToSlayerScalar(dVector[dIndexComponent[i + j]].x);
						vec1[j].y = ToSlayerScalar(dVector[dIndexComponent[i + j]].y);
						vec1[j].z = ToSlayerScalar(dVector[dIndexComponent[i + j]].z);
					}
					vec2[0] = vec1[1];
					vec2[1] = vec1[2];
					vec2[2] = vec1[0];
					for (int j = 0; j < 3; ++j)
					{
						vtx.SetPosition(vec1[j].x, vec1[j].y, vec1[j].z);
						vtx.SetColor(color);
						vtx.SetUV(0.0f, 0.0f);
						vtx.Next();
						vtx.SetPosition(vec2[j].x, vec2[j].y, vec2[j].z);
						vtx.SetColor(color);
						vtx.SetUV(0.0f, 0.0f);
						vtx.Next();
					}
				}
				vtx.Unlock();
				geoList.Add(pRender);
			}
		}

		dIndexComponent += nIndicesThisTime;
		nIndexComponent -= nIndicesThisTime;
	}

	Mem_PopCategory("DebugPhysicsRender");
}

















bool physics::debug::DrawWorldCollision() // FUNCTION: SHH 0x10fa23e0
{
	return TPhysicsManager::Instance()->GetWorld()->DrawWorldCollision(false);
}





























































































































































static const float INCH_TO_METER = 0.0254f;

physics::TWorld::TWorld() // STUB: SHH 0x10fa2440 // Both default TArray constructors stay calls with inline factories and X360 info/levelProperties. Reversing INCH_TO_METER operands still folds the double load. Recover the world bounds conversion before tuning the array trials.
	: m_initializedDebugData(false), m_bsp(0), m_pMultithreadingUtil(0), m_pCollisionCallbackUtil(0), m_pSpuUtil(0), m_pWorldFilter(0), m_collisionListener(0)
{
	Mem_PushCategory("Havok_System", MEMORYGROUP_PROGRAMMING);
	SetAllocationMark(7);
	ILevelProperties* props = ILevelProperties::GetGlobalInstance();

	{
		hkpWorldCinfo cinfo;
		cinfo.m_gravity.set(0.0f, -9.8f, 0.0f);
		cinfo.m_broadPhaseWorldAabb.m_min.set(
			static_cast<float>(-20100.0 * INCH_TO_METER),
			static_cast<float>(-6100.0 * INCH_TO_METER),
			static_cast<float>(-20100.0 * INCH_TO_METER));
		cinfo.m_broadPhaseWorldAabb.m_max.set(
			static_cast<float>(20100.0 * INCH_TO_METER),
			static_cast<float>(6100.0 * INCH_TO_METER),
			static_cast<float>(20100.0 * INCH_TO_METER));
		cinfo.setupSolverInfo(hkpWorldCinfo::SOLVER_TYPE_4ITERS_MEDIUM);
		cinfo.m_simulationType = hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
		cinfo.m_collisionTolerance = 0.1f;
		cinfo.m_broadPhaseBorderBehaviour = hkpWorldCinfo::BROADPHASE_BORDER_FIX_ENTITY;

		m_world = factory::InstantiateHavokClass<hkpWorld>(cinfo);
		m_world->setBroadPhaseBorder(new TBroadPhaseBorder(m_world, hkpWorldCinfo::BROADPHASE_BORDER_FIX_ENTITY));
	}

	ASSERTMSG(PHYSICS_CLASS_MAX <= 32, TString("There are too many collision filters. The max is 32."));
	m_pWorldFilter = factory::InstantiateHavokClass<TCollisionFilter>();
	m_pWorldFilter->disableCollisionsUsingBitfield(~1u, ~1u);
	for (int i = 1; i < PHYSICS_CLASS_MAX; ++i)
	{
		m_pWorldFilter->m_collisionLookupTable[i] = g_CollisionFilterMap[i] | 1;
	}
	m_world->setCollisionFilter(m_pWorldFilter, true, HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
	ClearAllocationMark();
	hkpAgentRegisterUtil::registerAllAgents(m_world->getCollisionDispatcher());
	m_collisionListener = new TGlobalCollisionListener(this);
	Mem_PopCategory("Havok_System");
}

physics::TWorld::~TWorld() // FUNCTION: SHH 0x10fa2a60
{
	delete m_collisionListener;
	hkpBroadPhaseBorder* bpb = m_world->getBroadPhaseBorder();
	DeallocateWorldCollision();
	delete m_world;
	m_world = 0;
	delete bpb;
	if (m_pWorldFilter)
	{
		delete m_pWorldFilter;
		m_pWorldFilter = 0;
	}
}






























void physics::TWorld::PreCache(const TString& map) // FUNCTION: SHH 0x10fa2bb0
{
	IStandard->base.pIF->pRes->PreCache(map, RESOURCETYPE_HAVOK_COLLISION, 0);

}
void physics::TWorld::Cleanup() // FUNCTION: SHH 0x10fa2c20
{
	DeallocateWorldCollision();
}

void physics::TWorld::Init(const TString& map) // FUNCTION: SHH 0x10fa2c40
{
	DeallocateWorldCollision();

	if (!map.IsEmpty())
	{
		m_sectorShapes.Add(new TSectorShape(TMeshProps(map)));
	}

	if (m_sectorShapes.IsEmpty())
		Warning(WARNING_LevelDesign, TString("No collision sectors found in level"));

	if (!m_sectorShapes.IsEmpty())
	{
		for (int i = 0; i < m_sectorShapes.Length(); ++i)
		{
			if (m_sectorShapes[i]->m_moppShape)
			{
				TRigidBodyProps props;
				props.m_myClass = PHYSICS_CLASS_SCENE;
				props.m_motionType = TRigidBodyProps::Fixed;
				props.m_userData = this;
				props.m_data.m_mass = 0.0f;

				TRigidBody* rbToAdd = new TRigidBody(0, props, m_sectorShapes[i]->m_moppShape);
				m_bsp.Add(rbToAdd);
				hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0x80, 0xff, 0x80, 0xff), (unsigned long)rbToAdd->GetRigidBody()->getCollidableRw());
				m_world->addEntity(rbToAdd->GetRigidBody(), HK_ENTITY_ACTIVATION_DO_ACTIVATE);
			}
		}

		if (m_bsp.Length() == 0)
			Warning(WARNING_LevelDesign, TString("No collision sectors found in level"));
	}
}













void physics::TWorld::SetWorldCollisionFilter(int PhysClass, unsigned int Value) // FUNCTION: SHH 0x10fa3220
{
	ASSERT(m_pWorldFilter);
	ASSERTMSG(( PhysClass > 0 ) && ( PhysClass < 32 ), TString("TWorld::SetWorldCollisionFilter: You cannot set layer 0 directly."));
	m_pWorldFilter->m_collisionLookupTable[PhysClass] = Value | 1;
}







void physics::TWorld::Tick(float elapsed) // FUNCTION: SHH 0x10fa3340
{
	if (m_world)
		m_world->stepDeltaTime(elapsed);
}












































bool physics::TWorld::SnapshotWorld() // FUNCTION: SHH 0x10fa3370
{
	return false;
}









bool physics::TWorld::DrawWorldCollision(bool bWireframeOnly) // FUNCTION: SHH 0x10fa3380
{
	AllocateWorldCollision();
	if (m_worldRenderGeo.IsEmpty())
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
void physics::TWorld::AllocateWorldCollision() // FUNCTION: SHH 0x10fa34c0
{
	if (m_initializedDebugData)
		return;
	m_initializedDebugData = true;
	SetAllocationMark(9);
	for (int i = 0; i < m_sectorShapes.Length(); ++i)
	{
		const TSectorCollisionData* data = m_sectorShapes[i]->GetSectorData();
		if (data)
		{
			debug::AssignSectorCollision(
				m_worldRenderGeo,
				data->m_vertexBuffer.Data(),
				data->m_vertexBuffer.Length(),
				data->m_indexBuffer.Data(),
				data->m_indexBuffer.Length());
		}
	}
	ClearAllocationMark();
}




































// Compiler-generated in this object:
// FUNCTION: SHH 0x10fa3d00 ??_EhkpWorldCinfo@@UAEPAXI@Z // ~hkBaseObject non-inline in HavokSystemApi.h
// FUNCTION: SHH 0x10fa3e60 ??_ETBroadPhaseBorder@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10fa41d0 ??1TMeshProps@physics@@QAE@XZ
// FUNCTION: SHH 0x10fa4f20 ??_GTCollisionFilter@physics@@UAEPAXI@Z


// FUNCTION: SHH 0x10fa5e00 ??_ETBroadPhaseBorder@physics@@WM@AEPAXI@Z // jumps to ??_E vs ??_G thunk
// FUNCTION: SHH 0x10fa5e10 ??_ETCollisionFilter@physics@@W7AEPAXI@Z
// FUNCTION: SHH 0x10fa5e20 ??_ETCollisionFilter@physics@@WM@AEPAXI@Z
// FUNCTION: SHH 0x10fa5e30 ??_ETCollisionFilter@physics@@WBA@AEPAXI@Z
// FUNCTION: SHH 0x10fa5e40 ??_ETCollisionFilter@physics@@WBE@AEPAXI@Z
// FUNCTION: SHH 0x10fa5e50 ??_ETBroadPhaseBorder@physics@@W7AEPAXI@Z // jumps to ??_E vs ??_G thunk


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

// FUNCTION: SHH 0x10fa5020 ??$ClearAndDelete@U?$TArray@PAUTSectorShape@physics@@@@@@YAXAAU?$TArray@PAUTSectorShape@physics@@@@@Z
template void ClearAndDelete<TArray<physics::TSectorShape*> >(TArray<physics::TSectorShape*>&);

// FUNCTION: SHH 0x10fa4230 ??C?$TResource@$$CBUTSectorCollisionData@physics@@@@QAEPBUTSectorCollisionData@physics@@XZ
template const physics::TSectorCollisionData* TResource<const physics::TSectorCollisionData>::operator->();
// FUNCTION: SHH 0x10fa46e0 ??0?$TArray@PAUTRigidBody@physics@@@@QAE@H@Z
template TArray<physics::TRigidBody*>::TArray(int);
// FUNCTION: SHH 0x10fa3cd0 ??1hkpWorldCinfo@@UAE@XZ
// FUNCTION: SHH 0x10fa3d60 ??3hkpBroadPhaseBorder@@SAXPAX@Z
// FUNCTION: SHH 0x10fa4b90 ??$InstantiateHavokClass@VhkpWorld@@VhkpWorldCinfo@@@factory@physics@@YAPAVhkpWorld@@AAVhkpWorldCinfo@@@Z
// FUNCTION: SHH 0x10fa4c50 ??3hkpWorld@@SAXPAX@Z
// FUNCTION: SHH 0x10fa4ca0 ??$InstantiateHavokClass@UTCollisionFilter@physics@@@factory@physics@@YAPAUTCollisionFilter@1@XZ
// FUNCTION: SHH 0x10fa4d50 ??3hkpCollisionFilter@@SAXPAX@Z
// FUNCTION: SHH 0x10fa4e10 ?numShapeKeyHitsLimitBreached@hkpCollisionFilter@@UBEHABUhkpCollisionInput@@ABVhkpCdBody@@1PBVhkpBvTreeShape@@AAVhkAabb@@PAIH@Z
// FUNCTION: SHH 0x10fa4e30 ?dummyUnused@hkpGroupFilter@@UAEHXZ
// FUNCTION: SHH 0x10fa4f60 ??$ClearAndDelete@U?$TArray@PAUTRigidBody@physics@@@@@@YAXAAU?$TArray@PAUTRigidBody@physics@@@@@Z
