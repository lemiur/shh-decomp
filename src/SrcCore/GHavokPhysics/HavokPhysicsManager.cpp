#include <GOPhysics.h>
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "../../Slayer/Tools/HavokTools/HavokSystem.h"
#include "../../Slayer/Tools/HavokTools/HavokSerialization.h"
#include "HavokAnimationAPI.h"
#include "../GCore/GObjects/GPhysicsData.h"
#include "StdDynArray.hpp"
#include "HavokCollisionTests.h"
#include "HavokPhantom.h"
#include "IObject.h"
#include "../GCore/GObjects/GO.h"
#include "StdMem_Track.h"
#include "HavokCollisionSystem.h"
// include: c:\slayer\PC\SrcCore\GCore
#include "HavokRigidBody.h"
#include "HavokCharacterPhysics.h"
#include "HavokDebugger.h"
#include "StdTimer.h"
#include "../../Slayer/Tools/HavokTools/BoneGroupFileNames.h"






// Creates the physics manager if there is none yet. The physics world is created later by CreateWorld().
void physics::TPhysicsManager::Initialize() // FUNCTION: SHH 0x10f94a50
{
	if (!m_instance)
		m_instance = new TPhysicsManager;
}


// Deletes the physics manager, and outside the editor also the world and Havok itself.
void physics::TPhysicsManager::Uninitialize() // FUNCTION: SHH 0x10f94ae0
{
	if (m_instance)
	{
		delete m_instance;
		m_instance = 0;
	}
}






// Starts Havok's base system and prepares the table of collision bodies. No world exists yet.
physics::TPhysicsManager::TPhysicsManager() // FUNCTION: SHH 0x10f94b40
	: m_simulationActive(true), m_tickCount(0), m_elapsed(0.0f), m_world(0), m_debugger(0), m_numEntities(0)
{
	InitializeBaseSystem();
	SetAllocationMark(4);
	m_instanceTable.SetDivisor(2717);
	ClearAllocationMark();
}
physics::TPhysicsManager::~TPhysicsManager() // FUNCTION: SHH 0x10f94d30
{
	if (TGO::RunningEditor())
		return;

	DestroyWorld();
	ReleaseBaseSystem();
}





// Creates the physics world, and outside the editor also the server for Havok's Visual Debugger.
void physics::TPhysicsManager::CreateWorld() // FUNCTION: SHH 0x10f94dd0
{	SetAllocationMark(4);
	m_world = new TWorld;

	if (!TGO::RunningEditor())
		m_debugger = new TVisualDebugger(m_world->GetHavokWorld());

	ClearAllocationMark();
}

// Deletes the physics world and the debugger that watches it.
void physics::TPhysicsManager::DestroyWorld() // FUNCTION: SHH 0x10f94ed0
{
	delete m_debugger;
	m_debugger = 0;
	delete m_world;
	m_world = 0;
}

// Frees the level's collision and the shared phantoms for shape traces when a map is unloaded.
void physics::TPhysicsManager::OnMapUnload() // FUNCTION: SHH 0x10f94f80
{
	m_world->Cleanup();
	ResetLoader();
	HavokAnimationAPI::OnMapUnload();
	tests::OnMapUnload();
}
// Has no effect: the low memory listener that would keep the callback is never created.
void physics::TPhysicsManager::SetLowMemoryCallback(void (*callback)()) // FUNCTION: SHH 0x10f94fb0
{
	physics::SetLowMemoryCallback(callback);
}
// Lets the simulation run. It is already on from the start, and nothing turns it off.
void physics::TPhysicsManager::StartSimulation() // FUNCTION: SHH 0x10f94fd0
{
	m_simulationActive = true;
}
// Advances physics by one step. The first four calls are skipped, and so is a step without elapsed time.
void physics::TPhysicsManager::StepSimulation(float elapsed) { // FUNCTION: SHH 0x10f94ff0
	ASSERT(m_world);

	++m_tickCount;

	if (!m_simulationActive || m_tickCount <= 4 || elapsed == 0.0)
		return;

	m_elapsed = elapsed;

	if (m_debugger)
		m_debugger->BeginFrame();

	SetAllocationMark(13);
	PreStepSimulation(m_elapsed);

	TTimerManager::PushTimer(__FILE__, __LINE__, "WorldSimulation");
	m_world->Tick(m_elapsed);
	TTimerManager::PopTimer(__FILE__, __LINE__);

	PostStepSimulation(m_elapsed);
	ClearAllocationMark();
}

// Sends the finished frame to the Visual Debugger, if it is running.
void physics::TPhysicsManager::EndFrame(float elapsed) // FUNCTION: SHH 0x10f95100
{	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_HAVOK);
	TTimerManager::PushTimer(__FILE__, __LINE__, "Debugger");
	if (m_debugger)
		m_debugger->EndFrame(elapsed);
	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_HAVOK);
}

// Draws the physics debug shapes that the flags select. See TVisualDebugger::Render().
void physics::TPhysicsManager::RenderDebug(int eRenderFlags) // FUNCTION: SHH 0x10f95170
{
	if (m_debugger)
		m_debugger->Render(eRenderFlags);
}
// Logs each object in the simulation with its state and its number of bodies, phantoms and proxies.
void physics::TPhysicsManager::DumpObjectsToLog() const // FUNCTION: SHH 0x10f951a0
{	Log("*** Objects registered with physics engine ***");
	Log("==============================");
	for (TEntityNode<TObjectInterface>* walk = m_entityList.GetNext(); walk; walk = walk->GetNext())
	{
		TObjectInterface* pObjectInterface = walk->GetEntityNodeData();
		IObject* inst = pObjectInterface->m_parent;
		const char* status = "active";
		if (inst->Ghosted())
			status = "ghosted";
		else if (inst->Disabled())
			status = "disabled";

		int proxies = pObjectInterface->m_characterProxy != 0 ? 1 : 0;
		int rigidBodies = pObjectInterface->m_rigidBodies.Length();
		int phantoms = pObjectInterface->m_phantoms.Length();

		Log(TString("%s_%d (%s) rigidbodies: %d, phantoms: %d, proxys: %d",
			inst->GetScriptName(), inst->GetID(), status, rigidBodies, phantoms, proxies));
	}
}

// Prepares the objects and keyframed bodies for a physics step, and moves the character proxies.
void physics::TPhysicsManager::PreStepSimulation(float elapsed) // FUNCTION: SHH 0x10f953a0
{	if (elapsed == 0.0) return;

	float invElapsed = (float)(1.0 / elapsed);


	TTimerManager::PushTimer(__FILE__, __LINE__, "PreStepSimulation");
	for (TEntityNode<TObjectInterface>* pNode = m_entityList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TObjectInterface* pEntity = pNode->GetEntityNodeData();
		pEntity->PreStepSimulation(invElapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PreStep_RigidBodies");
	for (TEntityNode<TRigidBody>* pNode = m_PreStepRigidBodyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TRigidBody* pBody = pNode->GetEntityNodeData();
		pBody->PreStep(invElapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PreStep_Proxies");
	for (TEntityNode<TCharacterProxy>* pNode = m_proxyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TCharacterProxy* pProxy = pNode->GetEntityNodeData();
		pProxy->PreStep(elapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Passes the results of a physics step on to the phantoms, rigid bodies and character proxies.
void physics::TPhysicsManager::PostStepSimulation(float elapsed) // FUNCTION: SHH 0x10f95500
{	if (elapsed == 0.0) return;


	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStepSimulation");
	for (TEntityNode<TObjectInterface>* pNode = m_entityList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TObjectInterface* pEntity = pNode->GetEntityNodeData();
		pEntity->PostStepSimulation(elapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStep_Phantoms");
	for (TEntityNode<TPhantom>* pNode = m_activePhantomList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TPhantom* pPhantom = pNode->GetEntityNodeData();
		pPhantom->PostStep(elapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStep_RigidBodies");
	for (TEntityNode<TRigidBody>* pNode = m_PostStepRigidBodyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TRigidBody* pBody = pNode->GetEntityNodeData();
		pBody->PostStep(elapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStep_Proxies");
	for (TEntityNode<TCharacterProxy>* pNode = m_proxyList.GetNext(); pNode; pNode = pNode->GetNext())
	{
		TCharacterProxy* pProxy = pNode->GetEntityNodeData();
		pProxy->PostStep(elapsed);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Gives a new rigid body its ID, by which GetInstance() finds it.
void physics::TPhysicsManager::RegisterEntity(physics::TRigidBody* rb) // FUNCTION: SHH 0x10f956a0
{
	RegisterRep(rb);
}
// Removes a rigid body from the table of IDs.
void physics::TPhysicsManager::UnregisterEntity(physics::TRigidBody* rb) // FUNCTION: SHH 0x10f956c0
{
	UnregisterRep(rb);
}
// Gives a new phantom its ID. It starts on the passive list, which is not updated in each step.
void physics::TPhysicsManager::RegisterEntity(physics::TPhantom* phantom) // FUNCTION: SHH 0x10f956e0
{
	m_passivePhantomList.AddToList(phantom);
	RegisterRep(phantom);
}
// Removes a phantom from the table of IDs and from the active or passive list.
void physics::TPhysicsManager::UnregisterEntity(physics::TPhantom* phantom) // FUNCTION: SHH 0x10f95730
{
	phantom->RemoveFromList();
	UnregisterRep(phantom);
}

// Gives a new character proxy its ID. It is not moved until it is put on the active list.
void physics::TPhysicsManager::RegisterEntity(physics::TCharacterProxy* proxy) // FUNCTION: SHH 0x10f95760
{
	RegisterRep(proxy);
}
// Removes a character proxy from the table of IDs. The active list is not changed.
void physics::TPhysicsManager::UnregisterEntity(physics::TCharacterProxy* proxy) // FUNCTION: SHH 0x10f95780
{
	UnregisterRep(proxy);
}
// Gives a collision body the next number as its ID and stores it in the table. IDs are not reused.
void physics::TPhysicsManager::RegisterRep(physics::TCollisionRep* rep) // FUNCTION: SHH 0x10f957a0
{
	static int nextId = 1;
	rep->m_id = nextId;
	++nextId;
	m_instanceTable.Insert(rep->m_id, rep);
}
void physics::TPhysicsManager::UnregisterRep(physics::TCollisionRep* rep) // FUNCTION: SHH 0x10f957e0
{
	m_instanceTable.Remove(rep->m_id);
}
// Has the phantom updated after each step from now on.
void physics::TPhysicsManager::MoveToActiveList(physics::TPhantom* pPhantom) // FUNCTION: SHH 0x10f95810
{
	m_activePhantomList.AddToList(pPhantom);
}
// Stops updating the phantom after each step.
void physics::TPhysicsManager::MoveToPassiveList(physics::TPhantom* pPhantom) // FUNCTION: SHH 0x10f95850
{
	m_passivePhantomList.AddToList(pPhantom);
}
// Has the rigid body updated before each step from now on.
void physics::TPhysicsManager::MoveToPreStepList(physics::TRigidBody* pBody) // FUNCTION: SHH 0x10f95890
{
	m_PreStepRigidBodyList.AddToList(&pBody->m_PreStepNode);
}
// Has the rigid body updated after each step from now on.
void physics::TPhysicsManager::MoveToPostStepList(physics::TRigidBody* pBody) // FUNCTION: SHH 0x10f958c0
{
	m_PostStepRigidBodyList.AddToList(&pBody->m_PostStepNode);
}
// Has the character proxy moved in each step from now on.
void physics::TPhysicsManager::MoveToActiveList(physics::TCharacterProxy* pProxy) // FUNCTION: SHH 0x10f958f0
{
	m_proxyList.AddToList(pProxy);
}
// Stops moving the character proxy in each step.
void physics::TPhysicsManager::RemoveFromActiveList(physics::TCharacterProxy* pProxy) // FUNCTION: SHH 0x10f95930
{
	pProxy->RemoveFromList();
}
// Returns the collision body with this ID, or null if it no longer exists.
physics::TCollisionRep* physics::TPhysicsManager::GetInstance(int id) // FUNCTION: SHH 0x10f95950
{
	return m_instanceTable.Find(id);
}
// Adds an object not yet in the simulation if it has a phantom, character proxy or a body that is not fixed.
void physics::TPhysicsManager::NotifyEntityAdded(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f95970
{
	if (!entity->IsInList() && entity->RequiresSimulationUpdate())
	{
		AddEntity(entity);
	}
}


// Takes an object out of the simulation once it has no phantom, no character proxy and only fixed bodies left.
void physics::TPhysicsManager::NotifyEntityRemoved(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f959b0
{
	if (!entity->RequiresSimulationUpdate())
	{
		RemoveEntity(entity);
	}
}
// Puts an object on the list of simulated objects and counts it.
void physics::TPhysicsManager::AddEntity(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f959e0
{
	m_entityList.AddToList(entity);
	++m_numEntities;
}
// Takes an object off the list of simulated objects. The count goes down even if it was not on the list.
void physics::TPhysicsManager::RemoveEntity(physics::TObjectInterface* entity) // FUNCTION: SHH 0x10f95a10
{
	entity->RemoveFromList();
	--m_numEntities;
}


// Compiler-generated in this object:


physics::TPhysicsManager* physics::TPhysicsManager::m_instance;


namespace physics { struct TObjectInterface; }

// FUNCTION: SHH 0x10f962f0 ??0?$TArray@PAUTObjectInterface@physics@@@@QAE@XZ
// FUNCTION: SHH 0x10f96370 ??1?$TArray@PAUTObjectInterface@physics@@@@UAE@XZ
// FUNCTION: SHH 0x10f96460 ?OnHeapSwitch@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ
// FUNCTION: SHH 0x10f964a0 ?OnHeapReset@?$TArray@PAUTObjectInterface@physics@@@@UAEXXZ





// FUNCTION: SHH 0x10f96970 ??_G?$TArray@PAUTObjectInterface@physics@@@@UAEPAXI@Z

namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f96560 ??1?$THash@PAUTCollisionRep@physics@@@@QAE@XZ

// FUNCTION: SHH 0x10f965b0 ?SetDivisor@?$THash@PAUTCollisionRep@physics@@@@QAEXI@Z

// FUNCTION: SHH 0x10f96790 ?Insert@?$THash@PAUTCollisionRep@physics@@@@QAE_NIPAUTCollisionRep@physics@@@Z

// FUNCTION: SHH 0x10f968b0 ?Remove@?$THash@PAUTCollisionRep@physics@@@@QAE_NI@Z

// FUNCTION: SHH 0x10f96af0 ?FreeNode@?$THash@PAUTCollisionRep@physics@@@@IAEXPAUTHashNode@1@@Z

// FUNCTION: SHH 0x10f96b80 ?Clear@?$THash@PAUTCollisionRep@physics@@@@QAEXXZ


// FUNCTION: SHH 0x10f95e30 ?RemoveFromList@?$TEntityNode@UTObjectInterface@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f95eb0 ?AddToList@?$TEntityNode@UTObjectInterface@physics@@@@QAEXPAU1@@Z

// FUNCTION: SHH 0x10f95f60 ?AddToList@?$TEntityNode@UTRigidBody@physics@@@@QAEXPAU1@@Z

// FUNCTION: SHH 0x10f96010 ?RemoveFromList@?$TEntityNode@UTPhantom@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f96090 ?AddToList@?$TEntityNode@UTPhantom@physics@@@@QAEXPAU1@@Z

// FUNCTION: SHH 0x10f96140 ?RemoveFromList@?$TEntityNode@UTCharacterProxy@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f961c0 ?AddToList@?$TEntityNode@UTCharacterProxy@physics@@@@QAEXPAU1@@Z

// FUNCTION: SHH 0x10f96270 ?RemoveFromList@?$TEntityNode@UTRigidBody@physics@@@@QAEXXZ

// FUNCTION: SHH 0x10f96820 ?Find@?$THash@PAUTCollisionRep@physics@@@@QAEPAUTCollisionRep@physics@@I@Z


// FUNCTION: SHH 0x10f969b0 ?FindItem@?$THash@PAUTCollisionRep@physics@@@@QBE?AUiterator@1@I@Z

// FUNCTION: SHH 0x10f96a70 ?AllocNode@?$THash@PAUTCollisionRep@physics@@@@IAEPAUTHashNode@1@XZ

