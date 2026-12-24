#include "RenderAPI.h"
#include "RndSortingAgent.h"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "Material/RndMaterial.h"
#include <d3d9.h>
#include "../../../Standard/StdMem_Track.h"
#include <new>
// include: c:\slayer\pc\slayer\engine\egraphics
struct TRndSortNode
{
	TRndRenderable* m_pRenderable;
};
// path: Slayer\Engine\eGraphics\scene\RndSortingAgent.cpp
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


unsigned int TRndSortingAgent::s_maxSortingNodes = 0; // GLOBAL: SHH 0x11e57c8c

static TRndDepthNode* s_pNode = 0; // GLOBAL: SHH 0x11e57c90

static TRndSortNode* s_pFadeNode = 0; // GLOBAL: SHH 0x11e57c94

static unsigned int s_numFadeNodes = 0; // GLOBAL: SHH 0x11e57c98

static unsigned int s_refCounter = 0; // GLOBAL: SHH 0x11e57c9c
static TRndSortBand** s_ppNode = 0; // GLOBAL: SHH 0x11e57ca0
static TRndSortBand* s_sortingBands = 0; // GLOBAL: SHH 0x11e57ca4
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "Scene/rndLight.h"
#include "../system/RndCameraState.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdTimer.h"
static unsigned char s_sortingGroupBias[RND_MATERIAL_SORTGROUP_NUMTYPES]; // GLOBAL: SHH 0x11e57864
static TRndSortBand* s_sortingGroupBand[RND_MATERIAL_SORTGROUP_MAXNUMTYPES + 1]; // GLOBAL: SHH 0x11e57888
struct TRndSortNodeShader
{
	TRndSortNodeCategorized* m_pNode;
	TRndSortNodeCategorized** m_ppNode;
	TRndSortNodeShader() { Clear(); } void Clear() { m_pNode = 0; m_ppNode = &m_pNode; }
};
static TRndSortNodeShader s_shaderGroups[RND_MATERIAL_NUMTYPES]; // GLOBAL: SHH 0x11e57cc0
struct TRndSortingGroupMask
{
	unsigned int m_mask[8];
	TRndSortingGroupMask() { Clear(); } void Clear()
	{
		for (unsigned int j = 0; j < sizeof(m_mask) / sizeof(m_mask[0]); ++j)
			m_mask[j] = 0;
	}
	unsigned int TestBit(unsigned char bit) const
	{
		int index = bit >> 5;
		int shift = bit - index * 32;
		return m_mask[index] & (1u << shift);
	}
	void SetBit(unsigned char bit)
	{
		int index = bit >> 5;
		int shift = bit - index * 32;
		m_mask[index] |= 1u << shift;
	}
};
static TRndSortingGroupMask s_sortGroupMask; // GLOBAL: SHH 0x11e57de8
// Starts the band empty; a band with a higher bias is drawn earlier.
inline void TRndSortBand::Init(unsigned int bias)
{
	m_bias = bias;
	m_pNodes = 0;
	m_ppNodes = &m_pNodes;
}
inline TRndSortNodeBias::TRndSortNodeBias(float val)
{
	value = val * 8.0;
	value += 8388608.0;
	data -= 0x4a800000;
}
inline void TRndSortNodeBias::operator+=(unsigned char group)
{
	data += static_cast<unsigned int>(group) << 24;
}

static unsigned int s_lightingFlags; // GLOBAL: SHH 0x11e57c88
// Geometry pieces of one model with consecutive index ranges, drawn in one call in a depth or shadow pass.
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


static TRndSMData s_globalVisibility; // GLOBAL: SHH 0x11e57cb0
// Starts an empty group for one material; its list link comes from the frame's stack memory.
inline void TRndSortNodeCategorized::Init(TRndMaterial* pMaterial) // FUNCTION: SHH 0x1113e780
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

static TRndSortBand* s_pCurrentSortBand = 0; // GLOBAL: SHH 0x11e57ca8
static unsigned int s_defaultLightingFlags; // GLOBAL: SHH 0x11e57860
static TRndDepthNode* s_pCurrentDepthNode = 0; // GLOBAL: SHH 0x11e57cac
TRndSortingAgent::TRndSortingAgent() // FUNCTION: SHH 0x111393f0
{
	InitLists(RND_SORTINPUTLIST_MAX, RND_SORTLIST_MAX, RND_NUM_RENDERPASSES);
	m_exclusionFlags = 0;
	m_lightCameraFlags = 0;
	m_pCurrentLight = 0;
	if (!s_refCounter)
	{
		ASSERTMSG(s_maxSortingNodes > 0, "Number of sorting nodes not set!");
		s_ppNode = new TRndSortBand*[s_maxSortingNodes];
		s_sortingBands = new TRndSortBand[s_maxSortingNodes];
		s_pNode = new TRndDepthNode[s_maxSortingNodes];
		s_pFadeNode = new TRndSortNode[s_maxSortingNodes];
		s_numFadeNodes = 0;
		s_lightingFlags = 0;
		s_defaultLightingFlags = 0;
		for (unsigned int i = 0; i < RND_MATERIAL_NUMTYPES; ++i)
			s_shaderGroups[i].Clear();

		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT0] = 255;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT1] = 254;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT2] = 253;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT3] = 252;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT4] = 251;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT5] = 250;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT6] = 249;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT7] = 248;

		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT] = 248;

		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL0] = 200;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL1] = 199;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL2] = 198;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL3] = 197;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL4] = 196;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL5] = 195;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL6] = 194;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DECAL7] = 193;

		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_DEFAULT] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR0] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR1] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR2] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR3] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR4] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR5] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR6] = 128;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_HAIR7] = 128;

		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY0] = 127;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY1] = 126;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY2] = 125;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY3] = 124;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY4] = 123;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY5] = 122;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY6] = 121;
		s_sortingGroupBias[RND_MATERIAL_SORTGROUP_OVERLAY7] = 120;
	}
	++s_refCounter;
}




































































































// The last agent frees the sorting buffers that all agents share.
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

// Lists the translucent objects: back to front in a color pass, where fading ones are lost; skips light passes.
void TRndSortingAgent::SortTransparencies() // FUNCTION: SHH 0x11139840
{
	if (!m_pCurrentLight)
	{
		if (m_executionHintFlags & RND_EXEC_COLOR)
		{
			TRndSortBand* pNode = s_sortingBands;
			unsigned int numLinks = s_pCurrentSortBand - s_sortingBands;
			unsigned int numAdded = 0;
			while (numLinks--)
			{
				if (numAdded)
				{
					unsigned int value = pNode->m_bias;
					int insertIndex = -1;
					int lowerIndex = 0;
					int upperIndex = numAdded - 1;
					unsigned int lowerVal = s_ppNode[0]->m_bias;
					unsigned int upperVal = s_ppNode[upperIndex]->m_bias;
					if (lowerVal == value)
						insertIndex = 0;
					else if (upperVal == value)
						insertIndex = upperIndex;

					if (insertIndex == -1 && upperVal < value && value < lowerVal)
					{
						while (upperIndex > lowerIndex + 1)
						{
							int middleIndex = (upperIndex + lowerIndex) >> 1;
							unsigned int middleVal = s_ppNode[middleIndex]->m_bias;
							if (middleVal == value)
							{
								insertIndex = middleIndex;
								break;
							}
							else if (middleVal < value)
								upperIndex = middleIndex;
							else
								lowerIndex = middleIndex;
						}

						if (insertIndex == -1)
						{
							lowerVal = s_ppNode[lowerIndex]->m_bias;
							upperVal = s_ppNode[upperIndex]->m_bias;
							if (lowerVal == value)
								insertIndex = lowerIndex;
							else if (upperVal == value)
								insertIndex = upperIndex;
						}
					}

					if (insertIndex == -1)
					{
						if (value > lowerVal)
							insertIndex = lowerIndex;
						else if (value > upperVal)
							insertIndex = upperIndex;
						else
							insertIndex = upperIndex + 1;
					}

					TRndSortBand** ppNode = &s_ppNode[numAdded];
					TRndSortBand** ppInsertNode = &s_ppNode[insertIndex];
					while (ppNode > ppInsertNode)
					{
						TRndSortBand** ppNodeNext = ppNode - 1;
						*ppNode = *ppNodeNext;
						ppNode = ppNodeNext;
					}
					*ppInsertNode = pNode;
				}
				else
					s_ppNode[0] = pNode;

				++pNode;
				++numAdded;
			}

			TRndSortBand** ppNode = s_ppNode;
			TRndLightBatch* pLastLightBatch = 0;
			TRndMaterial* pLastMaterial = 0;
			TRndSceneList* pLastRenderList = 0;
			while (numAdded--)
			{
				TRndSortBand* pNode = *ppNode;
				TRndDepthNode* pRenderable = pNode->m_pNodes;
				while (pRenderable)
				{
					TRndSceneList* pRenderList = pRenderable->m_pRenderList;
					TRndLightBatch* pLightBatch = pRenderable->m_pCurrentLightBatch;
					TRndMaterial* pMaterial = pRenderable->m_pMaterial;
					if (pRenderList != pLastRenderList)
					{
						pLastRenderList = pRenderList;
						pLastLightBatch = 0;
						pLastMaterial = 0;
					}
					if (pLightBatch && pLightBatch != pLastLightBatch)
					{
						pLastLightBatch = pLightBatch;
						pRenderList->m_renderableList.CreateAndAddLink(pLightBatch, RND_SCENELINK_LIGHT_BATCH);
					}
					if (pMaterial != pLastMaterial)
					{
						pLastMaterial = pMaterial;
						pRenderList->m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
					}
					pRenderList->AddRenderable(pRenderable->m_pRenderable, 1);
					pRenderable = pRenderable->m_pNext;
				}
				++ppNode;
			}
		}
		else
		{
			TRndDepthNode* pTransNode = s_pNode;
			TRndLightBatch* pLastLightBatch = 0;
			TRndMaterial* pLastMaterial = 0;
			TRndSceneList* pLastRenderList = 0;
			while (pTransNode < s_pCurrentDepthNode)
			{
				TRndSceneList* pRenderList = pTransNode->m_pRenderList;
				TRndLightBatch* pLightBatch = pTransNode->m_pCurrentLightBatch;
				TRndMaterial* pMaterial = pTransNode->m_pMaterial;
				if (pRenderList != pLastRenderList)
				{
					pLastRenderList = pRenderList;
					pLastLightBatch = 0;
					pLastMaterial = 0;
				}
				if (pLightBatch && pLightBatch != pLastLightBatch)
				{
					pLastLightBatch = pLightBatch;
					pRenderList->m_renderableList.CreateAndAddLink(pLightBatch, RND_SCENELINK_LIGHT_BATCH);
				}
				if (pMaterial != pLastMaterial)
				{
					pLastMaterial = pMaterial;
					pRenderList->m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
				}
				pRenderList->AddRenderable(pTransNode->m_pRenderable, 1);
				++pTransNode;
			}
		}
	}







































}

// Moves each light batch's opaque objects to the render lists, grouped by material if hint flag 8 is set.
void TRndSortingAgent::SortOpaques() // FUNCTION: SHH 0x11139c20
{
	if (m_executionHintFlags & 8)
	{
		TRndLightBatchMeshAssociation* pLightBatch = m_pLightBatches;
		while (pLightBatch)
		{
			TRndLightBatchMeshAssociation::TRndRenderableBatchPass* pRenderableList = pLightBatch->m_pRenderableList;
			while (pRenderableList)
			{
				TRndSceneList* pRenderList = pRenderableList->m_pRenderList;
				TRndLightBatchMeshAssociation::TRndMaterialRenderablePair* pMatRendPair = pRenderableList->m_pRenderables;
				if (pMatRendPair)
				{
					pRenderList->m_renderableList.CreateAndAddLink(pLightBatch, RND_SCENELINK_LIGHT_BATCH);
					while (pMatRendPair)
					{
						TRndMaterial* pMaterial = pMatRendPair->m_pMaterial;
						TRndRenderable* pRenderable = pMatRendPair->m_pRenderable;
						TRndSortNodeCategorized* pSortGroup = pMaterial->m_pSortNode;
						if (!pSortGroup)
						{
							TRndSortNodeShader& shaderGroup = s_shaderGroups[pMaterial->m_type];
							pMaterial->m_pSortNode = static_cast<TRndSortNodeCategorized*>(TRndStackPool::Alloc(sizeof(TRndSortNodeCategorized), RND_MEM_ALIGN_16));
							pSortGroup = pMaterial->m_pSortNode;
							pSortGroup->Init(pMaterial);
							*shaderGroup.m_ppNode = pSortGroup;
							shaderGroup.m_ppNode = &pSortGroup->m_pNext;
						}
						TRndSceneLink* pRenderableNode = static_cast<TRndSceneLink*>(TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16));
						pRenderableNode->m_pData = pRenderable;
						pRenderableNode->m_pNext = 0;
						pRenderableNode->m_type = RND_SCENELINK_RENDERABLE;
						pSortGroup->m_sortGroups[pRenderable->m_sortFlags[0] & 3].AddLink(pRenderableNode);
						pMatRendPair = pMatRendPair->m_pNext;
					}

					TRndSortNodeShader* pShaderGroup = s_shaderGroups;
					unsigned int numShaderGroups = RND_MATERIAL_NUMTYPES;
					TRndSceneLinkManager& renderLink = pRenderList->m_renderableList;
					while (numShaderGroups--)
					{
						TRndSortNodeCategorized* pGrouped = pShaderGroup->m_pNode;
						while (pGrouped)
						{
							TRndSceneLinkManager* pGroup = pGrouped->m_sortGroups;
							TRndMaterial* pMaterial = static_cast<TRndMaterial*>(pGrouped->m_pMaterial->m_pData);
							unsigned int cnt = RND_NUM_RENDERPASSES;
							pMaterial->m_pSortNode = 0;
							renderLink.AddLink(pGrouped->m_pMaterial);
							while (cnt--)
							{
								renderLink.AppendList(*pGroup);
								++pGroup;
							}
							pGrouped = pGrouped->m_pNext;
						}
						pShaderGroup->Clear();
						++pShaderGroup;
					}
				}
				pRenderableList->ClearRenderablesList();
				pRenderableList = pRenderableList->m_pNext;
			}
			pLightBatch = pLightBatch->m_pNext;
		}
	}
	else
	{
		TRndLightBatchMeshAssociation* pLightBatch = m_pLightBatches;
		while (pLightBatch)
		{
			TRndLightBatchMeshAssociation::TRndRenderableBatchPass* pRenderableList = pLightBatch->m_pRenderableList;
			while (pRenderableList)
			{
				TRndSceneList* pRenderList = pRenderableList->m_pRenderList;
				TRndLightBatchMeshAssociation::TRndMaterialRenderablePair* pMatRendPair = pRenderableList->m_pRenderables;
				TRndMaterial* pLastMaterial = 0;
				if (pMatRendPair)
					pRenderList->m_renderableList.CreateAndAddLink(pLightBatch, RND_SCENELINK_LIGHT_BATCH);
				while (pMatRendPair)
				{
					TRndMaterial* pMaterial = pMatRendPair->m_pMaterial;
					if (pMaterial != pLastMaterial)
					{
						pLastMaterial = pMaterial;
						pRenderList->m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
					}
					pRenderList->AddRenderable(pMatRendPair->m_pRenderable, 1);
					pMatRendPair = pMatRendPair->m_pNext;
				}
				pRenderableList->ClearRenderablesList();
				pRenderableList = pRenderableList->m_pNext;
			}
			pLightBatch = pLightBatch->m_pNext;
		}
	}












































}














// Turns the collected pieces of geometry into draw entries for the depth pre-pass or shadow map. Pieces with
// the same vertex offset whose index ranges follow each other are merged into one draw call; skinned pieces,
// and pieces with state flag 0x200, always stay separate.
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

// Adds a piece to the triangle list or triangle strip batch, ordered by where its index range starts.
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

// Adds a piece to the current batch, which is closed first if the model or the vertex buffer changes.
inline void TRndSortingAgent::AddConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry) // FUNCTION: SHH 0x1113f2d0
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

// Adds a piece to the depth or shadow pass: merged if its material is opaque, separately if alpha-tested.
inline void TRndSortingAgent::ProcessConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry, TRndSceneList* pRenderListTranslucent) // FUNCTION: SHH 0x1113f1a0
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
inline void TRndSortingAgent::AddGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndSceneList* pRenderList, unsigned int sortingHint)
{
	if (m_pCurrentLightBatch)
		m_pCurrentLightBatch->AddRenderable(pRenderList, pMaterial, pRenderable);
	else
	{
		pRenderList->AddMaterial(pMaterial); pRenderList->AddRenderable(pRenderable, 1);
	}
}
inline void TRndSortingAgent::ProcessGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndSortNodeBias depth, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, unsigned int sortingHint) // FUNCTION: SHH 0x1113eb20
{
	if (!pMaterial->PreProcessVisualHints(pRenderable))
		return;

	if (sortingHint & 4)
	{
		if (pMaterial->m_shadowmapCastEnable)
		{
			if (!pMaterial->m_shadowmapAlphaTestMode)
			{
				AddGeometry(pMaterial, pRenderable, pRenderListOpaque, sortingHint);
			}






			else
			{
				pRenderListTranslucent->m_renderableList.CreateAndAddLink(pMaterial, RND_SCENELINK_MATERIAL);
				pRenderListTranslucent->AddRenderable(pRenderable, 1);
			}
		}
		return;
	}

	if (pRenderable->IsOpaque())
	{
		if (!(sortingHint & 0x80))
			AddGeometry(pMaterial, pRenderable, pRenderListOpaque, sortingHint);








		return;
	}

	if (!(sortingHint & 0x100))
	{
		if (sortingHint & 2)
		{
			unsigned char currentSortingGroup = s_sortingGroupBias[pMaterial->m_sortingGroup];
			bool bNeedsNode = true;
			TRndSortBand* pBand;
			if (!s_sortGroupMask.TestBit(currentSortingGroup))
			{
				s_sortGroupMask.SetBit(currentSortingGroup);
				if (static_cast<unsigned int>(s_pCurrentSortBand - s_sortingBands) < s_maxSortingNodes)
				{
					depth += currentSortingGroup;
					pBand = s_pCurrentSortBand;
					pBand->Init(depth.data);
					++s_pCurrentSortBand;
					s_sortingGroupBand[currentSortingGroup] = pBand;
				}
				else
				{
					bNeedsNode = false;
					static bool bWarnedOnce = false;
					if (!bWarnedOnce)
					{
						bWarnedOnce = true;
						TErrorString message("Too many transparency bands!");
						++g_numEngineWarnings;
						IStandard->base.pWarning(WARNING_MiscArt, message.GetBuffer());
					}
				}
			}
			else
			{ pBand = s_sortingGroupBand[currentSortingGroup]; }

			if (bNeedsNode && static_cast<unsigned int>(s_pCurrentDepthNode - s_pNode) < s_maxSortingNodes)
			{
				*pBand->m_ppNodes = s_pCurrentDepthNode;
				pBand->m_ppNodes = &s_pCurrentDepthNode->m_pNext;
				s_pCurrentDepthNode->m_pCurrentLightBatch = m_pCurrentLightBatch;
				s_pCurrentDepthNode->m_pMaterial = pMaterial;
				s_pCurrentDepthNode->m_pRenderable = pRenderable;
				s_pCurrentDepthNode->m_pRenderList = pRenderListTranslucent;
				s_pCurrentDepthNode->m_pNext = 0;
				++s_pCurrentDepthNode;
			}
			else
			{
				static bool bWarnedOnce = false;
				if (!bWarnedOnce)
				{
					bWarnedOnce = true;
					TErrorString message("Too many transparencies. We've run out of sorting nodes!");
					++g_numEngineWarnings;
					IStandard->base.pWarning(WARNING_MiscArt, message.GetBuffer());
				}
			}
		}
		else if (static_cast<unsigned int>(s_pCurrentDepthNode - s_pNode) < s_maxSortingNodes)
		{
			s_pCurrentDepthNode->m_pCurrentLightBatch = m_pCurrentLightBatch;
			s_pCurrentDepthNode->m_pMaterial = pMaterial;
			s_pCurrentDepthNode->m_pRenderable = pRenderable;
			s_pCurrentDepthNode->m_pRenderList = pRenderListTranslucent;
			s_pCurrentDepthNode->m_pNext = 0;
			++s_pCurrentDepthNode;
		}
	}
}
#include "Geometry/RndImm.h"
// Sorts a mesh that was built at run time into the render lists, and lights it if it receives light.
void TRndSortingAgent::ProcessIMMMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // FUNCTION: SHH 0x1113a2b0
{
	TRndImmGeometry* pGeometry = static_cast<TRndImmGeometry*>(pRenderable);
	TRndMaterial* pMaterial = &*pGeometry->GetMaterial();
	TBoundSphere meshBound;
	if ((pRenderable->m_stateFlags & s_lightingFlags) && pGeometry->IsLightReceiver())
	{
		pRenderable->VisualHint_Light(pCurrentLight, m_pCurrentProjectorShaderConstants);
	}
	pGeometry->GetBoundSphere(meshBound);
	const TMatrix4* pWorldMtx = pGeometry->GetWorldMtx();
	if (pWorldMtx)
	{
		meshBound.m_center = *pWorldMtx * TVector(meshBound.m_center);
	}
	TVector centrePos = camMtx * TVector(meshBound.m_center);
	TRndSortNodeBias depth(centrePos.z - meshBound.m_radius);
	s_sortGroupMask.Clear();
	ProcessGeometry(pMaterial, pRenderable, depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);









}

// Sorts an instance of a run-time mesh into the render lists; only per-pixel lights are applied to it.
void TRndSortingAgent::ProcessIMMInstanceMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // FUNCTION: SHH 0x1113a660
{
	TRndInstancedImmGeometry* pInstance = static_cast<TRndInstancedImmGeometry*>(pRenderable);
	TRndImmGeometry* pGeometry = pInstance->m_pTemplateGeometry;
	TRndMaterial* pMaterial = &*pGeometry->GetMaterial();
	TBoundSphere meshBound;
	if ((pGeometry->m_stateFlags & s_lightingFlags) && pGeometry->IsLightReceiver() && pCurrentLight && pCurrentLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL) pRenderable->VisualHint_Light(pCurrentLight, 0);
	pInstance->GetBoundSphere(meshBound);
	TVector centrePos = camMtx * TVector(meshBound.m_center);
	TRndSortNodeBias depth(centrePos.z - meshBound.m_radius);
	s_sortGroupMask.Clear();
	ProcessGeometry(pMaterial, pInstance, depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
}
#include "../Geometry/RndParticleGeom.h"
#include "StdDynArray.hpp"
void TRndSortingAgent::ProcessParticleGroup(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, TRndSMData& camIDMask, TRndSMData& eyeMask, unsigned int sortingHint) // FUNCTION: SHH 0x1113a890
{
	TRndParticleGroup* pParticleGroup = static_cast<TRndParticleGroup*>(pRenderable);
	const unsigned int numParticleInstances = pParticleGroup->GetNumParticles();
	if (!numParticleInstances)
		return;

	TRndLight* pImmLight;
	if (pCurrentLight && (pCurrentLight->m_flags & RND_LIGHT_FLAG_AFFECTS_PARTICLES))
	{
		pImmLight = pCurrentLight;
		if (pCurrentLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
		{
			float sunStrength = 0.0f;
			m_pCurrentProjectorShaderConstants = static_cast<TRndProjectorLight*>(pCurrentLight)->GetShaderConstants(false, sunStrength);
		}
	}
	else
		pImmLight = 0;

	TBoundSphere meshBound;
	pRenderable->GetBoundSphere(meshBound);
	TVector centrePos = camMtx * TVector(meshBound.m_center);
	TArray<TRndParticleGeom*>& particleList = pParticleGroup->m_particle[0];
	s_sortGroupMask.Clear();
	for (unsigned int i = 0; i < numParticleInstances; ++i)
	{
		TRndParticleGeom* pImmBatch = particleList.At(i);
		TRndSMData visFlags = pImmBatch->GetSceneManagementFlags();
		TRndSortNodeBias depth(centrePos.z - meshBound.m_radius - pImmBatch->m_sortBias);
		visFlags |= s_globalVisibility;
		if (visFlags & camIDMask)
		{
			TRndMaterial* pParticleMaterial = &*pImmBatch->GetMaterial();
			if (pImmBatch->IsLightReceiver())
			{
				if (pImmLight)
				{
					if (visFlags & eyeMask)
						pImmBatch->VisualHint_Light(pImmLight, m_pCurrentProjectorShaderConstants);
				}
				else if (sortingHint & 0x200000)
					AssignLightBatch(pImmBatch);
			}
			else if (sortingHint & 0x200000)
				m_pCurrentLightBatch = m_pLightBatchNoLights;

			unsigned char currentSortingGroup = pParticleMaterial->m_sortingGroup;
			pParticleMaterial->m_sortingGroup = pImmBatch->m_sortingGroup;
			ProcessGeometry(&*pImmBatch->GetMaterial(), pImmBatch, depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
			pParticleMaterial->m_sortingGroup = currentSortingGroup;
		}
	}
}

// Lights the mesh if it can; returns false in a light pass if the mesh must not go into the shadow map.
bool TRndSortingAgent::ProcessMeshLightAndLOD(TRndStaticRenderable* pRenderable, const unsigned int meshFlags, const unsigned int lodBitMask, TRndLight* pCurrentLight, const unsigned int shadowExclusion, const float sunStrength) // FUNCTION: SHH 0x1113acf0
{
	if ((pRenderable->m_stateFlags & s_lightingFlags) && (meshFlags & 0x10) &&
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

// Sorts a copy of a shared template mesh into the render lists, if the template is valid for the camera.
void TRndSortingAgent::ProcessMeshRef(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint) // FUNCTION: SHH 0x1113adb0
{
	TRndMeshRef* pRefMesh = static_cast<TRndMeshRef*>(pRenderable);
	const TRndMesh* pMesh = pRefMesh->m_pTemplate;
	if (pMesh && pMesh->IsMeshValidForCamera(TRndCameraState::GetCurrentBase()) &&
		ProcessMeshLightAndLOD(pRenderable, pMesh->m_flags, -1, pCurrentLight, 0, 1.0f))
	{
		TBoundSphere meshBound;
		pRenderable->GetBoundSphere(meshBound);
		s_sortGroupMask.Clear();
		const TVectorP& centre = meshBound.m_center;
		const float bias = meshBound.m_radius - pMesh->m_sortBias;
		TVector centrePos = camMtx * TVector(centre);
		TRndSortNodeBias depth(centrePos.z - bias);
		const unsigned int numGeometries = pMesh->GetNumGeometries();
		if (!(sortingHint & 0x8004))
		{
			for (unsigned int j = 0; j < numGeometries; ++j)
			{
				TRndGeometryRef* pGeometryRef = &pRefMesh->m_pGeometries[static_cast<unsigned short>(j)];
				ProcessGeometry(&*pMesh->GetMaterial(static_cast<unsigned short>(j)), pGeometryRef, depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
			}
		}
		if (sortingHint & 0x100004)
		{
			for (unsigned int j = 0; j < numGeometries; ++j)
			{
				TRndGeometryRef* pGeometryRef = &pRefMesh->m_pGeometries[static_cast<unsigned short>(j)];
				ProcessConcatenatedGeometry(&*pMesh->GetMaterial(static_cast<unsigned short>(j)), pGeometryRef, pGeometryRef->m_pTemplate, pRenderListTranslucent);
			}
		}
	}


}

// Sorts every part of a mesh into the render lists, the depth pass, or both, as the hint flags ask.
void TRndSortingAgent::ProcessMesh(TRndMeshStatic* pMesh, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint, const unsigned int shadowExclusion) // FUNCTION: SHH 0x1113b120
{
	bool bVisible = pMesh->IsStatic() ? pMesh->IsValidForCurrentCamera(TRndCameraState::GetCurrentBase()) : 1;
	if (bVisible && ProcessMeshLightAndLOD(pMesh, pMesh->m_flags, pMesh->m_lodBitField, pCurrentLight, shadowExclusion, 1.0f))
	{
		s_sortGroupMask.Clear();
		const unsigned int numGeometries = pMesh->GetNumGeometries();
		if (!(sortingHint & 0x8004))
		{
			TBoundSphere meshBound;
			pMesh->GetBoundSphere(meshBound);
			const TVectorP& centre = meshBound.m_center;
			const float bias = meshBound.m_radius - pMesh->m_sortBias;
			TVector centrePos = camMtx * TVector(centre);
			TRndSortNodeBias depth(centrePos.z - bias);
			for (unsigned int j = 0; j < numGeometries; ++j)
			{
				ProcessGeometry(&*pMesh->GetMaterial(static_cast<unsigned short>(j)), pMesh->GetGeometry(static_cast<unsigned short>(j)), depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
			}
		}
		if (sortingHint & 0x100004)
		{
			for (unsigned int j = 0; j < numGeometries; ++j)
			{
				TRndGeometry* pGeometry = pMesh->GetGeometry(static_cast<unsigned short>(j));
				ProcessConcatenatedGeometry(&*pMesh->GetMaterial(static_cast<unsigned short>(j)), pGeometry, pGeometry, pRenderListTranslucent);
			}
		}
	}


}
#include "Geometry/rndModel.h"
#include "System/RndMemory.h"
void TRndSortingAgent::ProcessSkinnedModel(TRndModel* pModel, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, const unsigned int shadowExclusion, const float sunStrength, unsigned int sortingHint) // FUNCTION: SHH 0x1113b4c0
{
	struct TBoneSortGroup
	{
		struct TMeshGeomIdx
		{
			unsigned short m_meshIndex;
			unsigned short m_geomIndex;
			TRndSortNodeBias m_depth;
			TMeshGeomIdx* m_pNext;
		};

		TMeshGeomIdx* m_pNodes;
		TMeshGeomIdx** m_ppNodes;
		// Starts with no geometry in the bone group.
		void Init() // FUNCTION: SHH 0x1113bda0
		{
			m_pNodes = 0;
			m_ppNodes = &m_pNodes;
		}
	};

	const unsigned int numBoneGroups = pModel->GetBoneData()->m_numBoneGroups;
	const unsigned int numSortGroups = numBoneGroups + 1;
	TBoneSortGroup* pSortGroup = static_cast<TBoneSortGroup*>(TRndStackPool::Alloc(numSortGroups * sizeof(TBoneSortGroup), RND_MEM_ALIGN_16));
	for (unsigned int i = 0; i < numSortGroups; ++i)
		pSortGroup[i].Init();

	TRndSMData camIDMask(0);
	TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
	camIDMask.SetBit(pCamera->GetID());
	const unsigned int numMeshes = pModel->GetNumMeshes();
	for (unsigned int i = 0; i < numMeshes; ++i)
	{
		TRndMeshStatic* pMesh = pModel->GetMesh(static_cast<unsigned short>(i));
		if ((pMesh->GetSceneManagementFlags() & camIDMask) && pMesh->IsValidForCurrentCamera(pCamera) &&
			ProcessMeshLightAndLOD(pMesh, pMesh->m_flags, pMesh->m_lodBitField, pCurrentLight, shadowExclusion, sunStrength))
		{
			TBoundSphere meshBound;
			pMesh->GetBoundSphere(meshBound);
			s_sortGroupMask.Clear();

			const TVectorP& centre = meshBound.m_center;
			const float bias = meshBound.m_radius - pMesh->m_sortBias;
			TVector centrePos = camMtx * TVector(centre);
			TRndSortNodeBias depth(centrePos.z - bias);

			const unsigned int numGeometries = pMesh->GetNumGeometries();
			for (unsigned int j = 0; j < numGeometries; ++j)
			{
				TRndGeometry* pGeometry = pMesh->GetGeometry(static_cast<unsigned short>(j));
				TBoneSortGroup::TMeshGeomIdx* pNode = static_cast<TBoneSortGroup::TMeshGeomIdx*>(TRndStackPool::Alloc(sizeof(TBoneSortGroup::TMeshGeomIdx), RND_MEM_ALIGN_16));
				pNode->m_meshIndex = static_cast<unsigned short>(i);
				pNode->m_geomIndex = static_cast<unsigned short>(j);
				pNode->m_depth = depth;
				pNode->m_pNext = 0;

				unsigned int boneGroupID = pGeometry->GetBoneGroupID();
				TBoneSortGroup* pGroup;
				if (boneGroupID != static_cast<unsigned int>(-1))
					pGroup = &pSortGroup[boneGroupID];
				else
					pGroup = &pSortGroup[numBoneGroups];
				*pGroup->m_ppNodes = pNode;
				pGroup->m_ppNodes = &pNode->m_pNext;
			}
		}

	}

	if (!(m_executionHintFlags & 0x8004))
	{
		const unsigned int materialSortHint = sortingHint & 8;
		sortingHint &= ~8u;
		unsigned int i;
		for (i = 0; i < numBoneGroups; ++i)
		{
			TBoneSortGroup::TMeshGeomIdx* pNode = pSortGroup[i].m_pNodes;
			while (pNode)
			{
				const unsigned short geomIndex = pNode->m_geomIndex;
				TRndMeshStatic* pMesh = pModel->GetMesh(pNode->m_meshIndex);
				ProcessGeometry(&*pMesh->GetMaterial(geomIndex), pMesh->GetGeometry(geomIndex), pNode->m_depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
				pNode = pNode->m_pNext;
			}
		}
		sortingHint |= materialSortHint;

		TBoneSortGroup::TMeshGeomIdx* pNode = pSortGroup[i].m_pNodes;
		while (pNode)
		{
			const unsigned short geomIndex = pNode->m_geomIndex;
			TRndMeshStatic* pMesh = pModel->GetMesh(pNode->m_meshIndex);
			ProcessGeometry(&*pMesh->GetMaterial(geomIndex), pMesh->GetGeometry(geomIndex), pNode->m_depth, pRenderListOpaque, pRenderListTranslucent, sortingHint);
			pNode = pNode->m_pNext;
		}
	}

	if (m_executionHintFlags & 0x100004)
	{
		unsigned int i;
		for (i = 0; i < numBoneGroups; ++i)
		{
			TBoneSortGroup::TMeshGeomIdx* pNode = pSortGroup[i].m_pNodes;
			while (pNode)
			{
				const unsigned short geomIndex = pNode->m_geomIndex;
				TRndMeshStatic* pMesh = pModel->GetMesh(pNode->m_meshIndex);
				ProcessConcatenatedGeometry(&*pMesh->GetMaterial(geomIndex), pMesh->GetGeometry(geomIndex), pMesh->GetGeometry(geomIndex), pRenderListTranslucent);
				pNode = pNode->m_pNext;
			}
		}

		TBoneSortGroup::TMeshGeomIdx* pNode = pSortGroup[i].m_pNodes;
		while (pNode)
		{
			const unsigned short geomIndex = pNode->m_geomIndex;
			TRndMeshStatic* pMesh = pModel->GetMesh(pNode->m_meshIndex);
			ProcessConcatenatedGeometry(&*pMesh->GetMaterial(geomIndex), pMesh->GetGeometry(geomIndex), pMesh->GetGeometry(geomIndex), pRenderListTranslucent);
			pNode = pNode->m_pNext;
		}
	}


}

// Finds the batch for this set of lights, or adds a new one, and counts the use.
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


	AddLightBatch(pNewBatch);
	return pNewBatch;


}

// Zeroes the use counts, so that a batch kept by an object is added to the list again when next used.
void TRndSortingAgent::InvalidateLightBatches() // FUNCTION: SHH 0x1113beb0
{
	TRndLightBatchMeshAssociation* pBatch = m_pLightBatches;
	while (pBatch)
	{
		pBatch->m_refCounter = 0;
		pBatch = pBatch->m_pNext;
	}


}

// Selects the light batch for an object, so that objects lit by the same lights are drawn together.
void TRndSortingAgent::AssignLightBatch(TRndStaticRenderable* pRenderable) // FUNCTION: SHH 0x1113bef0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "\"AssignLightBatch\"");
	TRndVisualHintT_LightBatch* pHint = static_cast<TRndVisualHintT_LightBatch*>(pRenderable->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_LIGHTBATCH, RND_VISUALHINTLIFE_TEMPORARY));
	if (pHint)
	{


		TRndLightBatch* pBatch = pHint->m_pBatchData;

		if (!pBatch->m_perPixelKey && !pBatch->m_projectorKey)

		{


			enum { LightKeyBits = 12 };




			unsigned __int64 projectorKey = -1;
			TRndProjectorLightShaderConstants** ppProjectorLights = pBatch->m_pProjectorLights;
			const unsigned char numProjectors = pBatch->m_numProjectors;


			for (unsigned int i = 0; i < numProjectors; ++i)
			{
				projectorKey <<= LightKeyBits;
				projectorKey |= ppProjectorLights[i]->m_key;
			}
			unsigned __int64 perPixelKey = -1;
			TRndPixelLight** ppPixelLights = pBatch->m_pPerPixelLights;
			const unsigned char numPerPixels = pBatch->m_numPerPixels;


			for (unsigned int i = 0; i < numPerPixels; ++i)
			{
				perPixelKey <<= LightKeyBits;
				perPixelKey |= ppPixelLights[i]->GetShaderLightKey();
			}

			m_pCurrentLightBatch = GetLightBatch(projectorKey, perPixelKey);


			if (m_pCurrentLightBatch->m_refCounter == 1)
			{



				m_pCurrentLightBatch->m_numProjectorsUncapped = pBatch->m_numProjectorsUncapped;
				m_pCurrentLightBatch->m_numPerPixelsUncapped = pBatch->m_numPerPixelsUncapped;
				m_pCurrentLightBatch->m_numProjectors = numProjectors;
				for (unsigned int i = 0; i < numProjectors; ++i)
					m_pCurrentLightBatch->m_pProjectorLights[i] = ppProjectorLights[i];
				m_pCurrentLightBatch->m_numPerPixels = numPerPixels;
				for (unsigned int i = 0; i < numPerPixels; ++i)
					m_pCurrentLightBatch->m_pPerPixelLights[i] = ppPixelLights[i];
			}

			pHint->m_pBatchData = m_pCurrentLightBatch;
		}
		else
		{


			m_pCurrentLightBatch = static_cast<TRndLightBatchMeshAssociation*>(pBatch);
			if (!m_pCurrentLightBatch->m_refCounter)
				AddLightBatch(m_pCurrentLightBatch);
		}
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
	else
	{
		TTimerManager::PopTimer(__FILE__, __LINE__);


		m_pCurrentLightBatch = m_pLightBatchNoLights;
	}
}

// Returns the light if it may reach the model, else 0; outputs the sun strength and shadow exclusion too.
inline TRndLight* TRndSortingAgent::CalculateModelLightValidity(TRndDynamicRenderable* pParent, TRndLight* pValidLight, TRndLight* pDefaultCurrentLight, unsigned int lightExclusionFlags, const TRndSMData& zeroMask, float& sunStrength, unsigned int& shadowCasterExclusion) // FUNCTION: SHH 0x1113f5e0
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
				s_lightingFlags = s_defaultLightingFlags;
			}
			else
			{
				pDefaultCurrentLight = 0;
				s_lightingFlags = 0;
			}
		}
	}
	if (pDefaultCurrentLight)
	{
		const unsigned int stateFlags = pParent->m_stateFlags.m_flags[0].m_sumFlags;
		if (!(stateFlags & s_defaultLightingFlags) || (stateFlags & lightExclusionFlags))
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

// The shape drawn for an occlusion query, and the first mesh that depends on its result.
struct TRndOcclusionGeometry
{
	unsigned int m_id;
	TRndImmGeometry* m_pGeometry;
	TRndSceneLink* m_pFirstMesh;
};

#include "RndSector.h"
#include "platform_specific\dx9\RndDriver_DX9.hpp"
#include "System/RndDisplayManager.h"

// Splits the input objects into render lists: opaque ones by light batch and, with hint flag 8, by material;
// translucent ones, from back to front only with flag 2; and separate lists for fading objects and the skybox.
// A light pass also adds the current light to the objects, and lists only what casts a shadow.
void TRndSortingAgent::Execute() // FUNCTION: SHH 0x1113c220
{
	ClearOutputLists();


	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEOPAQUES)) m_executionHintFlags |= 0x80;
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLETRANSPARENCIES)) m_executionHintFlags |= 0x140;










	TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
	TRndSortNode* pFadeNode = s_pFadeNode;
	const TMatrix4& camMtx = pCamera->GetViewMatrix();
	unsigned int defaultOpaqueListOffset = (m_executionHintFlags & 0x8004) ? RND_SORTLIST_CONCATENATED_ZPREPASS : RND_SORTLIST_OPAQUE;
	unsigned int defaultTranslucentListOffset = (m_executionHintFlags & RND_EXEC_ZPREPASS) != 0;
	TRndSMData camIDMask(0);
	TRndSMData eyeMask(0);
	TRndSMData zeroMask(0);
	unsigned char currentLightID = 0;
	unsigned int conditionalGeometryCount = 0;
	unsigned short currentConditionalID;
	TRndOcclusionGeometry* pConditionalGeometryBase = static_cast<TRndOcclusionGeometry*>(TRndStackPool::Alloc(sizeof(TRndOcclusionGeometry) * 255, RND_MEM_ALIGN_16));
	TRndOcclusionGeometry* pConditionalGeometry = pConditionalGeometryBase;
	unsigned int lightExclusionFlags = 0;
	unsigned short projectorConditionalID = 0;



	camIDMask.SetBit(pCamera->GetID());
	eyeMask.SetBit(127);

	s_pCurrentSortBand = s_sortingBands;
	s_pCurrentDepthNode = s_pNode;
	s_numFadeNodes = 0;
	s_defaultLightingFlags = 0;

	if (m_executionHintFlags & (RND_EXEC_SORT_DYNAMIC | RND_EXEC_FADING))
	{
		m_pLightBatchNoLights = static_cast<TRndLightBatchMeshAssociation*>(TRndStackPool::Alloc(sizeof(TRndLightBatchMeshAssociation), RND_MEM_ALIGN_8));
		m_pLightBatchNoLights->Init();
		m_pCurrentLightBatch = m_pLightBatchNoLights;


		m_pLightBatches = m_pLightBatchNoLights;
		m_ppLightBatches = &m_pLightBatches->m_pNext;
	}
	else
	{
		m_pLightBatchNoLights = 0;
		m_pCurrentLightBatch = 0;
		m_pLightBatches = 0;
		m_ppLightBatches = 0;
	}
	m_lightCameraFlags = 0;
	m_allowableLOD = 0xffffffff;

	if (!pCamera->IsLight())
		camIDMask |= eyeMask;


	if (m_executionHintFlags & 0x10000)
		s_globalVisibility = 0;
	else
		s_globalVisibility = camIDMask;


	if (m_pCurrentLight)
	{
		if (!(m_pCurrentLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE))
		{

			if (m_pCurrentLight->m_flags & RND_LIGHT_FLAG_AFFECTSSTATIC) s_defaultLightingFlags |= 0x10000;
			if (m_pCurrentLight->m_flags & RND_LIGHT_FLAG_AFFECTSPROPS) s_defaultLightingFlags |= 0x8000;
			if (m_pCurrentLight->m_flags & RND_LIGHT_FLAG_AFFECTSCHARACTERS) s_defaultLightingFlags |= 0x4000;
			if (m_pCurrentLight->m_flags & RND_LIGHT_FLAG_AFFECTS_PARTICLES) s_defaultLightingFlags |= 0x40000000;
		}

		if (m_pCurrentLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
		{
			currentLightID = static_cast<TRndProjectorLight*>(m_pCurrentLight)->GetID();
			lightExclusionFlags |= 0x40000;



			if ((m_pCurrentLight->m_flags & RND_LIGHT_FLAG_LIGHTMAPPED) && !(m_pCurrentLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC)))
				s_defaultLightingFlags &= ~0x10000;


			if (m_executionHintFlags & RND_EXEC_CONDITIONAL_CULL)
			{
				TRndProjectorLight* pProjector = static_cast<TRndProjectorLight*>(m_pCurrentLight);

				projectorConditionalID = pProjector->m_occlusionQueryId;

				if (projectorConditionalID)



					GetOutputList(defaultOpaqueListOffset, 0)->AddConditionalNode(projectorConditionalID, false, true, 0);
			}

		}
		else
		{
			currentLightID = static_cast<TRndPixelLight*>(m_pCurrentLight)->GetID();
			lightExclusionFlags |= 0x80000;


			if (m_pCurrentLight->m_flags & RND_LIGHT_FLAG_LIGHTMAPPED)
				s_defaultLightingFlags &= ~0x10000;
		}
	}


	unsigned int renderableExclusionFlags = 0x800000;

	if (m_executionHintFlags & 0x800) renderableExclusionFlags |= 0x10000;
	if (m_executionHintFlags & 0x1000) renderableExclusionFlags |= 0x28000;
	if (m_executionHintFlags & 0x2000) renderableExclusionFlags |= 0x4000;
	if (m_executionHintFlags & 0x400) renderableExclusionFlags |= 0x40000000;
	if (m_executionHintFlags & 0x80000) renderableExclusionFlags &= ~0x800000;

	m_alphaTestedZPrePassList.Clear();
	m_concatenationData.Clean();


	for (unsigned int listIdx = 0; listIdx < m_numInputLists; ++listIdx)
	{
		TRndSceneList* pList = m_pInputLists[listIdx];

		if (pList)
		{
			unsigned int renderListOpaqueOffset;
			unsigned int renderListTranslucentOffset;


			if (listIdx == RND_SORTINPUTLIST_SKYBOX)
			{

				renderListOpaqueOffset = RND_SORTLIST_SKYBOX_OPAQUE;
				renderListTranslucentOffset = RND_SORTLIST_SKYBOX_OPAQUE + ((m_executionHintFlags & RND_EXEC_ZPREPASS) != 0);
			}
			else
			{

				renderListOpaqueOffset = defaultOpaqueListOffset;
				renderListTranslucentOffset = defaultTranslucentListOffset;
			}


			bool bConditionalOpen = false;
			TRndSceneLink* runner = pList->m_renderableList.GetHead();
			float sunStrength = 0.0f;
			unsigned int shadowCasterExclusion = 0;
			TRndDynamicRenderable* pLastDynamicParent = 0;
			TRndLight* pCurrentLight = 0;
			bool bProcessIndividualMeshes = true;



			if (m_pCurrentLight)


				m_lightCameraFlags.SetBit(currentLightID);


			while (runner)
			{










				TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(runner->m_pData);






				if (pRenderable->m_stateFlags & renderableExclusionFlags)
				{
					runner = runner->m_pNext;
					continue;
				}

				TRndSMData visFlags = pRenderable->GetSceneManagementFlags();

				visFlags |= s_globalVisibility;

				unsigned int visibleToEye = visFlags & eyeMask;


				if ((m_executionHintFlags & 0x4000) && !visibleToEye)
				{

					pRenderable->m_smFlags &= camIDMask;
					runner = runner->m_pNext;
					continue;
				}


				if (pRenderable->IsGroupedRender())
				{
					runner = runner->m_pNext;
					continue;
				}

				TRndDynamicRenderable* pTransformParent = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
				TRndRenderableType renderableType = pRenderable->GetRenderableType();
				unsigned int transformParentStateFlags = pTransformParent->m_stateFlags.Flags();
				unsigned int renderableStateFlags = pRenderable->m_stateFlags.Flags();


				unsigned int sortingHint = m_executionHintFlags;
				TRndSceneList* pRenderListOpaque;
				TRndSceneList* pRenderListTranslucent;

				if (!(transformParentStateFlags & 1) && !(renderableStateFlags & 1))
				{
					ERndRenderPass passIndex = RND_RENDERPASS_DEFAULT;

					if (pTransformParent && (m_executionHintFlags & 0x20000))
						passIndex = pTransformParent->GetRenderPassIndex();

					pRenderListOpaque = GetOutputList(renderListOpaqueOffset, passIndex);
					pRenderListTranslucent = GetOutputList(renderListTranslucentOffset, passIndex);

				}


				else if (!(m_executionHintFlags & 0x40))
				{
					ERndRenderPass passIndex = RND_RENDERPASS_DEFAULT;

					if (m_executionHintFlags & 0x20000)
						passIndex = RND_RENDERPASS_POSTPARTICLES;

					pRenderListOpaque = GetOutputList(RND_SORTLIST_FADING_OPAQUE, passIndex);
					pRenderListTranslucent = GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, passIndex);



					sortingHint &= ~0x100406;
				}
				else
				{
					runner = runner->m_pNext;
					continue;
				}


				if ((m_executionHintFlags & RND_EXEC_SORT_DYNAMIC) && renderableType != RND_RENDERABLE_PARTICLEGROUP)

					AssignLightBatch(pRenderable);



				if (pRenderable->IsStatic() || pTransformParent != pLastDynamicParent)
				{
					pLastDynamicParent = pTransformParent;

					s_lightingFlags = 0;
					shadowCasterExclusion = 0;
					sunStrength = 1.0f;
					pCurrentLight = 0;
					m_pCurrentProjectorShaderConstants = 0;


					if (m_pCurrentLight &&

						visibleToEye)
					{

						if (!(m_exclusionFlags & m_lightCameraFlags))
						{
							pCurrentLight = m_pCurrentLight;
							s_lightingFlags = s_defaultLightingFlags;
						}

						if (!pRenderable->IsStatic())
							pCurrentLight = CalculateModelLightValidity(pTransformParent, m_pCurrentLight, pCurrentLight, lightExclusionFlags, zeroMask, sunStrength, shadowCasterExclusion);

						if (pCurrentLight && pCurrentLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
							m_pCurrentProjectorShaderConstants = static_cast<TRndProjectorLight*>(pCurrentLight)->GetShaderConstants(pRenderable->IsStatic(), sunStrength);
					}

					bProcessIndividualMeshes = true;
					if (!pTransformParent->IsStatic())
					{
						TRndBoneData* pBoneData = pTransformParent->m_pBoneData;
						if (pBoneData && pBoneData->m_numBoneGroups)
						{
							ProcessSkinnedModel(static_cast<TRndModel*>(pTransformParent), pRenderListOpaque, pRenderListTranslucent, pCurrentLight, camMtx, shadowCasterExclusion, sunStrength, sortingHint);
							bProcessIndividualMeshes = false;
						}
					}
				}







				switch (renderableType)
				{
					case RND_RENDERABLE_MESH:
					{
						TRndMeshStatic* pMesh = static_cast<TRndMeshStatic*>(pRenderable);
						TRndSector* pParentSector = pMesh->m_pRootSector;



						bool bDrawMesh = bProcessIndividualMeshes;


						if (pParentSector)
						{

							if (!(pParentSector->m_smFlags & 0x20))
							{


								if ((pParentSector->m_type == RND_SECTOR_INDOORIMPOSTOR || pParentSector->m_type == RND_SECTOR_OUTDOORIMPOSTOR) && !visibleToEye)
									bDrawMesh = false;
							}
							else
								bDrawMesh = false;
						}


						if (bDrawMesh)
						{
							if ((m_executionHintFlags & RND_EXEC_CONDITIONAL_CULL) && pParentSector)
							{






								if ((pParentSector->m_conditionalRenderID == 0xff || pParentSector->m_conditionalRenderID == 0xfe) && bConditionalOpen)
								{

									SortOpaques();

									pRenderListOpaque->AddConditionalNode(currentConditionalID, false, false, 0);

									bConditionalOpen = false;
								}



								if (pParentSector->m_conditionalRenderID == 0xfe && conditionalGeometryCount < 0xfe)
								{

									currentConditionalID = TRndDriver::GetNewQueryIndex();


									pParentSector->m_conditionalRenderID = currentConditionalID;


									pRenderListOpaque->AddConditionalNode(currentConditionalID, false, true, 0);


									TRndImmGeometry* pOccusionGeom = pParentSector->m_pPortalGeometry;


									if (!(pParentSector->m_smFlags & 0x1000) && pParentSector->m_pHullGeometry)
										pOccusionGeom = pParentSector->m_pHullGeometry;

									pConditionalGeometry->m_pFirstMesh = runner;
									pConditionalGeometry->m_pGeometry = pOccusionGeom;
									pConditionalGeometry->m_id = currentConditionalID;
									pConditionalGeometry++;

									bConditionalOpen = true;
								}
							}



							ProcessMesh(pMesh, pRenderListOpaque, pRenderListTranslucent, pCurrentLight, camMtx, sortingHint, shadowCasterExclusion);
						}

						break;
					}

					case RND_RENDERABLE_PARTICLEGROUP:






						ProcessParticleGroup(pRenderable, pRenderListOpaque, pRenderListTranslucent, m_pCurrentLight, camMtx, camIDMask, eyeMask, sortingHint);

						break;

					case RND_RENDERABLE_IMMBATCH:
						if (!(sortingHint & 0x200))


							ProcessIMMMesh(pRenderable, pRenderListOpaque, pRenderListTranslucent, pCurrentLight, camMtx, sortingHint);


						break;

					case RND_RENDERABLE_INSTANCEDIMMBATCH:
						if (!(sortingHint & 0x200))


							ProcessIMMInstanceMesh(pRenderable, pRenderListOpaque, pRenderListTranslucent, pCurrentLight, camMtx, sortingHint);


						break;

					case RND_RENDERABLE_MESH_REF:
						ProcessMeshRef(pRenderable, pRenderListOpaque, pRenderListTranslucent, pCurrentLight, camMtx, sortingHint);

						break;

					default:
						Abort("Corrupt renderable!");
				}


				runner = runner->m_pNext;
			}


			SortOpaques();


			if (bConditionalOpen)
			{
				GetOutputList(renderListOpaqueOffset, 0)->AddConditionalNode(currentConditionalID, false, false, 0);

				bConditionalOpen = false;
			}

		}
	}

	SortTransparencies();


	TRndSceneList* pConditionalList = GetOutputList(RND_SORTLIST_CONDITIONALPASS, 0);

	while (pConditionalGeometryBase != pConditionalGeometry)
	{
		const unsigned int id = pConditionalGeometryBase->m_id;
		TRndImmGeometry* pGeometry = pConditionalGeometryBase->m_pGeometry;


		pConditionalList->AddConditionalNode(id, true, true, 0);


		pConditionalList->AddMaterial(&*pGeometry->GetMaterial());
		pConditionalList->AddRenderable(pGeometry, 1);

		pConditionalList->AddConditionalNode(id, true, false, pConditionalGeometryBase->m_pFirstMesh);

		pConditionalGeometryBase++;
	}


	if (!(m_executionHintFlags & 0x100000))
	{
		GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0)->m_renderableList = GetOutputList(RND_SORTLIST_OPAQUE, 0)->m_renderableList;
	}
	else
	{

		AddPreviousBatchToRenderList();


		GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0)->m_renderableList += m_alphaTestedZPrePassList;
	}


	if (projectorConditionalID)


		GetOutputList(defaultTranslucentListOffset, 0)->AddConditionalNode(projectorConditionalID, false, false, 0);



	InvalidateLightBatches();
	ClearInputLists();
}





// Adds an object and its material to the part of this batch that belongs to pRenderList, which is created on
// first use. The object is dropped if the frame's stack memory is full.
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



