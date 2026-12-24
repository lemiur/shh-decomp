#include "RenderAPI.h"
#include "ChunkSystem.h"
#include "StdDynArray.hpp"
#include "../../GMesh/GMMesh.h"
#include "StdMem_Track.h"
#include "InstanceManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdTimer.h"
#include "GPhysicsInterface.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "RndModel.hpp"










namespace ChunkSystem
{
TCachedChunkMesh::TCachedChunkMesh(const TGMMeshSpec& meshSpec, TGMMesh* pMesh, unsigned short meshIndex, int iSegment, bool bOwnMesh) // FUNCTION: SHH 0x105096d0
	: m_refCount(0), m_meshIndex(meshIndex), m_pMesh(pMesh), m_meshSpec(meshSpec), m_iSegment(iSegment), m_bOwnMesh(bOwnMesh)
{}
// Deletes the mesh if this entry owns it and it isn't in the global heap.
TCachedChunkMesh::~TCachedChunkMesh() // FUNCTION: SHH 0x10509720
{
	if (m_bOwnMesh && m_pMesh && !Mem_DataIsInGlobalHeap(m_pMesh))
	{
		delete m_pMesh;
	}
}
// Always returns null.
TMeshModelInterface* TCachedChunkMesh::GetMeshIF() const // FUNCTION: SHH 0x105097e0
{
	return 0;
}
// Drops a reference; the last one deletes a non-global entry and clears the mesh of others that share it.
void TChunkMeshCache::Release(int handle) // FUNCTION: SHH 0x105097f0
{
	int idx = handle;
	ASSERTMSG(idx >= 0 && idx < Length(), "Illegal ChunkMesh handle.");
	if (idx >= 0 && idx < Length())
	{
		TCachedChunkMesh* pCachedMesh = At(idx);
		--pCachedMesh->m_refCount;

		if (pCachedMesh->m_refCount == 0 && !Mem_DataIsInGlobalHeap(pCachedMesh))
		{

			At(idx) = 0;

			for (unsigned int i = 0; i < Length(); ++i)
			{
				TCachedChunkMesh* pOther = At(i);
				if (pOther && pOther != pCachedMesh && pOther->m_pMesh == pCachedMesh->m_pMesh)
					pOther->m_pMesh = 0;
			}


			delete pCachedMesh;
		}
	}
}
// Loads a chunk mesh or adds a reference; returns its handle or -1. A new entry fills every free slot.
int TChunkMeshCache::Cache(const TGMMesh* pMesh, const TGMMeshSpec& meshSpec, int iSegment, bool bOwnMesh) // FUNCTION: SHH 0x105099b0
{
	int handle = -1;
	TGMMesh* pNewMesh = 0;
	bool bCreatedMesh = false;


	if (!Find(handle, meshSpec, iSegment))
	{
		bool bValid = true;

		if (!pMesh)
		{
			pNewMesh = new TGMMesh;

			if (!pNewMesh->Load(meshSpec))
			{
				delete pNewMesh;


				handle = -1;


				bValid = false;
			}

			bCreatedMesh = true;
		}


		if (bValid)
		{

			TGMMesh* pMeshToUse = pMesh ? const_cast<TGMMesh*>(pMesh) : pNewMesh;
			unsigned short meshIndex = 0;

			pMeshToUse->m_pModel->GetMesh(meshSpec.m_baseMeshName, meshIndex);
			TCachedChunkMesh* pCachedMesh = new TCachedChunkMesh(meshSpec, pMeshToUse, meshIndex, iSegment, bOwnMesh || bCreatedMesh);

			++pCachedMesh->m_refCount;

			bool bAdded = false;
			for (unsigned int i = 0; i < Length(); ++i)
			{
				if (!(*this)[i])
				{
					At(i) = pCachedMesh;
					bAdded = true;
					handle = i;
				}
			}
			if (!bAdded)
				handle = Add(pCachedMesh);
		}
	}
	else
	{
		TCachedChunkMesh* pCachedMesh = (*this)[handle];
		++pCachedMesh->m_refCount;
	}
	return handle;
}
// Looks for a cached mesh with the same file, mesh name and segment; sets outHandle when found.
bool TChunkMeshCache::Find(int& outHandle, const TGMMeshSpec& meshSpec, int iSegment) const // FUNCTION: SHH 0x10509c30
{
	for (int i = 0, end = Length(); i < end; ++i)
	{
		TCachedChunkMesh* pMesh = (*this)[i];
		if (pMesh && meshSpec == pMesh->GetMeshSpec() && iSegment == pMesh->GetSegment())
		{
			outHandle = i;
			return true;
		}
	}
	return false;
}

INSTANCE_IMPLEMENT(IChunkSystemManager, IEntity) // FUNCTION: SHH 0x10509cb0 // FUNCTION: SHH 0x10509cc0 // FUNCTION: SHH 0x10509cd0 // FUNCTION: SHH 0x10509ce0 // FUNCTION: SHH 0x10509cf0 // The original-unit byte and referent check is pending.
// Sets up the single manager of all chunks, with room for as many active chunks as the pool holds.
IChunkSystemManager::IChunkSystemManager() // FUNCTION: SHH 0x10509d30 // Verify the PC manager flags, timer group, and constructor unwind.
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	managerFlags |= MANAGERFLAG_UNK40;
	m_timerGroup = 12;


	m_activeChunks.Reserve(TChunkPool::MaxChunks);

	m_chunkCount = 0;
}
// Releases the chunks that are still active.
IChunkSystemManager::~IChunkSystemManager() // FUNCTION: SHH 0x10509e20 // The original-unit byte and referent check is pending.
{
	CleanupSingleton();
}
// Removes all chunks when the map unloads.
void IChunkSystemManager::Singleton_OnMapEvent(const char* szMapName, EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10509ea0 // The original-unit byte and referent check is pending.
{
	if (eEvent == MAPEVENT_Unload)
	{
		CleanupSingleton();
	}
}
// Deletes all active chunks and returns them to the pool.
void IChunkSystemManager::CleanupSingleton() // FUNCTION: SHH 0x10509ed0 // The original-unit byte and referent check is pending.
{
	for (int i = m_activeChunks.Length() - 1; i >= 0; --i)
	{
		TChunk* pChunk = m_activeChunks.At(i);
		pChunk->Event_Delete();
		m_activeChunks.Remove(i);
		m_chunkPool.Free(pChunk);
	}
}
// Sets up physics for the chunks. It also allows them to collide with each other, but nothing reads that.
bool IChunkSystemManager::Init() // FUNCTION: SHH 0x10509f50
{
	if (!IEntity::Init())
		return false;



	physics::TObjectParams params;

	params.m_updateOwnerPosition = false;
	physics::InitPhysics(this, params);
	GetPhysics()->AllowInterEntityCollision(true);
	return true;
}
// Updates all active chunks, returns the expired ones to the pool, and queues the rest for rendering.
void IChunkSystemManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10509fa0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "T_ChunkSystem");
	for (int i = m_activeChunks.Length() - 1; i >= 0; --i)
	{
		TChunk* chunk = m_activeChunks.At(i);


		if (!chunk->IsExpired())
			chunk->Tick(params.elapsed);


		if (chunk->IsExpired())
		{
			chunk->Event_Delete();
			m_activeChunks.Remove(i);
			m_chunkPool.Free(chunk);
		}
		else
		{

			chunk->SetForRender(params.elapsed);
		}
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Passes a collision on to the chunk whose physics body was hit.
void IChunkSystemManager::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1050a0b0
{
	for (int i = 0; i < m_activeChunks.Length(); i++)
	{
		if (m_activeChunks[i]->GetPhysicsRep() == params.m_rep)
		{

			TChunk* chunk = m_activeChunks.At(i);

			chunk->Event_Bump(params);
			break;
		}
	}
}

// Keeps damage from destroying the manager. No chunk owner is told, as Event_Spawned clears all owners.
void IChunkSystemManager::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1050a140
{
	params.m_bDestroyObject = false;
	if (params.m_pDamage->m_physicsRep)
	{
		for (int i = 0; i < m_activeChunks.Length(); i++)
		{
			if (m_activeChunks[i]->GetPhysicsRep() == params.m_pDamage->m_physicsRep)
			{

				TChunk* chunk = m_activeChunks.At(i);
				if (chunk->m_owner)
					chunk->m_owner->Event_ChunkDamage(chunk, params);
				break;
			}
		}
	}
}
// Draws the chunks' boxes (drawChunkBounds) and spheres (drawPhysics) when those options are on.
void IChunkSystemManager::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1050a210
{


	if (IStandard->base.pIF->pDynamicParams->drawChunkBounds)
		for (int i = 0, numChunks = m_activeChunks.Length(); i < numChunks; ++i)
			m_activeChunks[i]->Render_Debug();

	if (IStandard->base.pIF->pDynamicParams->drawPhysics)
		for (int i = 0, numChunks = m_activeChunks.Length(); i < numChunks; ++i)
			m_activeChunks[i]->Render_Bounds();
}

// Returns a handle for a chunk mesh, or -1 when it can't be loaded. Each call needs a matching
// ReleaseChunkMesh.
int IChunkSystemManager::CacheChunkMesh(const TGMMesh* pMesh, const TGMMeshSpec& meshSpec, int iSegment, bool bOwnMesh) // FUNCTION: SHH 0x1050a2e0 // The original-unit byte and referent check is pending.
{
	return m_meshCache.Cache(pMesh, meshSpec, iSegment, bOwnMesh);
}
// Gives up a handle from CacheChunkMesh.
void IChunkSystemManager::ReleaseChunkMesh(int handle) // FUNCTION: SHH 0x1050a310 // The original-unit byte and referent check is pending.
{
	m_meshCache.Release(handle);
}
// Returns a chunk to fill in; recycles the oldest active one if none is free. End with ChunkSpawnEnd.
TSpawningChunk IChunkSystemManager::ChunkSpawnBegin() // FUNCTION: SHH 0x1050a330 // The allocation and recycling paths still need the retail temporary layout.
{
	TChunk* pSpawnedChunk = 0;
	TChunk* pChunk = m_chunkPool.Alloc();
	if (pChunk)
	{
		pChunk->Reset();
		pSpawnedChunk = pChunk;
	}
	else if (!m_activeChunks.IsEmpty())
	{


		TChunk* pOldChunk = m_activeChunks.At(0);
		m_activeChunks.Remove(0);
		pOldChunk->Reset();
		pSpawnedChunk = pOldChunk;
	}
	return TSpawningChunk(pSpawnedChunk);
}
void IChunkSystemManager::ChunkSpawnEnd(TSpawningChunk& spawningChunk) // FUNCTION: SHH 0x1050a420 // The original-unit byte and referent check is pending.
{
	TChunk* pChunk = spawningChunk.m_inst;
	if (pChunk)
	{
		pChunk->m_chunkID = m_chunkCount;
		++m_chunkCount;
		m_activeChunks.Add(pChunk);
		pChunk->SetupExternalPhysics();
		pChunk->Event_Spawned();
	}
	spawningChunk.OnSpawned();
}
void IChunkSystemManager::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1050a490
{
	Mem_PushCategory("Stream_ChunkLoad", MEMORYGROUP_PROGRAMMING);
	TChunkMeshTemplate* pChunkMeshTemplate = static_cast<TChunkMeshTemplate*>(pThisInstance);
	ASSERT(pChunkMeshTemplate != NULL);
	ASSERTMSG(pChunkMeshTemplate->m_pMesh != NULL, TErrorString("Invalid mesh pointer for chunk"));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);

	IStandard->base.pIF->pRes->BeginStreamGroup(pMasterResource->m_streamGroup);
	pChunkMeshTemplate->m_pMesh->Load(pChunkMeshTemplate->m_meshSpec);
	IStandard->base.pIF->pRes->EndStreamGroup();
	Mem_PopCategory("Stream_ChunkLoad");
}
// Registers the streamed model's meshes as chunks, unless the template already has chunk meshes.
void IChunkSystemManager::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1050a610
{
	Mem_PushCategory("Stream_ChunkAct", MEMORYGROUP_PROGRAMMING);
	TChunkMeshTemplate* pChunkMeshTemplate = static_cast<TChunkMeshTemplate*>(pThisInstance);
	ASSERT(pChunkMeshTemplate != NULL);
	ASSERTMSG(pChunkMeshTemplate->m_pMesh != NULL, TErrorString("Invalid mesh for chunk"));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);

	if (pChunkMeshTemplate->m_chunkMeshes.Length() != 0)
		return;

	TArray<TRndMeshEntry> entries;
	pChunkMeshTemplate->m_pMesh->m_pModel.m_pResBase->m_flags |= (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;
	pChunkMeshTemplate->m_pMesh->m_pModel->GetMeshEntries(entries);
	TGMMeshSpec chunkSpec = pChunkMeshTemplate->m_meshSpec;
	int numMeshes = entries.Length();
	for (int i = 0; i < numMeshes; ++i)
	{
		TRndMeshEntry& entry = entries[i];
		int meshIdx = i; // NOTE: Original dead store (R36).
		chunkSpec.m_baseMeshName = entry.name;
		int handle = IChunkSystemManager::Instance()->CacheChunkMesh(pChunkMeshTemplate->m_pMesh, chunkSpec, pChunkMeshTemplate->m_iSegment, false);
		if (handle != -1)
			pChunkMeshTemplate->m_chunkMeshes.Add(handle);
	}
	Mem_PopCategory("Stream_ChunkAct");
}












// Drops the template's chunk meshes and its link to the model data when a streamed model is deactivated. Meshes
// in the global heap stay registered.
void IChunkSystemManager::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1050a8d0
{
	Mem_PushCategory("Stream_ChunkDeact", MEMORYGROUP_PROGRAMMING);
	TChunkMeshTemplate* pChunkMeshTemplate = static_cast<TChunkMeshTemplate*>(pThisInstance);
	ASSERT(pChunkMeshTemplate != NULL);
	ASSERTMSG(pChunkMeshTemplate->m_pMesh != NULL, TErrorString("Invalid mesh pointer for chunk"));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);

	pChunkMeshTemplate->m_pMesh->HandleStreamingUnload();
	pChunkMeshTemplate->m_pMesh->m_pModel.InvalidateMemory();
	pChunkMeshTemplate->m_pMesh->m_pModel.GetResourceBase()->m_pStreamedData = 0;

	for (int i = pChunkMeshTemplate->m_chunkMeshes.Length() - 1; i >= 0; --i)
	{
		if (pChunkMeshTemplate->m_chunkMeshes[i] < 0)
			continue;

		TCachedChunkMesh* pCachedMesh = IChunkSystemManager::Instance()->GetChunkMesh(pChunkMeshTemplate->m_chunkMeshes[i]);
		if (pCachedMesh && !Mem_DataIsInGlobalHeap(pCachedMesh))
		{
			IChunkSystemManager::Instance()->ReleaseChunkMesh(pChunkMeshTemplate->m_chunkMeshes[i]);
			pChunkMeshTemplate->m_chunkMeshes.Remove(i);
		}
	}
	Mem_PopCategory("Stream_ChunkDeact");
}


// Releases the streamed instance of the model when it is unloaded.
void IChunkSystemManager::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1050ab40
{
	Mem_PushCategory("Stream_ChunkUnload", MEMORYGROUP_PROGRAMMING);
	TChunkMeshTemplate* pChunkMeshTemplate = static_cast<TChunkMeshTemplate*>(pThisInstance);
	ASSERT(pChunkMeshTemplate != NULL);
	ASSERTMSG(pChunkMeshTemplate->m_pMesh != NULL, TErrorString("Invalid mesh pointer for chunk"));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);


	TResource_Base* pResBase = pChunkMeshTemplate->m_pMesh->m_pModel.GetResourceBase();

	static_cast<TRndModel*>(pResBase->m_pData)->ReleaseStreamingInstance();
	Mem_PopCategory("Stream_ChunkUnload");
}
// Reads or writes the mesh, the mass and the shared physics settings of a kind of chunk.
void TXMLChunk::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1050ac90
{
	f.XML_Element("chunk:ChunkMeshTemplate", m_template, 0, "id");
	f.XML_Element("chunk:ChunkPhysicsProperties", m_physicsProps, 0, "id");
	f.XML_Element("chunk:ChunkSharedPhysicsProperties", m_sharedPhysicsProps, 0, "id");
}
// Loads the mesh for this kind of chunk; returns false if that fails.
bool TXMLChunk::Init() // FUNCTION: SHH 0x1050ad10
{
	return m_template.Init();
}
// Preloads the mesh and the effects for this kind of chunk.
void TXMLChunk::PreCache() // FUNCTION: SHH 0x1050ad30
{
	m_template.PreCache();
}
// Releases the meshes that were loaded for the level.
void TXMLChunk::OnMapUnload() // FUNCTION: SHH 0x1050ad50
{
	m_template.Cleanup();
}



}



namespace ChunkSystem { struct TCachedChunkMesh; }
namespace ChunkSystem { struct TChunk; }

// FUNCTION: SHH 0x1050b560 ??_GIChunkSystemManager@ChunkSystem@@UAEPAXI@Z // The original-unit byte and referent check is pending.
// FUNCTION: SHH 0x1050b5a0 ??1TChunkMeshCache@ChunkSystem@@UAE@XZ // The original-unit byte and referent check is pending.
// FUNCTION: SHH 0x1050b5c0 ??_GTChunkMeshCache@ChunkSystem@@UAEPAXI@Z // The original-unit byte and referent check is pending.
// FUNCTION: SHH 0x1050b6d0 ??0?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAE@XZ
// FUNCTION: SHH 0x1050b750 ??1?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAE@XZ
// FUNCTION: SHH 0x1050b840 ?OnHeapSwitch@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEXXZ
// FUNCTION: SHH 0x1050b880 ?OnHeapReset@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEXXZ
// FUNCTION: SHH 0x1050b940 ?Add@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEHABQAUTCachedChunkMesh@ChunkSystem@@@Z
// FUNCTION: SHH 0x1050baa0 ?Remove@?$TArray@PAUTChunk@ChunkSystem@@@@QAE_NH@Z
// FUNCTION: SHH 0x1050bf10 ?At@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEAAPAUTCachedChunkMesh@ChunkSystem@@H@Z
// FUNCTION: SHH 0x1050c000 ?Expand@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x1050c0a0 ?MoveToNewBuffer@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@AAEXXZ
// FUNCTION: SHH 0x1050c930 ?SetAllocLength@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEXH@Z
// FUNCTION: SHH 0x1050cae0 ?Allocate@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@CAPAPAUTCachedChunkMesh@ChunkSystem@@H@Z
// FUNCTION: SHH 0x1050cb30 ?Erase@?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@QAEXPAPAUTCachedChunkMesh@ChunkSystem@@0@Z













// FUNCTION: SHH 0x1050bed0 ??_E?$TArray@PAUTCachedChunkMesh@ChunkSystem@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1050cc10 ?CreateInstance@?$TScriptDefTemplate@UIChunkSystemManager@ChunkSystem@@@@UAEPAUIInstance@@XZ // The original-unit byte and referent check is pending.

// FUNCTION: SHH 0x1050cd90 ?GetTypeInfo@?$TScriptDefTemplate@UIChunkSystemManager@ChunkSystem@@@@UAE?AUTTypeInfoPrim@@XZ // The original-unit byte and referent check is pending.

// FUNCTION: SHH 0x1050cdc0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIChunkSystemManager@ChunkSystem@@@@MAEPAUIInstance@@XZ // The original-unit byte and referent check is pending.

// FUNCTION: SHH 0x1050cf60 ??_E?$TScriptDefTemplate@UIChunkSystemManager@ChunkSystem@@@@UAEPAXI@Z // The original-unit byte and referent check is pending.

// FUNCTION: SHH 0x1050bb10 ??$XML_Element@UTChunkMeshTemplate@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkMeshTemplate@ChunkSystem@@00@Z
// FUNCTION: SHH 0x1050bc50 ??$XML_Element@UTPhysicsProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTPhysicsProperties@ChunkSystem@@00@Z
// FUNCTION: SHH 0x1050bd90 ??$XML_Element@UTSharedPhysicsProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTSharedPhysicsProperties@ChunkSystem@@00@Z
// FUNCTION: SHH 0x1050c150 ??$XML_Element@UTChunkMeshTemplate@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkMeshTemplate@ChunkSystem@@11@Z
// FUNCTION: SHH 0x1050c3f0 ??$XML_Element@UTPhysicsProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPhysicsProperties@ChunkSystem@@11@Z
// FUNCTION: SHH 0x1050c690 ??$XML_Element@UTSharedPhysicsProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSharedPhysicsProperties@ChunkSystem@@11@Z
