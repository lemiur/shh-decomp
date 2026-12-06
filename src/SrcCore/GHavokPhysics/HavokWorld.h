#ifndef HAVOKWORLD_H
#define HAVOKWORLD_H

#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

class hkpMoppBvTreeShape;
class hkpWorld;
class hkpGroupFilter;
class hkpMultithreadingUtil;
class hkSpuCollisionCallbackUtil;
class hkSpuUtil;
struct TRndImmGeometry;
struct TString;

namespace physics
{
struct TGlobalCollisionListener;
struct TRigidBody;
struct TMeshProps;
struct TSectorCollisionData;

struct TSectorShape
{
	TSectorShape(const TMeshProps& props);
	~TSectorShape() {}
	const TSectorCollisionData* GetSectorData() const { return m_sector.GetPtr(); }

	hkpMoppBvTreeShape* m_moppShape;

private:
	TArray<float> m_vertexBuffer;
	TArray<unsigned short> m_indexBuffer;
	TResource<const TSectorCollisionData> m_sector;
};

struct TWorld
{
	TWorld();
	~TWorld();
	void PreCache(const TString& map);
	void Init(const TString& map);
	void Tick(float elapsed);
	void Cleanup();
	hkpWorld* GetHavokWorld() { return m_world; }
	const hkpWorld* GetHavokWorld() const { return m_world; }
	TGlobalCollisionListener* GetCollisionListener();
	TArray<TRigidBody*>& GetRigidBodies() { return m_bsp; }
	const TArray<TRigidBody*>& GetRigidBodies() const { return m_bsp; }
	bool SnapshotWorld();
	bool DrawWorldCollision(bool bWireframeOnly);
	void SetWorldCollisionFilter(int PhysClass, unsigned int Value);
	hkpGroupFilter* GetWorldCollisionFilter() { return m_pWorldFilter; }

private:
	void DeallocateWorldCollision();
	void AllocateWorldCollision();

	bool m_initializedDebugData;
	TArray<TSectorShape*> m_sectorShapes;
	TArray<TRigidBody*> m_bsp;
	TArray<TRndImmGeometry*> m_worldRenderGeo;
	hkpMultithreadingUtil* m_pMultithreadingUtil;
	hkSpuCollisionCallbackUtil* m_pCollisionCallbackUtil;
	hkSpuUtil* m_pSpuUtil;
	hkpWorld* m_world;
	hkpGroupFilter* m_pWorldFilter;
	TGlobalCollisionListener* m_collisionListener;
};
}

#endif
