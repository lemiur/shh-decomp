#ifndef HAVOKPHYSICSMANAGER_H
#define HAVOKPHYSICSMANAGER_H

#include "../GCore/GOPhysics.h"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdHash.h"






namespace physics { struct TWorld; }
namespace physics { struct TObjectInterface; }
namespace physics { struct TPhantom; }
namespace physics { struct TCharacterProxy; }
namespace physics { struct TRigidBody; }
namespace physics { struct TCollisionRep; }
namespace physics { struct TVisualDebugger; }
namespace physics { struct TMemoryManager; }
namespace physics { struct TErrorHandler; }
namespace physics
{
struct TPhysicsManager
{
	void CreateWorld(); // havokphysicsmanager.cpp:73
	void DestroyWorld(); // havokphysicsmanager.cpp:84
	void StepSimulation(float elapsed); // havokphysicsmanager.cpp:111
	void EndFrame(float elapsed); // havokphysicsmanager.cpp:136
	void RenderDebug(int eRenderFlags); // havokphysicsmanager.cpp:146
	void DumpObjectsToLog() const; // havokphysicsmanager.cpp:152
	float GetElapsed() const { return m_elapsed; }
	TWorld* GetWorld() { return m_world; }
	const TWorld* GetWorld() const { return m_world; }
	static TPhysicsManager* Instance() { ASSERT(m_instance != NULL); return m_instance; }
	static void Initialize(); // havokphysicsmanager.cpp:28
	static void Uninitialize(); // havokphysicsmanager.cpp:36
	const TEntityNode<TObjectInterface>& GetEntityList() const { return m_entityList; }
	const TEntityNode<TPhantom>& GetActivePhantomList() const { return m_activePhantomList; }
	const TEntityNode<TCharacterProxy>& GetProxyList() const { return m_proxyList; }
	void RegisterEntity(TRigidBody* rb); // havokphysicsmanager.cpp:245
	void RegisterEntity(TPhantom* phantom); // havokphysicsmanager.cpp:255
	void RegisterEntity(TCharacterProxy* proxy); // havokphysicsmanager.cpp:268
	void UnregisterEntity(TRigidBody* rb); // havokphysicsmanager.cpp:250
	void UnregisterEntity(TPhantom* phantom); // havokphysicsmanager.cpp:261
	void UnregisterEntity(TCharacterProxy* proxy); // havokphysicsmanager.cpp:273
	void MoveToActiveList(TPhantom* pPhantom); // havokphysicsmanager.cpp:290
	void MoveToActiveList(TCharacterProxy* pProxy); // havokphysicsmanager.cpp:310
	void MoveToPassiveList(TPhantom* pPhantom); // havokphysicsmanager.cpp:295
	void MoveToPreStepList(TRigidBody* pBody); // havokphysicsmanager.cpp:300
	void MoveToPostStepList(TRigidBody* pBody); // havokphysicsmanager.cpp:305
	void RemoveFromActiveList(TCharacterProxy* pProxy); // havokphysicsmanager.cpp:315
	TCollisionRep* GetInstance(int id); // havokphysicsmanager.cpp:320
	void StartSimulation(); // havokphysicsmanager.cpp:106
	void NotifyEntityAdded(TObjectInterface* entity); // havokphysicsmanager.cpp:325
	void NotifyEntityRemoved(TObjectInterface* entity); // havokphysicsmanager.cpp:335
	void SetLowMemoryCallback(void (*callback)()); // havokphysicsmanager.cpp:101
	THash<TCollisionRep*>& GetInstanceTable() { return m_instanceTable; }
	void OnMapUnload(); // havokphysicsmanager.cpp:93
private: friend struct TObjectInterface;
	TPhysicsManager(); // havokphysicsmanager.cpp:51
	~TPhysicsManager(); // havokphysicsmanager.cpp:59
	void RegisterRep(TCollisionRep* rep); // havokphysicsmanager.cpp:278
	void UnregisterRep(TCollisionRep* rep); // havokphysicsmanager.cpp:285
	void PreStepSimulation(float elapsed); // havokphysicsmanager.cpp:175
	void PostStepSimulation(float elapsed); // havokphysicsmanager.cpp:207
	void AddEntity(TObjectInterface* entity); // havokphysicsmanager.cpp:343
	void RemoveEntity(TObjectInterface* entity); // havokphysicsmanager.cpp:349
	bool m_simulationActive;
	int m_tickCount;
	float m_elapsed;
	TWorld* m_world;
	TVisualDebugger* m_debugger;
	TMemoryManager* m_memoryManager;
	TArray<TObjectInterface*> m_proxyUpdateList;
	THash<TCollisionRep*> m_instanceTable;
	TErrorHandler* m_errorHandler;
	int m_numEntities;
	TEntityNode<TObjectInterface> m_entityList;
	TEntityNode<TRigidBody> m_PreStepRigidBodyList;
	TEntityNode<TRigidBody> m_PostStepRigidBodyList;
	TEntityNode<TPhantom> m_activePhantomList;
	TEntityNode<TPhantom> m_passivePhantomList;
	TEntityNode<TCharacterProxy> m_proxyList;
	static TPhysicsManager* m_instance;
}; // sizeof 0xA4
} // namespace physics

























namespace physics
{
inline TPhysicsManager* Instance()
{	return TPhysicsManager::Instance();
}
}

#endif
