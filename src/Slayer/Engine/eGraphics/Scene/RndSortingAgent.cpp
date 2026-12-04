#include "RndSortingAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "../material/RndMaterial.h"
#include <d3d9.h>
#include <new>

struct TRndSortNode
{
	TRndRenderable* m_pRenderable;
};

struct TRndDepthNode : public TRndSortNode
{
	TRndLightBatch* m_pCurrentLightBatch;
	TRndMaterial* m_pMaterial;
	TRndDepthNode* m_pNext;
	TRndSceneList* m_pRenderList;
};

struct TRndSortBand
{
	unsigned int m_bias;
	TRndDepthNode* m_pNodes;
	TRndDepthNode** m_ppNodes;
	void Init(unsigned int numNodes);
};

// GLOBAL: SHH 0x11e57c90
static TRndDepthNode* s_pNode;
// GLOBAL: SHH 0x11e57c94
static TRndSortNode* s_pFadeNode;
// GLOBAL: SHH 0x11e57c9c
static unsigned int s_refCounter;
// GLOBAL: SHH 0x11e57ca0
static TRndSortBand** s_ppNode;
// GLOBAL: SHH 0x11e57ca4
static TRndSortBand* s_sortingBands;








void TRndSortNodeCategorized::Init(TRndMaterial* pMaterial) // FUNCTION: SHH 0x1113e780
{
	TRndSceneLink* pLink = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
	pLink->m_pData = pMaterial;
	pLink->m_pNext = 0;
	pLink->m_type = RND_SCENELINK_MATERIAL;
	for (unsigned int i = 0; i < RND_NUM_RENDERPASSES; ++i)
	{
		m_sortGroups[i].Clear();
	}
	m_pMaterial = pLink;
	m_pNext = 0;





}





































































































TRndSortingAgent::TRndSortingAgent() // STUB: SHH 0x111393f0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{






























































}


TRndSortingAgent::~TRndSortingAgent() // FUNCTION: SHH 0x111397b0
{
	if (--s_refCounter == 0)
	{
		delete[] s_ppNode;
		delete[] s_sortingBands;
		delete[] s_pFadeNode;
		delete[] s_pNode;
	}

}


void TRndSortingAgent::SortTransparencies() // STUB: SHH 0x11139840 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{






















































































































































































}


void TRndSortingAgent::SortOpaques() // STUB: SHH 0x11139c20 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{











































































































































}

















void TRndSortingAgent::AddPreviousBatchToRenderList() // STUB: SHH 0x11139fa0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{




















































































































}


void TRndConcatBatch::AddMaterialAndGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry) // FUNCTION: SHH 0x1113f360
{
	TRndGeometryBatch** ppBatch = pGeometry->m_primitiveType == D3DPT_TRIANGLELIST ? &m_pTriListGeomBatch : &m_pTriStrippedGeomBatch;
	TRndGeometryBatch* pBatch = *ppBatch;
	unsigned int rangeStart = pGeometry->m_renderRangeStart;
	while (pBatch)
	{
		if (rangeStart < pBatch->m_rangeStart)
		{
			break;
		}
		ppBatch = &pBatch->m_pNext;
		pBatch = pBatch->m_pNext;
	}
	TRndGeometryBatch* pNewGeometryBatch = static_cast<TRndGeometryBatch*>(TRndStackPool::Alloc(sizeof(TRndGeometryBatch), RND_MEM_ALIGN_4));
	if (pNewGeometryBatch)
	{
		TRndGeometryBatch* pNext = *ppBatch;
		*ppBatch = pNewGeometryBatch;
		pNewGeometryBatch->m_pNext = pNext;
		pNewGeometryBatch->m_pMaterial = pMaterial;
		pNewGeometryBatch->m_rangeStart = rangeStart;
		pNewGeometryBatch->m_pRenderable = pRenderable;
		pNewGeometryBatch->m_pGeometry = pGeometry;
	}





}


void TRndSortingAgent::AddConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry) // STUB: SHH 0x1113f2d0 // The concatenation path still has a smaller frame from an unrecovered inline helper.
{
	const TRndDynamicRenderable* pTransformParent = pRenderable->m_pTransformParent;
	if (pTransformParent != m_concatenationData.m_pTransformParent || m_concatenationData.m_currentVertexBuffer != pGeometry->m_pVtxStreams[0].m_pVertexBuffer)
	{
		AddPreviousBatchToRenderList();
		m_concatenationData.m_pTransformParent = pTransformParent;
		m_concatenationData.m_currentVertexBuffer = pGeometry->m_pVtxStreams[0].m_pVertexBuffer;
	}
	m_concatenationData.AddMaterialAndGeometry(pMaterial, pRenderable, pGeometry);




}


void TRndSortingAgent::ProcessConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry, TRndSceneList* pRenderListTranslucent) // STUB: SHH 0x1113f1a0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{






































}


void TRndSortingAgent::ProcessGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndSortNodeBias, TRndSceneList*, TRndSceneList*, unsigned int) // STUB: SHH 0x1113eb20 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{

















































































































}


void TRndSortingAgent::ProcessIMMMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // STUB: SHH 0x1113a2b0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{


























}


void TRndSortingAgent::ProcessIMMInstanceMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // STUB: SHH 0x1113a660 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{




















}


void TRndSortingAgent::ProcessParticleGroup(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, TRndSMData& camIDMask, TRndSMData& eyeMask, unsigned int sortingHint) // STUB: SHH 0x1113a890 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{










































































}


bool TRndSortingAgent::ProcessMeshLightAndLOD(TRndStaticRenderable* pRenderable, const unsigned int meshFlags, const unsigned int lodBitMask, TRndLight* pCurrentLight, const unsigned int shadowExclusion, const float sunStrength) // STUB: SHH 0x1113acf0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{
	return false;































}


void TRndSortingAgent::ProcessMeshRef(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // STUB: SHH 0x1113adb0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{








































}


void TRndSortingAgent::ProcessMesh(TRndMeshStatic* pMesh, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint, const unsigned int shadowExclusion) // STUB: SHH 0x1113b120 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{








































}


void TRndSortingAgent::ProcessSkinnedModel(TRndModel* pModel, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, const unsigned int shadowExclusion, const float sunStrength, unsigned int sortingHint) // STUB: SHH 0x1113b4c0 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{

































































































































































}













TRndLightBatchMeshAssociation* TRndSortingAgent::GetLightBatch(unsigned __int64 projectorKey, unsigned __int64 perPixelKey) // FUNCTION: SHH 0x1113bdc0
{
	TRndLightBatchMeshAssociation* pBatch = m_pLightBatches->m_pNext;
	while (pBatch)
	{
		if (projectorKey == pBatch->m_projectorKey && perPixelKey == pBatch->m_perPixelKey)
		{
			++pBatch->m_refCounter;
			return pBatch;
		}
		pBatch = pBatch->m_pNext;
	}
	TRndLightBatchMeshAssociation* pNewBatch = static_cast<TRndLightBatchMeshAssociation*>(TRndStackPool::Alloc(sizeof(TRndLightBatchMeshAssociation), RND_MEM_ALIGN_8));
	pNewBatch->m_projectorKey = projectorKey;
	pNewBatch->m_perPixelKey = perPixelKey;
	pNewBatch->m_refCounter = 1;
	pNewBatch->Init();
	AddLightBatch(pNewBatch);
	return pNewBatch;







}


void TRndSortingAgent::InvalidateLightBatches() // FUNCTION: SHH 0x1113beb0
{
	TRndLightBatchMeshAssociation* pBatch = m_pLightBatches;
	while (pBatch)
	{
		pBatch->m_refCounter = 0;
		pBatch = pBatch->m_pNext;
	}


}


void TRndSortingAgent::AssignLightBatch(TRndStaticRenderable* pRenderable) // STUB: SHH 0x1113bef0 // The light cache and batch association path is incomplete.
{











































































}


TRndLight* TRndSortingAgent::CalculateModelLightValidity(TRndDynamicRenderable* pParent, TRndLight* pValidLight, TRndLight* pDefaultCurrentLight, unsigned int lightExclusionFlags, const TRndSMData& zeroMask, float& sunStrength, unsigned int& shadowCasterExclusion) // STUB: SHH 0x1113f5e0 // The light cache and batch association path is incomplete.
{
	return pDefaultCurrentLight;


















































}


void TRndSortingAgent::Execute() // STUB: SHH 0x1113c220 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{






















































































































































































































































































































































































































































































































}

// STUB: SHH 0x1113a280 (no PDB evidence: ??0TTmpBatchStuff@?1??AddPreviousBatchToRenderList@TRndSortingAgent@@AAEXXZ@QAE@PAUTRndGeometryBatch@TRndConcatBatch@@HH@Z) // The original geometry batch, material ordering, or render-list dispatch path is incomplete.

// STUB: SHH 0x1113bda0 (no PDB evidence: ?Init@TBoneSortGroup@?1??ProcessSkinnedModel@TRndSortingAgent@@AAEXPAUTRndModel@@PAUTRndSceneList@@1PAUTRndLight@@ABUTMatrix4@@IMI@Z@QAEXXZ) // The original geometry batch, material ordering, or render-list dispatch path is incomplete.


void TRndLightBatchMeshAssociation::AddRenderable(TRndSceneList* pRenderList, TRndMaterial* pMaterial, TRndRenderable* pRenderable) // FUNCTION: SHH 0x1113f080
{
	TRndRenderableBatchPass* pRenderableList = m_pRenderableList;
	TRndRenderableBatchPass** ppRenderableList = &m_pRenderableList;
	while (pRenderableList)
	{
		if (pRenderableList->m_pRenderList == pRenderList)
		{
			break;
		}
		ppRenderableList = &pRenderableList->m_pNext;
		pRenderableList = pRenderableList->m_pNext;
	}
	if (!pRenderableList)
	{
		pRenderableList = static_cast<TRndRenderableBatchPass*>(TRndStackPool::Alloc(sizeof(TRndRenderableBatchPass), RND_MEM_ALIGN_4));
		pRenderableList->ClearRenderablesList();
		pRenderableList->m_pRenderList = pRenderList;
		pRenderableList->m_pNext = 0;
		*ppRenderableList = pRenderableList;
	}
	TRndMaterialRenderablePair* pPair = static_cast<TRndMaterialRenderablePair*>(TRndStackPool::Alloc(sizeof(TRndMaterialRenderablePair), RND_MEM_ALIGN_4));
	if (pPair)
	{
		pPair->m_pMaterial = pMaterial;
		pPair->m_pRenderable = pRenderable;
		pRenderableList->Add(pPair);
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1113e740 ??_ETRndSortingAgent@@UAEPAXI@Z
// STUB: SHH 0x1113ea10 ??_GTRndConcatenatedGeometry@@UAEPAXI@Z // The compiler-generated function needs its original owning class lifetime path.

// Additional functions owned by this object.
// STUB: SHH 0x1113e820 ??0TRndConcatenatedGeometry@@QAE@PAUTRndRenderable@@PAUTRndGeometry@@@Z // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// STUB: SHH 0x1113ea00 ??3TRndConcatenatedGeometry@@SAXPAX@Z // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// STUB: SHH 0x1113ea30 ??1TRndConcatenatedGeometry@@UAE@XZ // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// STUB: SHH 0x1113f4f0 ?GetNewQueryIndex@TRndDriver@@SAIXZ // The PC query allocator and its driver state have not been recovered.
