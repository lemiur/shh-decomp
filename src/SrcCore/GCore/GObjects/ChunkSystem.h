#ifndef CHUNKSYSTEM_H
#define CHUNKSYSTEM_H
#include "Chunk.h"
#include "ChunkMeshTemplate.h"
#include "IEntity.h"
#include "../../GMesh/GMMeshSpec.h"
#include "StdAssert.h"

struct TGMMesh;
struct TMeshModelInterface;
struct TResource_Base;

// Small loose pieces, such as debris and body parts, that are thrown off, fall and fade out.
namespace ChunkSystem
{
// A fixed pool of 1200 chunks, so that the chunks themselves are never allocated one by one.
struct TChunkPool
{
	enum
	{
		MaxChunks = 1200
	};


	// Marks every chunk in the pool as free.
	TChunkPool() : m_numFree(0) // FUNCTION: SHH 0x1050b380 // Verify the pool constructor and the original free-list initialization.
	{
		m_numFree = MaxChunks;
		for (int i = 0; i < m_numFree; ++i)
			m_freeList[i] = &m_pool[i];
	}
	TChunk* Alloc()
	{
		if (m_numFree <= 0)
			return 0;
		--m_numFree;
		return m_freeList[m_numFree];
	}
	void Free(TChunk*& p) // FUNCTION: SHH 0x1050b600 // The assertion file and line relocations require the original build path.
	{
		ASSERT(p);
		ASSERT(m_numFree < MaxChunks);
		m_freeList[m_numFree] = p;
		++m_numFree;
		p = 0;
	}

private:
	TChunk m_pool[MaxChunks];
	TChunk* m_freeList[MaxChunks];
	int m_numFree;
};
// A mesh used by chunks, with a reference count. Several entries can share one loaded model file.
struct TCachedChunkMesh
{
	TCachedChunkMesh(const TGMMeshSpec& meshSpec, TGMMesh* pMesh, unsigned short meshIndex, int iSegment, bool bOwnMesh);
	~TCachedChunkMesh();
	unsigned short GetMeshIndex() const { return m_meshIndex; }
	TGMMesh* GetMesh() const { return m_pMesh; }
	TMeshModelInterface* GetMeshIF() const;
	const TGMMeshSpec& GetMeshSpec() const { return m_meshSpec; }
	int GetSegment() const { return m_iSegment; }
	friend struct TChunkMeshCache;
	int m_refCount;

private:
	unsigned short m_meshIndex;
	TGMMesh* m_pMesh;
	TGMMeshSpec m_meshSpec;
	int m_iSegment;
	bool m_bOwnMesh;
};
// The cached chunk meshes; a handle is an index into this list, and released entries leave a gap.
struct TChunkMeshCache : public TArray<TCachedChunkMesh*>
{
	int Cache(const TGMMesh* pMesh, const TGMMeshSpec& meshSpec, int iSegment, bool bOwnMesh);
	void Release(int handle);

private:
	bool Find(int& outHandle, const TGMMeshSpec& meshSpec, int iSegment) const;
};
// A chunk between ChunkSpawnBegin and ChunkSpawnEnd; asserts if it is never finished.
struct TSpawningChunk
{
	TSpawningChunk(TChunk* inst) : m_inst(inst) {}
	TSpawningChunk(const TSpawningChunk&);
	~TSpawningChunk() // FUNCTION: SHH 0x102e13d0
	{
		ASSERTMSG(!m_inst, "Chunk was never spawned! ChunkSpawnEnd never called?");
	}
	TChunk* Inst() { return m_inst; }

private:
	friend struct IChunkSystemManager;

	TChunk* m_inst;
	void OnSpawned() { m_inst = 0; }
	TSpawningChunk& operator=(const TSpawningChunk&);
};
// The single manager that spawns, updates and renders all chunks and keeps their mesh cache.
struct IChunkSystemManager : public IEntity
{
	INSTANCE_DECLARE(IChunkSystemManager, IEntity, false) // FUNCTION: SHH 0x1050b440 // FUNCTION: SHH 0x1050b470 // FUNCTION: SHH 0x1050b500 // FUNCTION: SHH 0x1050b530 // FUNCTION: SHH 0x1050b550 // The original-unit byte and referent check is pending.
	IChunkSystemManager();
	virtual ~IChunkSystemManager();
	virtual bool Init();
	virtual void Render_Debug(const TDebugDrawOptions& options);
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void CleanupSingleton();
	virtual void Singleton_OnMapEvent(const char* szMapName, EMapEvent eEvent, unsigned int flags);

	int CacheChunkMesh(const TGMMesh* pMesh, const TGMMeshSpec& meshSpec, int iSegment, bool bOwnMesh);
	void ReleaseChunkMesh(int handle);
	TSpawningChunk ChunkSpawnBegin();
	void ChunkSpawnEnd(TSpawningChunk& spawningChunk);
	TCachedChunkMesh* GetChunkMesh(int handle) const { return m_meshCache.At(handle); } // chunksystem.h:114
	const TArray<TChunk*>& GetActiveChunkList() { return m_activeChunks; } // chunksystem.h:116
	static IChunkSystemManager* Instance() { return static_cast<IChunkSystemManager*>(GetSingleton()); } // chunksystem.h:118

	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData);

private:
	void RenderChunk(TChunk* pChunk, TCachedChunkMesh* pMesh);

	TChunkMeshCache m_meshCache;
	TArray<TChunk*> m_activeChunks;
	TChunkPool m_chunkPool;
	int m_chunkCount;
};
// The definition of a kind of chunk as read from XML: mesh, mass and shared physics settings.
struct TXMLChunk
{
	ChunkSystem::TChunkMeshTemplate m_template;
	ChunkSystem::TPhysicsProperties m_physicsProps;
	ChunkSystem::TSharedPhysicsProperties m_sharedPhysicsProps;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunksystem.cpp:399
	bool Init(); // chunksystem.cpp:406
	void PreCache(); // chunksystem.cpp:411
	void OnMapUnload(); // chunksystem.cpp:416
};

}

#endif
