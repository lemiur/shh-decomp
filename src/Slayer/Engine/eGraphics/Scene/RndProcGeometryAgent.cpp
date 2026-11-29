#include "RndProcGeometryAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "../../../Standard/StdHashMulti.h"
#include "../system/RndResourceManager.h"

// GLOBAL: SHH 0x11e55de8
TRndProcGeometryVtxBank TRndProcGeometryAgent::s_pBanks[MAX_NUM_PROC_GEOMETRY_VTX_BANKS];
// GLOBAL: SHH 0x11e55ee8
unsigned int TRndProcGeometryAgent::s_numInstances;
// GLOBAL: SHH 0x11e55eec
unsigned int TRndProcGeometryAgent::s_currentFrameID;
// GLOBAL: SHH 0x11e55ef0
THashMulti<TRndRenderable*>* TRndProcGeometryAgent::s_pRenderablesProcessed;
// GLOBAL: SHH 0x11e55ef4
unsigned int TRndProcGeometryAgent::s_numBuffers;
// GLOBAL: SHH 0x11e55ef8
unsigned int TRndProcGeometryAgent::s_bufferSize;
// GLOBAL: SHH 0x11e55efc
unsigned int TRndProcGeometryAgent::s_currentBufferID;
// GLOBAL: SHH 0x11e55f00
#include "../Geometry/RndModel.h"

static THashMulti<TRndModel*>* s_pModelsProcessed; // GLOBAL: SHH 0x11e55f04

static const unsigned int RND_GEOMETRY_BLEND_SHAPES = 0x400;
#include <d3d9.h>
#include "../system/RndMemory.h"
static const unsigned int RND_GEOMETRY_CLOTH = 0x800;













































static void* AllocHashNode(int nSize) // static: not in the PC map
{
}




static void DeleteHashNode(void* pDeallocate, int nSize) // static: not in the PC map
{

}



TRndProcGeometryAgent::TRndProcGeometryAgent() // STUB: SHH 0x11120790 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{














































}



TRndProcGeometryAgent::~TRndProcGeometryAgent() // STUB: SHH 0x111209f0 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{































}



void TRndProcGeometryAgent::BeginFrame() // FUNCTION: SHH 0x11120c00
{
	for (unsigned int i = 0; i < s_numBanks; ++i)
	{
		s_pBanks[i].m_bufferUsage = 0;
	}
	++s_currentFrameID;
	s_currentBufferID = s_currentFrameID % s_numBuffers;
	s_pRenderablesProcessed->Clear();
	s_pModelsProcessed->Clear();











}






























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
	s_pModelsProcessed->Clear();






}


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






























































bool TRndProcGeometryAgent::PrepareGeometryBuffers(TRndGeometry* pGeometry) // FUNCTION: SHH 0x111212f0
{
	unsigned int sizeToAllocate = pGeometry->m_pVtxStreams[0].m_vtxSize * pGeometry->m_numVtx;
	bool bSuccess = AllocateScratchSpace(sizeToAllocate, &pGeometry->m_pVtxStreams[0].m_pVertexBuffer, pGeometry->m_pVtxStreams[0].m_vertexBufferOffset);
	return bSuccess;
}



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



void TRndProcGeometryAgent::ProcessClothMesh(TRndMeshStatic* pMesh) // STUB: SHH 0x11121450 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{


















































































}
































void TRndProcGeometryAgent::ProcessDeferredSkinning() // FUNCTION: SHH 0x11121700
{




















































}



void TRndProcGeometryAgent::ProcessSkinning(TRndMeshStatic* pMesh) // FUNCTION: SHH 0x11121710
{
	const TRndDynamicRenderable* pTransformParent = pMesh->m_pTransformParent; // NOTE: The PC build reads the parent even though the skinning code is compiled out.


















































































}



void TRndProcGeometryAgent::ProcessCapsules(TRndRenderable* pRenderable) // STUB: SHH 0x11121730 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{




























}


void TRndProcGeometryAgent::UpdateClothRenderableData() // STUB: SHH 0x11121810 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{





























































}













































































bool TRndProcGeometryAgent::CheckProcessed(TRndRenderable* pRenderable) // STUB: SHH 0x11121a00 // The processed hash lookup still has a smaller frame from an unrecovered inline helper.
{
	return s_pRenderablesProcessed->Contains(reinterpret_cast<unsigned int>(pRenderable) >> 4, pRenderable);
}



void TRndProcGeometryAgent::Execute() // STUB: SHH 0x11121a40 // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.
{








































































































































}

// STUB: SHH 0x11121000 (no PDB evidence: ?AllocateScratchSpace@TRndProcGeometryAgent@@CA_NIPAPAUTRndVertexBufferResource@@AAI@Z) // The procedural vertex stream, bank lifetime, or geometry update path is incomplete.


// Compiler-generated in this object:
// FUNCTION: SHH 0x11122280 ??_GTRndProcGeometryAgent@@UAEPAXI@Z
// STUB: SHH 0x111222c0 ??_ETRndSceneList@@UAEPAXI@Z // The compiler-generated function needs its original owning class lifetime path.
// FUNCTION: SHH 0x11122350 ??_ETProcVtxBuffer@TRndProcGeometryVtxBank@@QAEPAXI@Z

// Additional functions owned by this object.
// STUB: SHH 0x11122410 ??0?$THashMulti@PAUTRndRenderable@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x11122530 ??1?$THashMulti@PAUTRndRenderable@@@@QAE@XZ // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x11122580 ?SetDivisor@?$THashMulti@PAUTRndRenderable@@@@QAEXI@Z // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x111226c0 ?Insert@?$THashMulti@PAUTRndRenderable@@@@QAEXIPAUTRndRenderable@@@Z // The hash specialization needs its original instantiation path or container helper.
// FUNCTION: SHH 0x11122780 ?Clear@?$THashMulti@PAUTRndRenderable@@@@QAEXXZ
// STUB: SHH 0x11122830 ??0?$THashMulti@PAUTRndModel@@@@QAE@P6APAXH@ZP6AXPAXH@Z_N@Z // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x11122950 ??1?$THashMulti@PAUTRndModel@@@@QAE@XZ // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x111229a0 ?SetDivisor@?$THashMulti@PAUTRndModel@@@@QAEXI@Z // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x11122ae0 ?Insert@?$THashMulti@PAUTRndModel@@@@QAEXIPAUTRndModel@@@Z // The hash specialization needs its original instantiation path or container helper.
// FUNCTION: SHH 0x11122ba0 ?Clear@?$THashMulti@PAUTRndModel@@@@QAEXXZ
// STUB: SHH 0x11122c50 ?GetNewNode@?$THashMulti@PAUTRndRenderable@@@@AAEPAU?$THashNodeMulti@PAUTRndRenderable@@@@XZ // The hash specialization needs its original instantiation path or container helper.
// FUNCTION: SHH 0x11122d00 ?FreeNode@?$THashMulti@PAUTRndRenderable@@@@AAEXPAU?$THashNodeMulti@PAUTRndRenderable@@@@@Z
// STUB: SHH 0x11122da0 ?Find@?$THashMulti@PAUTRndRenderable@@@@QBEPAU?$THashNodeMulti@PAUTRndRenderable@@@@IPAUTRndRenderable@@@Z // The hash specialization needs its original instantiation path or container helper.
// STUB: SHH 0x11122e50 ?GetNewNode@?$THashMulti@PAUTRndModel@@@@AAEPAU?$THashNodeMulti@PAUTRndModel@@@@XZ // The hash specialization needs its original instantiation path or container helper.
// FUNCTION: SHH 0x11122f00 ?FreeNode@?$THashMulti@PAUTRndModel@@@@AAEXPAU?$THashNodeMulti@PAUTRndModel@@@@@Z
// STUB: SHH 0x11122fa0 ?Find@?$THashMulti@PAUTRndModel@@@@QBEPAU?$THashNodeMulti@PAUTRndModel@@@@IPAUTRndModel@@@Z // The hash specialization needs its original instantiation path or container helper.
