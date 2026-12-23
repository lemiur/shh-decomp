#ifndef RNDSORTINGAGENT_H
#define RNDSORTINGAGENT_H

#include "RndAgent.h"
#include "Scene/RndScene.h"
#include "../VisualHints/RndVisualHint_AddLight.h"

struct TRndMaterial;
struct TRndRenderable;
struct TRndGeometry;
struct TRndDynamicRenderable;
struct TRndVertexBufferResource;
enum TRndSortingList
{
	RND_SORTLIST_OPAQUE = 0,
	RND_SORTLIST_TRANSLUCENT = 1,
	RND_SORTLIST_FADING_OPAQUE = 2,
	RND_SORTLIST_FADING_TRANSPARENT = 3,
	RND_SORTLIST_SKYBOX_OPAQUE = 4,
	RND_SORTLIST_SKYBOX_TRANSLUCENT = 5,
	RND_SORTLIST_CONDITIONALPASS = 6,
	RND_SORTLIST_CONCATENATED_ZPREPASS = 7,
	RND_SORTLIST_MAX = 8,
};

enum TRndSortingInputList
{
	RND_SORTINPUTLIST_NORMAL0 = 0,
	RND_SORTINPUTLIST_NORMAL1 = 1,
	RND_SORTINPUTLIST_SKYBOX = 2,
	RND_SORTINPUTLIST_MAX = 3,
};

struct TRndConcatBatch
{
	struct TRndGeometryBatch
	{
		unsigned int m_rangeStart;
		TRndMaterial* m_pMaterial;
		TRndRenderable* m_pRenderable;
		TRndGeometry* m_pGeometry;
		TRndConcatBatch::TRndGeometryBatch* m_pNext;
	};
	const TRndDynamicRenderable* m_pTransformParent;
	TRndVertexBufferResource* m_currentVertexBuffer;
	TRndConcatBatch::TRndGeometryBatch* m_pTriStrippedGeomBatch;
	TRndConcatBatch::TRndGeometryBatch* m_pTriListGeomBatch;
	void Clean()
	{
		m_pTransformParent = 0;
		m_currentVertexBuffer = 0;
		m_pTriStrippedGeomBatch = 0;
		m_pTriListGeomBatch = 0;
	}
	void AddMaterialAndGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry);
	TRndConcatBatch()
	{
		m_pTransformParent = 0;
		m_currentVertexBuffer = 0;
		m_pTriStrippedGeomBatch = 0;
		m_pTriListGeomBatch = 0;
	}
};

struct TRndLight;
struct TRndProjectorLightShaderConstants;
struct TRndLightBatchMeshAssociation : public TRndLightBatch
{
	struct TRndMaterialRenderablePair
	{
		TRndMaterial* m_pMaterial;
		TRndRenderable* m_pRenderable;
		TRndMaterialRenderablePair* m_pNext;
	};
	struct TRndRenderableBatchPass
	{
		TRndSceneList* m_pRenderList;
		TRndMaterialRenderablePair* m_pRenderables;
		TRndMaterialRenderablePair** m_ppRenderables;
		TRndRenderableBatchPass* m_pNext;

		void ClearRenderablesList()
		{
			m_pRenderList = 0;
			m_pRenderables = 0;
			m_ppRenderables = &m_pRenderables;
		}
		void Add(TRndMaterialRenderablePair* pPair)
		{
			pPair->m_pNext = 0;
			*m_ppRenderables = pPair;
			m_ppRenderables = &pPair->m_pNext;
		}
	};
	TRndRenderableBatchPass* m_pRenderableList;
	TRndLightBatchMeshAssociation* m_pNext;

	void AddRenderable(TRndSceneList* pRenderList, TRndMaterial* pMaterial, TRndRenderable* pRenderable);
	void ClearRenderablesList() { m_pRenderableList = 0; }
	void Init() { ClearBatch(); ClearRenderablesList(); m_pNext = 0; }
};
struct TRndStaticRenderable;
struct TRndMaterial;
struct TRndRenderable;
struct TRndSceneList;
struct TRndGeometry;
union TRndSortNodeBias
{
	unsigned int data;
	float value;
	TRndSortNodeBias(float val);
	void operator+=(unsigned char group);
};

struct TRndSortNodeCategorized
{
	TRndSceneLinkManager m_sortGroups[4];
	TRndSceneLink* m_pMaterial;
	TRndSortNodeCategorized* m_pNext;
	void Init(TRndMaterial* pMaterial);
};
struct TRndMeshStatic;
struct TMatrix4;
struct TRndModel;
struct TRndDynamicRenderable;
struct TRndSortingAgent : public TRndAgent
{
private:
	friend struct TRndShadowMapAgent;
	TRndConcatBatch m_concatenationData;
	TRndSceneLinkManager m_alphaTestedZPrePassList;
	TRndLight* m_pCurrentLight;
	TRndSMData m_exclusionFlags;
	TRndSMData m_lightCameraFlags;
	unsigned int m_allowableLOD;
	TRndProjectorLightShaderConstants* m_pCurrentProjectorShaderConstants;
	TRndLightBatchMeshAssociation* m_pLightBatches;
	TRndLightBatchMeshAssociation** m_ppLightBatches;
	TRndLightBatchMeshAssociation* m_pCurrentLightBatch;
	TRndLightBatchMeshAssociation* m_pLightBatchNoLights;
	static unsigned int s_maxSortingNodes;
	void AddLightBatch(TRndLightBatchMeshAssociation* pNewBatch)
	{
		pNewBatch->m_refCounter = 1;
		pNewBatch->ClearRenderablesList(); pNewBatch->m_pNext = 0;
		*m_ppLightBatches = pNewBatch;
		m_ppLightBatches = &pNewBatch->m_pNext;
	}
	TRndLightBatchMeshAssociation* GetLightBatch(unsigned __int64 projectorKey, unsigned __int64 perPixelKey);
	void AssignLightBatch(TRndStaticRenderable* pRenderable);
	void InvalidateLightBatches();
	void SortOpaques();
	void SortTransparencies();
	void AddPreviousBatchToRenderList();
	bool ProcessMeshLightAndLOD(TRndStaticRenderable* pRenderable, const unsigned int meshFlags, const unsigned int lodBitMask, TRndLight* pCurrentLight, const unsigned int shadowExclusion, const float sunStrength);
	void AddGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndSceneList* pRenderList, unsigned int sortingHint);
	void AddConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry);
	void ProcessConcatenatedGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndGeometry* pGeometry, TRndSceneList* pRenderListTranslucent);
	void ProcessGeometry(TRndMaterial* pMaterial, TRndRenderable* pRenderable, TRndSortNodeBias, TRndSceneList*, TRndSceneList*, unsigned int);
	void ProcessMesh(TRndMeshStatic* pMesh, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint, const unsigned int shadowExclusion);
	void ProcessMeshRef(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint);
	void ProcessIMMMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint);
	void ProcessIMMInstanceMesh(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, unsigned int sortingHint);
	void ProcessParticleGroup(TRndStaticRenderable* pRenderable, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, TRndSMData& camIDMask, TRndSMData& eyeMask, unsigned int sortingHint);
	void ProcessSkinnedModel(TRndModel* pModel, TRndSceneList* pRenderListOpaque, TRndSceneList* pRenderListTranslucent, TRndLight* pCurrentLight, const TMatrix4& camMtx, const unsigned int shadowExclusion, const float sunStrength, unsigned int sortingHint);
	TRndLight* CalculateModelLightValidity(TRndDynamicRenderable* pParent, TRndLight* pValidLight, TRndLight* pDefaultCurrentLight, unsigned int lightExclusionFlags, const TRndSMData& zeroMask, float& sunStrength, unsigned int& shadowCasterExclusion);
public:
	TRndSortingAgent();
	virtual ~TRndSortingAgent();
	virtual void Execute();
	void SetLightHint(TRndLight* pLight);
	void SetExclusionFlags(const TRndSMData& flags) { m_exclusionFlags = flags; }
	static void Init(unsigned int nodes) { s_maxSortingNodes = nodes; }
};

#endif
