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
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "RndLight.h"
static unsigned int s_lightReceiverFlag;
static unsigned int s_activeLightReceiverFlag;

struct TRndConcatenatedGeometry : public TRndGeometry
{
	TRndConcatenatedGeometry(TRndRenderable* pRenderable, TRndGeometry* pGeometry) // FUNCTION: SHH 0x1113e820
	{
		m_pTransformParent = pRenderable->m_pTransformParent;
		m_stateFlags = pRenderable->m_stateFlags;
		m_sortFlags = pRenderable->m_sortFlags;
		m_boneGroupID = pGeometry->m_boneGroupID;
		m_pVtxFormat = pGeometry->m_pVtxFormat;
		m_numVtx = pGeometry->m_numVtx;
		m_pVtxStreams = pGeometry->m_pVtxStreams;
		m_numVtxStreams = 1;
		m_renderRangeStart = pGeometry->m_renderRangeStart;
		m_renderRangeCount = pGeometry->m_renderRangeCount;
		m_useIndex16 = pGeometry->m_useIndex16;
		m_primitiveType = pGeometry->m_primitiveType;
		m_pIndexBuffer = pGeometry->m_pIndexBuffer;
		m_numIndices = pGeometry->m_numIndices;
		unk90 = pGeometry->unk90;
		m_profileNumPolys = pGeometry->m_profileNumPolys;
		m_visualHints[0].SetParent(&pRenderable->m_visualHints[0]);
	}
	virtual ~TRndConcatenatedGeometry() // FUNCTION: SHH 0x1113ea30 // FUNCTION: SHH 0x1113ea10 ??_GTRndConcatenatedGeometry@@UAEPAXI@Z
	{
		m_pVtxFormat = 0;
		m_pVtxStreams = 0;
		m_numVtxStreams = 0;
		m_pIndexBuffer = 0;
		m_visualHints[0].SetParent(0);
	}
	void AppendGeometry(TRndGeometry* pGeometry)
	{
		m_numVtx += pGeometry->m_numVtx;
		m_numIndices += pGeometry->m_numIndices;
		if (unk90 < pGeometry->unk90)
		{
			unk90 = pGeometry->unk90;
		}
		m_profileNumPolys += pGeometry->m_profileNumPolys;
	}
	static void* operator new(unsigned int size)
	{
		return TRndStackPool::Alloc(size, RND_MEM_ALIGN_16);
	}
	static void operator delete(void*) {} // FUNCTION: SHH 0x1113ea00
};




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

















void TRndSortingAgent::AddPreviousBatchToRenderList() // FUNCTION: SHH 0x11139fa0
{
	struct TTmpBatchStuff
	{
		TRndConcatBatch::TRndGeometryBatch* m_pBatch;
		int m_indexMultiplier;
		int m_indexOffset;
		TTmpBatchStuff(TRndConcatBatch::TRndGeometryBatch* pBatch, int indexMultiplier, int indexOffset) // FUNCTION: SHH 0x1113a280
		{
			m_pBatch = pBatch;
			m_indexMultiplier = indexMultiplier;
			m_indexOffset = indexOffset;
		}
	};

	TTmpBatchStuff batchPointers[2] = {
		TTmpBatchStuff(m_concatenationData.m_pTriListGeomBatch, 3, 0),
		TTmpBatchStuff(m_concatenationData.m_pTriStrippedGeomBatch, 1, -2)
	};

	for (unsigned int i = 0; i < 2; ++i)
	{
		TTmpBatchStuff* pBatchStuff = &batchPointers[i];
		TRndConcatBatch::TRndGeometryBatch* pBatch = pBatchStuff->m_pBatch;
		if (pBatch)
		{
			unsigned int prevOffset = 0xffffffff;
			unsigned int lastBase = 0xffffffff;
			TRndSceneLinkManager* pRenderLink = &GetOutputList(7, 0)->m_renderableList;
			TRndConcatenatedGeometry* pConcat = 0;
			TRndMaterial* pFirstMat = pBatch->m_pMaterial;
			pRenderLink->CreateAndAddLink(pFirstMat, RND_SCENELINK_MATERIAL);

			while (pBatch)
			{
				TRndMaterial* pMat = pBatch->m_pMaterial;
				TRndRenderable* pRenderable = pBatch->m_pRenderable;
				TRndGeometry* pGeometry = pBatch->m_pGeometry;
				unsigned int useCmdBuf = pRenderable->m_stateFlags & 0x200;
				unsigned int offset = pGeometry->m_pVtxStreams->m_vertexBufferOffset;

				if (pBatch->m_rangeStart != prevOffset || useCmdBuf || pGeometry->m_boneGroupID != 0xffffffff || offset != lastBase)
				{
					if (pConcat)
					{
						unsigned int numPrims = pConcat->m_numIndices / pBatchStuff->m_indexMultiplier + pBatchStuff->m_indexOffset;
						pConcat->m_renderRangeCount = numPrims;
					}
					if (useCmdBuf || pGeometry->m_boneGroupID != 0xffffffff)
					{
						pRenderLink->CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
					}
					else
					{
						pConcat = new TRndConcatenatedGeometry(pRenderable, pGeometry);
						pRenderLink->CreateAndAddLink(pConcat, RND_SCENELINK_RENDERABLE);
					}
				}
				else
				{
					pConcat->AppendGeometry(pGeometry);
				}

				unsigned int numIndices = (pGeometry->m_renderRangeCount - pBatchStuff->m_indexOffset) * pBatchStuff->m_indexMultiplier;
				lastBase = offset;
				prevOffset = pGeometry->m_renderRangeStart + numIndices;
				pBatch = pBatch->m_pNext;
			}

			if (pConcat)
			{
				unsigned int numPrims = pConcat->m_numIndices / pBatchStuff->m_indexMultiplier + pBatchStuff->m_indexOffset;
				pConcat->m_renderRangeCount = numPrims;
			}
		}
	}

	m_concatenationData.Clean();




















































































































}


inline void TRndConcatBatch::AddMaterialAndGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry) // FUNCTION: SHH 0x1113f360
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


void TRndSortingAgent::AddConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry) // FUNCTION: SHH 0x1113f2d0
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


void TRndSortingAgent::ProcessConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry, TRndSceneList* pRenderListTranslucent) // STUB: SHH 0x1113f1a0 // Body matches retail instructions; retail frame is 0x30 bytes larger (0x34 vs 0x04).
{
	if ((m_executionHintFlags & 0x8000) && !pMaterial->PreProcessVisualHints(pRenderable))
	{
		return;
	}
	if (m_executionHintFlags & 4)
	{
		if (pMaterial->m_shadowmapCastEnable)
		{
			if (!pMaterial->m_shadowmapAlphaTestMode)
			{
				AddConcatenatedGeometry(pMaterial, pRenderable, pGeometry);
			}
			else
			{
				pRenderListTranslucent->m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
				pRenderListTranslucent->m_renderableList.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
			}
		}
	}
	else if (pRenderable->IsZPrePassable())
	{
		if (!pMaterial->m_alphaTestMode)
		{
			AddConcatenatedGeometry(pMaterial, pRenderable, pGeometry);
		}
		else
		{
			m_alphaTestedZPrePassList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
			m_alphaTestedZPrePassList.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
		}
	}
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


bool TRndSortingAgent::ProcessMeshLightAndLOD(TRndStaticRenderable* pRenderable, const unsigned int meshFlags, const unsigned int lodBitMask, TRndLight* pCurrentLight, const unsigned int shadowExclusion, const float sunStrength) // FUNCTION: SHH 0x1113acf0
{
	if ((pRenderable->m_stateFlags & s_activeLightReceiverFlag) && (meshFlags & 0x10) &&
		(!(pCurrentLight->m_flags & 0x80) || (meshFlags & 0x60)) &&
		(!(pCurrentLight->m_flags & 0x80) || !(meshFlags & 0x40)))
	{
		pRenderable->VisualHint_Light(pCurrentLight, m_pCurrentProjectorShaderConstants);
	}
	if (m_pCurrentLight)
	{
		if (m_pCurrentLight->m_technique != 2 || !(meshFlags & 8))
		{
			return false;
		}
		if (shadowExclusion)
		{
			return false;
		}
		if (pRenderable->IsStatic() && !(lodBitMask & 1))
		{
			return false;
		}
	}
	return true;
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


TRndLight* TRndSortingAgent::CalculateModelLightValidity(TRndDynamicRenderable* pParent, TRndLight* pValidLight, TRndLight* pDefaultCurrentLight, unsigned int lightExclusionFlags, const TRndSMData& zeroMask, float& sunStrength, unsigned int& shadowCasterExclusion) // FUNCTION: SHH 0x1113f5e0
{
	const TRndSMData* pLightReceiverExclusionFlags = pParent->GetLightReceiverExclusionFlags();
	const TRndSMData* pShadowCasterExclusionFlags = pParent->GetShadowCasterExclusionFlags();
	sunStrength = 0.0f;
	if (pLightReceiverExclusionFlags)
	{
		if (*pLightReceiverExclusionFlags == zeroMask)
		{
		}
		else
		{
			if (!(*pLightReceiverExclusionFlags & m_lightCameraFlags))
			{
				pDefaultCurrentLight = pValidLight;
				s_activeLightReceiverFlag = s_lightReceiverFlag;
			}
			else
			{
				pDefaultCurrentLight = 0;
				s_activeLightReceiverFlag = 0;
			}
		}
	}
	if (pDefaultCurrentLight)
	{
		const unsigned int stateFlags = pParent->m_stateFlags.m_flags[0].m_sumFlags;
		if (!(stateFlags & s_lightReceiverFlag) || (stateFlags & lightExclusionFlags))
		{
			pDefaultCurrentLight = 0;
		}
		else if (pDefaultCurrentLight->m_flags & RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT)
		{
			TRndVisualHintP_AddLight* pRadianceHint = pParent->GetRadianceHint();
			if (pRadianceHint)
			{
				sunStrength = pRadianceHint->GetSunStrength();
			}
		}
	}
	if (pShadowCasterExclusionFlags)
	{
		shadowCasterExclusion = *pShadowCasterExclusionFlags & m_lightCameraFlags;
	}
	return pDefaultCurrentLight;
}
















void TRndSortingAgent::Execute() // STUB: SHH 0x1113c220 // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
{






















































































































































































































































































































































































































































































































}

// FUNCTION: SHH 0x1113a280 (no PDB evidence: ??0TTmpBatchStuff@?1??AddPreviousBatchToRenderList@TRndSortingAgent@@AAEXXZ@QAE@PAUTRndGeometryBatch@TRndConcatBatch@@HH@Z) // The original geometry batch, material ordering, or render-list dispatch path is incomplete.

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
// FUNCTION: SHH 0x1113ea10 ??_GTRndConcatenatedGeometry@@UAEPAXI@Z // The compiler-generated function needs its original owning class lifetime path.

// Additional functions owned by this object.
// FUNCTION: SHH 0x1113e820 ??0TRndConcatenatedGeometry@@QAE@PAUTRndRenderable@@PAUTRndGeometry@@@Z // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// FUNCTION: SHH 0x1113ea00 ??3TRndConcatenatedGeometry@@SAXPAX@Z // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// FUNCTION: SHH 0x1113ea30 ??1TRndConcatenatedGeometry@@UAE@XZ // The original geometry batch, material ordering, or render-list dispatch path is incomplete.
// STUB: SHH 0x1113f4f0 ?GetNewQueryIndex@TRndDriver@@SAIXZ // The PC query allocator and its driver state have not been recovered.
