#include "RenderAPI.h"
#include "RndProcGeometryAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "StdHashMulti.h"
#include "../system/RndResourceManager.h"
// include: c:\slayer\PC\Slayer\Standard
// GLOBAL: SHH 0x11e55de8
TRndProcGeometryVtxBank TRndProcGeometryAgent::s_pBanks[MAX_NUM_PROC_GEOMETRY_VTX_BANKS];
// GLOBAL: SHH 0x11e55ee8
unsigned int TRndProcGeometryAgent::s_numInstances = 0;
// GLOBAL: SHH 0x11e55eec
unsigned int TRndProcGeometryAgent::s_currentFrameID = 0;
// GLOBAL: SHH 0x11e55ef0
THashMulti<TRndRenderable*>* TRndProcGeometryAgent::s_pRenderablesProcessed = 0;
// GLOBAL: SHH 0x11e55ef4
unsigned int TRndProcGeometryAgent::s_numBuffers = 0;
// GLOBAL: SHH 0x11e55ef8
unsigned int TRndProcGeometryAgent::s_bufferSize = 0;
// GLOBAL: SHH 0x11e55efc
unsigned int TRndProcGeometryAgent::s_currentBufferID = 0;
unsigned int TRndProcGeometryAgent::s_numBanks = 0; // GLOBAL: SHH 0x11e55f00
#include "Geometry/rndModel.h"
// path: Slayer\Engine\eGraphics\scene\RndProcGeometryAgent.cpp
static THashMulti<TRndModel*>* s_pCapsulesProcessed = 0; // GLOBAL: SHH 0x11e55f04
static const unsigned int RND_GEOMETRY_BLEND_SHAPES = 0x400;
#include <d3d9.h>
#include "System/RndMemory.h"
static const unsigned int RND_GEOMETRY_CLOTH = 0x800;
#include "RndClothMesh.h"
#include "System/RndDisplayManager.h"
// One entry in the list of models whose capsules cloth can collide with.
struct TRndCapsuleContainer
{
	TRndModel* m_pModel;
	TRndCapsuleContainer* m_pNext;
};
// One cloth mesh that waits for its simulation step in this frame.
struct TRndClothDeferredJob
{
	TRndClothMesh* m_pMesh;
	const TRndDynamicRenderable* m_pParentRenderable;
	TRndGeometry* m_pGeometry;
	unsigned short m_numIterations;
	bool m_bTeleported;
	TRndClothDeferredJob* m_pNext;
};

static TRndCapsuleContainer* s_pCapsules = 0;
static TRndCapsuleContainer** s_ppCapsules = 0;
static TRndClothDeferredJob* s_pClothBatch = 0;
static TRndClothDeferredJob** s_ppClothJobs = &s_pClothBatch;
#include "../../../Standard/StdTimer.h"
#include "../platform_specific/dx9/RndResource_DX9.h"


















// Takes the nodes of the "already processed" hash tables from the per-frame stack pool.
static void* AllocHashNode(int nSize) // static: not in the PC map
{
	return TRndStackPool::Alloc(nSize, RND_MEM_ALIGN_4);
}


// Does nothing: hash nodes live in the stack pool and go away with it.
static void DeleteHashNode(void* pDeallocate, int nSize) // static: not in the PC map
{

}

// Reserves 48 input lists and room for 16 copied lists. The first agent also creates the shared hash tables and
// the first bank of scratch vertex buffers.
TRndProcGeometryAgent::TRndProcGeometryAgent() // FUNCTION: SHH 0x11120790
{
	if (s_numInstances == 0)
	{
		s_currentFrameID = 0;
		s_pRenderablesProcessed = new THashMulti<TRndRenderable*>(AllocHashNode, DeleteHashNode, true);
		s_pRenderablesProcessed->SetDivisor(1024);

		s_pCapsulesProcessed = new THashMulti<TRndModel*>(AllocHashNode, DeleteHashNode, true);
		s_pCapsulesProcessed->SetDivisor(1024);

		s_numBuffers = 2;
		s_bufferSize = 0x12a800;

		for (unsigned int i = 0; i < MAX_NUM_PROC_GEOMETRY_VTX_BANKS; ++i)
		{
			s_pBanks[i].m_bufferUsage = 0;
			s_pBanks[i].m_pScratchBuffer = 0;
		}
		AddBank();

		s_pClothBatch = 0;
		s_ppClothJobs = &s_pClothBatch;
	}

	++s_numInstances;

	InitLists(48, 0, 1);

	m_currentIndex = 0;
	m_maxIndex = 1;
	m_copiedInputLists = new TRndSceneList[16];















}


// Frees the copied input lists. The last agent also frees the shared hash tables and all vertex buffer banks.
TRndProcGeometryAgent::~TRndProcGeometryAgent() // FUNCTION: SHH 0x111209f0
{
	if (--s_numInstances == 0)
	{
		s_pRenderablesProcessed->Purge();
		delete s_pRenderablesProcessed;
		s_pRenderablesProcessed = 0;

		s_pCapsulesProcessed->Purge();
		delete s_pCapsulesProcessed;
		s_pCapsulesProcessed = 0;

		for (unsigned int i = 0; i < s_numBanks; ++i)
		{
			delete[] s_pBanks[i].m_pScratchBuffer;
		}
	}

	delete[] m_copiedInputLists;
















}

// Empties all scratch banks and switches to the next of the two buffers in each bank, so that the buffers of
// the previous frame are left alone. Also forgets which meshes were already processed.
void TRndProcGeometryAgent::BeginFrame() // FUNCTION: SHH 0x11120c00
{
	for (unsigned int i = 0; i < s_numBanks; ++i)
	{
		s_pBanks[i].m_bufferUsage = 0;
	}
	++s_currentFrameID;
	s_currentBufferID = s_currentFrameID % s_numBuffers;
	s_pRenderablesProcessed->Clear();
	s_pCapsulesProcessed->Clear();











}




























// Stores a sync fence for each bank used in this frame. The fence is always 0 here, so nothing ever waits for
// the graphics card.
void TRndProcGeometryAgent::EndFrame() // FUNCTION: SHH 0x11120c70
{
	unsigned int syncFence = 0;
	for (unsigned int i = 0; i < s_numBanks; ++i)
	{
		if (s_pBanks[i].m_bufferUsage)
		{
			s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence = syncFence;
		}
	}




}

// Releases the vertex buffer through the resource manager.
TRndProcGeometryVtxBank::TProcVtxBuffer::~TProcVtxBuffer() // FUNCTION: SHH 0x11120cd0
{
	if (m_pBuffer)
	{
		TRndResourceManager::Destroy(m_pBuffer);
	}
}
void TRndProcGeometryAgent::OnMapUnload() // FUNCTION: SHH 0x11120d00
{
	for (int i = s_numBanks - 1; i >= 0; --i)
	{
		if (!Mem_DataIsInGlobalHeap(s_pBanks[i].m_pScratchBuffer))
		{
			delete[] s_pBanks[i].m_pScratchBuffer;
			s_pBanks[i].m_pScratchBuffer = 0;
			--s_numBanks;
		}
	}
	s_pRenderablesProcessed->Clear();
	s_pCapsulesProcessed->Clear();






}

// Adds a bank of scratch vertex buffers; returns false if the limit is reached or a buffer can't be made.
bool TRndProcGeometryAgent::AddBank() // FUNCTION: SHH 0x11120db0
{
	ASSERTMSG(s_numBanks < MAX_NUM_PROC_GEOMETRY_VTX_BANKS, TString("Run out of proc geometry vtx banks"));
	if (s_numBanks >= MAX_NUM_PROC_GEOMETRY_VTX_BANKS)
	{
		return false;
	}
	s_pBanks[s_numBanks].m_pScratchBuffer = new TRndProcGeometryVtxBank::TProcVtxBuffer[s_numBuffers];
	for (unsigned int i = 0; i < s_numBuffers; ++i)
	{
		TRndHeap::PushCategory("Proc Geometry Bank");
		s_pBanks[s_numBanks].m_pScratchBuffer[i].m_pBuffer = TRndResourceManager::CreateVertexBuffer(
			s_bufferSize, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DPOOL_DEFAULT, true);
		TRndHeap::PopCategory();
		if (!s_pBanks[s_numBanks].m_pScratchBuffer[i].m_pBuffer)
		{
			delete[] s_pBanks[s_numBanks].m_pScratchBuffer;
			s_pBanks[s_numBanks].m_pScratchBuffer = 0;
			return false;
		}
	}
	++s_numBanks;
	return true;



}

// Reserves space for vertices in one of this frame's scratch buffers and adds a bank if all are full. Returns
// false if there is no room; the caller gets the buffer and the offset, and never frees them.
bool TRndProcGeometryAgent::AllocateScratchSpace(unsigned int sizeToAllocate, TRndVertexBufferResource** resultHandle, unsigned int& resultOffset) // FUNCTION: SHH 0x11121000
{
	for (unsigned int bankIdx = 0; bankIdx < s_numBanks; ++bankIdx)
	{
		if (s_pBanks[bankIdx].m_bufferUsage + sizeToAllocate < s_bufferSize)
		{
			unsigned int fence = s_pBanks[bankIdx].m_pScratchBuffer[s_currentBufferID].m_syncFence;
			if (fence != 0)
			{
				for (unsigned int i = 0; i < s_numBanks; ++i)
				{
					if (s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence == fence)
					{
						s_pBanks[i].m_pScratchBuffer[s_currentBufferID].m_syncFence = 0;
					}
				}
			}

			*resultHandle = s_pBanks[bankIdx].m_pScratchBuffer[s_currentBufferID].m_pBuffer;
			resultOffset = s_pBanks[bankIdx].m_bufferUsage;
			s_pBanks[bankIdx].m_bufferUsage += (sizeToAllocate + 3) & ~3;
			return true;
		}
	}











	bool added = AddBank();
	ASSERTMSG(added, TString("Couldn't add another proc geometry vtx bank!"));
	if (!added)
	{
		return false;
	}

	if (s_pBanks[s_numBanks - 1].m_bufferUsage + sizeToAllocate < s_bufferSize)
	{
		*resultHandle = s_pBanks[s_numBanks - 1].m_pScratchBuffer[s_currentBufferID].m_pBuffer;
		resultOffset = s_pBanks[s_numBanks - 1].m_bufferUsage;
		s_pBanks[s_numBanks - 1].m_bufferUsage += (sizeToAllocate + 3) & ~3;
		return true;
	}




	ASSERTMSG(FALSE, TString("Added a new bank, but that one couldn't hold the data. Try increasing the per-bank size"));
	return false;
}

// Gives the geometry a place in a scratch vertex buffer for this frame, so that its vertices can be rewritten.
// Returns false if there is no room.
bool TRndProcGeometryAgent::PrepareGeometryBuffers(TRndGeometry* pGeometry) // FUNCTION: SHH 0x111212f0
{
	unsigned int sizeToAllocate = pGeometry->m_pVtxStreams[0].m_vtxSize * pGeometry->m_numVtx;
	bool bSuccess = AllocateScratchSpace(sizeToAllocate, &pGeometry->m_pVtxStreams[0].m_pVertexBuffer, pGeometry->m_pVtxStreams[0].m_vertexBufferOffset);
	return bSuccess;
}

// Applies the active blend shapes (such as facial expressions) to the mesh's geometries, in scratch buffers.
// Returns true if at least one geometry was changed.
bool TRndProcGeometryAgent::ProcessMeshBlendShapes(TRndMesh* pMesh) // FUNCTION: SHH 0x11121340
{
	bool applied = false;
	for (unsigned int i = 0; i < pMesh->m_numGeometries; ++i)
	{
		TRndGeometry* pGeometry = &pMesh->m_pGeometries[i];
		if ((pGeometry->m_stateFlags & RND_GEOMETRY_BLEND_SHAPES) && pGeometry->BlendShapesActive())
		{
			if (PrepareGeometryBuffers(pGeometry))
			{
				pGeometry->ApplyBlendShapes();
				applied = true;
			}
		}
	}
	return applied;






















}


// Points geometries with blend shapes or cloth back at their original, unmodified vertex buffers.
void TRndProcGeometryAgent::ResetMeshVertexBuffers(TRndMesh* pMesh) // FUNCTION: SHH 0x111213d0
{
	for (unsigned int i = 0; i < pMesh->m_numGeometries; ++i)
	{
		TRndGeometry* pGeometry = &pMesh->m_pGeometries[i];
		if (pGeometry->m_stateFlags & (RND_GEOMETRY_BLEND_SHAPES | RND_GEOMETRY_CLOTH))
		{
			pGeometry->m_pVtxStreams[0].m_pVertexBuffer = pGeometry->m_pVtxStreams[0].m_pOriginalVertexBuffer;
			pGeometry->m_pVtxStreams[0].m_vertexBufferOffset = pGeometry->m_pVtxStreams[0].m_originalVertexBufferOffset;
		}
	}








}

// Queues a cloth mesh for simulation and moves its attachment points along with the parent. If the parent moved
// more than 8 units on any axis since last time, the cloth is reset and teleported, not dragged.
void TRndProcGeometryAgent::ProcessClothMesh(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11121450
{
	TRndGeometry* pGeometry = pMesh->m_pGeometries;
	if (pGeometry->m_stateFlags.m_flags[0].m_sumFlags & RND_GEOMETRY_CLOTH)
	{
		const TRndDynamicRenderable* pParentRenderable = pMesh->m_pTransformParent;
		TRndClothMesh* pClothMesh = pMesh->m_pClothMesh;
		bool bTeleported = false;
		if (pParentRenderable)
		{
			const TMatrix4& parentTransform = pParentRenderable->m_worldTransform[0];
			const TMatrix4& clothTransform = pClothMesh->m_previousWorldTransform;
			const float threshold = 8.0f;
			bool hasTranslatedSuddenly = false;
			if ((clothTransform.rl.x > parentTransform.rl.x + threshold) ||
				(clothTransform.rl.x < parentTransform.rl.x - threshold) ||
				(clothTransform.rl.y > parentTransform.rl.y + threshold) ||
				(clothTransform.rl.y < parentTransform.rl.y - threshold) ||
				(clothTransform.rl.z > parentTransform.rl.z + threshold) ||
				(clothTransform.rl.z < parentTransform.rl.z - threshold))
			{
				hasTranslatedSuddenly = true;
			}
			if (hasTranslatedSuddenly)
			{
				pClothMesh->ResetClothMesh();
				pClothMesh->TeleportClothMesh(parentTransform);
				pClothMesh->UpdateAttachmentPoints(pParentRenderable, pGeometry->GetBoneGroupID());
				pClothMesh->UpdateRenderData(true);
				pClothMesh->UpdateMinMaxPositions();
				bTeleported = true;
			}
			pClothMesh->m_previousWorldTransform = parentTransform;
			if (pClothMesh->GetEnabled())
			{
				pClothMesh->UpdateAttachmentPoints(pParentRenderable, pGeometry->GetBoneGroupID());
				pClothMesh->UpdateInternalCollisionPrimitives(pParentRenderable);
			}
		}

		TRndClothDeferredJob* pBatch = static_cast<TRndClothDeferredJob*>(TRndStackPool::Alloc(sizeof(TRndClothDeferredJob), RND_MEM_ALIGN_16));
		pBatch->m_pMesh = pClothMesh;
		pBatch->m_pParentRenderable = pParentRenderable;
		pBatch->m_pGeometry = pGeometry;
		pBatch->m_bTeleported = bTeleported;
		pBatch->m_pNext = 0;
		*s_ppClothJobs = pBatch;
		s_ppClothJobs = &pBatch->m_pNext;
	}
	else
	{































		ASSERTMSG(FALSE, "A cloth model has been flagged as a cloth, but the geometries are not flagged as cloth!");
	}
}































// Does nothing.
void TRndProcGeometryAgent::ProcessDeferredSkinning() // FUNCTION: SHH 0x11121700
{




















































}


// Does nothing; meshes are not skinned here.
void TRndProcGeometryAgent::ProcessSkinning(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11121710
{
	const TRndDynamicRenderable* pTransformParent = pMesh->m_pTransformParent; // NOTE: The PC build reads the parent even though the skinning code is compiled out.


















































































}


// Queues the capsules of the mesh's parent model, once per frame, so that cloth can collide with them.
void TRndProcGeometryAgent::ProcessCapsules(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11121730
{
	const TRndDynamicRenderable* pParent = pRenderable->m_pTransformParent;
	if (pParent && pParent->GetRenderableType() == RND_RENDERABLE_MODEL)
	{
		TRndModel* pModel = const_cast<TRndModel*>(static_cast<const TRndModel*>(pParent));
		if (pModel->HasCapsules())
		{
			TRndCapsuleContainer* pEntry;
			unsigned int hash = reinterpret_cast<unsigned int>(pModel) >> 4;
			if (s_pCapsulesProcessed->Contains(hash, pModel))
			{
				return;
			}
			pEntry = static_cast<TRndCapsuleContainer*>(TRndStackPool::Alloc(sizeof(TRndCapsuleContainer), RND_MEM_ALIGN_4));
			if (pEntry)
			{
				pEntry->m_pModel = pModel;
				pEntry->m_pNext = 0;
				*s_ppCapsules = pEntry;
				s_ppCapsules = &pEntry->m_pNext;
				s_pCapsulesProcessed->Insert(hash, pModel);
			}
		}
	}




}

// Writes the vertices of all queued cloth meshes to scratch vertex buffers, ready for drawing.
void TRndProcGeometryAgent::UpdateClothRenderableData() // FUNCTION: SHH 0x11121810
{
	TRndClothDeferredJob* pJob = s_pClothBatch;
	while (pJob)
	{
		TRndGeometry* pGeometry = pJob->m_pGeometry;
		unsigned short streamIndex = 0;
		if (PrepareGeometryBuffers(pGeometry))
		{




			TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshLockVBuffer");
			void* pVtxData = 0;
			HRESULT result = pGeometry->m_pVtxStreams[streamIndex].m_pVertexBuffer->Lock(
				pGeometry->m_pVtxStreams[streamIndex].m_vertexBufferOffset,
				pGeometry->m_pVtxStreams[streamIndex].m_vtxSize * pGeometry->m_numVtx, &pVtxData, D3DLOCK_NOOVERWRITE);
			ASSERT(result == D3D_OK);











			TTimerManager::PopTimer(__FILE__, __LINE__);


			TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshSplatOrigVBuffer");
			MemCpy(pVtxData, pGeometry->m_pVtxStreams[0].m_pOriginalVtxData, pGeometry->m_pVtxStreams[0].m_originalVtxDataLength);







			TTimerManager::PopTimer(__FILE__, __LINE__);


			TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshUpdateVBuffer");
			TRndClothMesh* pClothMesh = pJob->m_pMesh;
			pClothMesh->RenderToVertexBuffer(streamIndex, pGeometry->GetVtxFormat(), pVtxData);

			TTimerManager::PopTimer(__FILE__, __LINE__);


			TTimerManager::PushTimer(__FILE__, __LINE__, "ClothMeshUnlockVBuffer");
			pGeometry->m_pVtxStreams[streamIndex].m_pVertexBuffer->Unlock();





			TTimerManager::PopTimer(__FILE__, __LINE__);
		}
		pJob = pJob->m_pNext;
	}
}












































































// Returns true if this object's blend shapes or cloth were already updated in this frame.
bool TRndProcGeometryAgent::CheckProcessed(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11121a00
{
	return s_pRenderablesProcessed->Contains(reinterpret_cast<unsigned int>(pRenderable) >> 4, pRenderable);
}

// Updates the blend shapes and cloth of all meshes in the input lists, each mesh once per frame. The cloth
// meshes are queued first and then simulated together. Clears the input lists at the end.
void TRndProcGeometryAgent::Execute() // FUNCTION: SHH 0x11121a40
{
	TRndSceneList* pFirstList = m_pInputLists[0];
	bool bBlendShapesEnabled = !TRndDisplayManager::DebugRenderModeEnabled(static_cast<TRndDebugMode>(0x8000));

	s_pClothBatch = 0;
	s_ppClothJobs = &s_pClothBatch;
	s_pCapsules = 0;
	s_ppCapsules = &s_pCapsules;

	if (pFirstList && pFirstList->m_renderableList.GetHead())
	{
		for (unsigned int i = 0; i < m_maxIndex; ++i)
		{
			TRndSceneLink* pLink = m_pInputLists[i]->m_renderableList.GetHead();
			while (pLink)
			{
				TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
				unsigned int flags = pRenderable->m_stateFlags.m_flags[0].m_sumFlags;
				if (!(flags & 0x200))
				{
					pLink = pLink->m_pNext;
					continue;
				}
				unsigned int key = reinterpret_cast<unsigned int>(pRenderable) >> 4;
				if (!s_pRenderablesProcessed->Contains(key, pRenderable))
				{
					bool bDoBlendShapes = bBlendShapesEnabled && (flags & RND_GEOMETRY_BLEND_SHAPES);























					ASSERTMSG(pRenderable->m_type == RND_RENDERABLE_MESH, "Renderable must be a mesh at this point!");

					TRndMeshStatic* pMesh = static_cast<TRndMeshStatic*>(pRenderable);
					ResetMeshVertexBuffers(pMesh);

					if (bDoBlendShapes || (flags & 0x1800))
					{
						if (bDoBlendShapes)
						{
							ProcessMeshBlendShapes(pMesh);
						}
						if (flags & RND_GEOMETRY_CLOTH)
						{
							ProcessClothMesh(pMesh);
						}
						if (flags & 0x8000000)
						{
							ProcessCapsules(pMesh);
						}
						s_pRenderablesProcessed->Insert(key, pRenderable);
					}
				}
				pLink = pLink->m_pNext;
			}
		}

		TRndClothMesh::UpdateExternalCollisionLists(s_pClothBatch, s_pCapsules);
		TRndClothMesh::UpdateAllSimulations(s_pClothBatch);
		UpdateClothRenderableData();
		TRndClothMesh::UpdateParentGeometryBoundingBoxes(s_pClothBatch);
	}

	m_currentIndex = 0;
	m_maxIndex = 1;
	ClearInputLists();



















































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11122280 ??_GTRndProcGeometryAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x111222c0 ??_ETRndSceneList@@UAEPAXI@Z
// FUNCTION: SHH 0x11122350 ??_ETProcVtxBuffer@TRndProcGeometryVtxBank@@QAEPAXI@Z

// Additional functions owned by this object.
// FUNCTION: SHH 0x11122410 ??0?$THashMulti@PAUTRndRenderable@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x11122530 ??1?$THashMulti@PAUTRndRenderable@@@@QAE@XZ
// FUNCTION: SHH 0x11122580 ?SetDivisor@?$THashMulti@PAUTRndRenderable@@@@QAEXI@Z
// FUNCTION: SHH 0x111226c0 ?Insert@?$THashMulti@PAUTRndRenderable@@@@QAEXIPAUTRndRenderable@@@Z
// FUNCTION: SHH 0x11122780 ?Clear@?$THashMulti@PAUTRndRenderable@@@@QAEXXZ
// FUNCTION: SHH 0x11122830 ??0?$THashMulti@PAUTRndModel@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z
// FUNCTION: SHH 0x11122950 ??1?$THashMulti@PAUTRndModel@@@@QAE@XZ
// FUNCTION: SHH 0x111229a0 ?SetDivisor@?$THashMulti@PAUTRndModel@@@@QAEXI@Z
// FUNCTION: SHH 0x11122ae0 ?Insert@?$THashMulti@PAUTRndModel@@@@QAEXIPAUTRndModel@@@Z
// FUNCTION: SHH 0x11122ba0 ?Clear@?$THashMulti@PAUTRndModel@@@@QAEXXZ
// FUNCTION: SHH 0x11122c50 ?GetNewNode@?$THashMulti@PAUTRndRenderable@@@@AAEPAU?$THashNodeMulti@PAUTRndRenderable@@@@XZ
// FUNCTION: SHH 0x11122d00 ?FreeNode@?$THashMulti@PAUTRndRenderable@@@@AAEXPAU?$THashNodeMulti@PAUTRndRenderable@@@@@Z
// FUNCTION: SHH 0x11122da0 ?Find@?$THashMulti@PAUTRndRenderable@@@@QBEPAU?$THashNodeMulti@PAUTRndRenderable@@@@IPAUTRndRenderable@@@Z
// FUNCTION: SHH 0x11122e50 ?GetNewNode@?$THashMulti@PAUTRndModel@@@@AAEPAU?$THashNodeMulti@PAUTRndModel@@@@XZ
// FUNCTION: SHH 0x11122f00 ?FreeNode@?$THashMulti@PAUTRndModel@@@@AAEXPAU?$THashNodeMulti@PAUTRndModel@@@@@Z
// FUNCTION: SHH 0x11122fa0 ?Find@?$THashMulti@PAUTRndModel@@@@QBEPAU?$THashNodeMulti@PAUTRndModel@@@@IPAUTRndModel@@@Z
