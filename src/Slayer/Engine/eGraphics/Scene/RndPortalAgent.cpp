#include "RenderAPI.h"
#include "RndPortalAgent.h"
#include "RndPortal.h"
#include "RndSector.h"
#include "Scene/RndCamera.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdMathPlane.h"
#include "System/RndMemory.h"
#include "RndShadowMapAgent.h"
#include "Scene/RndLight.hpp"
#include "System/RndCameraState.hpp"
TPlane* TRndPortalHull::s_pPlaneStack = 0; // GLOBAL: SHH 0x11e55b84
TPlane* TRndPortalHull::s_pPlaneStackBase = 0; // GLOBAL: SHH 0x11e55b88
TVector* TRndPortalHull::s_pPositionStack = 0; // GLOBAL: SHH 0x11e55b8c
TVector* TRndPortalHull::s_pPositionStackBase = 0; // GLOBAL: SHH 0x11e55b90
unsigned int TRndPortalAgent::s_numSkyboxSectors = 0; // GLOBAL: SHH 0x11e55b94
TRndSector** TRndPortalAgent::s_pSector = 0; // GLOBAL: SHH 0x11e55b98
unsigned int TRndPortalAgent::s_sectorCnt = 0; // GLOBAL: SHH 0x11e55b9c
unsigned int TRndPortalAgent::s_validSectorCnt = 0; // GLOBAL: SHH 0x11e55ba0
#include "../../../Standard/StdTimer.h"
#include "Geometry/rndModel.h"
static const unsigned int NUM_PORTAL_PLANES = 12288, NUM_PORTAL_POSITIONS = 8192;
static const int MAX_PORTAL_HULLS = 256; static const unsigned int RND_PORTAL_STACK_DEPTH = 8, RND_SKYBOXSECTORS_MAX = 8;
// path: Slayer\Engine\eGraphics\scene\RndPortalAgent.cpp
static bool s_bCacheSunlightSectors = true; // GLOBAL: SHH 0x11900fd5
bool TRndPortalAgent::s_sectorCacheValid = false; // GLOBAL: SHH 0x11e55ba4
static bool s_bSunLightIsStatic = false; // GLOBAL: SHH 0x11e55ba5
static bool s_bDrawPortal = false;
static struct TRndWorld* s_pWorld; // GLOBAL: SHH 0x11e55b60




static unsigned int s_refCounter = 0; // GLOBAL: SHH 0x11e55ba8
static const unsigned int MAX_PORTAL_SECTORS = 128, NUM_SCENE_LINKS = 8192;
static const unsigned int NUM_SCENE_LINK_PAIRS = 512;
static const unsigned int NUM_SCENE_LINK_MANAGERS = 512;
static const float PORTAL_PI = 3.14159265358979323846f;
static const float PORTAL_QUARTER_TURN = 1.57079632679489661923f;
static const float PORTAL_NEGATIVE_QUARTER_TURN = -1.57079632679489661923f;
// Visibility bits inferred from the impostor traversal.
static const unsigned int SECTOR_VISIBILITY_IMPOSTOR_HIDDEN = 0x20, SECTOR_VISIBILITY_NO_IMPOSTOR = 0x40;
static const unsigned int SECTOR_VISIBILITY_UNTESTED = 0x80, SECTOR_VISIBILITY_ALLOW_IMPOSTORS = 0x200;
static const unsigned short PORTAL_HIDDEN_BY_IMPOSTOR = 0x10, ANTIPORTAL_TEMPORARY_FLAG = 0x4;
static const unsigned int SECTOR_VISIBILITY_TEMPORARY_FLAGS = 0x2a4b;
struct TRndPortalClone
{
	TRndPortal* m_pPortal;
	TVector* m_pVertices;
	unsigned short m_numVertices;
	TRndPortalClone* m_pNext;
	void operator=(TRndPortalClone& clone)
	{
		m_pPortal = clone.m_pPortal;
		m_pNext = 0;
		m_pVertices = clone.m_pVertices;
		m_numVertices = clone.m_numVertices;
	}
};
struct TRndPortalCachedEyeData
{
	TVector m_camPos;
	float m_yScale;
	float m_farClip;
	unsigned int m_bSectorVisibilityFlags;
	unsigned int m_ignorePortals;
	TMatrix4 m_viewMtx;
	bool m_bCameraIsSun;
	bool m_bCameraIsPointLight;
	bool m_bCameraIsLight;
};

static TRndSector* s_pDummyDynamicsSector = 0; // GLOBAL: SHH 0x11e55bac
#include "StdDynArray.hpp"
static TRndProjectorLight* s_pSunLight = 0; // GLOBAL: SHH 0x11e55bb0
static const unsigned int MAX_MANAGEABLE_LIGHTS = 512;
#include "rndWorld.h"
#include <float.h>
bool TRndPortalAgent::s_debugEnabledConditionalCull = true; static unsigned int s_impostorableIndex = 0; // GLOBAL: SHH 0x11e55ba6 // GLOBAL: SHH 0x11e55bb4
#include "../Helpers/Rnd3DPrim.h"
#include "../../../Standard/StdStatistics.h"
static const unsigned int SECTOR_VISIBILITY_BEHIND_NEAR_PLANE = 0x2000;
static const unsigned int PORTAL_RENDERABLE_MOTION_BLUR = 0x2000000, PORTAL_RENDERABLE_PROC_GEOMETRY = 0x200;
inline bool TRndRenderable::IsMotionBlurred() const { return (m_stateFlags & PORTAL_RENDERABLE_MOTION_BLUR) != 0; }
static const unsigned int SECTOR_VISIBILITY_OBJECT_CANDIDATE = 0x100;
static const unsigned int RND_SECTORLIST_MAXOVERLAP = 8;
#include "RndModel.hpp"
TRndSector* TRndPortalAgent::s_pSkyBoxSectors[RND_SKYBOXSECTORS_MAX];
TVector TRndPortalAgent::s_allSectorsBottom; TVector TRndPortalAgent::s_allSectorsTop;
static TMatrix3 s_orientationMtx[6]; // GLOBAL: SHH 0x11e55bc0
static TRndStructPool<TRndSceneLink> s_linkPool; static TRndStructPool<TRndSceneLinkPair> s_linkPairPool; static TRndStructPool<TRndSceneLinkManager> s_linkMgrPool; // GLOBAL: SHH 0x11e55d20 // GLOBAL: SHH 0x11e55ce0 // GLOBAL: SHH 0x11e55d00
inline void TRndSectorList::operator+=(unsigned int secId)
{

	if ((m_mask[0] & 0xff000000) == 0xff000000)
	{
		m_mask[0] <<= 8;
		m_mask[0] |= secId;
	}
	else
	{
		m_mask[1] <<= 8;
		m_mask[1] |= secId;
	}
}
inline bool TRndConvexHull::ComputePlane(const int index, const TVector& v1, const TVector& v2, const TVector& v3) // FUNCTION: SHH 0x1111f270
{
	TPlane& plane = m_pPlanes[index];

	plane.Compute(v1, v2, v3, 0.0f);

	return plane.n.LengthSquared() != 0.0f;
}
// Sets the hull's name, taken from its portal; the text is not copied.
inline void TRndPortalHull::SetName(const char* pName) { m_pName = pName; }
enum { PORTAL_HULL_HAS_PLANES = 1, PORTAL_HULL_PARALLEL = 8 };
union TRndIntFloat
{
	float m_fVal;
	unsigned int m_iVal;
	void operator=(const float fVal) { m_fVal = fVal; } // rndinternal.h:82
	TRndIntFloat() {} // FUNCTION: SHH 0x1111f3c0
	TRndIntFloat(const float fVal) : m_fVal(fVal) {}
};
void TRndPortalAgent::InitStatics() // FUNCTION: SHH 0x1110dc40
{
	if (s_refCounter == 0)
	{
		s_pDummyDynamicsSector = new TRndSector;
		s_pSector = new TRndSector*[MAX_PORTAL_SECTORS];
		s_sectorCnt = 0;
		s_pWorld = 0;
		s_pSunLight = 0;
		s_numSkyboxSectors = 0;

		s_linkPool.Init(NUM_SCENE_LINKS, 0);
		s_linkPairPool.Init(NUM_SCENE_LINK_PAIRS, 0);
		s_linkMgrPool.Init(NUM_SCENE_LINK_MANAGERS, 0);

		s_sectorCacheValid = false;
		s_bCacheSunlightSectors = true;

		Matrix3Construct(s_orientationMtx[0], 0.0f, 0.0f, 0.0f);
		Matrix3Construct(s_orientationMtx[1], 0.0f, PORTAL_PI, 0.0f);
		Matrix3Construct(s_orientationMtx[2], 0.0f, PORTAL_NEGATIVE_QUARTER_TURN, 0.0f);
		Matrix3Construct(s_orientationMtx[3], 0.0f, PORTAL_QUARTER_TURN, 0.0f);
		Matrix3Construct(s_orientationMtx[4], PORTAL_QUARTER_TURN, 0.0f, 0.0f);
		Matrix3Construct(s_orientationMtx[5], PORTAL_NEGATIVE_QUARTER_TURN, 0.0f, 0.0f);

		TRndPortalHull::Init();
		TRndPortalHull::Reset();
	}

	++s_refCounter;
}

// Frees the sector list, link pools and hull stacks when the last portal agent goes away.
void TRndPortalAgent::DestroyStatics() // FUNCTION: SHH 0x1110de50
{
	ASSERT(s_refCounter);

	if (--s_refCounter == 0)
	{


		delete s_pDummyDynamicsSector;
		delete[] s_pSector;

		s_linkPool.Shutdown();
		s_linkPairPool.Shutdown();
		s_linkMgrPool.Shutdown();

		s_sectorCnt = 0;
		s_pSunLight = 0;
		s_pSector = 0;
		s_pDummyDynamicsSector = 0;
		s_sectorCacheValid = false;
		TRndPortalHull::Destroy();
	}
}


// Allocates the two big stacks of planes and vertices that all portal hulls take their storage from.
void TRndPortalHull::Init() // FUNCTION: SHH 0x1110df40
{
	s_pPlaneStackBase = new TPlane[NUM_PORTAL_PLANES];
	s_pPositionStackBase = new TVector[NUM_PORTAL_POSITIONS];
	Reset();

}

// Frees the shared plane and vertex stacks.
void TRndPortalHull::Destroy() // FUNCTION: SHH 0x1110e020
{
	delete[] s_pPlaneStackBase;
	delete[] s_pPositionStackBase;
}

// Marks a sector as seen. With impostors on, hides the sectors it replaces, or itself if the eye is in one.
inline void TRndPortalHull::KnockOutImpostoredSectors(TRndSector* pSector, unsigned int sectorVisibilityFlags) // FUNCTION: SHH 0x1111f0a0
{

	pSector->m_smFlags |= sectorVisibilityFlags;

	pSector->m_smFlags &= ~SECTOR_VISIBILITY_UNTESTED;

	if (sectorVisibilityFlags & SECTOR_VISIBILITY_ALLOW_IMPOSTORS)
	{
		for (unsigned int i = 0; i < pSector->m_numSectorsToImpostor; ++i)
		{
			// NOTE: The original also reads the sector name while visiting its resource.
			const char* pSectorName = pSector->m_pSectorsToImpostor[i];

			TResource<TRndSector>& impostoredSector = pSector->m_pImpostoredSectors[i];

			if (impostoredSector.IsPtrValid())
			{
				if (impostoredSector->m_smFlags & SECTOR_VISIBILITY_NO_IMPOSTOR)
				{
					pSector->m_smFlags |= SECTOR_VISIBILITY_IMPOSTOR_HIDDEN;
				}
				else
				{
					impostoredSector->m_smFlags |= SECTOR_VISIBILITY_IMPOSTOR_HIDDEN;
					unsigned int numPortals = impostoredSector->m_numPortals;
					TRndPortal* pPortal = impostoredSector->m_pPortals;
					while (numPortals--)
					{
						pPortal->m_flags |= PORTAL_HIDDEN_BY_IMPOSTOR;
						++pPortal;
					}
				}
			}
		}
	}
}

// Sets up an empty hull for the view into some sectors, with storage from the shared stacks.
inline void TRndPortalHull::Init(TRndSector** ppSector, const unsigned int numSectors, const unsigned int numPlanes, const unsigned int numPositions, unsigned int sectorVisibilityFlags) // FUNCTION: SHH 0x1111efd0
{
	m_hull.InitPlanesAndVertices(numPlanes, s_pPlaneStack, numPositions, s_pPositionStack);
	m_ppSector = ppSector;
	m_numSectors = numSectors;
	if (sectorVisibilityFlags)
	{
		for (unsigned int i = 0; i < numSectors; ++i)
		{
			KnockOutImpostoredSectors(ppSector[i], sectorVisibilityFlags);
		}
	}
	s_pPlaneStack += numPlanes;
	s_pPositionStack += numPositions;


}

// Sets up the view into some sectors as a copy of the given hull; the vertices are shared, not copied.
inline void TRndPortalHull::Init(TRndSector** ppSector, const unsigned int numSectors, TRndConvexHull& hull, unsigned int sectorVisibilityFlags) // FUNCTION: SHH 0x1111ee80
{

	const unsigned int numPlanes = hull.NumPlanes();
	Init(ppSector, numSectors, numPlanes, hull.m_numVertices, sectorVisibilityFlags);

	for (unsigned int i = 0; i < numPlanes; ++i)
	{
		m_hull.Plane(i) = hull.GetPlane(i);
	}

	m_hull.m_name = hull.m_name;
	m_hull.m_numVertices = hull.m_numVertices;
	m_hull.m_planeFlags = hull.m_planeFlags;
	m_hull.m_pVertices = hull.m_pVertices;
	m_hull.m_bound = hull.m_bound;


}

// Opens or closes the portal. A change also flags the sunlight visibility as out of date.
void TRndPortal::SetActive(const bool isActive) // FUNCTION: SHH 0x1110e060
{
	const bool oldActive = m_bIsEnabled[0];
	if (oldActive != isActive)
	{
		TRndPortalAgent::InvalidateSunlightVisibility();
		m_bIsEnabled[0] = isActive;
	}







}

// Sets up the hull stacks and eight output lists. Dynamic and static renderables get separate lists, all
// volumetrics share one, and meshes, geometry, sectors and worlds get none of their own. The first agent also
// creates the shared static data.
TRndPortalAgent::TRndPortalAgent() // FUNCTION: SHH 0x1110e0a0
{
	InitLists(1, RND_PORTALLIST_MAX, 1);
	m_hullStackDepth = 0;
	m_pHullStack = new TRndPortalHull[MAX_PORTAL_HULLS];
	m_hullIndex = -1;
	m_pAntiHullStack = new TRndPortalHull[MAX_PORTAL_HULLS];
	m_antiHullIndex = -1;
	InitStatics();
	m_kdTreeAgent.SetPortalAgent(this);
	m_ppStaticCache = 0;
	m_bUseStaticMemForCache = false;
	m_visibilityThreshold = VISIBILITY_NOT_INVISIBLE;
	m_exclusionCameras.SetBits(0);
	m_eyeMask.SetBits(0);
	SetExecutionHints(0);
	for (unsigned int i = 0; i < RND_RENDERABLE_NUMTYPES; ++i)
	{
		m_renderableOutput[0][i] = &GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_renderableList;
		m_renderableOutput[1][i] = &GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList;
	}
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_renderableOutput[i][RND_RENDERABLE_VOLUMETRIC] = &GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0)->m_renderableList;
		m_renderableOutput[i][RND_RENDERABLE_MESH] = 0;
		m_renderableOutput[i][RND_RENDERABLE_GEOMETRY] = 0;
		m_renderableOutput[i][RND_RENDERABLE_SECTOR] = 0;
		m_renderableOutput[i][RND_RENDERABLE_WORLD] = 0;
	}
	m_ppCameraSectorsOverride = 0;
	m_cameraSectorsOverrideCount = 0;
	m_pCameraConvexHullOverride = 0;
	m_lodLevel = -1;













}

// Frees the hull stacks and gives up this agent's share of the static data.
TRndPortalAgent::~TRndPortalAgent() // FUNCTION: SHH 0x1110e3e0
{
	delete[] m_pHullStack;
	delete[] m_pAntiHullStack;
	DestroyStatics();


}

// Clears the temporary visibility flags of all sectors and portals. bClearStack also empties the hull storage.
inline void TRndPortalAgent::CleanHullStack(bool bClearStack) // FUNCTION: SHH 0x1111eb80
{

	for (unsigned int i = 0; i < s_sectorCnt; ++i)
	{
		TRndSector* pSector = s_pSector[i];

		pSector->m_smFlags &= ~SECTOR_VISIBILITY_TEMPORARY_FLAGS;



		TRndPortal* pPortals = pSector->m_pPortals;
		unsigned int numPortals = pSector->m_numPortals;
		for (unsigned int j = 0; j < numPortals; ++j)
		{
			pPortals[j].m_flags &= ~PORTAL_HIDDEN_BY_IMPOSTOR;
		}



		TRndPortal* pAntiPortals = pSector->m_pAntiPortals;
		unsigned int numAntiPortals = pSector->m_numAntiPortals;
		for (unsigned int j = 0; j < numAntiPortals; ++j)
		{
			pAntiPortals[j].m_flags &= ~ANTIPORTAL_TEMPORARY_FLAG;
		}
	}


	for (unsigned int i = 0; i < s_numSkyboxSectors; ++i)
	{
		s_pSkyBoxSectors[i]->m_smFlags &= ~SECTOR_VISIBILITY_TEMPORARY_FLAGS;
	}
	if (s_pDummyDynamicsSector)
	{
		s_pDummyDynamicsSector->m_smFlags &= ~SECTOR_VISIBILITY_TEMPORARY_FLAGS;
	}
	if (bClearStack)
	{
		TRndPortalHull::Reset();
	}
}

// Drops the light caches of all sectors; can also take a sector that is going away off the sector list.
void TRndPortalAgent::FreeCachedSectorLight(TRndSector* pLightSector, bool bRemoveFromSectorList) // FUNCTION: SHH 0x1110e4a0
{

	if (bRemoveFromSectorList)
	{
		s_sectorCacheValid = false;
	}


	TRndLight** ppDeletedLights = static_cast<TRndLight**>(TRndStackPool::Push(MAX_MANAGEABLE_LIGHTS * sizeof(TRndLight*), RND_MEM_ALIGN_16));
	unsigned int numDeletedLights = 0;

	for (unsigned int i = 0; i < s_sectorCnt; i++)
	{
		TRndSceneLink* pLightLink = s_pSector[i]->m_smStaticLightList.GetHead();

		while (pLightLink)
		{
			TRndLight* pLight = static_cast<TRndLight*>(pLightLink->m_pData);

			if (!(pLight->m_flags & RND_LIGHT_FLAG_ONDELETELIST))
			{
				ASSERTMSG(numDeletedLights < MAX_MANAGEABLE_LIGHTS, "Cannot delete this light cache!");

				pLight->m_flags |= RND_LIGHT_FLAG_ONDELETELIST;

				ppDeletedLights[numDeletedLights++] = pLight;
			}

			pLightLink = pLightLink->m_pNext;
		}
	}


	for (unsigned int i = 0; i < numDeletedLights; i++)
	{
		CleanLightCache(ppDeletedLights[i]);

		ppDeletedLights[i]->m_flags &= ~RND_LIGHT_FLAG_ONDELETELIST;
	}




	TRndStackPool::Pop();

	for (unsigned int i = 0; i < s_sectorCnt; i++)
	{
		s_pSector[i]->m_smFlags &= ~4;


		s_pSector[i]->m_smStaticLightList.Clear();
	}
	for (unsigned int i = 0; i < s_numSkyboxSectors; i++)
	{
		s_pSkyBoxSectors[i]->m_smFlags &= ~4;
		s_pSkyBoxSectors[i]->m_smStaticLightList.Clear();
		s_pSunLight = 0;
		s_bSunLightIsStatic = false;
	}

	if (bRemoveFromSectorList)
	{
		for (unsigned int i = 0; i < s_sectorCnt; i++)
		{
			if (s_pSector[i] == pLightSector)
			{
				for (unsigned int j = i; j < s_sectorCnt - 1; j++)
					s_pSector[j] = s_pSector[j + 1];


				s_sectorCnt--;




				break;
			}
		}

		for (unsigned int i = 0; i < s_numSkyboxSectors; i++)
		{
			if (s_pSkyBoxSectors[i] == pLightSector)
			{
				for (unsigned int j = i; j < s_numSkyboxSectors - 1; j++)
					s_pSkyBoxSectors[j] = s_pSkyBoxSectors[j + 1];
				s_numSkyboxSectors--;
				break;
			}
		}
	}


	for (unsigned int i = 0; i < s_sectorCnt; i++)
	{
		TRndSector* pSector = s_pSector[i];
		unsigned int numProjectorLights = pSector->m_numProjectorLights;
		TRndProjectorLight* pProjectorLight = pSector->m_pProjectorLights;
		while (numProjectorLights--)
		{
			unsigned int numSubLights = 1;
			TRndProjectorLight** ppSubLight = pProjectorLight->m_pSubLight;
			if (pProjectorLight->m_type == RND_LIGHT_OMNI)
				numSubLights = 6;

			for (unsigned int j = 0; j < numSubLights; j++)
			{
				TRndProjectorLight* pSubLight = *ppSubLight;
				TRndSceneLinkManager* pObjLinkMngr = pSubLight->m_pStaticCache;

				if (pSubLight && pObjLinkMngr)
				{


					ASSERTMSG(pObjLinkMngr->GetHead() == NULL, "This should be null!");


					s_linkMgrPool.Free(pObjLinkMngr);

					pSubLight->m_pStaticCache = 0;
				}
			}

			++pProjectorLight;
		}

		unsigned int numPixelLights = pSector->m_numPixelLights;
		TRndPixelLight* pPixelLights = pSector->m_pPixelLights;
		while (numPixelLights--)
		{
			TRndSceneLinkManager* pObjLinkMngr = pPixelLights->m_pStaticCache;

			if (pObjLinkMngr)
			{


				ASSERTMSG(pObjLinkMngr->GetHead() == NULL, "This should be null!");


				s_linkMgrPool.Free(pObjLinkMngr);

				pPixelLights->m_pStaticCache = 0;
			}

			++pPixelLights;
		}
	}
}


// Works out which sectors a light reaches and links the light to each of them. A static light with a stored
// object list uses that list; any other light starts from its own sectors and, if m_affectsSector is AUTOMATIC,
// also looks through the portals. Links of static lights are kept between frames, links of movable lights only
// last for this frame. Lights that are not real-time are skipped.
void TRndPortalAgent::AssociateLightWithSectorsAndEnvironmentGeometry(TRndLight* pLight, TRndSector* pSector) // FUNCTION: SHH 0x1110ea50
{
	if (!pLight->IsRealTime())
		return;
	TRndCameraBase* pCameraBase;
	TRndConvexHull* pFrustum;
	float yProjection;
	bool bCameraIsSun = false;

	if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
	{
		TRndProjectorLight* pProjector = (TRndProjectorLight*)pLight;

		pFrustum = &pProjector->GetFrustumHull(false);
		yProjection = pProjector->GetProjMatrix().ry.y;

		pCameraBase = pProjector;

		if (pProjector->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH))
			bCameraIsSun = true;
	}
	else
	{
		TRndPixelLight* pPixLight = (TRndPixelLight*)pLight;

		pFrustum = &pPixLight->GetFrustumHull(false);
		yProjection = 1.0f;

		pCameraBase = pPixLight;
	}

	bool bUseSceneManagement = true;

	if (pLight->m_transformability == RND_LIGHT_TRANFORMABILITY_STATIC && pLight->m_objectCache.m_pStaticObjects)
	{
		TRndLightObjectCacheElement* pCachedNames = pLight->m_objectCache.m_pStaticObjects;
		unsigned __int64 lightProcessStamp = pLight->m_objectCache.m_mysProcessStamp;
		int count = pLight->m_objectCache.m_numStaticObjects;
		TRndSceneLinkManager* pStaticList = s_linkMgrPool.New();

		ASSERTMSG(pStaticList, "Out of link memory!");

		pLight->m_pStaticCache = pStaticList;
		bUseSceneManagement = false;

		while (count--)
		{
			TRndSector* pUseSector = 0;
			unsigned int sectorIdx;



			for (unsigned int i = 0; i < s_sectorCnt; i++)
			{

				if (pCachedNames->m_sectorName == s_pSector[i]->GetName() && s_pSector[i]->m_mysProcessStamp == lightProcessStamp)
				{


					if (pLight->m_affectsSector == RND_LIGHT_AFFECTSSECTOR_ONLY_PARENT && s_pSector[i] != pLight->m_pParentSector)
						break;

					pUseSector = s_pSector[i];
					sectorIdx = i;


					if (!(pUseSector->m_smFlags & 8))
					{
						TRndSceneLink* pLink = s_linkPool.New();

						ASSERTMSG(pLink, "Out of link memory!");


						pLink->m_pData = pLight;
						pLink->m_type = RND_SCENELINK_STATIC_LIGHT;


						pUseSector->m_smStaticLightList.AddLink(pLink);

						pUseSector->m_smFlags |= 8;
					}

					break;
				}
			}

			if (pUseSector)
			{
				TRndSceneLink* pStaticLink = s_linkPool.New();

				if (pStaticLink)
				{
					TRndMeshStatic* pMesh = pUseSector->m_pModels[pCachedNames->m_modelIndex]->GetMesh(pCachedNames->m_meshIndex);

					pStaticLink->m_pData = static_cast<TRndStaticRenderable*>(pMesh);
					pStaticLink->m_type = RND_SCENELINK_RENDERABLE;

					pStaticList->AddLink(pStaticLink);
				}
				else
				{
					TRndSceneLink* pElement = pStaticList->GetHead();
					while (pElement) { s_linkPool.Free(pElement); pElement = pElement->m_pNext; }

					TRndSceneLinkManager& linkMngr = pUseSector->m_smStaticLightList;
					TRndSceneLink* pLink = linkMngr.BeginIterator();
					while (pLink)
					{
						if (pLink->m_pData == pLight)
						{
							linkMngr.DeleteElement();
							s_linkPool.Free(pLink);
						}
						pLink = linkMngr.NextElement();
					}
					linkMngr.EndIterator();


					s_linkMgrPool.Free(pStaticList);
					pLight->m_pStaticCache = 0;
					pUseSector->m_smFlags &= ~8;
					bUseSceneManagement = true;
					break;
				}
			}
			pCachedNames++;
		}
	}





















	if (bUseSceneManagement)
	{
		TRndSector** pCameraSector = (TRndSector**)TRndStackPool::Alloc((s_sectorCnt + 1) * sizeof(TRndSector*), RND_MEM_ALIGN_16);
		unsigned int secCnt = GetCameraSectors(pCameraBase, pCameraSector, bCameraIsSun);


		PushHullStack(pCameraSector, secCnt, *pFrustum, 3);
		{
			if (pLight->m_affectsSector == RND_LIGHT_AFFECTSSECTOR_AUTOMATIC)
			{

				s_bDrawPortal = false;
				GatherAntiPortalsAndPortalHulls(pCameraBase, yProjection, bCameraIsSun, 1, bCameraIsSun != false);
			}


			int hullCnt;
			TRndPortalHull* pHull = GetHullBase(hullCnt);

			while (hullCnt--)
			{
				TRndSector** ppSector = pHull->m_ppSector;
				unsigned int numSectors = pHull->m_numSectors;

				while (numSectors--)
				{
					TRndSector* pLightSector = *ppSector++;


					if (pLightSector->m_type != RND_SECTOR_SKYBOX && !(pLightSector->m_smFlags & 8))
					{

						if (pLight->m_transformability == RND_LIGHT_TRANFORMABILITY_STATIC)
						{
							TRndSceneLinkPairManager* pSectorMgr = pLight->m_pSectorCache;
							TRndSceneLink* pLink = s_linkPool.New();


							if (pLight->m_pParentSector && !pLight->m_pStaticCache)
							{
								TRndSceneLinkManager* pStaticList = s_linkMgrPool.New();

								ASSERTMSG(pStaticList, "Out of link memory!");



								pLight->m_pStaticCache = pStaticList;
							}

							ASSERTMSG(pLink, "Out of link memory!");


							if (pSectorMgr)
							{

								TRndSceneLinkPair* pSectorLink = s_linkPairPool.New();

								ASSERTMSG(pSectorLink, "Out of link memory!");

								pSectorLink->m_pData1 = &pLightSector->m_smStaticLightList;
								pSectorLink->m_pData2 = pLink;

								pSectorMgr->AddLink(pSectorLink);
							}


							pLink->m_pData = pLight;
							pLink->m_type = RND_SCENELINK_STATIC_LIGHT;

							pLightSector->m_smStaticLightList.AddLink(pLink);

						}
						else
						{
							TRndSceneLink* pLink = (TRndSceneLink*)TRndStackPool::Alloc(sizeof(TRndSceneLink), RND_MEM_ALIGN_16);

							pLink->m_pData = pLight;
							pLink->m_type = RND_SCENELINK_DYNAMIC_LIGHT;

							pLightSector->m_smDynamicLightList.AddLink(pLink);
						}


						pLightSector->m_smFlags |= 8;
					}
				}
				pHull++;
			}
		}
		PopHullStack();


		if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL)
			((TRndPixelLight*)pLight)->ReleaseID();
		else
			((TRndProjectorLight*)pLight)->ReleaseID();
	}
}

// Fits the sun around the world, then links the sector and scene lights to sectors, except exclusive ones.
void TRndPortalAgent::GatherLights(const TVector& worldCentre, const float worldRadius) // FUNCTION: SHH 0x1110f640
{
	unsigned int sectorCnt = s_sectorCnt;
	TRndSector** ppSector = s_pSector;
	TRndSceneLink* runner;



	if (s_numSkyboxSectors)
	{
		for (unsigned int i = 0; i < s_numSkyboxSectors; i++)
		{
			TRndSector* pSkyBoxSector = s_pSkyBoxSectors[i];

			if (!(pSkyBoxSector->m_smFlags & 4))
			{
				unsigned int numProjectorLights = pSkyBoxSector->m_numProjectorLights;
				TRndProjectorLight* pProjectorLight = pSkyBoxSector->m_pProjectorLights;


				while (numProjectorLights--)
				{
					unsigned int numSubProjectors = 1;
					TRndProjectorLight** ppLightFace = pProjectorLight->m_pSubLight;


					if (pProjectorLight->m_flags & RND_LIGHT_FLAG_SUNLIGHT)
					{
						ASSERTMSG(pProjectorLight->IsOrthogonal(), "Sunlight MUST be orthogonal!!!");
						ASSERTMSG(s_pSunLight==NULL, "We cannot have two large lights!!!");

						s_pSunLight = pProjectorLight;
						s_bSunLightIsStatic = true;


						TMatrix4 projMatrix = pProjectorLight->GetMatrix();
						float diameter = worldRadius * 2.0f;

						projMatrix.rl = worldCentre + projMatrix.rz * -worldRadius;

						pProjectorLight->UnlockForEdit();
						pProjectorLight->SetMatrix(projMatrix);
						pProjectorLight->SetNearClip(10.0f);
						pProjectorLight->SetFarClip(diameter);
						pProjectorLight->SetAspectRatio(1.0f);
						pProjectorLight->SetFOV(diameter);
						pProjectorLight->m_name = TIDString("SunLight");
						pProjectorLight->LockForEdit();

					}
				}

				pSkyBoxSector->m_smFlags |= 4;

			}
		}


		if (s_pSunLight && s_bCacheSunlightSectors)
		{
			s_bCacheSunlightSectors = false;
		}
	}

	while (sectorCnt--)
	{
		TRndSector* pSector = *ppSector;

		unsigned int numProjectorLights = pSector->m_numProjectorLights;
		TRndProjectorLight* pProjectorLight = pSector->m_pProjectorLights;
		const bool bCacheLights = !(pSector->m_smFlags & 4);


		while (numProjectorLights--)
		{


			if (!(pProjectorLight->m_flags & RND_LIGHT_FLAG_SUNLIGHT))
			{
				pProjectorLight->m_atlas.NewFrame();


				if (bCacheLights)
				{
					unsigned int numSubProjectors = 1;
					TRndProjectorLight** ppLightFace = pProjectorLight->m_pSubLight;

					if (pProjectorLight->m_type == RND_LIGHT_OMNI)
						numSubProjectors = 6;


					for (unsigned int side = 0; side < numSubProjectors; side++)
					{
						TRndProjectorLight* pLightFace = *ppLightFace;

						if (pLightFace)
						{
							if (side > 0)
							{
								TMatrix3 rotational, result;

								rotational.rx = pProjectorLight->GetMatrix().rx;
								rotational.ry = pProjectorLight->GetMatrix().ry;
								rotational.rz = pProjectorLight->GetMatrix().rz;

								Matrix3Mul(&result, &s_orientationMtx[side], &rotational);

								pLightFace->GetEditableMatrix().rx = result.rx;
								pLightFace->GetEditableMatrix().ry = result.ry;
								pLightFace->GetEditableMatrix().rz = result.rz;
								pLightFace->GetEditableMatrix().rl = pProjectorLight->GetMatrix().rl;
							}


							AssociateLightWithSectorsAndEnvironmentGeometry(pLightFace, pSector);
							CleanHullStack(true);
						}

						ppLightFace++;
					}
				}
			}


			pProjectorLight++;
		}

		if (bCacheLights)
		{
			unsigned int numPixelLights = pSector->m_numPixelLights;
			TRndPixelLight* pPixelLights = pSector->m_pPixelLights;

			while (numPixelLights--)
			{
				AssociateLightWithSectorsAndEnvironmentGeometry(pPixelLights, pSector);
				CleanHullStack(true);

				pPixelLights++;
			}


			pSector->m_smFlags |= 4;
		}

		ppSector++;
	}

	runner = m_pInputLists[0]->m_lightList.GetHead();

	while (runner)
	{
		TRndLight* pLight = (TRndLight*)runner->m_pData;



		ASSERT(pLight);

		if (!(pLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE))
		{
			if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
			{
				unsigned int numSubProjectors = 1;
				TRndProjectorLight* pProjectorLight = (TRndProjectorLight*)pLight;
				TRndProjectorLight** ppLightFace = pProjectorLight->m_pSubLight;


				pProjectorLight->m_atlas.NewFrame();

				if (pProjectorLight->m_type == RND_LIGHT_OMNI)
					numSubProjectors = 6;

				for (unsigned int side = 0; side < numSubProjectors; side++)
				{
					TRndProjectorLight* pLightFace = *ppLightFace;

					if (pLightFace)
					{
						if (side > 0)
						{
							TMatrix3 rotational, result;

							rotational.rx = pProjectorLight->GetMatrix().rx;
							rotational.ry = pProjectorLight->GetMatrix().ry;
							rotational.rz = pProjectorLight->GetMatrix().rz;

							Matrix3Mul(&result, &s_orientationMtx[side], &rotational);

							pLightFace->GetEditableMatrix().rx = result.rx;
							pLightFace->GetEditableMatrix().ry = result.ry;
							pLightFace->GetEditableMatrix().rz = result.rz;
							pLightFace->GetEditableMatrix().rl = pProjectorLight->GetMatrix().rl;
						}

						AssociateLightWithSectorsAndEnvironmentGeometry(pLightFace, 0);
						CleanHullStack(true);
					}
					ppLightFace++;
				}
			}
			else if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL)
			{
				AssociateLightWithSectorsAndEnvironmentGeometry(pLight, 0);
				CleanHullStack(true);
			}
		}
		runner = runner->m_pNext;
	}
}

// Adds every visible scene object to the sectors it is in, so that it is only drawn where a sector can be seen.
// Objects that don't use sectors go to the dummy sector, and hidden ones forget their sectors.
void TRndPortalAgent::PutObjectsInSectors() // FUNCTION: SHH 0x11110470
{
	TRndLinkManager& dynamicsList = s_pDummyDynamicsSector->m_smRenderableList;
	TRndSceneLink* pSceneLink = m_pInputLists[0]->m_renderableList.GetHead();
	while (pSceneLink)
	{
		TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(pSceneLink->m_pData);
		TRndDynamicRenderable* pObject = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
		pRenderable->m_renderListFlags &= pRenderable->m_persistentListFlags;
		if (pObject)
		{
			pObject->ClearSceneManagementFlags();
			if (!pObject->IsInvisible())
			{
				bool bTemporarilyHidden = (pObject->m_stateFlags & 8) != 0;
				pObject->RemoveStateFlag(8, 0);
				if (pObject->IsSectorable())
				{
					TRndSectorList& sectors = pObject->m_currentSectors;
					if (bTemporarilyHidden)
					{
						pObject->RemoveStateFlag(0x20000, 0);
						sectors.Clear();
					}
					else
					{
						pObject->AddStateFlag(0x20000, 0);
					}
					if (!sectors.IsValid() || !s_sectorCacheValid)
						GetObjectSectors(pRenderable, sectors);
					for (int i = 0; i < 8; i++)
					{
						unsigned int sectorIndex = sectors.GetIndex(i);
						if (sectorIndex == 0xff)
							break;
						TRndSector* pSector = s_pSector[sectorIndex];
						TRndLink* pLink = static_cast<TRndLink*>(TRndStackPool::Alloc(sizeof(TRndLink), RND_MEM_ALIGN_16));
						if (pLink)
						{
							pLink->m_pData = pRenderable;
							pSector->m_smRenderableList.AddLink(pLink);
							if (pSector->m_bApplyAmbientTint)
								pRenderable->VisualHint_Tint(1.0f, pSector->m_ambientTint, pSector->m_ambientAdd, true);
						}
					}
				}
				else
				{
					TRndLink* pLink = static_cast<TRndLink*>(TRndStackPool::Alloc(sizeof(TRndLink), RND_MEM_ALIGN_16));
					if (pLink)
					{
						pLink->m_pData = pRenderable;
						dynamicsList.AddLink(pLink);
					}
				}
				if (pObject->m_type == RND_RENDERABLE_MODEL)
				{
					TRndModel* pModel = static_cast<TRndModel*>(pObject);
					TArray<TRndLight*>& exclusionLights = pModel->m_dExclusionLights;
					unsigned int numLights = exclusionLights.Length();
					TRndSMData modelLightExclusionFlags(0);
					for (unsigned int i = 0; i < numLights; i++)
					{
						TRndLight* pLight = exclusionLights.At(i);
						modelLightExclusionFlags.SetBit(pLight->GetLightID());
					}
					pModel->m_lightReceiverExclusionFlags = modelLightExclusionFlags;
					pModel->m_shadowCasterExclusionFlags = modelLightExclusionFlags;
					pModel->m_sunSweep.m_pVertices = 0;
				}
			}
			else
			{
				pObject->m_currentSectors.Clear();
			}
		}
		pSceneLink = pSceneLink->m_pNext;
	}















































}
#include "../debugandprofile/RndDebug.h"
// Adds a sector to this frame's sector or skybox list, tints its models and grows the world bounds.
void TRndPortalAgent::CacheSector(TRndSector* pSector, TBoundBox& worldBound) // FUNCTION: SHH 0x11110820
{
	pSector->ClearSceneManagementFlags();

	if (pSector->m_type != RND_SECTOR_SKYBOX)
	{
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_SECTORBOUNDS))
		{

			TRndDebug::DrawSectorBoxes(pSector);
		}


		if (pSector->m_bApplyAmbientTint)
		{
			const TRGB& ambientTint = pSector->m_ambientTint;
			const TRGB& ambientOffset = pSector->m_ambientAdd;
			unsigned int numModels = pSector->m_numModels;
			TResource<TRndModel>* pModelArray = pSector->m_pModels;



			while (numModels--)
			{
				TResource<TRndModel> pModel = *pModelArray;
				pModel->VisualHint_Tint(1.0f, ambientTint, ambientOffset, true);
				++pModelArray;
			}
		}



		if (!pSector->IsInvisible())
		{
			if (pSector->m_smFlags & 0x10)
			{
				s_pSector[--s_impostorableIndex] = pSector;
			}
			else
			{
				pSector->m_smSectorId = s_sectorCnt;
				s_pSector[s_sectorCnt++] = pSector;
			}

			++s_validSectorCnt;
		}
		if (pSector->m_type != RND_SECTOR_OUTDOORIMPOSTOR && pSector->m_type != RND_SECTOR_INDOORIMPOSTOR)
		{
			worldBound += pSector->m_boundBox[0];
		}
	}
	else
	{
		ASSERTMSG(s_numSkyboxSectors < RND_SKYBOXSECTORS_MAX, "Too many skybox sectors!");
		s_pSkyBoxSectors[s_numSkyboxSectors++] = pSector;
	}
}
void TRndPortalAgent::PreCacheStatic() // FUNCTION: SHH 0x11110a40
{



	TTimerManager::PushTimer(__FILE__, __LINE__, "Portal_PreCache");



	if (!s_sectorCacheValid)
		ResetLightAssociations();


	s_pDummyDynamicsSector->ClearSceneManagementFlags();

	s_numSkyboxSectors = 0;
	s_sectorCnt = 0;
	s_validSectorCnt = 0;
	s_impostorableIndex = MAX_PORTAL_SECTORS;
	if (!s_bSunLightIsStatic)
		s_pSunLight = 0;



	TRndSceneLink* runner = m_pInputLists[0]->m_renderableList.GetHead();
	TBoundBox worldBound;

	worldBound.m_vMin = TVectorP(FLT_MAX, FLT_MAX, FLT_MAX);
	worldBound.m_vMax = TVectorP(-FLT_MAX, -FLT_MAX, -FLT_MAX);

	while (runner)

	{
		TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);

		TRndRenderableType renderableType = pRenderable->GetRenderableType();



		ASSERTMSG(renderableType!=RND_RENDERABLE_MESH, "No Mesh should be added apart from Model this stage!!!\n");
		ASSERTMSG(renderableType!=RND_RENDERABLE_GEOMETRY, "No Geometry should be added apart from Model this stage!!!\n");

		if (renderableType == RND_RENDERABLE_WORLD)
		{
			TRndWorld* pWorld = static_cast<TRndWorld*>(pRenderable);
			unsigned int numSectors = pWorld->GetNumOfSectors();

			for (unsigned int i = 0; i < numSectors; ++i)
			{
				TRndSector* pSector = pWorld->GetSector(i).GetPtr();
				if (pSector)
					CacheSector(pSector, worldBound);
			}
		}

		else if (renderableType == RND_RENDERABLE_SECTOR)
			CacheSector(static_cast<TRndSector*>(pRenderable), worldBound);


		runner = runner->m_pNext;
	}


	if (s_sectorCnt == 0)
	{
		s_pDummyDynamicsSector->m_smSectorId = 0;
		s_pSector[s_sectorCnt++] = s_pDummyDynamicsSector;
	}


	for (unsigned int i = s_impostorableIndex; i < MAX_PORTAL_SECTORS; ++i)

	{
		s_pSector[i]->m_smSectorId = s_sectorCnt;
		s_pSector[s_sectorCnt++] = s_pSector[i];
	}




	s_allSectorsBottom = TVector(worldBound.m_vMin);
	s_allSectorsTop = TVector(worldBound.m_vMax);
	TVector centre = (s_allSectorsBottom + s_allSectorsTop) * 0.5f;
	TVector delta = s_allSectorsTop - centre;
	float radius = sqrtf(delta.LengthSquared());


	GatherLights(centre, radius);





	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Adds the movable models of all sectors to the scene, then sorts every scene object into its sectors.
void TRndPortalAgent::PreCacheDynamic() // FUNCTION: SHH 0x11111230
{

	TTimerManager::PushTimer(__FILE__, __LINE__, "Portal_PreCache");
	for (unsigned int i = 0; i < s_sectorCnt; ++i)
	{
		TRndSector* pSector = s_pSector[i];
		if (!pSector->IsGhosted())
		{
			unsigned int numModels = pSector->m_numModels;
			TResource<TRndModel>* ppModel = pSector->m_pModels;
			while (numModels--)
			{
				TResource<TRndModel> pModel = *ppModel;
				if (!(pModel->m_flags & 1))
				{
					m_pInputLists[0]->m_renderableList.CreateAndAddLink(pModel.GetPtr(), RND_SCENELINK_RENDERABLE);
				}
				++ppModel;
			}
		}
	}
	PutObjectsInSectors();
	s_sectorCacheValid = true;

















	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Centres the skybox models on the camera and scales them to just fit inside the far clip distance.
void TRndPortalAgent::ProcessSkyBox() // FUNCTION: SHH 0x11111370
{
	for (unsigned int i = 0; i < s_numSkyboxSectors; i++)
	{
		TRndSector* pSector = s_pSkyBoxSectors[i];
		TRndCamera* pCamera = TRndCameraState::GetCurrent();
		float farClip = pCamera->GetFarClip();
		unsigned int numModels = pSector->m_numModels;
		TResource<TRndModel>* pModelArray = pSector->m_pModels;
		TVector camPos = pCamera->GetMatrix().GetTranslation();
		while (numModels--)
		{
			TResource<TRndModel>& pModel = *pModelArray;
			const TBoundSphere& sphere = pModel->GetTemplateBoundSphere();
			float radius = sphere.GetRadius();
			float scale = (farClip - 10.0) / radius;
			TVector offset = camPos - sphere.GetCenter() * scale;
			TMatrix4 worldMtx(TVector(scale, 0.0f, 0.0f), TVector(0.0f, scale, 0.0f), TVector(0.0f, 0.0f, scale), offset);
			pModel->SetWorldTransform(worldMtx, TVector::ZERO);
			++pModelArray;
		}
		pSector->m_smFlags &= ~0x1420;
	}
	for (unsigned int i = 0; i < s_sectorCnt; i++)
		s_pSector[i]->m_smFlags &= ~0x1420;












}

// Drops the light caches of all sectors, so that every light is linked to its sectors again.
void TRndPortalAgent::ResetLightAssociations() // FUNCTION: SHH 0x11111750
{
	for (unsigned int i = 0; i < s_sectorCnt; ++i)
	{
		TRndSector* pSector = s_pSector[i];
		FreeCachedSectorLight(pSector, false);
	}


}

// Removes a light from all sectors that cached it and frees its cached list of static objects.
void TRndPortalAgent::CleanLightCache(TRndLight* pLight) // FUNCTION: SHH 0x111117a0
{


	TRndSceneLinkPairManager* pSectorMgr = pLight->m_pSectorCache;

	if (pSectorMgr)
	{
		TRndSceneLinkPair* pSectorLink = pSectorMgr->GetHead();


		while (pSectorLink)
		{
			TRndSceneLinkManager* pLinkMngr = static_cast<TRndSceneLinkManager*>(pSectorLink->m_pData1);
			TRndSceneLink* pLightLink = static_cast<TRndSceneLink*>(pSectorLink->m_pData2);


			pLinkMngr->RemoveLink(pLightLink);


			s_linkPool.Free(pLightLink);

			pSectorMgr->RemoveLink(pSectorLink);
			s_linkPairPool.Free(pSectorLink);
			pSectorLink = pSectorLink->m_pNext;
		}



		pSectorMgr->Clear();
	}

	else
	{
		for (int i = 0; i < s_sectorCnt; ++i)
		{

			TRndSceneLinkManager& linkMngr = s_pSector[i]->m_smStaticLightList;
			TRndSceneLink* pLightLink = linkMngr.BeginIterator();



			while (pLightLink)
			{
				TRndLight* pCachedLight = static_cast<TRndLight*>(pLightLink->m_pData);

				if (pLight == pCachedLight)
				{
					linkMngr.DeleteElement();
					s_linkPool.Free(pLightLink);
				}

				pLightLink = linkMngr.NextElement();
			}



			linkMngr.EndIterator();
		}
	}


	TRndSceneLinkManager* pObjLinkMngr = pLight->m_pStaticCache;
	if (pObjLinkMngr)
	{
		TRndSceneLink* pObjLink = pObjLinkMngr->GetHead();
		while (pObjLink)
		{
			s_linkPool.Free(pObjLink);
			pObjLink = pObjLink->m_pNext;
		}


		s_linkMgrPool.Free(pObjLinkMngr);
	}

	pLight->m_pStaticCache = 0;


	if (pLight->m_flags & RND_LIGHT_FLAG_SUNLIGHT)
		s_pSunLight = 0;
}

// Flags that a portal was opened or closed. UpdateGridProjectors() gets the flag but ignores it.
void TRndPortalAgent::InvalidateSunlightVisibility() // FUNCTION: SHH 0x11111a00
{
	s_bCacheSunlightSectors = true;
}

// Splits the sun into projector lights around the camera and links each of them to its sectors.
void TRndPortalAgent::CreateSunLight() // FUNCTION: SHH 0x11111a10
{



	if (s_pSunLight)
	{
		TRndProjectorLight* pLightList[32];


		unsigned int numLights = TRndShadowMapAgent::UpdateGridProjectors(TRndCameraState::GetCurrent(), s_pSunLight, pLightList, s_bCacheSunlightSectors);

		ePlaneClipTest oldVisThresh = m_visibilityThreshold;



		TRndProjectorLight* pPreviousSunLight = s_pSunLight;
		for (int i = 0; i < numLights; ++i)
		{
			CleanLightCache(pLightList[i]);
		}
		s_pSunLight = pPreviousSunLight;
		for (int i = 0; i < numLights; ++i)
		{
			m_visibilityThreshold = VISIBILITY_NOT_INVISIBLE;
			CleanHullStack(false);
			AssociateLightWithSectorsAndEnvironmentGeometry(pLightList[i], 0);
		}
		m_visibilityThreshold = oldVisThresh;
	}
	else
	{
		TRndShadowMapAgent::UpdateGridProjectors(0, 0, 0, s_bCacheSunlightSectors);
	}
}

// Starts a new level of hulls whose first hull is the given view into the given sectors.
void TRndPortalAgent::PushHullStack(TRndSector** ppSector, const unsigned int numSectors, TRndConvexHull& hull, unsigned int sectorVisibilityFlags) // FUNCTION: SHH 0x11111b40
{




	ASSERTMSG(m_hullStackDepth < RND_PORTAL_STACK_DEPTH, "Hull stack too deep!");
	m_hullIndexStack[m_hullStackDepth].m_hullIndex = m_hullIndex;
	m_hullIndexStack[m_hullStackDepth].m_antiHullIndex = m_antiHullIndex;
	++m_hullStackDepth;
	++m_hullIndex;
	m_pHullStack[m_hullIndex].Init(ppSector, numSectors, hull, sectorVisibilityFlags);

}

// Drops the hulls and anti-portal hulls of the current level. Does nothing if the stack is empty.
void TRndPortalAgent::PopHullStack() // FUNCTION: SHH 0x11111c70
{
	if (m_hullStackDepth)
	{
		--m_hullStackDepth;
		m_hullIndex = m_hullIndexStack[m_hullStackDepth].m_hullIndex;
		m_antiHullIndex = m_hullIndexStack[m_hullStackDepth].m_antiHullIndex;
	}

}

// Returns the current level's view hulls, first the one from PushHullStack(); hullCount gets their number.
TRndPortalHull* TRndPortalAgent::GetHullBase(int& hullCount) // FUNCTION: SHH 0x11111ce0
{
	int start = m_hullIndexStack[m_hullStackDepth - 1].m_hullIndex + 1;
	hullCount = m_hullIndex + 1 - start;
	return m_pHullStack + start;


}

// Returns the current level's anti-portal hulls; hullCount gets their number.
TRndPortalHull* TRndPortalAgent::GetAntiHullBase(int& hullCount) // FUNCTION: SHH 0x11111d30
{
	int start = m_hullIndexStack[m_hullStackDepth - 1].m_antiHullIndex + 1;
	hullCount = m_antiHullIndex + 1 - start;
	return m_pAntiHullStack + start;


}

// Builds the view volume seen through a clipped portal, or returns null if it is flat or the stack is full.
TRndPortalHull* TRndPortalAgent::ConstructPortalHull(TRndPortal* pParentPortal, TVector* pInPoints, const int numInPoints, const TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // FUNCTION: SHH 0x11111d80
{

	if (m_hullIndex >= MAX_PORTAL_HULLS - 1)
		return 0;

	TRndPortalHull& hullElement = m_pHullStack[++m_hullIndex];
	int planeNum = 0;
	TRndConvexHull& hull = hullElement.m_hull;
	TVector p1 = pInPoints[0];
	TVector firstPoint = p1;
	TVector secondPoint = pInPoints[1];
	int numPoints = numInPoints - 1;
	const TRndConvexHull& eyeHull = ourEyeHull.m_hull;
	const TPlane& farPlane = eyeHull.GetPlane(eyeHull.NumPlanes() - 2);
	TVector eye = eyeData.m_camPos;
	TVector* pPoints = pInPoints + 1;




	hullElement.Init(reinterpret_cast<TRndSector**>(&pParentPortal->m_pAdjacentSector.m_pResBase->m_pData),
		1, numPoints + 3, numInPoints * 2, eyeData.m_bSectorVisibilityFlags);


	hullElement.SetName(pParentPortal->m_pName);

	hull.m_planeFlags = PORTAL_HULL_HAS_PLANES;

	if (!(eyeHull.m_planeFlags & PORTAL_HULL_PARALLEL))
	{

		while (numPoints--)
		{
			TVector p2 = *pPoints++;


			if (!hull.ComputePlane(planeNum, p1, eye, p2))
			{
				--m_hullIndex;
				return 0;

			}
			++planeNum;
			p1 = p2;
		}


		if (!hull.ComputePlane(planeNum, p1, eye, firstPoint))
		{
			--m_hullIndex;
			return 0;


		}
		++planeNum;


		if (!eyeData.m_bCameraIsLight)
		{

			TVector* pFrustumPoints = hull.m_pVertices;

			for (unsigned int i = 0; i < static_cast<unsigned int>(numInPoints); ++i)
			{
				TVector point = pInPoints[i];
				TVector eyeToPoint = point - eye;
				TVector normal = eyeToPoint.Normal();


				pFrustumPoints[i] = point;


				pFrustumPoints[i + numInPoints] = eye + normal * eyeData.m_farClip;
			}
		}
	}

	else
	{
		TVector normal = TVector(farPlane.n);


		hull.m_planeFlags |= PORTAL_HULL_PARALLEL;


		while (numPoints--)
		{
			TVector p2 = *pPoints++;


			if (!hull.ComputePlane(planeNum, p1, p1 + normal, p2))
			{
				--m_hullIndex;
				return 0;
			}

			++planeNum;
			p1 = p2;
		}


		if (!hull.ComputePlane(planeNum, p1, p1 + normal, firstPoint))
		{
			--m_hullIndex;
			return 0;
		}


		++planeNum;
	}


	hull.Plane(planeNum++) = farPlane;


	hull.ComputePlane(planeNum, secondPoint, firstPoint, p1);

	if (!eyeData.m_bCameraIsLight)
	{






		TRndSector* pEyeSector = *ourEyeHull.m_ppSector;

		if ((pEyeSector->m_smFlags & (SECTOR_VISIBILITY_ALLOW_IMPOSTORS | 2)) && pEyeSector->m_type == RND_SECTOR_INDOOR)
		{
			TRndSector* pNeighbour = pParentPortal->m_pAdjacentSector.GetPtr();
			TRndSectorType neighbourType = pNeighbour->m_type;

			if (neighbourType == RND_SECTOR_OUTDOOR || neighbourType == RND_SECTOR_OUTDOORIMPOSTOR)
			{

				unsigned int sectorCnt = s_sectorCnt;
				TRndSector** ppSector = s_pSector;
				unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;
				TRndSector** s_tmpSectorList = static_cast<TRndSector**>(TRndStackPool::Alloc((s_sectorCnt + 1) * sizeof(TRndSector*), RND_MEM_ALIGN_16));
				unsigned int numVisSectors = 0;


				while (sectorCnt--)
				{
					TRndSector* pSector = *ppSector++;

					if (pSector != pNeighbour && pSector->m_type == RND_SECTOR_OUTDOOR && !(pSector->m_smFlags & (SECTOR_VISIBILITY_IMPOSTOR_HIDDEN | 3)))
					{

						if (hull.TestBox(pSector->m_boundBox[0], coherency) != VISIBILITY_INVISIBLE)
						{
							if (numVisSectors < s_sectorCnt + 1)
							{
								s_tmpSectorList[numVisSectors] = pSector;
								++numVisSectors;
							}
							else
							{

								static bool bWarnedOnce = false;
								if (!bWarnedOnce)
								{
									bWarnedOnce = true;

									Warning(WARNING_MiscArt, "Too many outdoor sectors visible!");

								}
							}
						}
					}
				}

				if (numVisSectors)
				{
					unsigned int totalVisSectors = numVisSectors + 1;
					TRndSector** ppSectors = static_cast<TRndSector**>(TRndStackPool::Alloc(totalVisSectors * sizeof(TRndSector*), RND_MEM_ALIGN_16));

					if (ppSectors)
					{

						ppSectors[0] = hullElement.m_ppSector[0];


						for (int i = 0; i < numVisSectors; ++i)
						{
							TRndSector* pSector = s_tmpSectorList[i];

							ppSectors[i + 1] = pSector;

							hullElement.KnockOutImpostoredSectors(pSector, eyeData.m_bSectorVisibilityFlags & ~0x1000);
						}
						hullElement.m_numSectors = totalVisSectors;
						hullElement.m_ppSector = ppSectors;
					}
				}
			}
		}
	}


	return &hullElement;
}

// Builds the volume that an anti-portal hides from the eye. Null if it is flat or the stack is full.
TRndPortalHull* TRndPortalAgent::ConstructAntiPortalHull(const TVector& eye, const float cosTheta, TVector* pInPoints, const int numInPoints, const TRndConvexHull& eyeHull, const bool isEnabled, const char* pName) // FUNCTION: SHH 0x11112a80
{

	if (m_antiHullIndex >= MAX_PORTAL_HULLS - 1)
		return 0;

	++m_antiHullIndex;
	TRndPortalHull* pHull = &m_pAntiHullStack[m_antiHullIndex];




	TVector p1 = *pInPoints++;
	TVector firstPoint = p1;
	TVector secondPoint = *pInPoints;
	int numPoints = numInPoints - 1;
	int planeIndex = 0;
	TRndConvexHull& hull = pHull->m_hull;
	unsigned int numEyePlanes = eyeHull.NumPlanes();
	const TPlane& nearPlane = eyeHull.GetPlane(numEyePlanes - 2);
	ASSERT(numInPoints >= 3);






	pHull->Init(0, 1, numPoints + 3, 0, 0);
	pHull->m_bEnabled = isEnabled;
	pHull->SetName(pName);


	if (cosTheta < 0.0)
	{
		while (numPoints--)
		{
			TVector p2 = *pInPoints++;


			if (!hull.ComputePlane(planeIndex, p2, eye, p1))
			{
				--m_antiHullIndex;
				return 0;
			}
			++planeIndex;
			p1 = p2;
		}
		if (!hull.ComputePlane(planeIndex, firstPoint, eye, p1))
		{
			--m_antiHullIndex;
			return 0;
		}
		++planeIndex;



		hull.Plane(planeIndex++) = nearPlane;

		hull.ComputePlane(planeIndex, p1, firstPoint, secondPoint);
	}

	else
	{
		while (numPoints--)
		{
			TVector p2 = *pInPoints++;
			if (!hull.ComputePlane(planeIndex, p1, eye, p2))
			{
				--m_antiHullIndex;
				return 0;
			}
			++planeIndex;
			p1 = p2;
		}



		if (!hull.ComputePlane(planeIndex, p1, eye, firstPoint))
		{
			--m_antiHullIndex;
			return 0;
		}
		++planeIndex;




		hull.Plane(planeIndex++) = nearPlane;

		hull.ComputePlane(planeIndex, secondPoint, firstPoint, p1);
	}


	return pHull;
}

// Adds a portal to the output list unless it is completely hidden behind the given anti-portal hull.
inline int ClipPortal(TRndPortalHull& hullElement, unsigned int numPlanes, TRndPortalClone* pInPortal, TRndPortalClone**& ppOutPortals, int& outPortalCount) // FUNCTION: SHH 0x1111f300
{
	unsigned char clipCoherency = RND_PLANECACHE_UNKNOWN_PLANE;
	if (hullElement.m_hull.TestPoints(pInPortal->m_pVertices, pInPortal->m_numVertices, clipCoherency) != VISIBILITY_FULL)
	{
		TRndPortalClone* pOut = static_cast<TRndPortalClone*>(TRndStackPool::Alloc(sizeof(TRndPortalClone), RND_MEM_ALIGN_16));
		*ppOutPortals = pOut;
		ppOutPortals = &pOut->m_pNext;
		*pOut = *pInPortal;
		++outPortalCount;
	}
	return outPortalCount;










}

// Drops portals that are closed, face away or are hidden by one anti-portal; returns how many are left.
int TRndPortalAgent::ClipPortals(TRndPortalHull& hullElement, const TVector& camPos, TRndPortalClone*& pInPortal, int numPortals, TRndPortalClone**& ppOutPortals) // FUNCTION: SHH 0x11113110
{


	int outPortalCount = 0;
	unsigned int numPlanes = hullElement.m_hull.NumPlanes();


	TRndPortalClone* pPortal = pInPortal;
	TRndPortalClone** ppTail = ppOutPortals;

	while (numPortals--)
	{


		TRndPortal* pParentPortal = pPortal->m_pPortal;
		TVector eyeVector = pPortal->m_pVertices[0] - camPos;
		float dp3 = pParentPortal->m_plane.n ^ eyeVector;
		if (pParentPortal->m_bIsEnabled[0] && dp3 > 0.0)
		{
			ClipPortal(hullElement, numPlanes, pPortal, ppOutPortals, outPortalCount);
		}
		pPortal = pPortal->m_pNext;
	}
	pInPortal = *ppTail;

	return outPortalCount;
}

// Builds a view hull for each portal in sight and carries on through it into the neighbouring sector.
void TRndPortalAgent::GatherVisiblePortalHulls(TRndPortalClone* pPortal, TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // FUNCTION: SHH 0x11113210
{
	while (pPortal)
	{
		TRndPortal* pParentPortal = pPortal->m_pPortal;
		TVector planeNormal(pParentPortal->m_plane.n);
		TVector eyeVector = pPortal->m_pVertices[0] - eyeData.m_camPos;
		float dp3 = planeNormal ^ eyeVector;


		if (pParentPortal->m_bIsEnabled[0] && !(pParentPortal->m_flags & (ANTIPORTAL_TEMPORARY_FLAG | PORTAL_HIDDEN_BY_IMPOSTOR)) && dp3 > 0.0)
		{
			TRndSector* pAdjacentSector = pParentPortal->m_pAdjacentSector.GetPtr();
			if (pAdjacentSector && !(pAdjacentSector->m_smFlags & (SECTOR_VISIBILITY_IMPOSTOR_HIDDEN | 2))
				&& (!eyeData.m_bCameraIsSun || (pAdjacentSector->m_flags & 4)))
			{
				if (((eyeData.m_ignorePortals & 2) && (pAdjacentSector->m_type == RND_SECTOR_INDOORIMPOSTOR || pAdjacentSector->m_type == RND_SECTOR_OUTDOORIMPOSTOR))
					|| ((eyeData.m_ignorePortals & 8) && (pAdjacentSector->m_type == RND_SECTOR_OUTDOOR || pAdjacentSector->m_type == RND_SECTOR_OUTDOORIMPOSTOR || pAdjacentSector->m_type == RND_SECTOR_SKYBOX)))
					goto SkipThisSector;








				TVector* pClippedPoints = static_cast<TVector*>(TRndStackPool::Push(pPortal->m_numVertices * 3 * sizeof(TVector), RND_MEM_ALIGN_16));
				unsigned int numPlanes = ourEyeHull.m_hull.NumPlanes();
				int numPoints = ourEyeHull.m_hull.TestCoplanarPolygonAndClip(pPortal->m_pVertices, pPortal->m_numVertices, pClippedPoints, pParentPortal, numPlanes - 1);

				TArray<TVector> dPoint;
				if (numPoints > 2)
				{
					if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_PORTALS) && s_bDrawPortal)
					{
						for (int i = 0; i < numPoints - 1; ++i)
						{
							dPoint.Add(pClippedPoints[i]);
							dPoint.Add(pClippedPoints[i + 1]);
						}
					}

					TVector* pNearPoints = static_cast<TVector*>(TRndStackPool::Push(numPoints * 3 * sizeof(TVector), RND_MEM_ALIGN_16));
					unsigned int numNearPlanes = ourEyeHull.m_hull.NumPlanes();
					int numNearPoints;
					// The original stores the clip result but uses the point count to test visibility.
					bool bClipped = ourEyeHull.m_hull.TestCoplanarPolygonWithPlaneAndClip(numNearPlanes - 1, pClippedPoints, numPoints, pNearPoints, numNearPoints);

					if (!numNearPoints)
						pAdjacentSector->m_smFlags |= SECTOR_VISIBILITY_BEHIND_NEAR_PLANE;

					TRndStackPool::Pop();
					if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_PORTALS) || !s_bDrawPortal)
						TRndStackPool::Pop();












					TRndPortalHull* pHull;
					if ((eyeData.m_ignorePortals & 0x10) && (pAdjacentSector->m_smFlags & 1))
						pHull = &ourEyeHull;
					else
						pHull = ConstructPortalHull(pParentPortal, pClippedPoints, numPoints, ourEyeHull, eyeData);


					if (pHull)
					{
						if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_PORTALS) && dPoint.Length())
						{
							TRGBA debugColour(1.0f, 1.0f, 1.0f, 0.0f);
							switch (pAdjacentSector->m_type)
							{
							case RND_SECTOR_SKYBOX:
								debugColour = TRGBA(1.0f, 0.0f, 0.0f, 1.0f);
								break;
								break; // unreachable; the original repeats this break
							case RND_SECTOR_OUTDOOR:
								debugColour = TRGBA(1.0f, 0.0f, 1.0f, 1.0f);
								break;
							case RND_SECTOR_INDOORIMPOSTOR:
								debugColour = TRGBA(1.0f, 0.5f, 0.5f, 0.0f);
								break;
							case RND_SECTOR_OUTDOORIMPOSTOR:
								debugColour = TRGBA(1.0f, 0.0f, 0.5f, 0.5f);
								break;
							}
							TRnd3DPrim::List(dPoint, CONTEXTPRIM_LINELOOP, debugColour, 1.0f, true, -1);
						}








































						static TIDString __s_statName("Portals visible");
						static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
						__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);

						pParentPortal->m_flags |= ANTIPORTAL_TEMPORARY_FLAG;
						FilterPortalsWithAntiPortals(*pHull, eyeData);
						pParentPortal->m_flags &= ~ANTIPORTAL_TEMPORARY_FLAG;
					}
				}
				else
					TRndStackPool::Pop();
			}
		}









	SkipThisSector:
		pPortal = pPortal->m_pNext;
	}
}

// Drops the portals that are hidden behind anti-portals in these sectors, then looks through the others.
void TRndPortalAgent::FilterPortalsWithAntiPortals(TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // FUNCTION: SHH 0x111139c0
{
	if (!eyeData.m_bCameraIsPointLight)
	{


		TRndSector** ppSector = ourEyeHull.m_ppSector;
		unsigned int numSectors = ourEyeHull.m_numSectors;


		while (numSectors--)
		{

			TRndSector* pSector = *ppSector;
			TRndPortal* pAntiPortal = pSector->m_pAntiPortals;
			unsigned int antiPortalCnt = pSector->m_numAntiPortals;

			while (antiPortalCnt--)
			{


				if (!(pAntiPortal->m_flags & ANTIPORTAL_TEMPORARY_FLAG))
				{

					TVector eyeVector = pAntiPortal->m_pVertices[0] - eyeData.m_camPos;
					float cosTheta = pAntiPortal->m_plane.n ^ eyeVector;


					if (cosTheta != 0.0)
					{

						unsigned short numVertices = pAntiPortal->m_numVertices;
						TVector* pVertices = pAntiPortal->m_pVertices;
						const TRndConvexHull& hull = ourEyeHull.m_hull;
						ePlaneClipTest visTest = hull.TestPoints(pVertices, numVertices, pAntiPortal->m_clipCoherency);


						if (visTest != VISIBILITY_INVISIBLE)
						{


							const TBoundSphere& bound = pAntiPortal->m_bound;
							TVector midPoint = eyeData.m_viewMtx * TVector(bound.m_center);

							TRndIntFloat scale(midPoint.z * 4.0 / (bound.GetRadius() * eyeData.m_yScale));


							unsigned int exponent = (scale.m_iVal >> 23) & 0xff;
							int lod = exponent - 127;
							ASSERTMSG(m_antiHullIndex < MAX_PORTAL_HULLS, "Out of anti-portal stack... make it bigger\n");
							pAntiPortal->m_flags |= ANTIPORTAL_TEMPORARY_FLAG;
							if (ConstructAntiPortalHull(eyeData.m_camPos, cosTheta, pVertices, numVertices, hull, lod < 3, pAntiPortal->m_pName)
								&& s_bDrawPortal && TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_PORTALS))
							{
								TRndDebug::DrawPortal(pAntiPortal, TRGBA(1.0f, 1.0f, 0.0f, 0.0f));
							}
						}
					}
				}
				++pAntiPortal;
			}
			++ppSector;
		}
	}












	TRndSector** ppSector = ourEyeHull.m_ppSector;
	unsigned int numSectors = ourEyeHull.m_numSectors;

	TRndPortalClone* pPortalHead = 0;
	TRndPortalClone** ppPortalTail = &pPortalHead;
	int numClones = 0;

	if (!(eyeData.m_ignorePortals & 1))
	{
		while (numSectors--)
		{
			TRndSector* pSector = *ppSector;
			unsigned int numPortals = pSector->m_numPortals;
			TRndPortal* pPortals = pSector->m_pPortals;
			TRndPortalClone* pClones = static_cast<TRndPortalClone*>(TRndStackPool::Alloc(numPortals * sizeof(TRndPortalClone), RND_MEM_ALIGN_16));

			for (unsigned int i = 0; i < numPortals; ++i)
			{
				TRndPortalClone* pClone = &pClones[i];
				TRndPortal* pPortal = &pPortals[i];
				TRndSector* pAdjacentSector = pPortal->m_pAdjacentSector.GetPtr();
				if (pAdjacentSector)
				{
					pClone->m_pPortal = pPortal;
					pClone->m_pVertices = pPortal->m_pVertices;
					pClone->m_numVertices = pPortal->m_numVertices;
					pClone->m_pNext = 0;
					if (pAdjacentSector->m_type == RND_SECTOR_OUTDOORIMPOSTOR || pAdjacentSector->m_type == RND_SECTOR_INDOORIMPOSTOR)
					{
						if (!(eyeData.m_ignorePortals & 2))
						{
							if (!pPortalHead)
								ppPortalTail = &pClone->m_pNext;
							else
								pClone->m_pNext = pPortalHead;
							pPortalHead = pClone;
							++numClones;
						}
					}
					else
					{
						*ppPortalTail = pClone;
						ppPortalTail = &pClone->m_pNext;
						++numClones;
					}
				}
			}
			++ppSector;
		}
	}








	int antiHullCount;
	TRndPortalHull* pAntiHull = GetAntiHullBase(antiHullCount);
	while (antiHullCount--)
	{
		numClones = ClipPortals(*pAntiHull, eyeData.m_camPos, pPortalHead, numClones, ppPortalTail);
		++pAntiHull;
	}


	GatherVisiblePortalHulls(pPortalHead, ourEyeHull, eyeData);
}

// Finds all sectors the camera can see through portals, starting from the hull on top of the stack.
void TRndPortalAgent::GatherAntiPortalsAndPortalHulls(TRndCameraBase* pCamera, const float yProj, const bool bCameraIsSun, const unsigned int sectorVisibilityFlags, const unsigned int ignorePortals) // FUNCTION: SHH 0x11114130
{

	TRndPortalCachedEyeData eyeData;

	eyeData.m_camPos = pCamera->GetMatrix().GetTranslation();
	eyeData.m_viewMtx = pCamera->GetViewMatrix();
	eyeData.m_bCameraIsPointLight = pCamera->IsPointLight();
	eyeData.m_bCameraIsSun = bCameraIsSun;
	eyeData.m_bSectorVisibilityFlags = sectorVisibilityFlags;
	eyeData.m_yScale = yProj;
	eyeData.m_farClip = pCamera->GetFarClip();
	eyeData.m_bCameraIsLight = pCamera->IsLight();
	eyeData.m_ignorePortals = ignorePortals;
	FilterPortalsWithAntiPortals(m_pHullStack[m_hullIndex], eyeData);
}

// Fills hull with the view-aligned volume that covers a box and all space behind it, up to the far clip.
void TRndPortalAgent::CreateMeshVolume(TRndCameraBase* pCamera, const TBoundBox& box, TRndConvexHull& hull) // FUNCTION: SHH 0x11114240
{

	const TMatrix4& viewMatrix = pCamera->GetViewMatrix();









	TVector testBox[8];

	float minX = box.m_vMin.x, minY = box.m_vMin.y, minZ = box.m_vMin.z;
	float maxX = box.m_vMax.x, maxY = box.m_vMax.y, maxZ = box.m_vMax.z;

	testBox[0] = viewMatrix * TVector(minX, minY, minZ);
	testBox[1] = viewMatrix * TVector(minX, minY, maxZ);
	testBox[2] = viewMatrix * TVector(minX, maxY, minZ);
	testBox[3] = viewMatrix * TVector(minX, maxY, maxZ);
	testBox[4] = viewMatrix * TVector(maxX, minY, minZ);
	testBox[5] = viewMatrix * TVector(maxX, minY, maxZ);
	testBox[6] = viewMatrix * TVector(maxX, maxY, minZ);
	testBox[7] = viewMatrix * TVector(maxX, maxY, maxZ);
#define BOUNDS_LIMIT 10000000.0f // name not recorded

	float left = BOUNDS_LIMIT, minViewY = BOUNDS_LIMIT, nearClip = BOUNDS_LIMIT;
	float right = -BOUNDS_LIMIT, maxViewY = -BOUNDS_LIMIT;
	for (int i = 0; i < 8; ++i)
	{
		if (testBox[i].x < left)
			left = testBox[i].x;
		if (testBox[i].x > right)
			right = testBox[i].x;
		if (testBox[i].y < minViewY)
			minViewY = testBox[i].y;
		if (testBox[i].y > maxViewY)
			maxViewY = testBox[i].y;
		if (testBox[i].z < nearClip)
			nearClip = testBox[i].z;
	}



	const TMatrix4& matrix = pCamera->GetMatrix();
	float farClip = pCamera->GetFarClip();
	TVector* pVertices = hull.m_pVertices;
	pVertices[0] = matrix * TVector(left, maxViewY, nearClip);
	pVertices[1] = matrix * TVector(right, maxViewY, nearClip);
	pVertices[2] = matrix * TVector(right, minViewY, nearClip);
	pVertices[3] = matrix * TVector(left, minViewY, nearClip);
	pVertices[4] = matrix * TVector(left, maxViewY, farClip);
	pVertices[5] = matrix * TVector(right, maxViewY, farClip);
	pVertices[6] = matrix * TVector(right, minViewY, farClip);
	pVertices[7] = matrix * TVector(left, minViewY, farClip);
	hull.m_planeFlags = PORTAL_HULL_HAS_PLANES;
	hull.Plane(0).Compute(pVertices[7], pVertices[3], pVertices[0], 0.0f);
	hull.Plane(1).Compute(pVertices[6], pVertices[5], pVertices[1], 0.0f);
	hull.Plane(2).Compute(pVertices[0], pVertices[1], pVertices[5], 0.0f);
	hull.Plane(3).Compute(pVertices[3], pVertices[7], pVertices[6], 0.0f);
	hull.Plane(5).Compute(pVertices[2], pVertices[1], pVertices[0], 0.0f);
	hull.Plane(4).Compute(pVertices[6], pVertices[7], pVertices[4], 0.0f);
}

// Fills hull with a view-aligned box, 1.4 radii wide, from a sphere to a far clip distance behind it.
void TRndPortalAgent::CreateMeshVolume(TRndCameraBase* pCamera, const TBoundSphere& sphere, TRndConvexHull& hull) // FUNCTION: SHH 0x111150e0
{


	const TMatrix4& matrix = pCamera->GetMatrix();
	TVector centre = pCamera->GetViewMatrix() * sphere.GetCenter();





	float radius = sphere.GetRadius();
	float farClip = pCamera->GetFarClip();
	float halfSide = sqrtf(radius * radius * 0.5);
	TVector* pVertices = hull.m_pVertices;
	pVertices[0] = matrix * (centre + TVector(-halfSide, halfSide, -halfSide));
	pVertices[1] = matrix * (centre + TVector(halfSide, halfSide, -halfSide));
	pVertices[2] = matrix * (centre + TVector(halfSide, -halfSide, -halfSide));
	pVertices[3] = matrix * (centre + TVector(-halfSide, -halfSide, -halfSide));
	pVertices[4] = matrix * (centre + TVector(-halfSide, halfSide, farClip));
	pVertices[5] = matrix * (centre + TVector(halfSide, halfSide, farClip));
	pVertices[6] = matrix * (centre + TVector(halfSide, -halfSide, farClip));
	pVertices[7] = matrix * (centre + TVector(-halfSide, -halfSide, farClip));
	hull.m_planeFlags = PORTAL_HULL_HAS_PLANES;
	hull.Plane(0).Compute(pVertices[7], pVertices[3], pVertices[0], 0.0f);
	hull.Plane(1).Compute(pVertices[6], pVertices[5], pVertices[1], 0.0f);
	hull.Plane(2).Compute(pVertices[0], pVertices[1], pVertices[5], 0.0f);
	hull.Plane(3).Compute(pVertices[3], pVertices[7], pVertices[6], 0.0f);
	hull.Plane(5).Compute(pVertices[2], pVertices[1], pVertices[0], 0.0f);
	hull.Plane(4).Compute(pVertices[6], pVertices[7], pVertices[4], 0.0f);
}

// Lists the parents of all movable objects of the scene. Despite the name, no level of detail is computed.
void TRndPortalAgent::GatherDynamicObjectsAndCalcLOD() // FUNCTION: SHH 0x11115930
{

	// The PC build reads both camera values before traversing the list.
	TRndCamera* pCamera = TRndCameraState::GetCurrent();
	const TMatrix4& camMtx = pCamera->GetViewMatrix();
	const float yProj = pCamera->GetProjMatrix().ry.y;
	TRndSceneList* pOutputList = GetOutputList(RND_PORTALLIST_ALLDYNAMIC, 0);




	TRndSceneLink* runner = m_pInputLists[0]->m_renderableList.GetHead();

	while (runner)
	{
		TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(runner->m_pData);
		TRndDynamicRenderable* pTransformParent = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());

		if (pTransformParent && !pTransformParent->IsStatic())
		{

			pOutputList->AddRenderable(pTransformParent, 1);
		}

		runner = runner->m_pNext;
	}


}

// Fills the output lists with the dynamic and static objects this camera can see.
void TRndPortalAgent::FilterObjects() // FUNCTION: SHH 0x11115a00 // MATCH-PENDING: R17, constant-false debug condition (X360 tests TRndPortalAgent::s_debugEnabledConditionalCull; PC compiled it out); owner ruling pending
{
	TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
	const bool bIsLight = pCamera->IsLight();
	const bool bCameraIsSun = pCamera->IsProjector() && (static_cast<TRndProjectorLight*>(pCamera)->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH));
	TRndSceneList* outputListAll = GetOutputList(RND_PORTALLIST_ALL, 0);
	TRndSceneList* outputListStatic = GetOutputList(RND_PORTALLIST_STATIC, 0);
	TRndSceneList* outputListDynamic = GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
	TRndSceneList* outputListVolumetric = GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0);
	TRndSceneList* outputListMotionBlur = GetOutputList(RND_PORTALLIST_MOTIONBLUR, 0);
	TRndSceneList* outputListProcGeometry = GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0);




	if (!(m_executionHintFlags & RND_EXEC_COLOR))
	{


		int hullCnt;
		TRndPortalHull* pHull = GetHullBase(hullCnt);

		TRndSMData camIDMask(0);



		camIDMask.SetBit(pCamera->GetID());

		TRndSMData exclusionMask = m_exclusionCameras;
		exclusionMask |= camIDMask;


		camIDMask |= m_eyeMask;


		while (hullCnt--)
		{
			TRndSector** ppSector = pHull->m_ppSector;
			unsigned int numSector = pHull->m_numSectors;

			while (numSector--)
			{
				TRndSector* pSector = *ppSector;
				TRndLinkManager& sceneLink = pSector->m_smRenderableList;
				TRndLink* runner = sceneLink.BeginIterator();
				TRndConvexHull& hull = pHull->m_hull;
				unsigned int camID = pCamera->GetID();


				while (runner)
				{
					TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(runner->m_pData);


					if (!(pRenderable->m_smFlags & exclusionMask))
					{
						if (pRenderable->IsCullable())
						{
							const TBoundSphere& boundSphere = pRenderable->m_boundSphere[0];
							TRndPlaneCache& clipCache = pRenderable->m_clipCache;
							unsigned char clipCoherency = clipCache.GetPlane(camID);
							unsigned char newClipCoherency = clipCoherency;



							ePlaneClipTest clipTest = hull.TestSphere(boundSphere, newClipCoherency);

							if (clipTest & m_visibilityThreshold)
							{
								static float radiusThreshold = 20.0f;



								if (!(pRenderable->m_stateFlags & 0x1000) && boundSphere.GetRadius() > radiusThreshold)
								{
									const TBoundBox& boundBox = pRenderable->m_boundBox[0];
									const TRndDynamicRenderable* pTransformParent = pRenderable->m_pTransformParent;


									if (pTransformParent)
										clipTest = hull.TestLocalBox(pTransformParent->m_worldTransform[0], boundBox, newClipCoherency);
									else
										clipTest = hull.TestBox(boundBox, newClipCoherency);


									if (!(clipTest & m_visibilityThreshold))
									{

										runner = sceneLink.NextElement();

										continue;
									}
								}




								pRenderable->m_smFlags |= camIDMask;
								m_visibleDynamicRenderables.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);

								if (!bIsLight && !pCamera->IsReflection() && pRenderable->GetRenderableType() == RND_RENDERABLE_MODEL)
								{




									TRndModel* pModel = static_cast<TRndModel*>(pRenderable);

									if (s_pSunLight && (pModel->m_flags & 8))
									{


										for (unsigned int i = 0; i < RND_SECTORLIST_MAXOVERLAP; i++)
										{

											TRndSector* pSector = GetSector(pModel->m_currentSectors, i);

											if (!pSector)
												break;
											else if (pSector->m_flags & 4)
											{
												TRndShadowMapAgent::RequestPersonalizedProjector(pModel, s_pSunLight, static_cast<TRndCamera*>(pCamera));

												break;
											}
										}
									}
								}
							}

							if (newClipCoherency != clipCoherency)
								clipCache.SetPlane(camID, newClipCoherency);
						}
						else
						{


							pRenderable->m_smFlags |= camIDMask;
							m_visibleDynamicRenderables.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
						}
					}


					runner = sceneLink.NextElement();
				}

				sceneLink.EndIterator();


				ppSector++;
			}

			pHull++;
		}

		int antiHullCnt;
		TRndPortalHull* pAntiHull = GetAntiHullBase(antiHullCnt);
		unsigned int numOccludedMotionBlur = 0;
		unsigned int numOccludedProcGeometries = 0;


		while (antiHullCnt--)
		{

			if (pAntiHull->m_bEnabled)
			{

				TRndSceneLink* runner = m_visibleDynamicRenderables.BeginIterator();
				TRndConvexHull& hull = pAntiHull->m_hull;
				unsigned int camID = pCamera->GetID();


				while (runner)
				{

					TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(runner->m_pData);


					if (pRenderable->m_smFlags & exclusionMask)
					{

						TRndPlaneCache& clipCache = pRenderable->m_clipCache;
						unsigned char clipCoherency = clipCache.GetPlane(camID);
						unsigned char newClipCoherency = clipCoherency;


						if (hull.TestSphere(pRenderable->m_boundSphere[0], newClipCoherency) == VISIBILITY_FULL)
						{
							pRenderable->m_smFlags &= camIDMask;


							m_visibleDynamicRenderables.DeleteElement();
						}
					}



					runner = m_visibleDynamicRenderables.NextElement();
				}

				m_visibleDynamicRenderables.EndIterator();
			}


			pAntiHull++;
		}


		SplitModelsIntoMeshesAndAddToOutputRenderLists(m_visibleDynamicRenderables.GetHead(), *GetOutputList(RND_PORTALLIST_MOTIONBLUR, 0), *GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));
	}

	TRndSceneLinkManager* pStaticOutput = &m_kdTreeAgent.GetOutputList(RND_PORTALLIST_ALL, 0)->m_renderableList;

	if (!(m_executionHintFlags & RND_EXEC_ZPREPASS))
	{
		TRndSceneLinkManager* pStaticList = 0;
		bool bCacheStaticObjects = true;


		if (m_ppStaticCache)
		{

			pStaticList = *m_ppStaticCache;
			if (!pStaticList)
			{

				pStaticList = s_linkMgrPool.New();

				ASSERTMSG(pStaticList, "Out of link memory for visibilty caching!");

				*m_ppStaticCache = pStaticList;
			}
			else
			{
				bCacheStaticObjects = false;
				pStaticOutput = pStaticList;
			}
		}


		if (bCacheStaticObjects)
		{

			m_kdTreeAgent.SetInputList(0, 0);
			m_kdTreeAgent.Execute();


			if (!bIsLight)
			{

				outputListVolumetric->m_renderableList += m_kdTreeAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_renderableList;
				outputListStatic->m_reflectionPlaneList += m_kdTreeAgent.GetOutputList(RND_PORTALLIST_ALL, 0)->m_reflectionPlaneList;
			}



			if (pStaticList)
			{
				bool cannotCache = false;

				TRndSceneLink* pLink = pStaticOutput->GetHead();

				while (pLink)
				{
					TRndSceneLink* pStaticLink = s_linkPool.New();

					if (!pStaticLink)
					{
						TRndSceneLink* pElement = pStaticList->GetHead();

						while (pElement)
						{
							s_linkPool.Free(pElement);
							pElement = pElement->m_pNext;
						}

						cannotCache = true;
						break;
					}

					pStaticLink->m_pData = pLink->m_pData;
					pStaticLink->m_type = RND_SCENELINK_RENDERABLE;
					pStaticList->AddLink(pStaticLink);

					pLink = pLink->m_pNext;
				}


				if (cannotCache)
				{
					s_linkMgrPool.Free(pStaticList);
					*m_ppStaticCache = 0;
					pStaticOutput = &m_kdTreeAgent.GetOutputList(RND_PORTALLIST_ALL, 0)->m_renderableList;
				}
			}
		}


		outputListStatic->m_renderableList += *pStaticOutput;
	}
	else
		outputListStatic->m_renderableList.Clear();


	if (!bIsLight)
	{
		// Retail PC folds this debug switch to false; the Xbox 360 debug build reads it.
		if (false && s_debugEnabledConditionalCull)
			outputListAll->m_renderableList = outputListDynamic->m_renderableList;
		else
		{
			if (!(m_executionHintFlags & RND_EXEC_ZPREPASS))
				outputListAll->m_renderableList = *pStaticOutput;
			outputListAll->m_renderableList += outputListDynamic->m_renderableList;
		}

		GetOutputList(RND_PORTALLIST_SKYBOX, 0)->m_renderableList = m_kdTreeAgent.GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList;
	}
}




// Sorts visible objects into the output lists: models are split into those of their meshes that suit the camera
// and level of detail, other objects are added whole. Motion-blurred objects and objects with procedural
// geometry (blend shapes, cloth) are also added to a list of their own.
void TRndPortalAgent::SplitModelsIntoMeshesAndAddToOutputRenderLists(TRndSceneLink* pLink, TRndSceneList& outputListMotionBlur, TRndSceneList& outputListProcGeometry) // FUNCTION: SHH 0x11116ac0
{

	TRndSMData camIDMask(0);




	TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
	TRndSMData camLODInclusionIDMaskFirstThrowout(0);
	unsigned int lodActive = m_lodLevel;
	TRndSMData eyeMask(0);

	bool bIsLight = pCamera->IsLight();
	unsigned char camID = pCamera->GetID();
	camIDMask.SetBit(camID);
	camIDMask |= m_eyeMask;

	GetTransformParentLODSMFlags(pCamera, eyeMask);



	TMatrix4 camMtx;
	float yProj;
	bool bSkipParentMask;
	if (!(m_executionHintFlags & RND_EXEC_PORTAL_INPUT_ONLY))
	{
		bSkipParentMask = !bIsLight;
		camLODInclusionIDMaskFirstThrowout.SetBit(MAX_PORTAL_SECTORS - 1);
		if ((m_eyeMask & camLODInclusionIDMaskFirstThrowout) && m_lodLevel != 0xffffffff)
		{
			TRndCamera* pEyeCamera = static_cast<TRndCamera*>(pCamera);
			camMtx = pEyeCamera->GetViewMatrix();
			yProj = pEyeCamera->GetProjMatrix().ry.y;
		}
		else
			lodActive = 0xffffffff;
	}
	else
	{
		bSkipParentMask = true;
		lodActive = 1;
	}




	while (pLink)
	{
		TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(pLink->m_pData);
		if (m_eyeMask & camLODInclusionIDMaskFirstThrowout)
		{
			static TIDString __s_statName("Dynamic meshes visible");
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);

			if (m_lodLevel != 0xffffffff)
				pRenderable->CalculateLODAndBlendScale(camMtx, yProj);
		}
		pRenderable->m_renderListFlags &= pRenderable->m_persistentListFlags;
		if (bSkipParentMask || (pRenderable->m_smFlags & eyeMask))
		{
			TRndRenderableType renderableType = pRenderable->m_type;
			if (renderableType == RND_RENDERABLE_MODEL)
			{
				TRndModel* pModel = static_cast<TRndModel*>(pRenderable);
				unsigned int numMeshes = pModel->m_numMeshes;
				TRndSceneLinkManager* pOutput = m_renderableOutput[0][pRenderable->m_type];
				bool bMotionBlur = !bIsLight && pRenderable->IsMotionBlurred();
				TRndSMData camLODInclusionIDMaskSecondThrowout;
				GetMeshLODSMFlags(pCamera, pRenderable, eyeMask, camLODInclusionIDMaskSecondThrowout, lodActive);

				for (unsigned int i = 0; i < numMeshes; ++i)
				{
					TRndMeshStatic* pMesh = &pModel->m_pMeshes[i];
					if ((pMesh->m_lodBitField & lodActive) && pMesh->IsValidForCurrentCamera(pCamera))
					{
						pMesh->m_smFlags |= camIDMask;
						if (bIsLight && !(pMesh->m_smFlags & camLODInclusionIDMaskSecondThrowout))
						{
							// The retail build retains the flags reference on this rejected-mesh path.
							const TRndSMData& rejectedMeshFlags = pMesh->m_smFlags;
							continue;
						}

						TRndStaticRenderable* pMeshRenderable = pMesh;
						pOutput->CreateAndAddLink(pMeshRenderable, RND_SCENELINK_RENDERABLE);
						if (bMotionBlur)
							outputListMotionBlur.m_renderableList.CreateAndAddLink(pMeshRenderable, RND_SCENELINK_RENDERABLE);
						if (pMesh->m_stateFlags & PORTAL_RENDERABLE_PROC_GEOMETRY)
							outputListProcGeometry.m_renderableList.CreateAndAddLink(pMeshRenderable, RND_SCENELINK_RENDERABLE);
					}
				}
			}
			else
			{
				m_renderableOutput[0][pRenderable->m_type]->CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
				if (!bIsLight && pRenderable->IsMotionBlurred())
					outputListMotionBlur.m_renderableList.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
				if (pRenderable->m_stateFlags & PORTAL_RENDERABLE_PROC_GEOMETRY)
					outputListProcGeometry.m_renderableList.CreateAndAddLink(pRenderable, RND_SCENELINK_RENDERABLE);
			}
		}
		pLink = pLink->m_pNext;
	}















}

// Picks the light's shadow map level from its cone's size on screen: 0 full, 1 half, 2 to 4 no shadow.
void CalcProjectorLOD(TRndProjectorLight* pProjectorLight) // FUNCTION: SHH 0x11117300
{

	TRndCamera* pCamera = TRndCameraState::GetCurrent();
	const TMatrix4& camMtx = pCamera->GetViewMatrix();
	TRndConvexHull& camHull = pCamera->GetFrustumHull(false);
	TRndConvexHull testHull;
	TPlane testPlanes[2];
	TVector outPoints[6];
	TVector inPoints[3];
	TVector* pFrustumBox = pProjectorLight->GetFrustumBox();



	testHull.InitPlanesAndVertices(2, testPlanes, 0, NULL);
	testHull.Plane(0) = camHull.GetPlane(4);
	testHull.Plane(1) = camHull.GetPlane(5);

	inPoints[0] = (pFrustumBox[0] + pFrustumBox[1] + pFrustumBox[2] + pFrustumBox[3]) * 0.25f;
	inPoints[1] = (pFrustumBox[4] + pFrustumBox[5] + pFrustumBox[6] + pFrustumBox[7]) * 0.25f;
	inPoints[2] = (pFrustumBox[4] + pFrustumBox[5] + pFrustumBox[6] + pFrustumBox[7]) * 0.25f;

	int clipPoints = testHull.TestCoplanarPolygonAndClip(inPoints, 3, outPoints, NULL, -1);
	TVector midPoint[2];


	TVector newFrustumBox[8];
	TVector* frustumBox;

	if (clipPoints != 0)
	{

		const TMatrix4& viewMtx = pProjectorLight->GetViewMatrix();
		TVector nearWRTLight = viewMtx * outPoints[0];
		TVector farWRTLight = viewMtx * outPoints[1];


		pProjectorLight->BuildFrustumBox(nearWRTLight.z, farWRTLight.z, newFrustumBox);


		midPoint[0] = (newFrustumBox[0] + newFrustumBox[1] + newFrustumBox[2] + newFrustumBox[3]) * 0.25f;
		midPoint[1] = (newFrustumBox[4] + newFrustumBox[5] + newFrustumBox[6] + newFrustumBox[7]) * 0.25f;

		frustumBox = newFrustumBox;
	}
	else
	{
		frustumBox = pFrustumBox;
		midPoint[0] = inPoints[0];
		midPoint[1] = inPoints[1];
	}


	TVector deltaToCorner1 = frustumBox[0] - midPoint[0];
	TVector deltaToCorner2 = frustumBox[4] - midPoint[1];
	float radius[2];
	radius[0] = sqrtf(deltaToCorner1 ^ deltaToCorner1);
	radius[1] = sqrtf(deltaToCorner2 ^ deltaToCorner2);


	TVector centre[2];
	TRndIntFloat heightScale[2];
	float projy = pCamera->GetProjMatrix().ry.y;

	centre[0] = camMtx * midPoint[0];
	centre[1] = camMtx * midPoint[1];


	if (centre[0].z > 0.0f) heightScale[0] = centre[0].z / (radius[0] * projy);
	else heightScale[0] = 0.0f;
	if (centre[1].z > 0.0f) heightScale[1] = centre[1].z / (radius[1] * projy);
	else heightScale[1] = 0.0f;

	unsigned int exponent1 = heightScale[0].m_iVal >> 23;
	unsigned int exponent2 = heightScale[1].m_iVal >> 23;
	unsigned int lodBit1 = 0, lodBit2 = 0;









	if (exponent1 > 127)
	{

		if (exponent1 > 131) lodBit1 = 4;
		else lodBit1 = exponent1 - 127;
	}

	if (exponent2 > 127)
	{

		if (exponent2 > 131) lodBit2 = 4;
		else lodBit2 = exponent2 - 127;
	}
	unsigned int useLodBit;
	if (exponent1 < exponent2) useLodBit = lodBit1;
	else useLodBit = lodBit2;


	TRndShadowMapCache& shadowMap = pProjectorLight->m_shadowMap;

	shadowMap.m_lodSampleTick = 8;
	if (shadowMap.m_lodBit != useLodBit)
	{
		shadowMap.m_lodChanged = true;
		shadowMap.m_lodBit = (unsigned char)useLodBit;
	}
}

// Adds the lights from pLink that the camera can see to the sun or regular list, each light only once.
void TRndPortalAgent::FilterLightList(TRndSceneLink* pLink, TRndConvexHull& cameraHull, TRndSceneLinkManager& sunLights, TRndSceneLinkManager& regularLights, const TRndSceneLinkType outLinkType) // FUNCTION: SHH 0x111189b0
{
	TRndCamera* pEyeCamera = TRndCameraState::GetCurrent();
	while (pLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLink->m_pData);
		if (pLight->IsActive() && !(pLight->m_flags & RND_LIGHT_FLAG_SM_VISIBLE))
		{
			TRndProjectorLight* pProjector;
			ePlaneClipTest clipResult;
			if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
			{
				pProjector = static_cast<TRndProjectorLight*>(pLight);
				clipResult = cameraHull.TestBox(pProjector->GetFrustumBox(), pProjector->m_clipTest);
				if (clipResult != VISIBILITY_INVISIBLE)
				{
					if (!pProjector->GenerateVisibleFrustumGeometry(cameraHull, pEyeCamera, 0))
						clipResult = VISIBILITY_INVISIBLE;
				}
			}
			else
			{
				TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
				clipResult = cameraHull.TestSphere(pPixelLight->GetFrustumHull(false).m_bound, pPixelLight->m_clipTest);
				pProjector = 0;
			}
			if (clipResult != VISIBILITY_INVISIBLE)
			{
				TRndSceneLinkManager* pLightList = &regularLights;
				if (pProjector)
				{
					if (pLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH))
						pLightList = &sunLights;
					else if (pProjector->m_shadowMap.m_lodSampleTick > 0)
						--pProjector->m_shadowMap.m_lodSampleTick;
					else
						CalcProjectorLOD(pProjector);
				}
				pLight->m_flags |= RND_LIGHT_FLAG_SM_VISIBLE;
				pLightList->CreateAndAddLink(pLight, outLinkType);
			}
		}
		pLink = pLink->m_pNext;
	}




























}

// Lists the visible lights that no anti-portal hides completely. Exclusive lights are always added.
void TRndPortalAgent::FilterLights() // FUNCTION: SHH 0x11118b60
{
	int count;
	TRndPortalHull* pHull = GetHullBase(count);
	TRndSceneLinkManager sunLights;
	TRndSceneLinkManager regularLights;
	while (count--)
	{
		TRndSector** ppSector = pHull->m_ppSector;
		unsigned int numSectors = pHull->m_numSectors;
		TRndConvexHull& cameraHull = pHull->m_hull;
		while (numSectors--)
		{
			TRndSector* pSector = *ppSector;
			if (!pSector->m_bDisableLights && !(pSector->m_smFlags & SECTOR_VISIBILITY_IMPOSTOR_HIDDEN))
			{
				TRndSceneLink* pLightLink = pSector->m_smStaticLightList.GetHead();
				FilterLightList(pSector->m_smStaticLightList.GetHead(), cameraHull, sunLights, regularLights, RND_SCENELINK_STATIC_LIGHT);
			}
			FilterLightList(pSector->m_smDynamicLightList.GetHead(), cameraHull, sunLights, regularLights, RND_SCENELINK_DYNAMIC_LIGHT);
			++ppSector;
		}
		++pHull;
	}

	TRndSceneList& outputList = *GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
	outputList.m_lightList.AppendList(regularLights);
	outputList.m_lightList.AppendList(sunLights);

	int antiHullCnt;
	TRndPortalHull* pAntiHull = GetAntiHullBase(antiHullCnt);
	while (antiHullCnt--)
	{
		TRndSceneLinkManager& sceneLink = outputList.m_lightList;
		TRndSceneLink* runner = sceneLink.BeginIterator();
		TRndConvexHull& hull = pAntiHull->m_hull;
		while (runner)
		{
			TRndLight* pLight = static_cast<TRndLight*>(runner->m_pData);
			ePlaneClipTest clipResult = VISIBILITY_INVISIBLE;
			if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
			{
				TRndProjectorLight* pProjectorLight = static_cast<TRndProjectorLight*>(pLight);
				clipResult = hull.TestBox(pProjectorLight->GetFrustumBox(), pProjectorLight->m_clipTest);
			}
			else if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL)
			{
				TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
				clipResult = hull.TestSphere(pPixelLight->GetFrustumHull(false).m_bound, pPixelLight->m_clipTest);
			}
			if (clipResult == VISIBILITY_FULL)
			{
				pLight->m_flags &= ~RND_LIGHT_FLAG_SM_VISIBLE;
				sceneLink.DeleteElement();
			}
			runner = sceneLink.NextElement();
		}
		sceneLink.EndIterator();
		++pAntiHull;
	}

	TRndSceneLink* runner = m_pInputLists[0]->m_lightList.GetHead();
	while (runner)
	{
		TRndLight* pLight = static_cast<TRndLight*>(runner->m_pData);
		if (pLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE)
		{
			pLight->m_flags |= RND_LIGHT_FLAG_SM_VISIBLE;
			outputList.m_lightList.CreateAndAddLink(pLight, RND_SCENELINK_DYNAMIC_LIGHT);
		}
		runner = runner->m_pNext;
	}



























































}






#define MAX_SECTOR_OVERLAP (s_sectorCnt + 1)
// Lists and counts the sectors the camera is in, or all in view if none. Most sector lights get their parent.
unsigned int TRndPortalAgent::GetCameraSectors(TRndCameraBase* pCamera, TRndSector** pSectorList, bool bCameraIsSun) // FUNCTION: SHH 0x11118f20
{
	unsigned int numSectors = 0;
	unsigned int occupyFlags = 0x41;
	bool bConsiderAllSectors = (m_executionHintFlags & 0x20) != 0;



	if (pCamera->IsLight())
	{
		occupyFlags = 1;

		if (pCamera->IsProjector())
		{
			TRndProjectorLight* pLight = static_cast<TRndProjectorLight*>(pCamera);

			if (pLight->m_affectsSector == RND_LIGHT_AFFECTSSECTOR_ALL)
				bConsiderAllSectors = true;
			else if (pLight->m_pParentSector)
			{
				*pSectorList = pLight->m_pParentSector;

				return 1;
			}
		}

		if (pCamera->IsPointLight())
		{
			TRndPixelLight* pLight = static_cast<TRndPixelLight*>(pCamera);

			if (pLight->m_affectsSector == RND_LIGHT_AFFECTSSECTOR_ALL)
				bConsiderAllSectors = true;
			else if (pLight->m_pParentSector)
			{
				*pSectorList = pLight->m_pParentSector;

				return 1;
			}
		}
	}

	if (m_executionHintFlags & RND_EXEC_FADING)
		occupyFlags &= ~0x40;

	*pSectorList = s_pDummyDynamicsSector;







	if (m_cameraSectorsOverrideCount)
	{
		for (unsigned int i = 0; i < m_cameraSectorsOverrideCount; i++)
		{
			TRndSector* pSector = m_ppCameraSectorsOverride[i];

			pSector->m_smFlags |= occupyFlags;

			pSectorList[i] = pSector;
		}

		return m_cameraSectorsOverrideCount;
	}


	const TVector& camPos = pCamera->GetMatrix().rl;
	TBoundSphere bound(camPos, pCamera->IsProjector() ? pCamera->GetNearClip() : 8.0f);
	unsigned int sectorCnt = s_sectorCnt;
	TRndSector** ppSector = s_pSector;
	TRndSector** pIndoorSectors = (TRndSector**)TRndStackPool::Alloc((s_sectorCnt + 1) * sizeof(TRndSector*), RND_MEM_ALIGN_16);
	TRndSector** pOutdoorSectors = (TRndSector**)TRndStackPool::Alloc((s_sectorCnt + 1) * sizeof(TRndSector*), RND_MEM_ALIGN_16);
	unsigned int indoorCnt = 0;
	unsigned int outdoorCnt = 0;
	TVector objectPos(bound.m_center);
	unsigned int totalOutdoorSectors = 0;


	if (!bConsiderAllSectors)
	{


		if (bCameraIsSun)
		{
			unsigned int sectorCnt = s_sectorCnt;
			TRndSector** ppSector = s_pSector;
			TRndConvexHull& hull = pCamera->GetFrustumHull(false);
			unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;

			numSectors = 0;

			while (sectorCnt--)
			{
				TRndSector* pSector = *ppSector;


				if ((pSector->m_flags & 4) && !(pSector->m_smFlags & 0x820) &&

					(hull.TestBox(pSector->m_boundBox[0], coherency) & (m_visibilityThreshold | VISIBILITY_PARTIAL)))
				{




					if (!(pSector->m_smFlags & 0x400) && (pSector->m_type == RND_SECTOR_OUTDOORIMPOSTOR || pSector->m_type == RND_SECTOR_INDOORIMPOSTOR))
					{
						bool bSafeToUse = true;

						for (unsigned int j = 0; j < pSector->m_numSectorsToImpostor; j++)
						{
							const char* pSectorName = pSector->m_pSectorsToImpostor[j];
							TResource<TRndSector>& impostoredSector = pSector->m_pImpostoredSectors[j];


							if (!impostoredSector.IsPtrValid() || (impostoredSector->m_smFlags & 0x440))
							{
								bSafeToUse = false;
								break;
							}
						}

						if (bSafeToUse)
						{
							for (unsigned int j = 0; j < pSector->m_numSectorsToImpostor; j++)
							{
								TResource<TRndSector>& impostoredSector = pSector->m_pImpostoredSectors[j];

								impostoredSector->m_smFlags |= 0x800;
							}


							ASSERTMSG(numSectors < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

							pSectorList[numSectors++] = pSector;
						}
					}
					else
					{

						ASSERTMSG(numSectors < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

						pSectorList[numSectors++] = pSector;
					}
				}


				ppSector++;
			}

			return numSectors;
		}


		while (sectorCnt--)
		{
			TRndSector* pSector = *ppSector;


			TRndSector* pAddedSector = 0;
			TRndSectorType secType = pSector->m_type;


			if (secType == RND_SECTOR_OUTDOOR)
				totalOutdoorSectors++;


			if (pSector->m_numSectorHulls)
			{
				unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;

				if (pSector->m_pSectorHulls->TestSphere(bound, coherency) != VISIBILITY_INVISIBLE)
				{

					switch (secType)
					{
					case RND_SECTOR_INDOOR:

						ASSERTMSG(indoorCnt < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

						pIndoorSectors[indoorCnt++] = pSector;

						break;
					case RND_SECTOR_OUTDOOR:

						ASSERTMSG(outdoorCnt < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

						pOutdoorSectors[outdoorCnt++] = pSector;
						break;
					}
				}
			}


			ppSector++;
		}


		if (indoorCnt)
		{

			for (unsigned int idx = 0; idx < indoorCnt; idx++)
			{

				TRndSector* pIndoorSector = pIndoorSectors[idx];
				int numHulls = pIndoorSector->m_numSectorHulls - 1;
				TRndConvexHull* pHull = pIndoorSector->m_pSectorHulls + 1;
				unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;



				while (numHulls > 0)
				{
					if (pHull->TestSphere(bound, coherency) != VISIBILITY_INVISIBLE)
					{
						pIndoorSector->m_smFlags |= occupyFlags;

						pSectorList[numSectors++] = pIndoorSector;
						break;
					}
					numHulls--;
					pHull++;
				}
			}

















			if (!numSectors)
			{

				for (unsigned int idx = 0; idx < indoorCnt; idx++)
				{

					TRndSector* pIndoorSector = pIndoorSectors[idx];
					int numHulls = pIndoorSector->m_numSectorHulls - 1;
					TRndConvexHull* pHull = pIndoorSector->m_pSectorHulls + 1;
					unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;



					while (numHulls > 0)
					{
						if (pHull->TestSphere(bound, coherency) != VISIBILITY_INVISIBLE)
						{
							pIndoorSector->m_smFlags |= occupyFlags;

							pSectorList[numSectors++] = pIndoorSector;
							break;
						}
						numHulls--;
						pHull++;
					}
				}
			}















			if (numSectors)
				return numSectors;
		}

		if (outdoorCnt)
		{
			bool bFound = false;

			numSectors = 0;


			for (unsigned int idx = 0; idx < outdoorCnt; idx++)
			{

				TRndSector* pOutdoorSector = pOutdoorSectors[idx];
				int numHulls = pOutdoorSector->m_numSectorHulls - 1;
				TRndConvexHull* pHull = pOutdoorSector->m_pSectorHulls + 1;
				unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;



				while (numHulls > 0)
				{
					if (pHull->TestSphere(bound, coherency) != VISIBILITY_INVISIBLE)
					{
						pOutdoorSector->m_smFlags |= occupyFlags;

						pSectorList[numSectors++] = pOutdoorSector;
						bFound = true;
						break;
					}
					numHulls--;
					pHull++;
				}

				if (bFound)
					break;
			}


			for (unsigned int idx = 0; idx < outdoorCnt; idx++)
			{
				TRndSector* pOutdoorSector = pOutdoorSectors[idx];

				if (!(pOutdoorSector->m_smFlags & 1))
				{
					pOutdoorSector->m_smFlags |= 1;
					pSectorList[numSectors++] = pOutdoorSector;
				}
			}


			unsigned int sectorCnt = s_sectorCnt;
			TRndSector** ppSector = s_pSector;
			TRndConvexHull& hull = pCamera->GetFrustumHull(false);
			unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;


			while (sectorCnt--)
			{
				TRndSector* pSector = *ppSector;














				if (!(pSector->m_smFlags & 1) && pSector->m_type == RND_SECTOR_OUTDOOR &&

					hull.TestBox(pSector->m_boundBox[0], coherency) != VISIBILITY_INVISIBLE)
				{

					ASSERTMSG(numSectors < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

					pSectorList[numSectors++] = pSector;
				}


				ppSector++;
			}

			return numSectors;
		}
	}



	if (!numSectors && s_sectorCnt)
	{


		unsigned int sectorCnt = s_sectorCnt;
		TRndSector** ppSector = s_pSector;
		TRndConvexHull& hull = pCamera->GetFrustumHull(false);
		unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;

		numSectors = 0;

		while (sectorCnt--)
		{
			TRndSector* pSector = *ppSector;

			if (hull.TestBox(pSector->m_boundBox[0], coherency) & m_visibilityThreshold)
			{






				ASSERTMSG(numSectors < MAX_SECTOR_OVERLAP, "Camera in too many sectors!");

				pSectorList[numSectors++] = pSector;
			}




			ppSector++;
		}

		return numSectors;
	}

	return 1;
}

// Finds the sectors (at most 8) that an object is in or touches, also through portals; returns their number.
unsigned int TRndPortalAgent::GetObjectSectors(TRndStaticRenderable* pRenderable, TRndSectorList& curSectors) // FUNCTION: SHH 0x1111a0b0
{

	unsigned int numSectors = 0;
	TRndSectorList newSectorList;



	if (s_pSector[0] == s_pDummyDynamicsSector)
	{
		newSectorList += 0;
		curSectors = newSectorList;
		return 1;
	}



	const TBoundSphere& bound = *pRenderable->GetBoundSphere();
	unsigned int numIndoorCandidates = 0;
	unsigned int numOutdoorCandidates = 0;
	unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;
	TVector centre(bound.m_center);
	float radius = bound.m_radius;
	unsigned int indoorCandidateList[RND_SECTORLIST_MAXOVERLAP];
	unsigned int outdoorCandidateList[RND_SECTORLIST_MAXOVERLAP];






	for (unsigned int i = 0; i < s_sectorCnt; ++i)
	{
		TRndSector* pSector = s_pSector[i];
		unsigned int numHulls = pSector->m_numSectorHulls;
		TRndConvexHull* pHulls = pSector->m_pSectorHulls;

		pSector->m_smFlags &= ~SECTOR_VISIBILITY_OBJECT_CANDIDATE;



		for (unsigned int j = 0; j < numHulls; ++j)
		{
			if (pHulls[j].TestPoint(centre) == VISIBILITY_INVISIBLE)
			{
				if (!j)
					break;

			}

			else if (numHulls == 1 || j > 0)
			{




				ASSERTMSG((numOutdoorCandidates+numIndoorCandidates) < RND_SECTORLIST_MAXOVERLAP, "Object in too many sectors!");
				pSector->m_smFlags |= SECTOR_VISIBILITY_OBJECT_CANDIDATE;
				if (pSector->m_type == RND_SECTOR_OUTDOOR)
				{
					outdoorCandidateList[numOutdoorCandidates] = i;
					++numOutdoorCandidates;
				}
				else if (pSector->m_type == RND_SECTOR_INDOOR)
				{
					indoorCandidateList[numIndoorCandidates] = i;
					++numIndoorCandidates;
				}
			}
		}
	}
	if (numIndoorCandidates && numOutdoorCandidates)
		numOutdoorCandidates = 0;




	if (numIndoorCandidates || numOutdoorCandidates)
	{
		unsigned int candidateList[RND_SECTORLIST_MAXOVERLAP];
		unsigned int numCandidates = 0;

		for (unsigned int i = 0; i < numIndoorCandidates; ++i)
		{
			candidateList[numCandidates] = indoorCandidateList[i];
			++numCandidates;
		}
		for (unsigned int i = 0; i < numOutdoorCandidates; ++i)
		{
			candidateList[numCandidates] = outdoorCandidateList[i];
			++numCandidates;
		}

		for (unsigned int i = 0; i < numCandidates; ++i)
		{
			unsigned int sectorIndex = candidateList[i];
			TRndSector* pSector = s_pSector[sectorIndex];
			TRndPortal* pPortal = pSector->m_pPortals;
			unsigned int numPortals = pSector->m_numPortals;
			bool bOutdoor = pSector->m_type == RND_SECTOR_OUTDOOR;



			while (numPortals--)
			{
				TRndSector* pAdjacentSector = pPortal->m_pAdjacentSector.GetPtr();
				if (pAdjacentSector && !(pAdjacentSector->m_smFlags & SECTOR_VISIBILITY_OBJECT_CANDIDATE))
				{
					if ((bOutdoor && pAdjacentSector->m_type == RND_SECTOR_INDOOR) || !bOutdoor)
					{
						TPlane portalPlane = pPortal->m_plane;
						portalPlane.Invert();

						float distance = portalPlane.DistanceToPlane(centre);
						if (distance < radius && distance >= -radius)
						{
							TRndConvexHull* pPortalHull = pPortal->GetVolumeHull();
							if (pPortalHull->TestSphere(bound, coherency) != VISIBILITY_INVISIBLE)
							{










								pAdjacentSector->m_smFlags |= SECTOR_VISIBILITY_OBJECT_CANDIDATE;

								ASSERTMSG(numSectors < RND_SECTORLIST_MAXOVERLAP, "Object in too many sectors!");

								pAdjacentSector->m_smFlags |= SECTOR_VISIBILITY_OBJECT_CANDIDATE; // set twice, as in retail and the X360 build

								newSectorList += pAdjacentSector->m_smSectorId; ++numSectors;
							}
						}
					}
				}
				++pPortal;
			}
		}
		if (numOutdoorCandidates)
		{
			for (unsigned int i = 0; i < s_sectorCnt; ++i)
			{
				TRndSector* pSector = s_pSector[i];
				if (pSector->m_type == RND_SECTOR_OUTDOOR && !(pSector->m_smFlags & SECTOR_VISIBILITY_OBJECT_CANDIDATE))
				{
					unsigned int numHulls = pSector->m_numSectorHulls;
					TRndConvexHull* pHulls = pSector->m_pSectorHulls;
					for (unsigned int j = 0; j < numHulls; ++j)
					{
						if (pHulls[j].TestSphere(bound, coherency) == VISIBILITY_INVISIBLE)
						{
							if (!j)
								break;

						}
						else if (numHulls == 1 || j > 0)
						{









							ASSERTMSG(numSectors < RND_SECTORLIST_MAXOVERLAP, "Object in too many sectors!");
							newSectorList += i;
							++numSectors;
							break;
						}
					}
				}
			}
		}
		for (unsigned int i = 0; i < numCandidates; ++i)
		{
			newSectorList += candidateList[i];
			++numSectors;
		}
	}







	else
	{
		unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;
		for (unsigned int i = 0; i < s_sectorCnt; ++i)
		{
			TRndSector* pSector = s_pSector[i];
			unsigned int numHulls = pSector->m_numSectorHulls;
			TRndConvexHull* pHulls = pSector->m_pSectorHulls;
			for (unsigned int j = 0; j < numHulls; ++j)
			{
				if (pHulls[j].TestSphere(bound, coherency) == VISIBILITY_INVISIBLE)
				{
					if (!j)
						break;

				}
				else if (numHulls == 1 || j > 0)
				{
					if (numSectors < RND_SECTORLIST_MAXOVERLAP)
					{
						newSectorList += i;
						++numSectors;
					}
					break;
				}
			}
		}
	}




	curSectors = newSectorList;

	return numSectors;
}
void TRndPortalAgent::SetExclusionCameras(signed char* pCamID, unsigned int numCameras) // FUNCTION: SHH 0x1111acd0
{
	TRndSMData mask(0);
	if (pCamID)
	{
		while (numCameras--)
		{
			signed char camID = *pCamID++;
			if (camID != -1)
			{
				mask.SetBit(camID);
			}
		}
	}
	m_exclusionCameras = mask;



}

// Forces the next Execute() to start from these sectors and this hull instead of the camera's own.
void TRndPortalAgent::SetCameraOverride(TRndSector** ppCameraSectors, int numSectors, TRndConvexHull* pConvexHull) // FUNCTION: SHH 0x1111ad90
{
	m_ppCameraSectorsOverride = ppCameraSectors;
	m_cameraSectorsOverrideCount = ppCameraSectors ? numSectors : 0;
	m_pCameraConvexHullOverride = pConvexHull;
}

// Removes this camera's "visible" marks from the listed dynamic, static and skybox objects and their parents.
void TRndPortalAgent::ClearVisibilityFlags() // FUNCTION: SHH 0x1111add0
{



	TRndSMData camIDMask(0);
	camIDMask.SetBit(TRndCameraState::GetCurrentBase()->GetID());





	camIDMask |= m_eyeMask;

	TRndSceneLinkManager* outputLists[3];
	outputLists[0] = &m_visibleDynamicRenderables;
	outputLists[1] = &GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList;
	outputLists[2] = &GetOutputList(RND_PORTALLIST_SKYBOX, 0)->m_renderableList;
	for (unsigned int i = 0; i < 3; ++i)
	{
		TRndDynamicRenderable* pLastTransformParent = 0;

		TRndSceneLink* runner = outputLists[i]->GetHead();
		while (runner)
		{

			TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(runner->m_pData);


			TRndDynamicRenderable* pTransformParent = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
			if (pTransformParent && pTransformParent != pLastTransformParent)
			{
				pTransformParent->m_smFlags &= camIDMask;
				pLastTransformParent = pTransformParent;
			}
			pRenderable->m_smFlags &= camIDMask;
			runner = runner->m_pNext;
		}
	}
}
// Finds the objects and lights the current camera or light can see, then resets all one-time options.
void TRndPortalAgent::Execute() // FUNCTION: SHH 0x1111af30
{
	ClearOutputLists();
	m_visibleDynamicRenderables.Clear();
	m_lodLevel = 0xffffffff;

	if (!(m_executionHintFlags & RND_EXEC_PORTAL_INPUT_ONLY))
	{
		TRndCameraBase* pCamera = TRndCameraState::GetCurrentBase();
		bool bIsLight = pCamera->IsLight();
		float projMtxY = pCamera->IsPointLight() ? 1.0f : TRndCameraState::GetCurrent()->GetProjMatrix().ry.y;
		TRndSector** pCameraSector = static_cast<TRndSector**>(TRndStackPool::Alloc((s_sectorCnt + 1) * sizeof(TRndSector*), RND_MEM_ALIGN_16));
		bool bCameraIsSun = pCamera->IsProjector() && (static_cast<TRndProjectorLight*>(pCamera)->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH));
		unsigned int numSectors = GetCameraSectors(pCamera, pCameraSector, bCameraIsSun);
		unsigned int sectorVisiblityFlags = 1;
		unsigned int portallingFlags = 0;
		bool bIgnoreAllPortals = bCameraIsSun || (m_executionHintFlags & 0x10);
		bool bLookThroughPortals = true;
		bool bCameraIsEye = false; // The original leaves this eye-camera flag unused.

		if (pCamera->IsPointLight() && static_cast<TRndPixelLight*>(pCamera)->m_affectsSector != RND_LIGHT_AFFECTSSECTOR_AUTOMATIC)
			bLookThroughPortals = false;
		if (pCamera->IsProjector() && static_cast<TRndProjectorLight*>(pCamera)->m_affectsSector != RND_LIGHT_AFFECTSSECTOR_AUTOMATIC)
			bLookThroughPortals = false;

		m_eyeMask.SetBits(0);
		if (m_executionHintFlags & 4)
			portallingFlags = 2;
		if (!bIsLight && !(m_executionHintFlags & RND_EXEC_FADING))
		{
			m_eyeMask.SetBit(MAX_PORTAL_SECTORS - 1);
			sectorVisiblityFlags |= 0x1600;
			ProcessSkyBox();
		}

		m_lodLevel = (m_executionHintFlags & 0x80) ? 0x80000001 : 0x80000000;
		if (m_executionHintFlags & 0x100)
			m_lodLevel = 0xffffffff;

		pCameraSector[numSectors] = s_pDummyDynamicsSector;
		++numSectors;
		PushHullStack(pCameraSector, numSectors, m_pCameraConvexHullOverride ? *m_pCameraConvexHullOverride : pCamera->GetFrustumHull(false), (sectorVisiblityFlags | 2) & ~0x1000);

		if (bLookThroughPortals)
		{
			s_bDrawPortal = !bIsLight;
			GatherAntiPortalsAndPortalHulls(pCamera, projMtxY, bCameraIsSun, sectorVisiblityFlags, bIgnoreAllPortals ? 1 : portallingFlags);
		}

		if (sectorVisiblityFlags & SECTOR_VISIBILITY_ALLOW_IMPOSTORS)
			GatherDynamicObjectsAndCalcLOD();
		FilterObjects();
		if (sectorVisiblityFlags & SECTOR_VISIBILITY_ALLOW_IMPOSTORS)
		{
			CreateSunLight();
			FilterLights();
		}
		PopHullStack();
		CleanHullStack(true);
		if (m_executionHintFlags & 0x40)
			ClearVisibilityFlags();
	}
	else
	{
		SplitModelsIntoMeshesAndAddToOutputRenderLists(m_pInputLists[0]->m_renderableList.GetHead(), *GetOutputList(RND_PORTALLIST_MOTIONBLUR, 0), *GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));
	}

	m_ppStaticCache = 0;
	m_visibilityThreshold = VISIBILITY_NOT_INVISIBLE;
	m_exclusionCameras.SetBits(0);
	m_executionHintFlags = 0;
	SetCameraOverride(0, 0, 0);








































}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1111eab0 ??_ETRndPortalAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x1111eaf0 ??_ETRndPortalHull@@QAEPAXI@Z

// Additional functions owned by this object.
// FUNCTION: SHH 0x1111ed90 ?AddLink@TRndLinkManager@@QAEXPAUTRndLink@@@Z // inline body on RndScene.h:59; retail asserts on rndscene.h line 88 (lowercase __FILE__), which our header layout does not reach


// FUNCTION: SHH 0x1111f3e0 ?Invert@TPlane@@QAEXXZ

// FUNCTION: SHH 0x1111f870 ?New@?$TRndStructPool@UTRndSceneLink@@@@QAEPAUTRndSceneLink@@XZ
// FUNCTION: SHH 0x1111f940 ?Free@?$TRndStructPool@UTRndSceneLink@@@@QAEXPAUTRndSceneLink@@@Z
// FUNCTION: SHH 0x1111fb10 ?Init@?$TRndStructPool@UTRndSceneLink@@@@QAEXII@Z
// FUNCTION: SHH 0x1111fc90 ?Shutdown@?$TRndStructPool@UTRndSceneLink@@@@QAEXXZ
// FUNCTION: SHH 0x1111fd60 ?New@?$TRndStructPool@UTRndSceneLinkPair@@@@QAEPAUTRndSceneLinkPair@@XZ
// FUNCTION: SHH 0x1111fe50 ?Free@?$TRndStructPool@UTRndSceneLinkPair@@@@QAEXPAUTRndSceneLinkPair@@@Z
// FUNCTION: SHH 0x11120020 ?Init@?$TRndStructPool@UTRndSceneLinkPair@@@@QAEXII@Z
// FUNCTION: SHH 0x111201c0 ?Shutdown@?$TRndStructPool@UTRndSceneLinkPair@@@@QAEXXZ
// FUNCTION: SHH 0x11120290 ?New@?$TRndStructPool@UTRndSceneLinkManager@@@@QAEPAUTRndSceneLinkManager@@XZ
// FUNCTION: SHH 0x11120370 ?Free@?$TRndStructPool@UTRndSceneLinkManager@@@@QAEXPAUTRndSceneLinkManager@@@Z
// FUNCTION: SHH 0x11120530 ?Init@?$TRndStructPool@UTRndSceneLinkManager@@@@QAEXII@Z
// FUNCTION: SHH 0x111206c0 ?Shutdown@?$TRndStructPool@UTRndSceneLinkManager@@@@QAEXXZ














// Returns the volume in front of and behind the portal opening, used to test which objects stick through it. It
// has one side plane per portal edge and no end caps. It is built on first use and owned by the portal.
inline TRndConvexHull* TRndPortal::GetVolumeHull() // FUNCTION: SHH 0x1111f430
{
	if (!m_pVolumeHull)
	{
		m_pVolumeHull = new TRndConvexHull;
		m_pVolumeHull->InitPlanesAndVertices(m_numVertices, 0, 0, 0);
		TPlane portalPlane = m_plane;
		unsigned int numVertices = m_numVertices;
		TVector* pVertices = m_pVertices;
		unsigned int planeId = 0;
		TVector planeOffset;
		portalPlane.Invert();
		planeOffset = *portalPlane.Get_Vector3();
		int vtxIdx;
		for (vtxIdx = 0; vtxIdx < m_numVertices - 1; ++vtxIdx)
		{
			m_pVolumeHull->Plane(planeId).Compute(pVertices[vtxIdx], pVertices[vtxIdx] + planeOffset, pVertices[vtxIdx + 1], 0.0f);
			++planeId;
		}
		m_pVolumeHull->Plane(planeId).Compute(pVertices[vtxIdx], pVertices[vtxIdx] + planeOffset, pVertices[0], 0.0f);
	}
	return m_pVolumeHull;
}
