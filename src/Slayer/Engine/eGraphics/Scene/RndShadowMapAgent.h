#ifndef RNDSHADOWMAPAGENT_H
#define RNDSHADOWMAPAGENT_H

#include "RndPortalAgent.h"
#include "RndSortingAgent.h"
#include "RndRenderAgent.h"
#include "RndShadowMapAgentInternal.h"

struct TRndProcGeometryAgent;
struct TRndProjectorLight;
struct TRndLight;
struct TRndCamera;
struct TBoundSphere;
struct TRndAtlas;
struct TRectangle;
struct TRndModel;
struct TRndSMData;
struct TRndTexture;
struct TRndShadowMapAgent : public TRndAgent
{
private:
	TRndPortalAgent m_portalAgent;
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent* m_pProcGeomAgent;
	TRndRenderAgent m_renderAgent;
	static void CreateGridPool();
	static void ResetEverything();
	static void ClearSharedShadowMap();
	static void SetReservedSunAtlasData(TRndProjectorLight* pSunProjector);
	void CreateTextureFromMaterial(TRndProjectorLight* pLight);
	void AssignShadowBuffer(TRndProjectorLight* pLight);
	void BodgeNonShadowCasterAtlas(TRndProjectorLight* pLight);
	void ProcessPixelLight(TRndLight* pLight);
	void ProcessProjectorLight(TRndProjectorLight* pProjectorLight);
	void PackShadowMaps();
	void GenerateAtlasScales(TRndProjectorLight* pProjectorLight);
	void TemporarilyDisableShadowCasting(TRndProjectorLight* pProjector);
	bool CalculateProjectionForPersonalizedProjector(TRndCamera* pCamera, TRndProjectorLight* pOriginalProjector, TRndProjectorLight* pPersonalizedProjector, const TBoundSphere& focusBound, const TRndAtlas& srcAtlas);
	unsigned int CalcClippedFrustumViewport(TRndCamera* pCamera, TRndProjectorLight* pProjector, const TBoundSphere& bound, TRectangle& viewport);
	TRndPersonalizedProjectorGroup::TCandidateLink* AddPersonalizedProjector(TRndProjectorLight* pProjector, const TBoundSphere& concatBound, TRndPersonalizedProjectorGroup::TCandidateLink* pCandidate, unsigned int numCandidates);
	void GatherVisibleObjects(TRndLight* pLight, const TRndSceneLinkType);
	void SetExclusionFlagsForModelsThatHavePersonalizedProjectors();
	void AddModelToPersonalizedList(TRndModel* pModel, TRndSMData& inclusionFlags);
	void DoFullScreenPass(TRndProjectorLight* pProjectorLight, bool bHiResPass);
	void AddExclusiveLightToObjects(TRndLight* pLight);
	void PrepPersistentObjectListForThisProjector(TRndProjectorLight* pProjectorLight);
	void ProcessPersonalizedProjectorRequests();
public:
	TRndShadowMapAgent();
	virtual ~TRndShadowMapAgent();
	static void PreAllocateTexturesAndShaders();
	static TRndTexture* GetShadowmapTexture();
	static void UpdateGlobalProjector();
	static unsigned int UpdateGridProjectors(TRndCamera* pCamera, TRndProjectorLight* pMasterLight, TRndProjectorLight** ppLight, bool sunLightStatusHasChanged);
	static void ResetResources(const bool bDelete);
	static bool RequestPersonalizedProjector(TRndModel* pModel, TRndProjectorLight* pProjector, TRndCamera* pCamera);
	static void EnableHiResShadowMapping(const bool bIsActive);
	static bool HiResShadowMappingEnabled();
	static void RegisterProjector(TRndProjectorLight* pLight, bool bSynchronizeMe, int threadList, bool bJustLink);
	static void UnregisterProjector(TRndProjectorLight* pLight);
	static void SynchronizeRegisteredProjectors();
	static void PackProjectorTextures();
	static void InvalidateProjectorTextureAtlas(TRndProjectorLight* pProjector);
	static void EnableProjectorRegistry(bool bIsEnabled);
	void SetProceduralGeometryAgent(TRndProcGeometryAgent* pProcGeomAgent) { m_pProcGeomAgent = pProcGeomAgent; }
	void DoFullScreenPasses();
	void ExecuteSceneManagement();
	virtual void Execute();
};

struct TRndAtlasCache
{
	TRndTexture* m_pTexture;
	TRndAtlas* m_pAtlas;
	TRndAtlasCache(TRndTexture* pTexture, TRndAtlas* pAtlas)
	{
		m_pTexture = pTexture;
		m_pAtlas = pAtlas;
	}
};

struct TRndProjectorRegistry
{
	TRndProjectorLight* m_pRegisteredProjectors;
	TRndProjectorLight** m_ppRegisteredProjectors;
	unsigned int m_numRegisteredProjectors;
	unsigned int m_mergeStateFlags;
	TRndProjectorRegistry()
	{
		m_pRegisteredProjectors = 0;
		m_ppRegisteredProjectors = &m_pRegisteredProjectors;
		m_numRegisteredProjectors = 0;
		m_mergeStateFlags = 0;
	}
};

#endif
