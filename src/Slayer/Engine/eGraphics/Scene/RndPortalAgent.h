#ifndef RNDPORTALAGENT_H
#define RNDPORTALAGENT_H

#include "RndKDTreeAgent.h"
#include "RndScene.h"
#include "RndConvexHull.h"

enum TRndPortalList
{
	RND_PORTALLIST_ALL = 0,
	RND_PORTALLIST_STATIC = 1,
	RND_PORTALLIST_DYNAMIC = 2,
	RND_PORTALLIST_SKYBOX = 3,
	RND_PORTALLIST_ALLDYNAMIC = 4,
	RND_PORTALLIST_VOLUMETRIC = 5,
	RND_PORTALLIST_MOTIONBLUR = 6,
	RND_PORTALLIST_PROCGEOMETRY = 7,
	RND_PORTALLIST_MAX = 8,
};

struct TRndPortalHullStack
{
	short m_hullIndex;
	short m_antiHullIndex;
};

struct TRndSector;
struct TVector;
struct TRndConvexHull;
struct TRndPortalHull
{
private:
	static TPlane* s_pPlaneStack;
	static TPlane* s_pPlaneStackBase;
	static TVector* s_pPositionStack;
	static TVector* s_pPositionStackBase;
	const char* m_pName;
public:
	TRndConvexHull m_hull;
	TRndSector** m_ppSector;
	unsigned int m_numSectors;
	bool m_bEnabled;
	void SetName(const char* pName);
	const char* GetName();
	void KnockOutImpostoredSectors(TRndSector* pSector, unsigned int sectorVisibilityFlags);
	void Init(TRndSector** ppSector, unsigned int numSectors, unsigned int numPlanes, unsigned int numPositions, unsigned int sectorVisibilityFlags);
	void Init(TRndSector** ppSector, unsigned int numSectors, TRndConvexHull& hull, unsigned int sectorVisibilityFlags);
	static void Init();
	TRndPortalHull() // FUNCTION: SHH 0x1111ea40
	{
		m_ppSector = 0;
		m_numSectors = 0;
		m_bEnabled = true;
		m_pName = "";
	}
	~TRndPortalHull() {} // FUNCTION: SHH 0x1111ea90
	static void Destroy();
	static void Reset()
	{
		s_pPlaneStack = s_pPlaneStackBase;
		s_pPositionStack = s_pPositionStackBase;
	}
};
struct TRndPortalClone;
struct TRndLight;
struct TRndPortalCachedEyeData;
struct TRndPortal;
struct TRndCameraBase;
struct TRndSceneLink;
struct TBoundBox;
struct TBoundSphere;
struct TRndSceneList;
struct TRndPixelLight;
struct TRndStaticRenderable;
struct TRndSectorList;
struct TRndPortalAgent : public TRndAgent
{
private:
	static TRndSector* s_pSkyBoxSectors[8];
	static unsigned int s_numSkyboxSectors;
	static TRndSector** s_pSector;
	static unsigned int s_sectorCnt;
	static unsigned int s_validSectorCnt;
	static bool s_sectorCacheValid;
	static bool s_bCachePortalGeometry;
	static TVector s_allSectorsBottom;
	static TVector s_allSectorsTop;
	TRndKDTreeAgent m_kdTreeAgent;
	TRndSceneLinkManager** m_ppStaticCache;
	bool m_bUseStaticMemForCache;
	unsigned int m_hullStackDepth;
	TRndPortalHullStack m_hullIndexStack[8];
	TRndSceneLinkManager* m_renderableOutput[2][RND_RENDERABLE_NUMTYPES];
	TRndSceneLinkManager m_visibleDynamicRenderables;
	unsigned int m_lodLevel;
	TRndSector** m_ppCameraSectorsOverride;
	unsigned int m_cameraSectorsOverrideCount;
	TRndConvexHull* m_pCameraConvexHullOverride;
	static void InitStatics();
	static void DestroyStatics();
	void PushHullStack(TRndSector** ppSector, const unsigned int numSectors, TRndConvexHull& hull, unsigned int sectorVisibilityFlags);
	void PopHullStack();
	void ProcessSkyBox();
	void CleanHullStack(bool bClearStack);
	int ClipPortals(TRndPortalHull& hullElement, const TVector& camPos, TRndPortalClone*& pInPortal, int numPortals, TRndPortalClone**& ppOutPortals);
	void GatherLightHulls(TRndLight* pLight, TRndSector* pSector);
	void GatherVisiblePortalHulls(TRndPortalClone* pPortal, TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData);
	void FilterPortalsWithAntiPortals(TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData);
	TRndPortalHull* ConstructAntiPortalHull(const TVector& eye, const float cosTheta, TVector* pInPoints, const int numInPoints, const TRndConvexHull& eyeHull, const bool isEnabled, const char* pName);
	TRndPortalHull* ConstructPortalHull(TRndPortal* pParentPortal, TVector* pInPoints, const int numInPoints, const TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData);
	void GatherAntiPortalsAndPortalHulls(TRndCameraBase* pCamera, const float yProj, const bool bCameraIsSun, const unsigned int sectorVisibilityFlags, const unsigned int ignorePortals);
	void GatherLights(const TVector& worldCentre, const float worldRadius);
	void CreateSunLight();
	void FilterObjects();
	void FilterLightList(TRndSceneLink* pLink, TRndConvexHull& cameraHull, TRndSceneLinkManager& sunLights, TRndSceneLinkManager& regularLights, const TRndSceneLinkType);
	void FilterLights();
	void PutObjectsInSectors();
	void GatherDynamicObjectsAndCalcLOD();
	void CreateMeshVolume(TRndCameraBase* pCamera, const TBoundBox& box, TRndConvexHull& hull);
	void CreateMeshVolume(TRndCameraBase* pCamera, const TBoundSphere& sphere, TRndConvexHull& hull);
	void CreatePortalGeometry();
	void SplitModelsIntoMeshesAndAddToOutputRenderLists(TRndSceneLink* pLink, TRndSceneList& outputListMotionBlur, TRndSceneList& outputListProcGeometry);
	void ClearVisibilityFlags();
	void AssociateLightWithSectorsAndEnvironmentGeometry(TRndLight* pLight, TRndSector* pSector);
public:
	static const TVector& GetAllSectorsBottom() { return s_allSectorsBottom; }
	static const TVector& GetAllSectorsTop() { return s_allSectorsTop; }
	static bool s_debugEnabledConditionalCull;
	TRndPortalHull* m_pAntiHullStack;
	int m_antiHullIndex;
	TRndPortalHull* m_pHullStack;
	int m_hullIndex;
	ePlaneClipTest m_visibilityThreshold;
	TRndSMData m_exclusionCameras;
	TRndSMData m_eyeMask;
	TRndPortalAgent();
	virtual ~TRndPortalAgent();
	virtual void Execute();
	void PreCacheStatic();
	void PreCacheDynamic();
	unsigned int GetSkyBoxSectors(TRndSector**& ppSkyboxSectors)
	{
		ppSkyboxSectors = s_pSkyBoxSectors;
		return s_numSkyboxSectors;
	}
	void SetStaticObjectList(TRndSceneLinkManager** ppStaticCache, bool bIsStatic);
	void SetVisibilityThreshold(ePlaneClipTest visibilityThreshold);
	void SetExclusionCameras(signed char* pCamID, unsigned int numCameras);
	void SetCameraOverride(TRndSector** ppCameraSectors, int numSectors, TRndConvexHull* pConvexHull);
	unsigned int GetPixelLightSectors(TRndPixelLight*, TRndSector**);
	unsigned int GetCameraSectors(TRndCameraBase* pCamera, TRndSector** pSectorList, bool bCameraIsSun);
	unsigned int GetObjectSectors(TRndStaticRenderable* pRenderable, TRndSectorList& curSectors);
	TRndPortalHull* GetHullBase(int& hullCount);
	TRndPortalHull* GetAntiHullBase(int& hullCount);
	unsigned int GetLODLevel() { return m_lodLevel; }
	static void CacheSector(TRndSector* pSector, TBoundBox& worldBound);
	static unsigned int GetNumValidSectors() { return s_validSectorCnt; }
	static TRndSector* GetSector(TRndSectorList& secList, const unsigned int idx);
	static void InvalidateSectorCache() { s_sectorCacheValid = false; }
	static void FreeCachedSectorLight(TRndSector* pLightSector, bool bRemoveFromSectorList);
	static void ResetLightAssociations();
	static void CleanLightCache(TRndLight* pLight);
	static void InvalidateSunlightVisibility();
};

#include "../Geometry/RndRenderable.h"

inline TRndSector* TRndPortalAgent::GetSector(TRndSectorList& secList, const unsigned int idx)
{
	unsigned int secId = secList.GetIndex(idx);
	return (secId != 0xFF) ? s_pSector[secId] : 0;
}

#endif
