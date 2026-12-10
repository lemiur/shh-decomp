#include "RndPortalAgent.h"
#include "RndPortal.h"
#include "RndSector.h"
#include "RndCamera.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdMathPlane.h"
#include "../system/RndMemory.h"
#include "RndShadowMapAgent.h"
#include "RndLight.hpp"
#include "../system/RndCameraState.hpp"
TPlane* TRndPortalHull::s_pPlaneStack; // GLOBAL: SHH 0x11e55b84
TPlane* TRndPortalHull::s_pPlaneStackBase; // GLOBAL: SHH 0x11e55b88
TVector* TRndPortalHull::s_pPositionStack; // GLOBAL: SHH 0x11e55b8c
TVector* TRndPortalHull::s_pPositionStackBase; // GLOBAL: SHH 0x11e55b90
TRndSector** TRndPortalAgent::s_pSector; // GLOBAL: SHH 0x11e55b98
unsigned int TRndPortalAgent::s_sectorCnt; // GLOBAL: SHH 0x11e55b9c
unsigned int TRndPortalAgent::s_validSectorCnt; // GLOBAL: SHH 0x11e55ba0
bool TRndPortalAgent::s_sectorCacheValid; // GLOBAL: SHH 0x11e55ba4
#include "../../../Standard/StdTimer.h"
#include "../Geometry/rndModel.h"
static const unsigned int NUM_PORTAL_PLANES = 12288, NUM_PORTAL_POSITIONS = 8192;
static const unsigned int NUM_PORTAL_HULLS = 256, RND_PORTAL_STACK_DEPTH = 8, RND_SKYBOXSECTORS_MAX = 8;
// path: Slayer\Engine\eGraphics\scene\RndPortalAgent.cpp
static bool s_bCacheSunlightSectors = true; // GLOBAL: SHH 0x11900fd5
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e55ba8
static TRndSector* s_pDummyDynamicsSector; // GLOBAL: SHH 0x11e55bac
static TRndProjectorLight* s_pSunLight; // GLOBAL: SHH 0x11e55bb0
static struct TRndWorld* s_pWorld; // GLOBAL: SHH 0x11e55b60
static TMatrix3 s_orientationMtx[6]; // GLOBAL: SHH 0x11e55bc0
static TRndStructPool<TRndSceneLinkPair> s_linkPairPool; // GLOBAL: SHH 0x11e55ce0
static TRndStructPool<TRndSceneLinkManager> s_linkMgrPool; // GLOBAL: SHH 0x11e55d00
static TRndStructPool<TRndSceneLink> s_linkPool; // GLOBAL: SHH 0x11e55d20
unsigned int TRndPortalAgent::s_numSkyboxSectors; // GLOBAL: SHH 0x11e55b94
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

static unsigned int s_impostorableIndex; // GLOBAL: SHH 0x11e55bb4
#include "../../../Standard/StdDynArray.hpp"
static bool s_bSunLightIsStatic; // GLOBAL: SHH 0x11e55ba5
static const unsigned int MAX_MANAGEABLE_LIGHTS = 512;
#include "rndWorld.h"
#include <float.h>
bool TRndPortalAgent::s_bCachePortalGeometry; // GLOBAL: SHH 0x11e55ba6













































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



void TRndPortalHull::Init() // FUNCTION: SHH 0x1110df40
{
	s_pPlaneStackBase = new TPlane[NUM_PORTAL_PLANES];
	s_pPositionStackBase = new TVector[NUM_PORTAL_POSITIONS];
	Reset();

}


void TRndPortalHull::Destroy() // FUNCTION: SHH 0x1110e020
{
	delete[] s_pPlaneStackBase;
	delete[] s_pPositionStackBase;
}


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


void TRndPortal::SetActive(const bool isActive) // FUNCTION: SHH 0x1110e060
{
	const bool oldActive = m_bIsEnabled[0];
	if (oldActive != isActive)
	{
		TRndPortalAgent::InvalidateSunlightVisibility();
		m_bIsEnabled[0] = isActive;
	}







}




TRndPortalAgent::TRndPortalAgent() // FUNCTION: SHH 0x1110e0a0
{
	InitLists(1, RND_PORTALLIST_MAX, 1);
	m_hullStackDepth = 0;
	m_pHullStack = new TRndPortalHull[NUM_PORTAL_HULLS];
	m_hullIndex = -1;
	m_pAntiHullStack = new TRndPortalHull[NUM_PORTAL_HULLS];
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


TRndPortalAgent::~TRndPortalAgent() // FUNCTION: SHH 0x1110e3e0
{
	delete[] m_pHullStack;
	delete[] m_pAntiHullStack;
	DestroyStatics();


}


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



























































































































































































































































void TRndPortalAgent::GatherLights(const TVector& worldCentre, const float worldRadius) // STUB: SHH 0x1110f640 // The light cache and batch association path is incomplete.
{


















































































































































































































}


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


void TRndPortalAgent::ResetLightAssociations() // FUNCTION: SHH 0x11111750
{
	for (unsigned int i = 0; i < s_sectorCnt; ++i)
	{
		TRndSector* pSector = s_pSector[i];
		FreeCachedSectorLight(pSector, false);
	}


}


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


void TRndPortalAgent::InvalidateSunlightVisibility() // FUNCTION: SHH 0x11111a00
{
	s_bCacheSunlightSectors = true;
}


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


void TRndPortalAgent::PushHullStack(TRndSector** ppSector, const unsigned int numSectors, TRndConvexHull& hull, unsigned int sectorVisibilityFlags) // FUNCTION: SHH 0x11111b40
{




	ASSERTMSG(m_hullStackDepth < RND_PORTAL_STACK_DEPTH, "Hull stack too deep!");
	m_hullIndexStack[m_hullStackDepth].m_hullIndex = m_hullIndex;
	m_hullIndexStack[m_hullStackDepth].m_antiHullIndex = m_antiHullIndex;
	++m_hullStackDepth;
	++m_hullIndex;
	m_pHullStack[m_hullIndex].Init(ppSector, numSectors, hull, sectorVisibilityFlags);

}


void TRndPortalAgent::PopHullStack() // FUNCTION: SHH 0x11111c70
{
	if (m_hullStackDepth)
	{
		--m_hullStackDepth;
		m_hullIndex = m_hullIndexStack[m_hullStackDepth].m_hullIndex;
		m_antiHullIndex = m_hullIndexStack[m_hullStackDepth].m_antiHullIndex;
	}

}


TRndPortalHull* TRndPortalAgent::GetHullBase(int& hullCount) // FUNCTION: SHH 0x11111ce0
{
	int start = m_hullIndexStack[m_hullStackDepth - 1].m_hullIndex + 1;
	hullCount = m_hullIndex + 1 - start;
	return m_pHullStack + start;


}


TRndPortalHull* TRndPortalAgent::GetAntiHullBase(int& hullCount) // FUNCTION: SHH 0x11111d30
{
	int start = m_hullIndexStack[m_hullStackDepth - 1].m_antiHullIndex + 1;
	hullCount = m_antiHullIndex + 1 - start;
	return m_pAntiHullStack + start;


}


TRndPortalHull* TRndPortalAgent::ConstructPortalHull(TRndPortal* pParentPortal, TVector* pInPoints, const int numInPoints, const TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // STUB: SHH 0x11111d80 // The portal hull, sector visibility, or traversal path is incomplete.
{
	return 0;







































































































































































































}


TRndPortalHull* TRndPortalAgent::ConstructAntiPortalHull(const TVector& eye, const float cosTheta, TVector* pInPoints, const int numInPoints, const TRndConvexHull& eyeHull, const bool isEnabled, const char* pName) // STUB: SHH 0x11112a80 // The portal hull, sector visibility, or traversal path is incomplete.
{
	return 0;



























































































}


int ClipPortal(TRndPortalHull& hullElement, unsigned int numPlanes, TRndPortalClone* pInPortal, TRndPortalClone**& ppOutPortals, int& outPortalCount) // FUNCTION: SHH 0x1111f300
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


void TRndPortalAgent::GatherVisiblePortalHulls(TRndPortalClone* pPortal, TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // STUB: SHH 0x11113210 // The portal hull, sector visibility, or traversal path is incomplete.
{
































































































































































}


void TRndPortalAgent::FilterPortalsWithAntiPortals(TRndPortalHull& ourEyeHull, const TRndPortalCachedEyeData& eyeData) // STUB: SHH 0x111139c0 // The portal hull, sector visibility, or traversal path is incomplete.
{














































































































































}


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


void TRndPortalAgent::CreateMeshVolume(TRndCameraBase* pCamera, const TBoundBox& box, TRndConvexHull& hull) // STUB: SHH 0x11114240 // The projection or clipping math and its inline vector operations are incomplete.
{






























































}


void TRndPortalAgent::CreateMeshVolume(TRndCameraBase* pCamera, const TBoundSphere& sphere, TRndConvexHull& hull) // STUB: SHH 0x111150e0 // The projection or clipping math and its inline vector operations are incomplete.
{




























}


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


void TRndPortalAgent::FilterObjects() // STUB: SHH 0x11115a00 // The portal hull, sector visibility, or traversal path is incomplete.
{

































































































































































































































































































































}


void TRndPortalAgent::SplitModelsIntoMeshesAndAddToOutputRenderLists(TRndSceneLink* pLink, TRndSceneList& outputListMotionBlur, TRndSceneList& outputListProcGeometry) // STUB: SHH 0x11116ac0 // The portal hull, sector visibility, or traversal path is incomplete.
{






















































































































}


void CalcProjectorLOD(TRndProjectorLight* pProjectorLight) // STUB: SHH 0x11117300 // The required PC light layout, including the array stride, is still open.
{













































































































}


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


unsigned int TRndPortalAgent::GetCameraSectors(TRndCameraBase* pCamera, TRndSector** pSectorList, bool bCameraIsSun) // STUB: SHH 0x11118f20 // The portal hull, sector visibility, or traversal path is incomplete.
{
	return 0;





























































































































































































































































































































































































































}


unsigned int TRndPortalAgent::GetObjectSectors(TRndStaticRenderable* pRenderable, TRndSectorList& curSectors) // STUB: SHH 0x1111a0b0 // The portal hull, sector visibility, or traversal path is incomplete.
{
	return 0;





































































































































































































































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


void TRndPortalAgent::SetCameraOverride(TRndSector** ppCameraSectors, int numSectors, TRndConvexHull* pConvexHull) // FUNCTION: SHH 0x1111ad90
{
	m_ppCameraSectorsOverride = ppCameraSectors;
	m_cameraSectorsOverrideCount = ppCameraSectors ? numSectors : 0;
	m_pCameraConvexHullOverride = pConvexHull;
}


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

void TRndPortalAgent::Execute() // STUB: SHH 0x1111af30 // VC8 emits SUB instead of ADD for the LOD flag bias.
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

		m_lodLevel = 0x80000000u + ((m_executionHintFlags & 0x80u) != 0);
		if (m_executionHintFlags & 0x100)
			m_lodLevel = 0xffffffff;

		pCameraSector[numSectors] = s_pDummyDynamicsSector;
		++numSectors;
		PushHullStack(pCameraSector, numSectors, m_pCameraConvexHullOverride ? *m_pCameraConvexHullOverride : pCamera->GetFrustumHull(false), (sectorVisiblityFlags | 2) & ~0x1000);

		if (bLookThroughPortals)
		{
			s_bCachePortalGeometry = !bIsLight;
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

// STUB: SHH 0x1110ea50 (no PDB evidence: ?AssociateLightWithSectorsAndEnvironmentGeometry@TRndPortalAgent@@AAEXPAUTRndLight@@PAUTRndSector@@@Z) // The portal hull, sector visibility, or traversal path is incomplete.


// Compiler-generated in this object:
// FUNCTION: SHH 0x1111eab0 ??_ETRndPortalAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x1111eaf0 ??_ETRndPortalHull@@QAEPAXI@Z

// Additional functions owned by this object.
// FUNCTION: SHH 0x1111ed90 ?AddLink@TRndLinkManager@@QAEXPAUTRndLink@@@Z // inline body on RndScene.h:59; retail asserts on rndscene.h line 88 (lowercase __FILE__), which our header layout does not reach
// STUB: SHH 0x1111f270 ?ComputePlane@TRndConvexHull@@QAE_NHABUTVector@@00@Z // The sector data, bounds, or renderer ownership path is incomplete.
// STUB: SHH 0x1111f3c0 ??0TRndIntFloat@@QAE@XZ // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x1111f3e0 ?Invert@TPlane@@QAEXXZ // The PC helper body and its original caller have not both been recovered.
// STUB: SHH 0x1111f430 ?GetVolumeHull@TRndPortal@@QAEPAUTRndConvexHull@@XZ // The portal hull, sector visibility, or traversal path is incomplete.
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

template TRndSceneLink* TRndStructPool<TRndSceneLink>::New();
template void TRndStructPool<TRndSceneLink>::Free(TRndSceneLink*);
template void TRndStructPool<TRndSceneLink>::Init(unsigned int, unsigned int);
template void TRndStructPool<TRndSceneLink>::Shutdown();

template TRndSceneLinkPair* TRndStructPool<TRndSceneLinkPair>::New();
template void TRndStructPool<TRndSceneLinkPair>::Free(TRndSceneLinkPair*);
template void TRndStructPool<TRndSceneLinkPair>::Init(unsigned int, unsigned int);
template void TRndStructPool<TRndSceneLinkPair>::Shutdown();

template TRndSceneLinkManager* TRndStructPool<TRndSceneLinkManager>::New();
template void TRndStructPool<TRndSceneLinkManager>::Free(TRndSceneLinkManager*);
template void TRndStructPool<TRndSceneLinkManager>::Init(unsigned int, unsigned int);
template void TRndStructPool<TRndSceneLinkManager>::Shutdown();
