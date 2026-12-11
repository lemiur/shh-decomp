#include "RndShadowMapAgent.h"
#include "RndLight.hpp"
#include "RndProcGeometryAgent.h"
#include "../material/RndTexture.hpp"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdCriticalSection.h"
#include "../Geometry/RndRenderable.h"
#include "../system/RndDriver.h"
#include "../system/RndCameraState.hpp"
#include "../Geometry/RndModel.h"
// path: Slayer\Engine\eGraphics\scene\RndShadowMapAgent.cpp
#include "../material/RndDynamicTexture.h"
#include "../../../Standard/StdStatistics.h"
#include "../debugandprofile/RndDebug.h"
#include <stdio.h>
enum
{
	RND_EXEC_PIXEL_LIGHT = 0x10180,
	RND_MAX_PERSONALIZED_MEMBERS = 32
};
struct TRndPersonalizedProjectorClub
{
	TRndModel* m_pModel;
	TRndSMData m_inclusionFlags;
};
static TGridData s_gridData[9]; // GLOBAL: SHH 0x11e56610
static unsigned char s_numPersonalizedClubMembers; // GLOBAL: SHH 0x11e56277
static TRndPersonalizedProjectorClub s_personalizedClubMember[RND_MAX_PERSONALIZED_MEMBERS]; // GLOBAL: SHH 0x11e56978
static bool s_bRegistryEnabled = true; // GLOBAL: SHH 0x11901058
static bool s_bLightMappedSunlight = true; // GLOBAL: SHH 0x11901059
static bool s_bDoHiResShadowMapping; // GLOBAL: SHH 0x11e5625a
static bool s_bUpdateGlobalProjector; // GLOBAL: SHH 0x11e5625b
static bool s_bClearSharedShadowmaps; // GLOBAL: SHH 0x11e56274
static TRndAtlas s_whiteTextureAtlas; // GLOBAL: SHH 0x11e562a0
static TRndShadowMapCache s_gridProjCache[3]; // GLOBAL: SHH 0x11e56320
static TRndProjectorRegistry s_projectorRegistry[2]; // GLOBAL: SHH 0x11e56540
static TRndPersonalizedProjectorGroup* s_pPersonalizedProjectorGroups; // GLOBAL: SHH 0x11e56268
static unsigned int s_numPersonalizedProjectorGroups; // GLOBAL: SHH 0x11e5626c
static bool s_bAllocatedSharedShadowMap; // GLOBAL: SHH 0x11e56275
static TRndProjectorLight** s_ppProjectorList; // GLOBAL: SHH 0x11e5627c
static TRectangle s_masterLightViewport; // GLOBAL: SHH 0x11e56c90
static int s_gridResResolution; // GLOBAL: SHH 0x11e56288
static unsigned int s_totalRes; // GLOBAL: SHH 0x11e56290
static unsigned int s_numProjectorsToAllocate; // GLOBAL: SHH 0x11e56280
static float s_parallelDepthBias = 1.0f; // GLOBAL: SHH 0x11901070
static float s_parallelSlopeBias = 4.5f; // GLOBAL: SHH 0x11901074
static float s_spotDepthBias = 1.0f; // GLOBAL: SHH 0x11901078
static float s_spotSlopeBias = 4.5f; // GLOBAL: SHH 0x1190107c
float TRndAtlasClamp::s_gridResTotalWidth; // GLOBAL: SHH 0x11e56294
float TRndAtlasClamp::s_gridResTotalHeight; // GLOBAL: SHH 0x11e56298
static int s_shadowMapScaleRequested; // GLOBAL: SHH 0x11e56284
static int s_shadowMapScale = -1; // GLOBAL: SHH 0x1190105c
static int s_gridResTexStep; // GLOBAL: SHH 0x11e5628c
static bool s_bGridCreated; // GLOBAL: SHH 0x11e56276
static TRndShadowMapResource s_gridProjResource; // GLOBAL: SHH 0x11e567d4
static TRndAtlasOverlay s_colourMapAtlas(1024, 512, 64, 0, 0); // GLOBAL: SHH 0x11e56838
enum { SUN_GRID_RESOLUTION = 1024, SUN_ATLAS_BLOCK_SIZE = 128, SUN_ATLAS_INITIAL_SIZE = 3072 };
static TRndAtlasOverlay s_shadowMapAtlas(SUN_ATLAS_INITIAL_SIZE, SUN_ATLAS_INITIAL_SIZE, SUN_ATLAS_BLOCK_SIZE, 0, 0); // GLOBAL: SHH 0x11e56bf8
static TRndAtlasOverlay s_staticShadowMapAtlas(SUN_ATLAS_INITIAL_SIZE, SUN_ATLAS_INITIAL_SIZE, SUN_ATLAS_BLOCK_SIZE, 0, 0); // GLOBAL: SHH 0x11e56408
static TRndAtlasMap s_sunAtlasScalesAndOffset[10]; // GLOBAL: SHH 0x11e568d0
static TVector4 s_sunAtlasClamp[10]; // GLOBAL: SHH 0x11e564a0

static TRectangle s_sunWorldToAtlasMapper[10] = // GLOBAL: SHH 0x11e56368
{
	TRectangle(0, 0, 1, 1),
	TRectangle(4, 4, 1, 1),
	TRectangle(4, 3, 2, 1),
	TRectangle(5, 4, 1, 2),
	TRectangle(3, 5, 2, 1),
	TRectangle(3, 3, 1, 2),
	TRectangle(3, 0, 6, 3),
	TRectangle(6, 3, 3, 6),
	TRectangle(0, 6, 6, 3),
	TRectangle(0, 0, 3, 6)
};

static TRectangle s_sunAtlasAssignment[10] = // GLOBAL: SHH 0x11e56570
{
	TRectangle(0, 0, 2, 2),
	TRectangle(2, 2, 2, 2),
	TRectangle(2, 1, 2, 1),
	TRectangle(4, 2, 1, 2),
	TRectangle(2, 4, 2, 1),
	TRectangle(1, 2, 1, 2),
	TRectangle(2, 0, 2, 1),
	TRectangle(5, 2, 1, 2),
	TRectangle(2, 5, 2, 1),
	TRectangle(0, 2, 1, 2)
};

static TVector2 s_sunStaticCacheAssignment[9] = // GLOBAL: SHH 0x11e567f0
{
	TVector2(0, 0),
	TVector2(2, 0),
	TVector2(2, 2),
	TVector2(2, 1),
	TVector2(3, 2),
	TVector2(0, 2),
	TVector2(4, 0),
	TVector2(0, 3),
	TVector2(4, 2)
};


static TRndProjectorLight* s_pPersonalizedProjectors[2]; // GLOBAL: SHH 0x11e56240
static TRndProjectorLight* s_pSunlightNearProjector; // GLOBAL: SHH 0x11e56248 // Name inferred from the grid update.
static TRndProjectorLight* s_pSunlightProjector50; // GLOBAL: SHH 0x11e56250
static TRndProjectorLight* s_pSunlightFarProjector; // GLOBAL: SHH 0x11e56254 // Name inferred from the grid update.
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e56260
static TRndTexture* s_pColourMap; // GLOBAL: SHH 0x11e56278
static TRndShadowMapResource s_gridProjDBResource; // GLOBAL: SHH 0x11e567c0
static TRndSunlightGrid s_sunlightGrid; // GLOBAL: SHH 0x11e56970
static unsigned int s_unk11e5624c; // GLOBAL: SHH 0x11e5624c // The PC constructor clears this slot on the first instance.
static unsigned int s_numPersonalizedProjectors; // GLOBAL: SHH 0x11e56270
static unsigned int s_sunBufferIndex; // GLOBAL: SHH 0x11e5625c
static TVector s_sunFocusPos; // GLOBAL: SHH 0x11e56560
static int s_sunlightFrozen = 1; // GLOBAL: SHH 0x11901054
static bool s_bDoubleBufferedGrid; // GLOBAL: SHH 0x11e56258
static bool s_bSunlightDirty; // GLOBAL: SHH 0x11e56259
static TRndProjectorLight* s_pMasterSunlight; // GLOBAL: SHH 0x11e56264



























































inline void TRndAtlasOverlay::Reserve(const TRndAtlasOverlay& initAtlas)
{
	for (int i = 0; i < 32; ++i)
	{
		m_allocFlag[i] |= initAtlas.m_allocFlag[i];
	}
}

inline bool TRndAtlas::SetResolution(int res)
{
	m_resolution = static_cast<unsigned char>(res);
	return m_previousResolution != m_resolution;
}



#include "../Helpers/RndPrimitives.h"
#include "../Helpers/Rnd2DPrim.h"
#include "../ViewportFX/RndVFXManager.h"
#include "../system/RndDisplayManager.h"
#include "../Geometry/RndIMM.h"

#include "../../../Standard/StdTimer.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../material/RndMaterial.h"

inline TRectangle* TRndShadowMapCache::GetAtlasArea(eRndShadowMapID id)
{
	return m_pAtlasArea[id];
}

inline void TRndShadowMapCache::CopyBuffer(eRndShadowMapID destID, eRndSurfaceUsage destUsage, TRndShadowMapCache& srcMap, eRndShadowMapID srcID, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea)
{
	if (m_pShadowMap[destID] && srcMap.m_pShadowMap[srcID])
	{
		m_pShadowMap[destID]->CopyBuffer(srcMap.m_pShadowMap[srcID], destUsage, srcUsage, pSrcArea, pDestArea);
	}
}







inline void TRndPortalAgent::SetStaticObjectList(TRndSceneLinkManager** ppStaticCache, bool bIsStatic)
{
	m_ppStaticCache = ppStaticCache;
	m_bUseStaticMemForCache = bIsStatic;
}

inline void TRndPortalAgent::SetVisibilityThreshold(ePlaneClipTest visibilityThreshold)
{
	m_visibilityThreshold = visibilityThreshold;
}

inline bool TRndRenderable::IsRequiringShadowMapUpdate() const
{
	// Retail's bitwise OR makes the radiance bit unconditional.
	return ((m_stateFlags & 0xc00) | 0x10) != 0;
}


































static void OutputLightStatistics(TRndLight* pLight, TRndSceneLinkType lightType, TRndSceneLinkManager& cameraList) // FUNCTION: SHH 0x11133430 static OutputLightStatistics
{
	if (lightType == RND_SCENELINK_STATIC_LIGHT)
	{
		if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
		{
			if ((pLight->m_flags & (RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | 0x40)) != 0x40)
			{
				// Original precedence bug: bitwise OR binds looser than bitwise AND.
				if ((pLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)) | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC)
				{
					static TIDString __s_statName("Static Shadowmap Projectors Visible");
					static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
					__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
				}
				else
				{
					static TIDString __s_statName("Static Non-Shadowmap Projectors Visible");
					static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
					__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
				}
			}
		}
		else
		{
			static TIDString __s_statName("Static Pixel Lights Visible");
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
		}
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_LIGHTFRUSTUMS))
			TRndDebug::DrawLightFrustum(pLight, TRGBA(1.0f, 0.0f, 1.0f, 0.0f));
		TRndSceneLink* pCameraLink = cameraList.GetHead();
		while (pCameraLink)
		{
			if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_LIGHTFRUSTUMS))
				TRndDebug::DrawLightName(static_cast<TRndCamera*>(pCameraLink->m_pData), pLight, TRGBA(1.0f, 0.0f, 1.0f, 0.0f));
			pCameraLink = pCameraLink->m_pNext;
		}
	}
	else if (lightType == RND_SCENELINK_DYNAMIC_LIGHT)
	{
		if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
		{
			if ((pLight->m_flags & (RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | 0x40)) != 0x40)
			{
				// Original precedence bug: bitwise OR binds looser than bitwise AND.
				if ((pLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)) | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC)
				{
					static TIDString __s_statName("Dynamic Shadowmap Projectors Visible");
					static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
					__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
				}
				else
				{
					static TIDString __s_statName("Total Dynamic Non-Shadowmap Projectors");
					static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
					__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
				}
			}
		}
		else
		{
			static TIDString __s_statName("Dynamic Pixel Lights Visible");
			static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
			__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1);
		}
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_LIGHTFRUSTUMS))
			TRndDebug::DrawLightFrustum(pLight, TRGBA(1.0f, 1.0f, 1.0f, 0.0f));
		TRndSceneLink* pCameraLink = cameraList.GetHead();
		while (pCameraLink)
		{
			if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_LIGHTFRUSTUMS))
				TRndDebug::DrawLightName(static_cast<TRndCamera*>(pCameraLink->m_pData), pLight, TRGBA(1.0f, 1.0f, 1.0f, 0.0f));
			pCameraLink = pCameraLink->m_pNext;
		}
	}
}

static TRndPersonalizedProjectorGroup* GetPersonalizedProjectorGroup(TRndProjectorLight* pProjector) // FUNCTION: SHH 0x1112d8e0 static GetPersonalizedProjectorGroup
{
	TRndPersonalizedProjectorGroup* pGroup = s_pPersonalizedProjectorGroups;
	while (pGroup)
	{
		if (pGroup->m_pSourceProjector == pProjector)
		{
			return pGroup;
		}
		pGroup = pGroup->m_pNext;
	}
	pGroup = static_cast<TRndPersonalizedProjectorGroup*>(TRndStackPool::Alloc(sizeof(TRndPersonalizedProjectorGroup), RND_MEM_ALIGN_4));
	if (pGroup)
	{
		pGroup->Init(pProjector);
		pGroup->m_pNext = s_pPersonalizedProjectorGroups;
		s_pPersonalizedProjectorGroups = pGroup;
		++s_numPersonalizedProjectorGroups;
		return pGroup;
	}
	return 0;





}
bool TRndProjListGroup::Demote(unsigned int index) // FUNCTION: SHH 0x111283c0
{
	for (int i = index; i >= 0; --i)
	{
		unsigned int count = m_projList[index].m_projList[i].m_projListCnt;

		if (count)
		{
			--count;

			TRndProjectorLight* pDemotedProjector = m_projList[index].m_projList[i].m_ppProjList[count];

			m_projList[index].m_projList[i].m_projListCnt = count;
			++m_projList[index].m_budget;

			const unsigned int newBudget = m_projList[index].m_budget;

			switch (index)
			{
			case 0:
				m_projList[1].m_budget += 4;
				m_projList[2].m_budget += 16;
				m_projList[3].m_budget += 64;
				break;
			case 1:
				m_projList[0].m_budget = newBudget / 4;
				m_projList[2].m_budget += 4;
				m_projList[3].m_budget += 16;
				break;
			case 2:
				m_projList[0].m_budget = newBudget / 16;
				m_projList[1].m_budget = newBudget / 4;
				m_projList[3].m_budget += 4;
				break;
			case 3:
				m_projList[0].m_budget = newBudget / 64;
				m_projList[1].m_budget = newBudget / 16;
				m_projList[2].m_budget = newBudget / 4;
				break;
			}


			return Add(pDemotedProjector, i, index + 1);
		}
	}

	return false;
}


bool TRndProjListGroup::Add(TRndProjectorLight* pProjector, unsigned int originalIndex, unsigned int desiredIndex) // FUNCTION: SHH 0x11128570
{
	if (originalIndex > 3) originalIndex = 3;
	if (desiredIndex > 3) desiredIndex = 3;

	unsigned int index = desiredIndex;


	while (!m_projList[index].Add(pProjector, originalIndex))
	{
		if (index == 3)
		{


			unsigned int demoteIndex = originalIndex;
			bool demoteSuccess;



			do
			{
				if (demoteIndex > 0)
					--demoteIndex;

				demoteSuccess = Demote(demoteIndex);


				if (demoteIndex == 0 && !demoteSuccess)

					return false;

			} while (!demoteSuccess);

			index = originalIndex;
		}
		else
		{

			if (index != desiredIndex && Demote(index))
				--index;

			++index;
		}
	}


	const unsigned int newBudget = m_projList[index].m_budget;

	switch (index)
	{
	case 0:
		m_projList[1].m_budget -= 4;
		m_projList[2].m_budget -= 16;
		m_projList[3].m_budget -= 64;
		break;
	case 1:
		m_projList[0].m_budget = newBudget / 4;
		m_projList[2].m_budget -= 4;
		m_projList[3].m_budget -= 16;
		break;
	case 2:
		m_projList[0].m_budget = newBudget / 16;
		m_projList[1].m_budget = newBudget / 4;
		m_projList[3].m_budget -= 4;
		break;
	case 3:
		m_projList[0].m_budget = newBudget / 64;
		m_projList[1].m_budget = newBudget / 16;
		m_projList[2].m_budget = newBudget / 4;
		break;
	}

	return true;
}





void TRndShadowMapAgent::PreAllocateTexturesAndShaders() // FUNCTION: SHH 0x11128780
{


































}



TRndShadowMapAgent::TRndShadowMapAgent() // FUNCTION: SHH 0x11128790
{



	InitLists(2, 0, 1);

	if (s_refCounter == 0)
	{
		s_bRegistryEnabled = true;

		for (unsigned int i = 0; i < sizeof(s_pPersonalizedProjectors) / sizeof(s_pPersonalizedProjectors[0]); ++i)
		{

			TRndProjectorLight* pProjector = new TRndProjectorLight;

			pProjector->SetAspectRatio(1.0f);
			pProjector->SetLightType(RND_LIGHT_PARALLEL);
			pProjector->SetNearClip(10.0f);
			pProjector->SetSlopeBias(4.5f);
			pProjector->SetDepthBias(1.0f);

			pProjector->m_attenuationType = RND_LIGHT_ATTENUATION_NONE;


			enum { RND_LIGHT_FLAG_SUNLIGHT_LOCAL = 0x00800000 };
			pProjector->m_flags |= RND_LIGHT_FLAG_SUNLIGHT_LOCAL | RND_LIGHT_FLAG_PERSONALIZED | RND_LIGHT_FLAG_AFFECTSCHARACTERS;
			pProjector->m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
			pProjector->m_updateStaticTick = 1;
			pProjector->m_updateDynamicTick = 1;
			pProjector->SetName(TErrorString("Character Light %d", i).GetBuffer());
			s_pPersonalizedProjectors[i] = pProjector;
		}
		s_pSunlightFarProjector = 0;
		s_pSunlightNearProjector = 0;
		s_pSunlightProjector50 = 0;
		s_unk11e5624c = 0;
		s_numPersonalizedProjectors = 0;

		s_pColourMap = new TRndTexture;
		s_pColourMap->Allocate("Colour Atlas", 1024, 512, 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);


		s_shadowMapScaleRequested = 0;
		s_bAllocatedSharedShadowMap = false;
		s_bClearSharedShadowmaps = true;
		s_bLightMappedSunlight = true;
		s_pPersonalizedProjectorGroups = 0;


		ResetEverything();
		CreateGridPool();
	}
	m_pProcGeomAgent = 0;




	++s_refCounter;
}


TRndShadowMapAgent::~TRndShadowMapAgent() // FUNCTION: SHH 0x11128a70
{

	s_sunlightGrid.Free();

	TRndShadowMapResource::ShutDown();

	if (--s_refCounter == 0)
	{

		delete s_pSunlightFarProjector;
		delete s_pSunlightNearProjector;
		delete s_pSunlightProjector50;

		for (unsigned int i = 0; i < sizeof(s_pPersonalizedProjectors) / sizeof(s_pPersonalizedProjectors[0]); ++i)

			delete s_pPersonalizedProjectors[i];


		delete s_pColourMap;
		s_pColourMap = 0;

		s_gridProjResource.Destroy();
		s_gridProjDBResource.Destroy();
	}
}


void TRndShadowMapAgent::EnableProjectorRegistry(bool bIsEnabled) // FUNCTION: SHH 0x11128c40
{
	s_bRegistryEnabled = bIsEnabled;
}


void TRndShadowMapAgent::InvalidateProjectorTextureAtlas(TRndProjectorLight* pProjector) // FUNCTION: SHH 0x11128c50
{
	s_projectorRegistry[0].m_mergeStateFlags = 1;





















}


void TRndShadowMapAgent::RegisterProjector(TRndProjectorLight* pLight, bool bSynchronizeMe, int threadList, bool bJustLink) // FUNCTION: SHH 0x11128c60
{
	if (s_bRegistryEnabled)
	{
		TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_PROJECTORREGISTRY));
		if (threadList == -1)
		{
			threadList = 0;
		}
		TRndProjectorRegisteryLink& regLink = pLight->m_registryLink[threadList];
		if (!regLink.m_ppThis)
		{
			TRndProjectorRegistry& projectorRegistry = s_projectorRegistry[threadList];
			unsigned int syncFlags = bSynchronizeMe != false;
			const unsigned int updateFlags = 1;
			pLight->m_registryThread = threadList;
			*projectorRegistry.m_ppRegisteredProjectors = pLight;
			regLink.m_synchronizeFlags = syncFlags;
			regLink.m_ppThis = projectorRegistry.m_ppRegisteredProjectors;
			projectorRegistry.m_ppRegisteredProjectors = &regLink.m_pNext;
			projectorRegistry.m_mergeStateFlags = updateFlags;
		}
	}




















}


void TRndShadowMapAgent::UnregisterProjector(TRndProjectorLight* pLight) // FUNCTION: SHH 0x11128d30
{
	if (s_bRegistryEnabled)
	{
		TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_PROJECTORREGISTRY));
		int threadList = pLight->m_registryThread;
		TRndProjectorRegisteryLink& regLink = pLight->m_registryLink[threadList];
		if (regLink.m_ppThis)
		{
			TRndProjectorRegistry& projectorRegistry = s_projectorRegistry[threadList];
			TRndProjectorLight* pNext = regLink.m_pNext;
			*regLink.m_ppThis = pNext;
			if (pNext)
			{
				pNext->m_registryLink[threadList].m_ppThis = regLink.m_ppThis;
			}
			else
			{
				projectorRegistry.m_ppRegisteredProjectors = regLink.m_ppThis;
			}
			regLink.m_ppThis = 0;
			regLink.m_pNext = 0;
			projectorRegistry.m_mergeStateFlags = 1;
		}
	}




}


void TRndShadowMapAgent::SynchronizeRegisteredProjectors() // FUNCTION: SHH 0x11128e00
{


	// These bits invalidate the merged projector list and the color atlas.
	enum { REBUILD_PROJECTOR_LIST = 1, REPACK_COLOR_ATLAS = 2, PROJECTOR_TEXTURE_CHANGED = 4 };
	enum { PROJECTOR_TEXTURE_IN_ATLAS = 0x800, OMNI_PROJECTOR_FACES = 6 };

	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_PROJECTORREGISTRY));


	TRndProjectorRegistry& mainThreadRegistry = s_projectorRegistry[0];
	// R36: The PC build uses the main-thread registry for both input lists.
	TRndProjectorRegistry& renderThreadRegistry = s_projectorRegistry[0];
	TRndProjectorRegistry& mergedThreadRegistry = s_projectorRegistry[1];
	unsigned int mergeState = mainThreadRegistry.m_mergeStateFlags | renderThreadRegistry.m_mergeStateFlags;
	renderThreadRegistry.m_mergeStateFlags = 0;
	mainThreadRegistry.m_mergeStateFlags = 0;



	if (mergeState)
	{
		mergedThreadRegistry.m_ppRegisteredProjectors = &mergedThreadRegistry.m_pRegisteredProjectors;
		mergedThreadRegistry.m_numRegisteredProjectors = 0;


		TRndProjectorRegistry& threadRegistry = s_projectorRegistry[0];
		TRndProjectorLight* pProjector = threadRegistry.m_pRegisteredProjectors;


		while (pProjector)
		{
			TRndProjectorRegisteryLink& regSrcLink = pProjector->m_registryLink[0];
			TRndProjectorRegisteryLink& regDestLink = pProjector->m_registryLink[1];





			regDestLink.m_ppThis = mergedThreadRegistry.m_ppRegisteredProjectors;
			regDestLink.m_pNext = 0;


			*mergedThreadRegistry.m_ppRegisteredProjectors = pProjector;
			mergedThreadRegistry.m_ppRegisteredProjectors = &regDestLink.m_pNext;







			if (pProjector->m_type == RND_LIGHT_OMNI)
			{
				mergedThreadRegistry.m_numRegisteredProjectors += OMNI_PROJECTOR_FACES;
			}
			else
			{
				++mergedThreadRegistry.m_numRegisteredProjectors;
			}










			pProjector = regSrcLink.m_pNext;
		}
































		mergedThreadRegistry.m_mergeStateFlags = REBUILD_PROJECTOR_LIST;
	}



	else if (mergedThreadRegistry.m_numRegisteredProjectors)
	{
		TRndProjectorLight* pProjector = mergedThreadRegistry.m_pRegisteredProjectors;

		while (pProjector)
		{





			unsigned int numFaces = 1;
			TRndProjectorLight** ppSubProjector = pProjector->m_pSubLight;
			unsigned int& synchronizeFlags = pProjector->m_registryLink[1].m_synchronizeFlags;
			if (pProjector->m_type == RND_LIGHT_OMNI)
				numFaces = OMNI_PROJECTOR_FACES;

			for (unsigned int i = 0; i < numFaces; ++i)
			{
				TRndProjectorLight* pSubProjector = *ppSubProjector++;
				TRndTexture* pTexture = pSubProjector->GetTexture().GetPtr();
				if (!pTexture)
					continue;

				pTexture->CalculateCurrentFrame();


				if (pTexture->m_prevFrame != pTexture->m_curFrame)
				{
					pTexture->m_flags &= ~PROJECTOR_TEXTURE_IN_ATLAS;
					synchronizeFlags |= PROJECTOR_TEXTURE_CHANGED;
					mergedThreadRegistry.m_mergeStateFlags |= REPACK_COLOR_ATLAS;
				}
			}



			pProjector = pProjector->m_registryLink[1].m_pNext;
		}
	}

}


void TRndShadowMapAgent::ResetEverything() // FUNCTION: SHH 0x11129080
{
	if (s_shadowMapScaleRequested != s_shadowMapScale)
	{






		s_shadowMapScale = s_shadowMapScaleRequested;
		s_gridResResolution = SUN_GRID_RESOLUTION >> s_shadowMapScale;
		if (s_gridResResolution < SUN_ATLAS_BLOCK_SIZE)
			s_gridResResolution = SUN_ATLAS_BLOCK_SIZE;
		s_gridResTexStep = s_gridResResolution >> 1;
		const float gridResTexStep = static_cast<float>(s_gridResTexStep);
		const float gridResTotalWidth = static_cast<float>(s_gridResTexStep) * 4.0;
		const float gridResTotalHeight = static_cast<float>(s_gridResTexStep) * 4.0;
		TRndAtlasClamp::s_gridResTotalWidth = gridResTotalWidth;
		TRndAtlasClamp::s_gridResTotalHeight = gridResTotalHeight;




















		for (unsigned int i = 0; i < sizeof(s_sunAtlasAssignment) / sizeof(s_sunAtlasAssignment[0]); ++i)
		{
			s_sunAtlasScalesAndOffset[i] = TRndAtlasMap(s_sunWorldToAtlasMapper[i], s_sunAtlasAssignment[i]);
			s_sunAtlasClamp[i] = TRndAtlasClamp(s_sunAtlasAssignment[i]);
		}

		for (unsigned int i = 0; i < sizeof(s_gridData) / sizeof(s_gridData[0]); ++i)
		{
			s_gridData[i].SetWorldArea(s_sunWorldToAtlasMapper[i + 1], 9.0f, 9.0f, 700.0f);
			s_gridData[i].SetAtlasAreas(s_sunStaticCacheAssignment[i], s_sunAtlasAssignment[i + 1], gridResTexStep);
		}
		s_shadowMapAtlas.Reset(static_cast<unsigned int>(gridResTotalWidth), static_cast<unsigned int>(gridResTotalHeight), SUN_ATLAS_BLOCK_SIZE, 0, 0);
		s_staticShadowMapAtlas.Reset(static_cast<unsigned int>(gridResTotalWidth), static_cast<unsigned int>(gridResTotalHeight), SUN_ATLAS_BLOCK_SIZE, 0, 0);

		s_gridProjResource.Create(1, static_cast<unsigned int>(gridResTotalWidth), static_cast<unsigned int>(gridResTotalHeight));



		s_masterLightViewport.x = 0.0f;
		s_masterLightViewport.y = 0.0f;
		s_masterLightViewport.width = static_cast<float>(s_gridResResolution);
		s_masterLightViewport.height = static_cast<float>(s_gridResResolution);
		s_bGridCreated = false;
		TRndShadowMapResource::Init(sizeof(s_gridData) / sizeof(s_gridData[0]), static_cast<unsigned int>(gridResTotalWidth), static_cast<unsigned int>(gridResTotalHeight));
		TRndShadowMapResource::CreateSunAtlasBufferData(sizeof(s_sunAtlasClamp) / sizeof(s_sunAtlasClamp[0]), s_sunAtlasScalesAndOffset, s_sunAtlasClamp);
	}
}


void TRndShadowMapAgent::EnableHiResShadowMapping(const bool bIsActive) // FUNCTION: SHH 0x111294f0
{
	s_bDoHiResShadowMapping = bIsActive;
}


bool TRndShadowMapAgent::HiResShadowMappingEnabled() // FUNCTION: SHH 0x11129500
{
	return s_bDoHiResShadowMapping;
}


void TRndShadowMapAgent::ResetResources(const bool bDelete) // FUNCTION: SHH 0x11129510
{
	s_bUpdateGlobalProjector = true;
	s_projectorRegistry[0].m_mergeStateFlags = 1;
	s_bClearSharedShadowmaps = true;
}


void TRndGridProj::Allocate(TGridData& gridData) // STUB: SHH 0x11129530 // The grid projector allocation, naming, and shadow-map buffer borrows are incomplete.
{
	m_matrix.rl = TVector(gridData.m_xOffset, gridData.m_yOffset, 0.0f);
	for (unsigned int i = 0; i < 2; ++i)
	{
		if (!m_pSunSamplerProjector[i])
		{
			m_pSunSamplerProjector[i] = new TRndProjectorLight(false);
			m_pSunSamplerProjector[i]->SetFOV(gridData.m_yFOV);
			m_pSunSamplerProjector[i]->SetAspectRatio(gridData.m_yFOV / gridData.m_xFOV);
			m_pSunSamplerProjector[i]->SetMatrix(m_matrix);
			m_pSunSamplerProjector[i]->SetLightType(RND_LIGHT_PARALLEL);
			m_pSunSamplerProjector[i]->SetNearClip(10.0f);
			m_pSunSamplerProjector[i]->SetFarClip(10000.0f);
			m_pSunSamplerProjector[i]->SetSlopeBias(4.5f);
			m_pSunSamplerProjector[i]->SetDepthBias(1.0f);
			m_pSunSamplerProjector[i]->m_attenuationType = RND_LIGHT_ATTENUATION_NONE;
			m_pSunSamplerProjector[i]->SetColor(TRGB(1.0f, 1.0f, 1.0f));
			m_pSunSamplerProjector[i]->m_flags |= RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH | RND_LIGHT_FLAG_SUNLIGHT | 0x40 | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSSTATIC;
			m_pSunSamplerProjector[i]->m_pSectorCache = new TRndSceneLinkPairManager();
			m_pSunSamplerProjector[i]->m_updateStaticTick = s_sunlightFrozen;
			m_pSunSamplerProjector[i]->m_updateDynamicTick = 1;
			m_pSunSamplerProjector[i]->SetName(TErrorString("SLProj (%d,%d) %d", (int)gridData.m_staticAtlasArea.x, (int)gridData.m_staticAtlasArea.y, i).GetBuffer());
			m_pSunSamplerProjector[i]->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[i], RND_SHADOWMAP_STATIC);
			m_pSunSamplerProjector[i]->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
		}
		m_pSunSamplerProjector[i]->m_shadowMap.SetAtlasArea(RND_SHADOWMAP_STATIC, &gridData.m_staticAtlasArea);
		m_pSunSamplerProjector[i]->m_shadowMap.SetAtlasArea(RND_SHADOWMAP_DYNAMIC, &gridData.m_dynamicAtlasArea);
		m_pSunSamplerProjector[i]->SetViewport(gridData.m_staticAtlasArea);
	}
	s_sunlightFrozen += 2;













}


void TRndSunlightGrid::Allocate(const unsigned int numSegments) // FUNCTION: SHH 0x11129a50
{
	if (m_numSegments == 0)
	{
		m_numSegments = numSegments;
		m_pSegment = new TRndGridProj[numSegments];
		for (unsigned int i = 0; i < numSegments; ++i)
		{
			m_pSegment[i].Allocate(s_gridData[i]);
		}
	}
	else
	{
		for (unsigned int j = 0; j < m_numSegments; ++j)
		{
			m_pSegment[j].Allocate(s_gridData[j]);
		}
	}


}


void TRndSunlightGrid::Free() // FUNCTION: SHH 0x11129bb0
{
	for (unsigned int i = 0; i < m_numSegments; ++i)
	{
		delete m_pSegment[i].m_pSunSamplerProjector[0];
		delete m_pSegment[i].m_pSunSamplerProjector[1];
		m_pSegment[i].m_pSunSamplerProjector[0] = 0;
		m_pSegment[i].m_pSunSamplerProjector[1] = 0;
	}


}


void TRndSunlightGrid::Update(TRndCamera* pCamera, TRndProjectorLight* pMasterLight, unsigned int& numLights, TRndProjectorLight** ppLight) // FUNCTION: SHH 0x11129c80
{
	unsigned int numSegments = m_numSegments;
	TRndGridProj* pSegment = m_pSegment;
	TMatrix4 lightMtx(pMasterLight->GetMatrix());
	unsigned int nextBuffer = (s_sunBufferIndex + 1) & 1;

	TVector camToSun = lightMtx.rl - s_sunFocusPos;
	TVector camToOurSunUnit(-lightMtx.rz.x, -lightMtx.rz.y, -lightMtx.rz.z);
	float camToSunLength = camToSun.Normalize();
	float cosTheta = camToSun ^ camToOurSunUnit;
	float distToOurSun = camToSunLength * cosTheta;

	TVector camToOurSun = camToOurSunUnit * distToOurSun;
	lightMtx.rl = s_sunFocusPos + camToOurSun;

	float fnear;
	float ffar;
	pMasterLight->GetNearFarClip(fnear, ffar);

	while (numSegments--)
	{
		TRndProjectorLight** ppProjector = pSegment->m_pSunSamplerProjector;
		TRndProjectorLight* pProjector = ppProjector[s_sunBufferIndex];
		TRndProjectorLight* pSampledProjector = ppProjector[nextBuffer];
		TRndShadowMapCache& shadowMap = pProjector->m_shadowMap;
		unsigned int updateFlags = 0;

		if (!s_sunlightFrozen)
		{
			TMatrix4 projMtx = pSegment->m_matrix * lightMtx;
			ppLight[numLights++] = pProjector;

			pProjector->m_color[0] = pMasterLight->m_color[0];
			pProjector->SetMatrix(projMtx);
			pProjector->SetFarClip(ffar);
		}

		if (--pProjector->m_updateStaticTick == 0)
		{
			pProjector->m_updateStaticTick = 9;
			if (pMasterLight->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC)
			{
				updateFlags |= RND_LIGHT_FLAG_SM_UPDATESTATIC;
			}
		}

		if (--pSampledProjector->m_updateDynamicTick == 0)
		{
			pSampledProjector->m_updateDynamicTick = 1;
			if (pMasterLight->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)
			{
				pSampledProjector->m_flags |= RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
			}
		}

		pProjector->m_flags &= ~RND_LIGHT_FLAG_SM_VISIBLE;
		pProjector->m_flags |= updateFlags;
		++pSegment;
	}












}

unsigned int TRndShadowMapAgent::UpdateGridProjectors(TRndCamera* pCamera, TRndProjectorLight* pMasterLight, TRndProjectorLight** ppLight, bool sunLightStatusHasChanged) // STUB: SHH 0x1112a0b0 // Verify PC sunlight update and the camera transform expansions.
{

	unsigned int numLights = 0;

	if (pMasterLight)
	{
		if (TRndDisplayManager::s_useLightmaps && (pMasterLight->m_flags & RND_LIGHT_FLAG_LIGHTMAPPED))
			s_bLightMappedSunlight = true;
		else
			s_bLightMappedSunlight = false;
		// The PC path retains values from the Xbox 360 grid-buffer update.
		unsigned int nextGridUpdate = s_sunlightFrozen - 1;
		bool updateGlobalMatrix = false;
		unsigned int nextSampleIdx = (s_sunBufferIndex + 1) & 1;

		if (!s_bDoubleBufferedGrid)
		{
			s_bDoubleBufferedGrid = true;
			const unsigned int width = static_cast<unsigned int>(s_masterLightViewport.width);
			const unsigned int height = static_cast<unsigned int>(s_masterLightViewport.height);



			pMasterLight->TRndCamera::SetViewport(s_masterLightViewport);
			pMasterLight->m_flags &= ~(RND_LIGHT_FLAG_AFFECTSSTATIC | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS);
			pMasterLight->m_flags |= RND_LIGHT_FLAG_SM_UPDATESTATIC | 0x10000000 | 0x40;
			pMasterLight->SetSlopeBias(4.5f);
			pMasterLight->SetDepthBias(1.0f);
			pMasterLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
			pMasterLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
		}













		if (TRndDeviceManager::RenderTargetsWereReset())
		{
			s_bUpdateGlobalProjector = true;
			pMasterLight->m_flags |= RND_LIGHT_FLAG_SM_UPDATESTATIC;
		}





		s_sunlightFrozen = nextGridUpdate;
























		if (s_bUpdateGlobalProjector)
		{
			s_projectorRegistry[0].m_mergeStateFlags = 1;
			s_sunFocusPos = pCamera->GetMatrix().GetTranslation();
			s_sunlightGrid.Update(pCamera, pMasterLight, numLights, ppLight);
		}
















































































		TVector camPos;
		camPos.Set(pCamera->GetMatrix().GetTranslation());
		TVector camDir(pCamera->GetMatrix().GetRZ());
		if (camDir.y >= -0.9f && camDir.y < 0.9f)
		{

			camDir.y = 0.0f;
			camDir.Normalize();
			camDir *= s_pSunlightFarProjector->GetFOV() * 0.5;
			camPos += camDir;
		}

		TVector2 snapScale(5600.0 / static_cast<float>(s_gridResResolution), 2800.0 / static_cast<float>(s_gridResTexStep));
		TVector newPos = s_pSunlightFarProjector->GetViewMatrix() * camPos;
		int snapx = static_cast<int>(static_cast<double>(newPos.x) / snapScale.x);
		int snapy = static_cast<int>(static_cast<double>(newPos.y) / snapScale.y);
		float newx = static_cast<float>(snapx) * static_cast<double>(snapScale.x);
		float newy = static_cast<float>(snapy) * static_cast<double>(snapScale.y);
		s_sunFocusPos = s_pSunlightFarProjector->GetMatrix() * TVector(newx, newy, newPos.z);


		TMatrix4 lightMtx(pMasterLight->GetMatrix());
		TVector camToSun = lightMtx.rl - s_sunFocusPos;
		TVector camToOurSunUnit(-lightMtx.rz.x, -lightMtx.rz.y, -lightMtx.rz.z);
		float camToSunLength = camToSun.Normalize();
		float cosTheta = camToSun ^ camToOurSunUnit;
		float distToOurSun = camToSunLength * cosTheta;
		lightMtx.rl = s_sunFocusPos + camToOurSunUnit * cosTheta;



		float fnear;
		float ffar;
		pMasterLight->GetNearFarClip(fnear, ffar);





		s_pSunlightFarProjector->SetFarClip(ffar);
		s_pSunlightFarProjector->SetMatrix(lightMtx);
		s_pSunlightFarProjector->m_color[0] = pMasterLight->m_color[0];
		s_pSunlightFarProjector->m_flags &= ~0x40;
		s_pSunlightFarProjector->m_flags |= RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING;
		s_pSunlightFarProjector->m_flags |= pMasterLight->m_flags & (RND_LIGHT_FLAG_AFFECTSSTATIC | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTS_SUBSURFACE_AND_RIM | RND_LIGHT_FLAG_AFFECTS_PARTICLES);
		s_pSunlightFarProjector->m_flags |= RND_LIGHT_FLAG_AFFECTS_PARTICLES;

		updateGlobalMatrix = true;


		s_pSunlightNearProjector->SetFarClip(ffar);
		s_pSunlightNearProjector->SetMatrix(lightMtx);
		s_pSunlightNearProjector->m_color[0] = pMasterLight->m_color[0];
		s_pSunlightNearProjector->m_flags |= RND_LIGHT_FLAG_SM_UPDATESTATIC;

		// Retail's bitwise OR makes this predicate true for every light.
		if ((s_pSunlightNearProjector->m_flags & RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC) | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)
		{
			s_pSunlightNearProjector->m_flags |= RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
		}
		ppLight[numLights++] = s_pSunlightNearProjector;
		ppLight[numLights++] = s_pSunlightFarProjector;
	}

	s_pMasterSunlight = pMasterLight;
	return numLights;
}
void TRndShadowMapAgent::UpdateGlobalProjector() // FUNCTION: SHH 0x1112a940
{
	s_bUpdateGlobalProjector = false;
























}


void TRndShadowMapAgent::ClearSharedShadowMap() // FUNCTION: SHH 0x1112a950
{






	if (s_bClearSharedShadowmaps && s_bAllocatedSharedShadowMap)
	{
		TRndCameraState::PushCurrent(0);
		TRndCameraState::BeginContext(0, false);
		TRndTexture* frameBuffers[3];
		frameBuffers[0] = s_gridProjCache[0].GetRenderTarget(RND_SHADOWMAP_STATIC);
		frameBuffers[1] = s_gridProjCache[1].GetRenderTarget(RND_SHADOWMAP_STATIC);
		frameBuffers[2] = s_gridProjCache[2].GetRenderTarget(RND_SHADOWMAP_STATIC);



		for (unsigned int i = 0; i < sizeof(frameBuffers) / sizeof(frameBuffers[0]); ++i)
		{
			TRndTexture* pFrameBuffer = frameBuffers[i];
			pFrameBuffer->SetAutoFlush(false);
			pFrameBuffer->SetDiscardFlag();
			TRndCameraState::SetRenderTarget(pFrameBuffer, true);

			TRndDriver::ColorWrite_Set(0, 0xf);
			TRndDriver::DepthTest_Set(true, 1);
			TRndDriver::ClearFrameBuffer(0x31, TColor(255, 255, 255, 255), 1.0f, 0);
		}
		TRndCameraState::EndContext();
		TRndCameraState::PopCurrent();
		s_bClearSharedShadowmaps = false;
	}







































}



TRndTexture* TRndShadowMapAgent::GetShadowmapTexture() // FUNCTION: SHH 0x1112ab20
{
	TRndTexture* pTexture = s_gridProjCache[2].GetBuffer(RND_SHADOWMAP_STATIC);
	return pTexture;
}


void TRndShadowMapAgent::SetReservedSunAtlasData(TRndProjectorLight* pSunProjector) // FUNCTION: SHH 0x1112ab60
{




	const float xpos = s_masterLightViewport.x;
	const float ypos = s_masterLightViewport.y;
	const float width = s_masterLightViewport.width;
	const float height = s_masterLightViewport.height;
	pSunProjector->TRndCamera::SetViewport(s_masterLightViewport);


	pSunProjector->m_atlas.m_shadowViewport.x = xpos;
	pSunProjector->m_atlas.m_shadowViewport.y = ypos;
	pSunProjector->m_atlas.m_shadowViewport.width = width;
	pSunProjector->m_atlas.m_shadowViewport.height = height;


	pSunProjector->m_atlas.m_resolution = 0;













	TRndTexture* pRenderTarget = s_gridProjCache[2].GetRenderTarget(RND_SHADOWMAP_STATIC);
	TRectangle shadowTexelViewport(xpos, ypos, width, height);
	shadowTexelViewport.x += 0.5;
	shadowTexelViewport.y += 0.5;
	shadowTexelViewport.width -= 1.0;
	shadowTexelViewport.height -= 1.0;
	pSunProjector->m_atlas.m_shadowViewportTexelCorrected = shadowTexelViewport;
	TRectangle textureViewport;
	textureViewport.x = shadowTexelViewport.x / static_cast<float>(pRenderTarget->Width());
	textureViewport.y = shadowTexelViewport.y / static_cast<float>(pRenderTarget->Height());
	textureViewport.width = shadowTexelViewport.width / static_cast<float>(pRenderTarget->Width());
	textureViewport.height = shadowTexelViewport.height / static_cast<float>(pRenderTarget->Height());
	pSunProjector->TRndCamera::SetTextureViewport(textureViewport);
	pSunProjector->TRndCamera::SetRenderTarget(pRenderTarget);
	pSunProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
	pSunProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
}
void TRndShadowMapAgent::CreateGridPool() // FUNCTION: SHH 0x1112add0
{
	s_bGridCreated = true;
	if (!s_bAllocatedSharedShadowMap)
	{
		if (!s_bDoubleBufferedGrid)
		{
			s_gridProjResource.Allocate(s_gridProjCache[2], RND_LIGHT_FLAG_SM_UPDATESTATIC, true);
			s_gridProjCache[0] = s_gridProjCache[2];
			s_gridProjCache[1] = s_gridProjCache[0];
		}
		s_bAllocatedSharedShadowMap = true;
	}

	if (!s_pSunlightFarProjector)
	{
		s_pSunlightFarProjector = new TRndProjectorLight(true);
		s_pSunlightFarProjector->SetFOV(700.0f);
		s_pSunlightFarProjector->SetAspectRatio(1.0f);
		s_pSunlightFarProjector->SetLightType(RND_LIGHT_PARALLEL);
		s_pSunlightFarProjector->SetNearClip(10.0f);
		s_pSunlightFarProjector->SetFarClip(10000.0f);
		s_pSunlightFarProjector->SetSlopeBias(4.5f);
		s_pSunlightFarProjector->m_attenuationType = RND_LIGHT_ATTENUATION_NONE;
		s_pSunlightFarProjector->m_color[0] = TRndColorConvert(10.0f, 1.0f, 1.0f, 1.0f);
		s_pSunlightFarProjector->m_transformability = RND_LIGHT_TRANFORMABILITY_STATIC;
		s_pSunlightFarProjector->m_flags &= ~(RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC);
		s_pSunlightFarProjector->m_flags |= RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSSTATIC;
		s_pSunlightFarProjector->SetName("Global Sunlight");
		s_staticShadowMapAtlas.Reserve(
			static_cast<unsigned int>(s_masterLightViewport.x),
			static_cast<unsigned int>(s_masterLightViewport.y),
			static_cast<unsigned int>(s_masterLightViewport.width),
			static_cast<unsigned int>(s_masterLightViewport.height));
		SetReservedSunAtlasData(s_pSunlightFarProjector);
	}

	if (!s_pSunlightNearProjector)
	{
		s_pSunlightNearProjector = new TRndProjectorLight(true);
		s_pSunlightNearProjector->SetFOV(700.0f);
		s_pSunlightNearProjector->SetAspectRatio(1.0f);
		s_pSunlightNearProjector->SetLightType(RND_LIGHT_PARALLEL);
		s_pSunlightNearProjector->SetNearClip(10.0f);
		s_pSunlightNearProjector->SetFarClip(10000.0f);
		s_pSunlightNearProjector->SetSlopeBias(4.5f);
		s_pSunlightNearProjector->m_attenuationType = RND_LIGHT_ATTENUATION_NONE;
		const TRndColor sunColor = { 10.0f, 1.0f, 1.0f, 1.0f };	s_pSunlightNearProjector->m_color[0] = sunColor;
		s_pSunlightNearProjector->m_transformability = RND_LIGHT_TRANFORMABILITY_STATIC;
		s_pSunlightNearProjector->m_flags &= ~(RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSSTATIC);
		s_pSunlightNearProjector->m_flags |= RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
		s_pSunlightNearProjector->SetName("Local Sunlight");
		SetReservedSunAtlasData(s_pSunlightNearProjector);
	}

	s_sunBufferIndex = 0;
	s_sunlightFrozen = 1;
	s_sunFocusPos = TVector(0.0f, 0.0f, 0.0f);
	s_bSunlightDirty = false;
	s_bUpdateGlobalProjector = true;
















































































}


unsigned int TRndShadowMapAgent::CalcClippedFrustumViewport(TRndCamera* pCamera, TRndProjectorLight* pProjector, const TBoundSphere& bound, TRectangle& viewport) // STUB: SHH 0x1112b390 // Verify the scoped face constructor, projection helpers, and clipping code generation.
{


	TVector centre(bound.GetCenter());
	const float radius = bound.GetRadius();
	TVector viewCentre = pProjector->GetViewMatrix() * centre;
	TVector nearFace[4];
	TVector farFace[4];

	nearFace[0] = viewCentre + TVector(-radius, radius, -radius);
	nearFace[1] = viewCentre + TVector(radius, radius, -radius);
	nearFace[2] = viewCentre + TVector(radius, -radius, -radius);
	nearFace[3] = viewCentre + TVector(-radius, -radius, -radius);

	farFace[0] = nearFace[0] + TVector(0.0f, 0.0f, radius * 2.0);
	farFace[1] = nearFace[1] + TVector(0.0f, 0.0f, radius * 2.0);
	farFace[2] = nearFace[2] + TVector(0.0f, 0.0f, radius * 2.0);
	farFace[3] = nearFace[3] + TVector(0.0f, 0.0f, radius * 2.0);

	const TMatrix4x4& projMtx = pProjector->GetProjMatrix();

	const float invProjx = 1.0 / projMtx.rx.x;
	const float invProjy = 1.0 / projMtx.ry.y;

	for (unsigned int j = 0; j < 4; ++j)
	{

		{
			TVector4 vec = projMtx * TVector4(nearFace[j].x, nearFace[j].y, nearFace[j].z, 1.0f);

			if (vec.x > vec.w)
				vec.x = vec.w;
			else if (vec.x < -vec.w)
				vec.x = -vec.w;
			if (vec.y > vec.w)
				vec.y = vec.w;
			else if (vec.y < -vec.w)
				vec.y = -vec.w;

			nearFace[j].x = vec.x * invProjx;
			nearFace[j].y = vec.y * invProjy;
			nearFace[j] = pProjector->GetMatrix() * nearFace[j];
		}
		{
			TVector4 vec = projMtx * TVector4(farFace[j].x, farFace[j].y, farFace[j].z, 1.0f);

			if (vec.x > vec.w)
				vec.x = vec.w;
			else if (vec.x < -vec.w)
				vec.x = -vec.w;
			if (vec.y > vec.w)
				vec.y = vec.w;
			else if (vec.y < -vec.w)
				vec.y = -vec.w;

			farFace[j].x = vec.x * invProjx;
			farFace[j].y = vec.y * invProjy;
			farFace[j] = pProjector->GetMatrix() * farFace[j];
		}
	}






	struct TBoxFace
	{
		TVector face[4];
		TVector outFace[12];
		unsigned int numOutPoints;
	};

	static TBoxFace s_frustumFaces[7];



	s_frustumFaces[0].face[0] = nearFace[0];
	s_frustumFaces[0].face[1] = farFace[0];
	s_frustumFaces[0].face[2] = farFace[3];
	s_frustumFaces[0].face[3] = nearFace[3];

	s_frustumFaces[1].face[0] = nearFace[1];
	s_frustumFaces[1].face[1] = farFace[1];
	s_frustumFaces[1].face[2] = farFace[2];
	s_frustumFaces[1].face[3] = nearFace[2];

	s_frustumFaces[2].face[0] = nearFace[0];
	s_frustumFaces[2].face[1] = farFace[0];
	s_frustumFaces[2].face[2] = farFace[1];
	s_frustumFaces[2].face[3] = nearFace[1];

	s_frustumFaces[3].face[0] = nearFace[3];
	s_frustumFaces[3].face[1] = farFace[3];
	s_frustumFaces[3].face[2] = farFace[2];
	s_frustumFaces[3].face[3] = nearFace[2];

	s_frustumFaces[4].face[0] = farFace[0];
	s_frustumFaces[4].face[1] = farFace[1];
	s_frustumFaces[4].face[2] = farFace[2];
	s_frustumFaces[4].face[3] = farFace[3];

	s_frustumFaces[5].face[0] = nearFace[0];
	s_frustumFaces[5].face[1] = nearFace[1];
	s_frustumFaces[5].face[2] = nearFace[2];
	s_frustumFaces[5].face[3] = nearFace[3];



	TRndConvexHull tmpHull;
	tmpHull.InitPlanesAndVertices(6, static_cast<TPlane*>(TRndStackPool::Alloc(6 * sizeof(TPlane), RND_MEM_ALIGN_16)), 0, 0);
	tmpHull.m_planeFlags = 1;

	tmpHull.Plane(0).Compute(farFace[3], nearFace[3], farFace[0], 0.0f);
	tmpHull.Plane(1).Compute(farFace[1], nearFace[1], farFace[2], 0.0f);
	tmpHull.Plane(2).Compute(farFace[0], nearFace[0], farFace[1], 0.0f);
	tmpHull.Plane(3).Compute(farFace[2], nearFace[2], farFace[3], 0.0f);
	tmpHull.Plane(5).Compute(nearFace[3], nearFace[2], nearFace[0], 0.0f);
	tmpHull.Plane(4).Compute(farFace[0], farFace[1], farFace[3], 0.0f);



















	unsigned char vtxIndices[] = { 3, 2, 1, 0 };



	TVector* pInPoints = static_cast<TVector*>(TRndStackPool::Push(4 * sizeof(TVector), RND_MEM_ALIGN_16));

	if (pInPoints)
	{
		TVector* pEyeBox = pCamera->GetFrustumBox();

		for (unsigned int vtx = 0; vtx < 4; ++vtx)
			pInPoints[vtx] = pEyeBox[vtxIndices[vtx]];


		s_frustumFaces[6].numOutPoints = tmpHull.TestCoplanarPolygonAndClip(pInPoints, 4, s_frustumFaces[6].outFace, 0, -1);

		TRndStackPool::Pop();
	}


	unsigned int totalPoints = 0;

	for (unsigned int j = 0; j < 6; ++j)
	{
		unsigned int numClippedPoints = pCamera->GetFrustumHull(false).TestCoplanarPolygonAndClip(s_frustumFaces[j].face, 4, s_frustumFaces[j].outFace, 0, -1);

		s_frustumFaces[j].numOutPoints = numClippedPoints;
		totalPoints += numClippedPoints;
	}



	totalPoints += s_frustumFaces[6].numOutPoints;


	TVector minVec(1.0f, 1.0f, 0.0f);
	TVector maxVec(-1.0f, -1.0f, 0.0f);
	const TMatrix4x4& viewProjMtx = pProjector->GetViewProjMatrix();

	for (int j = 0; j < 7; ++j)
	{
		for (int k = 0; k < s_frustumFaces[j].numOutPoints; ++k)
		{
			const TVector& p = s_frustumFaces[j].outFace[k];
			TVector4 vec = viewProjMtx * TVector4(p.x, p.y, p.z, 1.0f);
			TVector homogenusVec = TVector(vec.x, vec.y, vec.z) / vec.w;

			if (homogenusVec.x > 1.0)
				homogenusVec.x = 1.0f;
			else if (homogenusVec.x < -1.0)
				homogenusVec.x = -1.0f;
			if (homogenusVec.y > 1.0)
				homogenusVec.y = 1.0f;
			else if (homogenusVec.y < -1.0)
				homogenusVec.y = -1.0f;

			if (homogenusVec.x < minVec.x)
				minVec.x = homogenusVec.x;
			if (homogenusVec.x > maxVec.x)
				maxVec.x = homogenusVec.x;
			if (homogenusVec.y < minVec.y)
				minVec.y = homogenusVec.y;
			if (homogenusVec.y > maxVec.y)
				maxVec.y = homogenusVec.y;
		}
	}

	viewport.x = minVec.x;
	viewport.y = minVec.y;
	viewport.width = maxVec.x - minVec.x;
	viewport.height = maxVec.y - minVec.y;
	if (viewport.width > 0.0 && viewport.height > 0.0) return totalPoints;
	return 0;
}
bool TRndShadowMapAgent::RequestPersonalizedProjector(TRndModel* pModel, TRndProjectorLight* pProjector, TRndCamera* pCamera) // STUB: SHH 0x1112cff0 // Recover the TVector4 projection and division helpers in their shared header.
{

	TRndSMData eyeMask(0);
	eyeMask.SetBit(127);

	if (pModel->m_lightReceiverExclusionFlags & eyeMask)
	{
		const TBoundSphere& boundSphere = *pModel->GetBoundingSphere();
		const TMatrix4& camMtx = pCamera->GetViewMatrix();
		TVector midPoint = camMtx * boundSphere.GetCenter();
		float distance = midPoint.z < 0.0 ? -midPoint.z : midPoint.z;
		float heightWithDistanceRatioScale = 0.0f;
		if (distance > 0.0)
		{
			const float radius = boundSphere.GetRadius();
			heightWithDistanceRatioScale = distance / (static_cast<double>(radius) * pCamera->GetProjMatrix().ry.y);
		}

		static float s_personalizedProjectorHeightThreshold = 1.15f; // GLOBAL: SHH 0x11901060
		if (heightWithDistanceRatioScale < s_personalizedProjectorHeightThreshold)
		{
			TRndProjectorLight* pRuntimeProjector = (pProjector->m_flags & RND_LIGHT_FLAG_SUNLIGHT) ? s_pSunlightFarProjector : pProjector;
			const TBoundSphere& boundSphere = *pModel->GetBoundingSphere();
			const TMatrix4& projCamMtx = pProjector->GetViewMatrix();
			const TMatrix4x4& projProjMtx = pProjector->GetProjMatrix();
			float radius = boundSphere.GetRadius();
			TVector centre = projCamMtx * boundSphere.GetCenter();
			TVector4 boundBox[4];

			TVector4 corner;
			corner.SetZeroed(centre + TVector(-radius, 0.0f, 0.0f));
			corner.w = 1.0f;
			boundBox[0].Set(projProjMtx * corner);
			corner.SetZeroed(centre + TVector(radius, 0.0f, 0.0f));
			corner.w = 1.0f;
			boundBox[1].Set(projProjMtx * corner);
			corner.SetZeroed(centre + TVector(radius, radius, 0.0f));
			corner.w = 1.0f;
			boundBox[2].Set(projProjMtx * corner);
			corner.SetZeroed(centre + TVector(-radius, -radius, 0.0f));
			corner.w = 1.0f;
			boundBox[3].Set(projProjMtx * corner);

			TVector projBox[4];
			for (unsigned int i = 0; i < 4; ++i)
			{
				TVector4 projectedPos = boundBox[i] * static_cast<float>(1.0 / boundBox[i].w);
				projBox[i].x = projectedPos.x > 1.0 ? 1.0f : projectedPos.x < -1.0 ? -1.0f : projectedPos.x;
				projBox[i].y = projectedPos.y > 1.0 ? 1.0f : projectedPos.y < -1.0 ? -1.0f : projectedPos.y;
			}

			float res = static_cast<float>(s_gridResResolution >> pProjector->m_atlas.m_resolution);
			unsigned int width = static_cast<unsigned int>((projBox[1].x - projBox[0].x) * res);
			unsigned int height = static_cast<unsigned int>((projBox[2].y - projBox[3].y) * res);
			unsigned int areaCovered = (width * height) >> 2;
			static float s_personalizedProjectorAreaThreshold = 0.25f; // GLOBAL: SHH 0x1190106c
			if (areaCovered <= static_cast<unsigned int>(res * res * s_personalizedProjectorAreaThreshold))
			{
				TRndPersonalizedProjectorGroup* pGroup = GetPersonalizedProjectorGroup(pRuntimeProjector);
				if (pGroup)
				{
					pGroup->AddCandidate(pCamera, pModel, distance);
					return true;
				}
			}
		}
	}
	return false;

















}


bool TRndShadowMapAgent::CalculateProjectionForPersonalizedProjector(TRndCamera* pCamera, TRndProjectorLight* pOriginalProjector, TRndProjectorLight* pPersonalizedProjector, const TBoundSphere& focusBound, const TRndAtlas& srcAtlas) // FUNCTION: SHH 0x1112d970
{
	TRectangle viewport;
	if (CalcClippedFrustumViewport(pCamera, pOriginalProjector, focusBound, viewport))
	{
		TRectangle normalizedViewport(
			viewport.x * 0.5 + 0.5,
			viewport.y * 0.5 + 0.5,
			viewport.width * 0.5,
			viewport.height * 0.5);
		normalizedViewport.y = 1.0 - (normalizedViewport.y + normalizedViewport.height);

		float xScale = 1.0 / normalizedViewport.width;
		float yScale = 1.0 / normalizedViewport.height;
		TRectangle desiredViewport(
			-normalizedViewport.x * xScale,
			-normalizedViewport.y * yScale,
			xScale,
			yScale);

		TRectangle newViewport;
		TMatrix4x4 vpFudgeMatrix;
		TRndCameraState::GetViewportProjectionFudgeMatrix(vpFudgeMatrix, newViewport, TRectangle(0.0f, 0.0f, 1.0f, 1.0f), desiredViewport, false);

		pPersonalizedProjector->m_atlas.ScaleAtlasToViewport(normalizedViewport, srcAtlas);
		pPersonalizedProjector->m_atlas.m_pColorTexture = srcAtlas.m_pColorTexture;
		pPersonalizedProjector->SetProjMatrix(pOriginalProjector->GetProjMatrix() * vpFudgeMatrix);
		return true;
	}
	return false;
}


void TRndShadowMapAgent::ProcessPersonalizedProjectorRequests() // FUNCTION: SHH 0x1112dd50
{
	if (s_numPersonalizedProjectorGroups)
	{
		TRndPersonalizedProjectorGroup* pGroup = s_pPersonalizedProjectorGroups;
		TRndPersonalizedProjectorGroup** ppGroups = static_cast<TRndPersonalizedProjectorGroup**>(
			TRndStackPool::Alloc(sizeof(TRndPersonalizedProjectorGroup*) * s_numPersonalizedProjectorGroups, RND_MEM_ALIGN_4));

		if (ppGroups)
		{
			unsigned int numPersonalizedProjectorsAdded = 0;

			while (pGroup)
			{
				TRndColor ourColor = pGroup->m_pSourceProjector->GetColor();
				float ourBrightness = ourColor.r * 0.3f + ourColor.g * 0.5f + ourColor.b * 0.2f;

				unsigned int index;
				for (index = 0; index < numPersonalizedProjectorsAdded; ++index)
				{
					TRndColor theirColor = ppGroups[index]->m_pSourceProjector->GetColor();
					float theirBrightness = theirColor.r * 0.3f + theirColor.g * 0.5f + theirColor.b * 0.2f;

					if (ourBrightness > theirBrightness)
					{
						for (unsigned int i = numPersonalizedProjectorsAdded; i > index; --i)
						{
							ppGroups[i] = ppGroups[i - 1];
						}
						break;
					}
				}

				ppGroups[index] = pGroup;
				++numPersonalizedProjectorsAdded;
				pGroup = pGroup->m_pNext;
			}

			if (numPersonalizedProjectorsAdded > 2)
				numPersonalizedProjectorsAdded = 2;

			for (unsigned int i = 0; i < numPersonalizedProjectorsAdded; ++i)
			{
				TRndProjectorLight* pProjector = ppGroups[i]->m_pSourceProjector;
				TRndPersonalizedProjectorGroup::TCandidateLink* pCandidate = ppGroups[i]->m_pCandidate;
				TRndPersonalizedProjectorGroup::TCandidateLink* pStartCandidate = ppGroups[i]->m_pCandidate;

				while (pStartCandidate && s_numPersonalizedProjectors < 2)
				{
					TVector totalCentre(0.0f, 0.0f, 0.0f);
					float maxRadius = 0.0f;
					float maxCorner_x = -100000000.0f;
					float maxCorner_y = -100000000.0f;
					float maxCorner_z = -100000000.0f;
					unsigned int numAdded = 0;
					unsigned int numCandidates = 0;
					TVector averageCentre;
					float concatRadius;

					while (pCandidate)
					{
						TRndModel* pModel = pCandidate->m_pModel;
						const TBoundSphere& boundSphere = *pModel->GetBoundSphere();
						TVector centre = boundSphere.GetCenter();
						float radius = boundSphere.GetRadius();
						TVector corner = centre + TVector(0.57735f, 0.57735f, 0.57735f) * radius;

						if (corner.x > maxCorner_x)
							maxCorner_x = corner.x;
						if (corner.y > maxCorner_y)
							maxCorner_y = corner.y;
						if (corner.z > maxCorner_z)
							maxCorner_z = corner.z;
						if (radius > maxRadius)
							maxRadius = radius;

						++numCandidates;
						totalCentre += centre;
						TVector newAverageCentre = totalCentre * (1.0f / static_cast<float>(numCandidates));

						float diff_x = maxCorner_x - newAverageCentre.x;
						float diff_y = maxCorner_y - newAverageCentre.y;
						float diff_z = maxCorner_z - newAverageCentre.z;
						float newConcatRadius = MSqrt(diff_x * diff_x + diff_y * diff_y + diff_z * diff_z);

						if (newConcatRadius > maxRadius * 2.0f)
							break;

						concatRadius = newConcatRadius;
						averageCentre = newAverageCentre;
						numAdded = numCandidates;
						pCandidate = pCandidate->m_pNext;
					}

					pStartCandidate = AddPersonalizedProjector(pProjector, TBoundSphere(averageCentre, concatRadius), pStartCandidate, numAdded);
				}
			}
		}

		s_numPersonalizedProjectorGroups = 0;
	}















}


TRndPersonalizedProjectorGroup::TCandidateLink* TRndShadowMapAgent::AddPersonalizedProjector(TRndProjectorLight* pProjector, const TBoundSphere& concatBound, TRndPersonalizedProjectorGroup::TCandidateLink* pCandidate, unsigned int numCandidates) // FUNCTION: SHH 0x1112e490
{
	TRndProjectorLight* pPersonalizedProjector = s_pPersonalizedProjectors[s_numPersonalizedProjectors++];
	TRndSMData lightingExcludeFlags(0);
	bool bNewProjectionWasValid = false;
	TRndSceneLinkType linkType = RND_SCENELINK_DYNAMIC_LIGHT;

	lightingExcludeFlags.SetBit(pProjector->GetID());
	pPersonalizedProjector->SetParentSector(pProjector->m_pParentSector);

	if (pProjector->m_flags & RND_LIGHT_FLAG_SUNLIGHT)
	{
		TVector centre(concatBound.GetCenter());
		float radius = concatBound.GetRadius();
		TMatrix4 lightMtx(s_pMasterSunlight->GetMatrix());
		TVector camToSun = lightMtx.rl - centre;
		TVector camToOurSunUnit(-lightMtx.rz.x, -lightMtx.rz.y, -lightMtx.rz.z);
		float camToSunLength = camToSun.Normalize();
		float cosTheta = camToSun ^ camToOurSunUnit;
		float distToOurSun = camToSunLength * cosTheta;

		TVector camToOurSun = camToOurSunUnit * distToOurSun;
		lightMtx.rl = centre + camToOurSun;

		pPersonalizedProjector->SetLightType(s_pMasterSunlight->m_type);
		pPersonalizedProjector->ClearProjMatrix();
		pPersonalizedProjector->SetFOV(radius * 2.0f);
		pPersonalizedProjector->SetAspectRatio(1.0f);
		pPersonalizedProjector->SetNearAndFarClip(s_pMasterSunlight->GetNearClip(), distToOurSun + radius);
		pPersonalizedProjector->SetAttenuationType(s_pMasterSunlight->m_attenuationType, s_pMasterSunlight->m_attenuationPower);
		pPersonalizedProjector->SetMatrix(lightMtx);
		pPersonalizedProjector->m_color[0] = s_pMasterSunlight->GetColor();
		pPersonalizedProjector->m_updateStaticTick = 1;
		pPersonalizedProjector->m_updateDynamicTick = 1;
		pPersonalizedProjector->m_flags &= ~0x7ff;
		pPersonalizedProjector->m_flags |= 0x800034;
		pPersonalizedProjector->m_flags |= RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING;

		bNewProjectionWasValid = CalculateProjectionForPersonalizedProjector(
			pCandidate->m_pCamera, pPersonalizedProjector, pPersonalizedProjector, concatBound, s_whiteTextureAtlas);
	}
	else
	{
		pPersonalizedProjector->SetLightType(pProjector->m_type);
		pPersonalizedProjector->SetFOV(pProjector->GetFOV());
		pPersonalizedProjector->SetAspectRatio(pProjector->GetAspectRatio());
		pPersonalizedProjector->SetShadowmapContainsStatic((pProjector->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC) ? 1 : 0);
		pPersonalizedProjector->SetShadowmapContainsDynamic((pProjector->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC) ? 1 : 0);
		pPersonalizedProjector->SetAttenuationType(pProjector->m_attenuationType, pProjector->m_attenuationPower);
		pPersonalizedProjector->SetNearAndFarClip(pProjector->GetNearClip(), pProjector->GetFarClip());
		pPersonalizedProjector->SetMatrix(pProjector->GetMatrix());
		pPersonalizedProjector->m_color[0] = pProjector->GetColor();
		pPersonalizedProjector->m_updateStaticTick = 1;
		pPersonalizedProjector->m_updateDynamicTick = 1;
		pPersonalizedProjector->m_flags &= ~0x8007ff;
		pPersonalizedProjector->m_flags |= (pProjector->m_flags & 0x7ff);

		if (pProjector->m_pStaticCache && pProjector->m_pStaticCache->GetHead())
		{
			pPersonalizedProjector->m_pStaticCache = pProjector->m_pStaticCache;
			linkType = RND_SCENELINK_STATIC_LIGHT;
		}

		bNewProjectionWasValid = CalculateProjectionForPersonalizedProjector(
			pCandidate->m_pCamera, pProjector, pPersonalizedProjector, concatBound, pProjector->m_atlas);

		if (bNewProjectionWasValid && !pProjector->m_shadowMap.m_lodBit)
		{
			unsigned int totalResolution = static_cast<unsigned int>(TRndAtlasClamp::s_gridResTotalWidth * TRndAtlasClamp::s_gridResTotalHeight);
			if (s_totalRes > totalResolution)
			{
				pProjector->m_shadowMap.m_lodBit = 1;
			}
		}
	}

	if (bNewProjectionWasValid)
	{
		m_pInputLists[1]->AddLight(pPersonalizedProjector, linkType);

		TRndSMData lightingIncludeFlags(0);
		lightingIncludeFlags.SetBit(pPersonalizedProjector->GetID());

		while (numCandidates--)
		{
			TRndModel* pModel = pCandidate->m_pModel;
			AddModelToPersonalizedList(pModel, lightingIncludeFlags);
			pModel->m_lightReceiverExclusionFlags |= lightingExcludeFlags;
			pCandidate = pCandidate->m_pNext;
		}

		return pCandidate;
	}
	else
	{
		pPersonalizedProjector->ReleaseID();
	}

	return 0;






























}



void TRndShadowMapAgent::AddModelToPersonalizedList(TRndModel* pModel, TRndSMData& inclusionFlags) // FUNCTION: SHH 0x1112eca0
{
	unsigned char i;
	for (i = 0; i < s_numPersonalizedClubMembers; ++i)
	{
		if (s_personalizedClubMember[i].m_pModel == pModel)
		{
			s_personalizedClubMember[i].m_inclusionFlags |= inclusionFlags;
			break;
		}
	}
	if (i == s_numPersonalizedClubMembers)
	{
		ASSERTMSG(s_numPersonalizedClubMembers < RND_MAX_PERSONALIZED_MEMBERS, "Too many personalized models!");
		s_personalizedClubMember[i].m_pModel = pModel;
		s_personalizedClubMember[i].m_inclusionFlags = inclusionFlags;
		++s_numPersonalizedClubMembers;
	}





}


void TRndShadowMapAgent::SetExclusionFlagsForModelsThatHavePersonalizedProjectors() // FUNCTION: SHH 0x1112ee20
{
	TRndSMData globalLightingExcludeFlags(0);

	for (unsigned char i = 0; i < s_numPersonalizedClubMembers; ++i)
	{
		const TRndSMData& inclusionFlags = s_personalizedClubMember[i].m_inclusionFlags;
		globalLightingExcludeFlags |= inclusionFlags;



		for (unsigned char j = 0; j < s_numPersonalizedClubMembers; ++j)
		{
			if (i != j)
			{




				TRndSMData thisExcludeFlags = inclusionFlags;
				thisExcludeFlags &= s_personalizedClubMember[j].m_inclusionFlags;
				s_personalizedClubMember[j].m_pModel->m_lightReceiverExclusionFlags |= thisExcludeFlags;
			}
		}
	}


	for (unsigned char i = 0; i < s_numPersonalizedClubMembers; ++i)
	{
		s_personalizedClubMember[i].m_inclusionFlags.SetBits(0);
	}

	s_numPersonalizedClubMembers = 0;



	m_sortingAgent.SetExclusionFlags(globalLightingExcludeFlags);
}


void TRndShadowMapAgent::CreateTextureFromMaterial(TRndProjectorLight* pLight) // FUNCTION: SHH 0x1112ef80
{



















}


static inline void RenderTextureToColorAtlas(bool bAllocateFromAtlas, TArray<TRndAtlasCache>& atlasCache, TRndAtlas& projAtlas, TResource<TRndTexture>& pProjTexture, bool bAllocateFromTop) // FUNCTION: SHH 0x1112faa0 static RenderTextureToColorAtlas
{
	unsigned int xpos, ypos;
	unsigned int width = pProjTexture->Width();
	unsigned int height = pProjTexture->Height();
	TRndImmStreamAPI* pVtx;

	bool bAssignedToAtlas;
	if (bAllocateFromAtlas)
	{
		TRectangle remapViewport;
		bAssignedToAtlas = s_colourMapAtlas.Alloc(width, height, xpos, ypos, bAllocateFromTop);

		if (!bAssignedToAtlas)
		{
			Warning(WARNING_EnvironmentalArt, TString("Couldn't assign texture '%s' to the atlas!! Attempting to scale...", pProjTexture->m_pName));

			do
			{

				width >>= 1;
				height >>= 1;


				if (width < 64 || height < 64)
				{
					Warning(WARNING_EnvironmentalArt, TString("Failed to scale '%s'! Using white.", pProjTexture->m_pName));


					TResource<TRndTexture>& pProjTexture = TRndDisplayManager::m_pWhiteTexture;


					int numCached = atlasCache.Length();

					for (int j = 0; j < numCached; j++)
					{
						if (atlasCache[j].m_pTexture == pProjTexture.GetPtr())
						{
							TRectangle cachedViewport = atlasCache[j].m_pAtlas->m_whiteViewport;

							xpos = (unsigned int)cachedViewport.x;

							ypos = (unsigned int)cachedViewport.y;



							width = (unsigned int)cachedViewport.width;
							height = (unsigned int)cachedViewport.height;

							break;
						}
					}

					break;
				}

				bAssignedToAtlas = s_colourMapAtlas.Alloc(width, height, xpos, ypos, true);

			} while (!bAssignedToAtlas);
		}





		remapViewport.y = (float)ypos;



		remapViewport.x = (float)xpos;
		remapViewport.width = (float)width;
		remapViewport.height = (float)height;

		projAtlas.m_colViewport = remapViewport;
		projAtlas.m_whiteViewport = remapViewport;
		projAtlas.m_pColorTexture = s_pColourMap;
	}
	else
	{

		xpos = (unsigned int)projAtlas.m_colViewport.x;
		width = (unsigned int)projAtlas.m_colViewport.width;
		height = (unsigned int)projAtlas.m_colViewport.height;

		ypos = (unsigned int)projAtlas.m_colViewport.y;
	}





	pProjTexture->m_flags |= RND_TEXTUREUSAGE_ASSIGNEDTOATLAS;


	TRectangle renderViewport((float)xpos, (float)ypos, (float)width, (float)height);

	TRndVFX::CopyBuffer(pProjTexture.GetPtr(), s_pColourMap, NULL, &renderViewport, 0);


	TRndCameraState::SetViewport(TRectangle(0.0f, 0.0f, (float)s_pColourMap->Width(), (float)s_pColourMap->Height()), false, 0.0f, 1.0f);
	TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
	TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);

	TRndImm::SetMaterial(TResource<TRndTexture>::Null, 7, RND_FINALBLEND_REPLACE, RND_ALPHATEST_GREATER, 2.0f);

	pVtx = TRndImm::Begin(0, 3, 5, RND2DCOORD_ABSOLUTE, 1);
	if (pVtx)
	{
		TColor borderColour(255, 0, 0, 0);


		pVtx->SetPosition(TVector((float)xpos, (float)ypos, 0.0f));
		pVtx->SetColor(borderColour);
		pVtx->Next();

		pVtx->SetPosition(TVector(xpos + width - 1.0, (float)ypos, 0.0f));
		pVtx->SetColor(borderColour);
		pVtx->Next();

		pVtx->SetPosition(TVector(xpos + width - 1.0, ypos + height - 1.0, 0.0f));
		pVtx->SetColor(borderColour);
		pVtx->Next();

		pVtx->SetPosition(TVector((float)xpos, ypos + height - 1.0, 0.0f));
		pVtx->SetColor(borderColour);
		pVtx->Next();

		pVtx->SetPosition(TVector((float)xpos, (float)ypos, 0.0f));
		pVtx->SetColor(borderColour);
		pVtx->Next();

		TRndImm::EndAndRenderNow();
	}


	atlasCache.Add(TRndAtlasCache(&*pProjTexture, &projAtlas));
}


void TRndShadowMapAgent::PackProjectorTextures() // FUNCTION: SHH 0x1112ef90
{
	TRndProjectorRegistry& projectorRegistry = s_projectorRegistry[1];
	static bool s_bDrawColorTexture = false;

	s_ppProjectorList = static_cast<TRndProjectorLight**>(TRndStackPool::Alloc(projectorRegistry.m_numRegisteredProjectors * sizeof(TRndProjectorLight*), RND_MEM_ALIGN_16));

	if (projectorRegistry.m_mergeStateFlags && projectorRegistry.m_numRegisteredProjectors)
	{
		TRndProjectorLight** ppTmpProjector = s_ppProjectorList;
		TRndProjectorLight* pProjector = projectorRegistry.m_pRegisteredProjectors;
		unsigned int projectorCount = projectorRegistry.m_numRegisteredProjectors;
		bool bAllocateFromAtlas;
		if (projectorRegistry.m_mergeStateFlags & 1)
		{
			unsigned int numProjectorsAdded = 0;

			while (pProjector)
			{
				unsigned int numFaces = 1;
				TRndProjectorLight** ppSubProjector = pProjector->m_pSubLight;

				if (pProjector->m_type == RND_LIGHT_OMNI)
					numFaces = 6;

				for (unsigned int i = 0; i < numFaces; i++)
				{
					TRndProjectorLight* pSubProjector = *ppSubProjector++;

					if (!pSubProjector->GetTexture().IsPtrValid())
					{
						pSubProjector->GetTexture().Allocate(RESOURCETYPE_TEXTURE);
					}


					pSubProjector->GetTexture()->m_flags &= ~RND_TEXTUREUSAGE_ASSIGNEDTOATLAS;


					*ppTmpProjector++ = pSubProjector;
					numProjectorsAdded++;
				}

				pProjector = pProjector->m_registryLink[1].m_pNext;
			}

			ASSERTMSG(numProjectorsAdded == projectorCount, "Num projectors found doesn't match the num projectors registered!!");


			bool done = false;

			while (!done)
			{
				done = true;

				for (int i = 0; i < projectorCount - 1; i++)
				{
					TRndProjectorLight* pProjector1 = s_ppProjectorList[i];
					TRndProjectorLight* pProjector2 = s_ppProjectorList[i + 1];
					unsigned int size1 = pProjector1->GetTexture()->Width() * pProjector1->GetTexture()->Height();
					unsigned int size2 = pProjector2->GetTexture()->Width() * pProjector2->GetTexture()->Height();

					if (size1 < size2)
					{
						s_ppProjectorList[i] = pProjector2;
						s_ppProjectorList[i + 1] = pProjector1;

						done = false;
					}
				}
			}


			s_pColourMap->SetDiscardFlag();

			s_colourMapAtlas.Clear();

			bAllocateFromAtlas = true;

		}
		else
		{
			projectorCount = 0;

			while (pProjector)
			{
				unsigned int syncFlags = pProjector->m_registryLink[1].m_synchronizeFlags;

				if (syncFlags & 4)
				{
					unsigned int numFaces = 1;
					TRndProjectorLight** ppSubProjector = pProjector->m_pSubLight;

					if (pProjector->m_type == RND_LIGHT_OMNI)
						numFaces = 6;

					for (unsigned int i = 0; i < numFaces; i++)
					{
						TRndProjectorLight* pSubProjector = *ppSubProjector++;


						if (!(pSubProjector->GetTexture()->m_flags & RND_TEXTUREUSAGE_ASSIGNEDTOATLAS))
						{

							*ppTmpProjector++ = pSubProjector;
							projectorCount++;
						}
					}


					pProjector->m_registryLink[1].m_synchronizeFlags &= ~4;
				}

				pProjector = pProjector->m_registryLink[1].m_pNext;
			}

			bAllocateFromAtlas = false;
		}


		TArray<TRndAtlasCache> atlasCache;

		atlasCache.Reserve(projectorCount);


		TRndCameraState::PushCurrent(NULL);
		TRndCameraState::BeginContext(0, false);
		{
			TRndCameraState::SetRenderTarget(s_pColourMap, true);

			TRndDriver::ColorWrite_Set(0, 0xf);
			TRndDriver::DepthTest_Set(0, 0);

			if (projectorRegistry.m_mergeStateFlags & 1)
			{
				static TColor s_clearColor(255, 0, 0, 0);

				TRndDriver::ClearFrameBuffer(1, s_clearColor, 1.0f, 0);
			}


			TResource<TRndTexture>& pProjTexture = TRndDisplayManager::m_pWhiteTexture;

			if (!(pProjTexture->m_flags & RND_TEXTUREUSAGE_ASSIGNEDTOATLAS))

				RenderTextureToColorAtlas(bAllocateFromAtlas, atlasCache, s_whiteTextureAtlas, pProjTexture, false);

			else
			{

				int numCached = atlasCache.Length();

				for (int j = 0; j < numCached; j++)
				{
					if (atlasCache[j].m_pTexture == pProjTexture.GetPtr())
					{
						s_whiteTextureAtlas.m_colViewport = atlasCache[j].m_pAtlas->m_whiteViewport;
						s_whiteTextureAtlas.m_whiteViewport = atlasCache[j].m_pAtlas->m_whiteViewport;
						s_whiteTextureAtlas.m_pColorTexture = atlasCache[j].m_pAtlas->m_pColorTexture;
						break;
					}
				}
			}



			for (int i = 0; i < projectorCount; i++)
			{
				TRndProjectorLight* pProjector = s_ppProjectorList[i];
				TResource<TRndTexture>& pProjTexture = pProjector->GetTexture();
				TRndAtlas& projAtlas = pProjector->m_atlas;


				if (!(pProjTexture->m_flags & RND_TEXTUREUSAGE_ASSIGNEDTOATLAS))

					RenderTextureToColorAtlas(bAllocateFromAtlas, atlasCache, projAtlas, pProjTexture, true);

				else
				{

					int numCached = atlasCache.Length();

					for (int j = 0; j < numCached; j++)
					{
						if (atlasCache[j].m_pTexture == pProjTexture.GetPtr())
						{
							projAtlas.m_colViewport = atlasCache[j].m_pAtlas->m_colViewport;
							break;
						}
					}
				}

				projAtlas.m_pColorTexture = s_pColourMap;
			}



			for (int i = 0; i < projectorCount; i++)
			{
				s_ppProjectorList[i]->m_atlas.m_whiteViewport = s_whiteTextureAtlas.m_whiteViewport;
			}
		}
		TRndCameraState::EndContext();
		TRndCameraState::PopCurrent();
	}

	projectorRegistry.m_mergeStateFlags = 0;
	s_numProjectorsToAllocate = 0;




	if (s_bDrawColorTexture)
	{

		TRndRectanglePrim vtxInfo;


		vtxInfo.m_dSSVertex[0] = TVector2(64.0f, 64.0f);
		vtxInfo.m_dSSVertex[1] = TVector2(1088.0f, 64.0f);
		vtxInfo.m_dSSVertex[2] = TVector2(1088.0f, 576.0f);
		vtxInfo.m_dSSVertex[3] = TVector2(64.0f, 576.0f);

		TRndImm::SetMaterial(s_pColourMap, 7, RND_FINALBLEND_REPLACE, RND_ALPHATEST_NONE, 2.0f);
		TRnd2DPrim::RectangleTextured(vtxInfo, TColor(255, 255, 255, 255), -1, 1.0f);
	}

}





void TRndShadowMapAgent::PackShadowMaps() // STUB: SHH 0x11130940 // Verify atlas cache inlining, render viewport conversions, and unwind data.
{
	if (s_numProjectorsToAllocate)
	{








		TRndProjListGroup projList;


		for (unsigned int i = 0; i < s_numProjectorsToAllocate; ++i)
		{



			TRndProjectorLight* pProjector = s_ppProjectorList[i];
			unsigned int lod = pProjector->m_shadowMap.m_lodBit;
			enum { SHADOW_ATLAS_LOD_COUNT = 2 };
			if (lod >= SHADOW_ATLAS_LOD_COUNT || !projList.Add(pProjector, lod, lod))
			{
				TemporarilyDisableShadowCasting(pProjector);
			}
		}

		s_shadowMapAtlas.Clear();
		s_shadowMapAtlas.Reserve(s_staticShadowMapAtlas);
		bool bWeHaveStaticProjectors = false;

		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 4; ++j)
			{
				unsigned int cnt = projList.m_projList[i].m_projList[j].m_projListCnt;
				TRndProjectorLight** ppProjectors = projList.m_projList[i].m_projList[j].m_ppProjList;
				for (int k = 0; k < cnt; ++k)
				{
					TRndProjectorLight* pProjector = ppProjectors[k];
					bool bResChanged = pProjector->m_atlas.SetResolution(i);
					if (!bResChanged && pProjector->m_transformability == RND_LIGHT_TRANFORMABILITY_STATIC)
					{
						s_shadowMapAtlas.Reserve(static_cast<unsigned int>(pProjector->m_atlas.m_shadowViewport.x),
							static_cast<unsigned int>(pProjector->m_atlas.m_shadowViewport.y),
							static_cast<unsigned int>(pProjector->m_atlas.m_shadowViewport.width),
							static_cast<unsigned int>(pProjector->m_atlas.m_shadowViewport.height));
						pProjector->m_flags &= ~(RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC);
						ppProjectors[k] = 0;

						bWeHaveStaticProjectors = true;
					}
				}
			}
		}


		// The PC path records a reallocation request without repeating the pass here.
		bool bBailAndReallocate = true;
		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 4; ++j)
			{
				unsigned int cnt = projList.m_projList[i].m_projList[j].m_projListCnt;
				TRndProjectorLight** ppProjectors = projList.m_projList[i].m_projList[j].m_ppProjList;
				for (int k = 0; k < cnt; ++k)
				{
					TRndProjectorLight* pProjector = ppProjectors[k];
					if (pProjector)
					{
						unsigned int xpos;
						unsigned int ypos;

						unsigned int width = s_gridResResolution >> i;
						unsigned int height = s_gridResResolution >> i;
						TRndTexture* pRenderTarget = pProjector->m_shadowMap.GetBuffer(RND_SHADOWMAP_STATIC);

						if (s_shadowMapAtlas.Alloc(width, height, xpos, ypos, true))
						{
							pProjector->m_atlas.m_shadowViewport.x = static_cast<float>(xpos);
							pProjector->m_atlas.m_shadowViewport.y = static_cast<float>(ypos);
							pProjector->m_atlas.m_shadowViewport.width = static_cast<float>(width);
							pProjector->m_atlas.m_shadowViewport.height = static_cast<float>(height);

							pProjector->TRndCamera::SetViewport(static_cast<int>(xpos), static_cast<int>(ypos), width, height);
							if (!pRenderTarget)
							{
								pProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
								pProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
								pRenderTarget = pProjector->m_shadowMap.GetBuffer(RND_SHADOWMAP_STATIC);
								pProjector->TRndCamera::SetRenderTarget(pRenderTarget);
							}

							TRectangle shadowTexelViewport(static_cast<float>(xpos), static_cast<float>(ypos), static_cast<float>(width), static_cast<float>(height));
							shadowTexelViewport.x += 0.5;
							shadowTexelViewport.y += 0.5;
							shadowTexelViewport.width -= 1.0;
							shadowTexelViewport.height -= 1.0;
							pProjector->m_atlas.m_shadowViewportTexelCorrected = shadowTexelViewport;

							TRectangle textureViewport;
							textureViewport.x = static_cast<double>(shadowTexelViewport.x) / static_cast<float>(pRenderTarget->Width());
							textureViewport.y = static_cast<double>(shadowTexelViewport.y) / static_cast<float>(pRenderTarget->Height());
							textureViewport.width = static_cast<double>(shadowTexelViewport.width) / static_cast<float>(pRenderTarget->Width());
							textureViewport.height = static_cast<double>(shadowTexelViewport.height) / static_cast<float>(pRenderTarget->Height());
							pProjector->TRndCamera::SetTextureViewport(textureViewport);

							char statMsg[255];
							sprintf(statMsg, "Shadowmaps allocated for resolution ID %ld", i);
							{
								static TIDString __s_statName(statMsg);
								static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0;
								__s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_LIGHTING, 1);
							}

							pProjector->m_flags &= ~0x40;
							pProjector->m_flags |= RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING;
						}
						else if (bWeHaveStaticProjectors)
						{
							Warning(WARNING_Programming, "Shadowmap couldn't be allocated, possible fragmentation\n");
							bWeHaveStaticProjectors = false;
							bBailAndReallocate = true;
						}
						else
						{
							pProjector->m_flags &= ~(RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING);
							BodgeNonShadowCasterAtlas(pProjector);
						}
					}
				}
			}
		}





























	}
}


inline void TRndShadowMapAgent::BodgeNonShadowCasterAtlas(TRndProjectorLight* pLight) // FUNCTION: SHH 0x11137da0
{
	float xpos = 0.0f;
	float ypos = 0.0f;
	float width = 8.0f;
	float height = 8.0f;
	pLight->m_atlas.m_shadowViewport.x = xpos;
	pLight->m_atlas.m_shadowViewport.y = ypos;
	pLight->m_atlas.m_shadowViewport.width = width;
	pLight->m_atlas.m_shadowViewport.height = height;
	TRndTexture* pRenderTarget = s_gridProjCache[2].GetRenderTarget(RND_SHADOWMAP_STATIC);

	float rcpMaxTexelX = 1.0 / static_cast<float>(pRenderTarget->Width());
	float rcpMaxTexelY = 1.0 / static_cast<float>(pRenderTarget->Height());

	TRectangle shadowTexelViewport(xpos, ypos, width, height);
	shadowTexelViewport.x += 0.5;
	shadowTexelViewport.y += 0.5;
	shadowTexelViewport.width -= 1.0;
	shadowTexelViewport.height -= 1.0;
	pLight->m_atlas.m_shadowViewportTexelCorrected = shadowTexelViewport;

	TRectangle textureViewport;
	textureViewport.x = shadowTexelViewport.x * static_cast<double>(rcpMaxTexelX);
	textureViewport.y = shadowTexelViewport.y * static_cast<double>(rcpMaxTexelY);
	textureViewport.width = shadowTexelViewport.width * static_cast<double>(rcpMaxTexelX);
	textureViewport.height = shadowTexelViewport.height * static_cast<double>(rcpMaxTexelY);
	pLight->TRndCamera::SetTextureViewport(textureViewport);

	pLight->TRndCamera::SetRenderTarget(pRenderTarget);
	if (!pLight->m_shadowMap.GetRenderTarget(RND_SHADOWMAP_STATIC))
	{
		pLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
		pLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
	}













}


void TRndShadowMapAgent::AssignShadowBuffer(TRndProjectorLight* pLight) // FUNCTION: SHH 0x11131410
{
	if (!(pLight->m_flags & RND_LIGHT_FLAG_SUNLIGHT))
	{
		if (!(pLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC |
			RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC)))
		{
			BodgeNonShadowCasterAtlas(pLight);
		}
		else
		{
			s_ppProjectorList[s_numProjectorsToAllocate++] = pLight;
			if (pLight->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC)
			{
				pLight->m_flags |= RND_LIGHT_FLAG_SM_UPDATESTATIC;
			}
			if (pLight->m_flags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)
			{
				pLight->m_flags |= RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
			}
			pLight->m_updateStaticTick = 1;
			pLight->m_updateDynamicTick = 1;
			if (pLight->m_type == RND_LIGHT_SPOT)
			{
				pLight->SetSlopeBias(s_spotSlopeBias);
				pLight->SetDepthBias(s_spotDepthBias);
			}
			else
			{
				pLight->SetSlopeBias(s_parallelSlopeBias);
				pLight->SetDepthBias(s_parallelDepthBias);
			}
		}
	}








}





TVector4 GetShadowToColorAtlasScales(const TRectangle& shadowViewportTexelSpace, const TRndTexture* pShadowMap, const TRectangle& colvp, const TRndTexture* pColorMap, bool bIsPersonalized) // FUNCTION: SHH 0x11131540
{
	float cxpos = colvp.x;
	float cypos = colvp.y;
	float cwidth = colvp.width;
	float cheight = colvp.height;
	if (!bIsPersonalized)
	{
		cxpos += 0.5;
		cypos += 0.5;
		cwidth -= 1.0;
		cheight -= 1.0;
	}

	const float rprojWidth = 1.0 / static_cast<float>(pShadowMap->Width());
	const float rprojHeight = 1.0 / static_cast<float>(pShadowMap->Height());
	const float rcojWidth = 1.0 / static_cast<float>(pColorMap->Width());
	const float rcojHeight = 1.0 / static_cast<float>(pColorMap->Height());
	float scalex = (cwidth * rcojWidth) / (shadowViewportTexelSpace.width * rprojWidth);
	float scaley = (cheight * rcojHeight) / (shadowViewportTexelSpace.height * rprojHeight);
	float offsetTo0x = shadowViewportTexelSpace.x * rprojWidth;
	float offsetTo0y = shadowViewportTexelSpace.y * rprojHeight;
	float offsetx = cxpos * rcojWidth;
	float offsety = cypos * rcojHeight;













	return TVector4(offsetx - scalex * offsetTo0x, offsety - scaley * offsetTo0y, scalex, scaley);
}


inline void TRndShadowMapAgent::GenerateAtlasScales(TRndProjectorLight* pProjectorLight) // FUNCTION: SHH 0x111380e0
{
	TRndAtlas& atlasData = pProjectorLight->m_atlas;
	if (pProjectorLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT))
	{
		atlasData.m_pColorTexture = s_whiteTextureAtlas.m_pColorTexture;
		atlasData.m_colViewport = s_whiteTextureAtlas.m_colViewport;
		atlasData.m_whiteViewport = s_whiteTextureAtlas.m_whiteViewport;
	}

	const TRndTexture* pColorMap = atlasData.m_pColorTexture;
	const TRndTexture* pShadowMap = pProjectorLight->m_shadowMap.GetRenderTarget(RND_SHADOWMAP_STATIC);
	if (pShadowMap && pColorMap)
	{
		atlasData.m_shadowMapToColorMapFactors = GetShadowToColorAtlasScales(atlasData.m_shadowViewportTexelCorrected,
			pShadowMap, atlasData.m_colViewport, atlasData.m_pColorTexture, (pProjectorLight->m_flags & RND_LIGHT_FLAG_PERSONALIZED) ? 1 : 0);
		atlasData.m_shadowMapToWhiteColorMapFactors = GetShadowToColorAtlasScales(atlasData.m_shadowViewportTexelCorrected,
			pShadowMap, atlasData.m_whiteViewport, atlasData.m_pColorTexture, (pProjectorLight->m_flags & RND_LIGHT_FLAG_PERSONALIZED) ? 1 : 0);
	}

}
















void TRndShadowMapAgent::DoFullScreenPass(TRndProjectorLight* pProjectorLight, bool bHiResPass) // FUNCTION: SHH 0x111317b0
{
















































































































































































































}



void TRndShadowMapAgent::DoFullScreenPasses() // FUNCTION: SHH 0x111317c0
{























































}


void TRndShadowMapAgent::TemporarilyDisableShadowCasting(TRndProjectorLight* pProjector) // FUNCTION: SHH 0x111317d0
{
	pProjector->m_flags &= ~(RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING | RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC);
	BodgeNonShadowCasterAtlas(pProjector);
	GenerateAtlasScales(pProjector);
	pProjector->RefreshShaderConstants();


}



void TRndShadowMapAgent::ProcessPixelLight(TRndLight* pLight) // FUNCTION: SHH 0x11131820
{
	TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
	TRndCameraState::PushCurrent(pPixelLight);
	pPixelLight->InitializeShaderConstants();

	if (!(pPixelLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE))
	{
		m_sortingAgent.m_pCurrentLight = pPixelLight;
		m_sortingAgent.SetExecutionHints(RND_EXEC_PIXEL_LIGHT);
		unsigned int flags = pLight->m_flags;
		if ((flags & RND_LIGHT_FLAG_AFFECTSSTATIC) && !(flags & RND_LIGHT_FLAG_LIGHTMAPPED))
		{
			m_sortingAgent.SetInputList(0, pLight->m_pStaticObjectsVisible);
		}
		if (flags & (RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTS_PARTICLES))
		{
			m_sortingAgent.SetInputList(1, pLight->m_pDynamicObjectsVisible);
		}
		m_sortingAgent.Execute();
		m_sortingAgent.m_pCurrentLight = 0;
	}
	else
	{
		AddExclusiveLightToObjects(pPixelLight);
	}
	TRndCameraState::PopCurrent();











}



void TRndShadowMapAgent::ProcessProjectorLight(TRndProjectorLight* pProjectorLight) // STUB: SHH 0x11131930 // Verify cache helper expansions and static and dynamic sorting flags.
{

	if (pProjectorLight->m_pMaterial.IsPtrValid())
	{
		CreateTextureFromMaterial(pProjectorLight);
	}




	GenerateAtlasScales(pProjectorLight);




	TRndCameraState::PushCurrent(pProjectorLight);


	unsigned int updateFlags = pProjectorLight->m_flags;
	unsigned int visualHintFlags = 0;


	pProjectorLight->InitializeShaderConstants();

	if ((updateFlags & RND_LIGHT_FLAG_AFFECTSSTATIC) &&
		(!(updateFlags & RND_LIGHT_FLAG_LIGHTMAPPED) || (updateFlags & RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)))
	{
		visualHintFlags |= RND_LIGHT_FLAG_SM_UPDATESTATIC;
	}
	if (updateFlags & (RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS))
	{
		visualHintFlags |= RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
	}

	if (!(updateFlags & 0x40))
	{
		m_sortingAgent.m_pCurrentLight = pProjectorLight;
	}

	m_sortingAgent.SetExecutionHints(0x11800d);
	TRndShadowMapCache& shadowMap = pProjectorLight->m_shadowMap;
	TRndShadowMapCache* pDestShadowMap = &pProjectorLight->m_shadowMap;
	bool bJustDynamic = (updateFlags & RND_LIGHT_FLAG_SM_UPDATEDYNAMIC) &&
		shadowMap.GetBuffer(RND_SHADOWMAP_STATIC) == shadowMap.GetBuffer(RND_SHADOWMAP_DYNAMIC);

	if (((updateFlags & RND_LIGHT_FLAG_SM_UPDATESTATIC) || bJustDynamic) && shadowMap.GetBuffer(RND_SHADOWMAP_STATIC))
	{
		bool bAnythingRendered;
		bool bDoStencilDynamicPass = false;
		unsigned int clearFlags = 0x31;
		shadowMap.GetBuffer(RND_SHADOWMAP_STATIC)->SetDiscardFlag();

		if ((updateFlags & (RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC)) ==
			(RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | RND_LIGHT_FLAG_STENCIL_CONTAINS_DYNAMIC))
		{
			bDoStencilDynamicPass = true;
			bJustDynamic = false;
		}

		pProjectorLight->TRndCamera::SetClearFunction(static_cast<unsigned char>(clearFlags), TColor(255, 255, 255, 255), 1.0f, 0);
		pProjectorLight->TRndCamera::SetRenderTarget(shadowMap.GetBuffer(RND_SHADOWMAP_STATIC));

		if (bJustDynamic)
		{
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL1, pProjectorLight->m_pDynamicObjectsVisible);
			updateFlags &= ~RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
			visualHintFlags &= ~RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
		}
		if (updateFlags & RND_LIGHT_FLAG_SM_UPDATESTATIC)
		{
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, pProjectorLight->m_pStaticObjectsVisible);
			visualHintFlags &= ~RND_LIGHT_FLAG_SM_UPDATESTATIC;
		}
		m_sortingAgent.Execute();

		unsigned int renderFlags = RND_EXEC_ZPREPASS | RND_EXEC_COLOR;
		if (pProjectorLight->m_flags & RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH)
		{
			renderFlags |= 0x40;
		}
		if (pProjectorLight->m_occlusionQueryId)
		{
			pProjectorLight->m_occlusionQueryId = 0;
			renderFlags |= 0x20;
		}





		m_renderAgent.SetExecutionHints(renderFlags);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0), RND_MODE_SHADOWMAP, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_TRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 0), RND_MODE_SHADOWMAP_ALPHA, false);
		TTimerManager::PushTimer(__FILE__, __LINE__, "RenderAgent_StaticShadows");
		TRndProfile::BeginGPUSample("RenderStaticShadow_GPU");
		m_renderAgent.Execute();
		bAnythingRendered = m_renderAgent.DidWeRenderAnything();
		TRndProfile::EndGPUSample();
		TTimerManager::PopTimer(__FILE__, __LINE__);

		if (bAnythingRendered)
		{
			shadowMap.CopyBuffer(RND_SHADOWMAP_STATIC, RND_SURFACEUSAGE_TEXTURE, shadowMap, RND_SHADOWMAP_STATIC,
				RND_SURFACEUSAGE_RENDERTARGET, 0, shadowMap.GetAtlasArea(RND_SHADOWMAP_STATIC));
		}
		else
		{
			TemporarilyDisableShadowCasting(pProjectorLight);
		}
	}

	if ((updateFlags & RND_LIGHT_FLAG_SM_UPDATEDYNAMIC) && shadowMap.GetBuffer(RND_SHADOWMAP_DYNAMIC))
	{
		pProjectorLight->TRndCamera::SetClearFunction(0x10, TColor(255, 255, 255, 255), 1.0f, 0);
		shadowMap.GetBuffer(RND_SHADOWMAP_STATIC)->SetDiscardFlag();
		shadowMap.GetBuffer(RND_SHADOWMAP_DYNAMIC)->SetDiscardFlag();
		shadowMap.CopyBuffer(RND_SHADOWMAP_DYNAMIC, RND_SURFACEUSAGE_RENDERTARGET, shadowMap, RND_SHADOWMAP_STATIC,
			RND_SURFACEUSAGE_TEXTURE, shadowMap.GetAtlasArea(RND_SHADOWMAP_STATIC), shadowMap.GetAtlasArea(RND_SHADOWMAP_DYNAMIC));

		TRndMode renderModeOpaque = RND_MODE_SHADOWMAP_DYNAMIC;
		TRndMode renderModeTranslucent = RND_MODE_SHADOWMAP_ALPHA_DYNAMIC;
		pProjectorLight->TRndCamera::SetRenderTarget(shadowMap.GetBuffer(RND_SHADOWMAP_DYNAMIC));

		TRectangle viewport;
		TRectangle* pRestoreViewport = 0;
		if (shadowMap.GetAtlasArea(RND_SHADOWMAP_DYNAMIC))
		{
			pProjectorLight->GetViewport(viewport);
			pProjectorLight->TRndCamera::SetViewport(*shadowMap.GetAtlasArea(RND_SHADOWMAP_DYNAMIC));
			pRestoreViewport = &viewport;
		}

		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, pProjectorLight->m_pDynamicObjectsVisible);
		m_sortingAgent.Execute();

		TRndMaterial::s_pDstShadowArea = shadowMap.GetAtlasArea(RND_SHADOWMAP_DYNAMIC);
		TRndMaterial::s_pSrcShadowArea = shadowMap.GetAtlasArea(RND_SHADOWMAP_STATIC);
		TRndMaterial::s_pSrcShadowmap = shadowMap.GetBuffer(RND_SHADOWMAP_STATIC);
		m_renderAgent.SetExecutionHints(RND_EXEC_ZPREPASS | RND_EXEC_COLOR | 0x20);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0), renderModeOpaque, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_TRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 0), renderModeTranslucent, false);






		TTimerManager::PushTimer(__FILE__, __LINE__, "RenderAgent_DynamicShadows");
		TRndProfile::BeginGPUSample("RenderDynamicShadow_GPU");
		m_renderAgent.Execute();
		TRndProfile::EndGPUSample();
		TTimerManager::PopTimer(__FILE__, __LINE__);

		TRndMaterial::s_pSrcShadowmap = 0;
		TRndMaterial::s_pSrcShadowArea = 0;
		TRndMaterial::s_pDstShadowArea = 0;
		if (pRestoreViewport)
		{
			pProjectorLight->TRndCamera::SetViewport(viewport);
		}
		TRndProfile::BeginGPUSample("RenderDynamicShadow_GPU");
		shadowMap.CopyBuffer(RND_SHADOWMAP_DYNAMIC, RND_SURFACEUSAGE_TEXTURE, shadowMap, RND_SHADOWMAP_DYNAMIC,
			RND_SURFACEUSAGE_RENDERTARGET, 0, shadowMap.GetAtlasArea(RND_SHADOWMAP_DYNAMIC));
		TRndProfile::EndGPUSample();

		visualHintFlags &= ~RND_LIGHT_FLAG_SM_UPDATEDYNAMIC;
	}


	m_sortingAgent.SetExecutionHints(0x8000);
	if (visualHintFlags & RND_LIGHT_FLAG_SM_UPDATESTATIC)
	{
		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, pProjectorLight->m_pStaticObjectsVisible);
		m_sortingAgent.Execute();
	}
	if (visualHintFlags & RND_LIGHT_FLAG_SM_UPDATEDYNAMIC)
	{
		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, pProjectorLight->m_pDynamicObjectsVisible);
		m_sortingAgent.Execute();
	}
	m_sortingAgent.m_pCurrentLight = 0;
	if (pProjectorLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE)
	{
		AddExclusiveLightToObjects(pProjectorLight);
	}

	pProjectorLight->m_flags &= ~(RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC);
	pProjectorLight->m_pShaderConstants[0] = 0;
	pProjectorLight->m_pShaderConstants[1] = 0;
	TRndCameraState::PopCurrent();













































}


void TRndShadowMapAgent::AddExclusiveLightToObjects(TRndLight* pLight) // FUNCTION: SHH 0x11132400
{
	TRndProjectorLightShaderConstants* pProjectorShaderConstants[2];
	pProjectorShaderConstants[0] = 0;
	pProjectorShaderConstants[1] = 0;
	if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
	{
		pProjectorShaderConstants[0] = static_cast<TRndProjectorLight*>(pLight)->GetShaderConstants(false, 1.0f);
		pProjectorShaderConstants[1] = static_cast<TRndProjectorLight*>(pLight)->GetShaderConstants(true, 1.0f);
	}

	TRndSceneLink* pLink = pLight->m_pStaticObjectsVisible->m_renderableList.GetHead();
	while (pLink)
	{
		TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
		pRenderable->VisualHint_Light(pLight, pProjectorShaderConstants[1]);
		pLink = pLink->m_pNext;
	}

	pLink = pLight->m_pDynamicObjectsVisible->m_renderableList.GetHead();
	while (pLink)
	{
		TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
		pRenderable->VisualHint_Light(pLight, pProjectorShaderConstants[0]);
		pLink = pLink->m_pNext;
	}








}


void TRndShadowMapAgent::PrepPersistentObjectListForThisProjector(TRndProjectorLight* pProjectorLight) // FUNCTION: SHH 0x111324d0
{




	pProjectorLight->m_pStaticObjectsVisible->m_renderableList = pProjectorLight->m_pStaticObjectsVisible->m_persistentRenderableList;


	TRndSceneList proxySceneList;

	proxySceneList.m_renderableList = pProjectorLight->m_pDynamicObjectsVisible->m_persistentRenderableList;



	m_portalAgent.SetExecutionHints(RND_EXEC_PORTAL_INPUT_ONLY);
	m_portalAgent.SetInputList(0, &proxySceneList);


	static_cast<TRndAgent&>(m_portalAgent).Execute();


	pProjectorLight->m_pDynamicObjectsVisible->m_renderableList = m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_renderableList;

	m_pProcGeomAgent->AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));

	pProjectorLight->m_atlas.InvalidateStaticCache();
	int res = s_gridResResolution >> pProjectorLight->m_shadowMap.m_lodBit;
	s_totalRes += res * res;

}


void TRndShadowMapAgent::GatherVisibleObjects(TRndLight* pLight, const TRndSceneLinkType lightType) // FUNCTION: SHH 0x11132680
{
	if (lightType == RND_SCENELINK_STATIC_LIGHT)
	{
		m_portalAgent.SetStaticObjectList(&pLight->m_pStaticCache, false);
	}
	else if (lightType == RND_SCENELINK_DYNAMIC_LIGHT)
	{
		m_portalAgent.SetStaticObjectList(0, false);
	}

	m_portalAgent.SetCameraFlags(m_eyeCameraFlags, m_reflectionCameraFlags);

	if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PERPIXEL)
	{
		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOLIGHT))
		{
			TRndPixelLight* pPixelLight = static_cast<TRndPixelLight*>(pLight);
			if (!(pPixelLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE))
			{
				TRndCameraState::PushCurrent(pPixelLight);

				unsigned int updateFlags = pLight->m_flags;
				unsigned int portallingHints = 0x100;
				if (!(updateFlags & RND_LIGHT_FLAG_AFFECTSSTATIC))
					portallingHints |= 1;
				if (!(updateFlags & (RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_AFFECTS_PARTICLES)))
					portallingHints |= 2;

				m_portalAgent.SetExecutionHints(portallingHints);
				m_portalAgent.SetInputList(0, m_pInputLists[0]);
				static_cast<TRndAgent&>(m_portalAgent).Execute();

				pLight->m_pStaticObjectsVisible->m_renderableList = m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList;
				pLight->m_pDynamicObjectsVisible->m_renderableList = m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_renderableList;

				TRndCameraState::PopCurrent();
			}
			else
			{
				pPixelLight->m_pStaticObjectsVisible->m_renderableList = pPixelLight->m_pStaticObjectsVisible->m_persistentRenderableList;
				pPixelLight->m_pDynamicObjectsVisible->m_renderableList = pPixelLight->m_pDynamicObjectsVisible->m_persistentRenderableList;
			}
		}
	}
	else
	{
		TRndProjectorLight* pProjectorLight = static_cast<TRndProjectorLight*>(pLight);
		pProjectorLight->m_atlas.m_weight += 2;
		if ((pLight->m_flags & (RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | 0x40)) != 0x40)
		{
			TRndCameraState::PushCurrent(pProjectorLight);

			if (!(pProjectorLight->m_flags & RND_LIGHT_FLAG_EXCLUSIVE))
			{
				float oldFOV;
				float oldNear;
				float oldFar;
				TMatrix4 oldMatrix;
				if (pProjectorLight == s_pSunlightFarProjector)
				{
					oldFOV = pProjectorLight->GetFOV();
					pProjectorLight->GetNearFarClip(oldNear, oldFar);
					oldMatrix = pProjectorLight->GetMatrix();

					pProjectorLight->SetFOV(s_pMasterSunlight->GetFOV());
					pProjectorLight->SetNearClip(s_pMasterSunlight->GetNearClip());
					pProjectorLight->SetFarClip(s_pMasterSunlight->GetFarClip());
					pProjectorLight->SetMatrix(s_pMasterSunlight->GetMatrix());
					pProjectorLight->m_flags |= 0x400000;
				}

				unsigned int updateFlags = pProjectorLight->m_flags;
				unsigned int portallingHints = 0x100;
				if (!(updateFlags & (RND_LIGHT_FLAG_AFFECTSSTATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC)))
					portallingHints |= 1;
				if (!(updateFlags & (RND_LIGHT_FLAG_AFFECTSCHARACTERS | RND_LIGHT_FLAG_AFFECTSPROPS | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)))
					portallingHints |= 2;

				m_portalAgent.SetExecutionHints(portallingHints);
				m_portalAgent.SetInputList(0, m_pInputLists[0]);
				m_portalAgent.SetVisibilityThreshold(pProjectorLight->m_visibilityThreshold);
				static_cast<TRndAgent&>(m_portalAgent).Execute();

				m_pProcGeomAgent->AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));

				pLight->m_pStaticObjectsVisible->m_renderableList = m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0)->m_renderableList;
				pLight->m_pDynamicObjectsVisible->m_renderableList = m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_renderableList;

				if (pLight->m_pStaticObjectsVisible->m_renderableList.GetHead() || pLight->m_pDynamicObjectsVisible->m_renderableList.GetHead())
				{
					unsigned int widthPixels = s_gridResResolution >> pProjectorLight->m_shadowMap.m_lodBit;
					s_totalRes += widthPixels * widthPixels;
				}

				TRndSceneLink* pLink = pLight->m_pDynamicObjectsVisible->m_renderableList.GetHead();
				while (pLink)
				{
					TRndDynamicRenderable* pRenderable = static_cast<TRndDynamicRenderable*>(pLink->m_pData);
					if (pRenderable->IsRequiringShadowMapUpdate())
					{
						pProjectorLight->m_atlas.InvalidateStaticCache();
						break;
					}
					pLink = pLink->m_pNext;
				}

				const unsigned int bCameraIsSun = pProjectorLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH);
				const bool bCameraCanBePersonalized = !bCameraIsSun &&
					(pProjectorLight->m_flags & (RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC)) &&
					!(pProjectorLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_EXCLUSIVE | RND_LIGHT_FLAG_PERSONALIZED | 0x800000 | RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH));
				if (bCameraCanBePersonalized)
				{
					TRndSceneLink* pLink = pLight->m_pDynamicObjectsVisible->m_renderableList.GetHead();
					const TRndDynamicRenderable* pLastTransformParent = 0;
					while (pLink)
					{
						TRndStaticRenderable* pRenderable = static_cast<TRndStaticRenderable*>(pLink->m_pData);
						const TRndDynamicRenderable* pTransformParent = pRenderable->GetTransformParent();
						if (pTransformParent != pLastTransformParent && pTransformParent->GetRenderableType() == RND_RENDERABLE_MODEL)
						{
							pLastTransformParent = pTransformParent;
							TRndModel* pModel = const_cast<TRndModel*>(static_cast<const TRndModel*>(pTransformParent));
							if (pModel->m_flags & 8)
							{
								TRndSceneLink* pEyeCameraLink = m_pInputLists[0]->m_cameraList.GetHead();
								while (pEyeCameraLink)
								{
									TRndCamera* pCamera = static_cast<TRndCamera*>(pEyeCameraLink->m_pData);
									if (!pCamera->IsReflection() && RequestPersonalizedProjector(pModel, pProjectorLight, pCamera))
										break;
									pEyeCameraLink = pEyeCameraLink->m_pNext;
								}
							}
						}
						pLink = pLink->m_pNext;
					}
				}




























































				if (pProjectorLight == s_pSunlightFarProjector)
				{
					pProjectorLight->SetFOV(oldFOV);
					pProjectorLight->SetNearClip(oldNear);
					pProjectorLight->SetFarClip(oldFar);
					pProjectorLight->SetMatrix(oldMatrix);
					pProjectorLight->m_flags &= ~0x400000;
				}
				ASSERTMSG(pProjectorLight->m_atlas.m_pColorTexture, TErrorString("Projector '%s' has not been synchronized correctly!", pProjectorLight->m_pName));
			}
			else
			{
				PrepPersistentObjectListForThisProjector(pProjectorLight);
			}
			TRndCameraState::PopCurrent();
		}
	}







}



void TRndShadowMapAgent::ExecuteSceneManagement() // FUNCTION: SHH 0x11133170
{
	TRndProjectorLight::ClearShaderConstantsList();
	PackProjectorTextures();

	TRndSceneLink* pLink = m_pInputLists[1]->m_lightList.GetHead();
	TRndSceneLink** ppTail = 0;
	while (pLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLink->m_pData);
		pLight->m_flags &= ~RND_LIGHT_FLAG_SM_VISIBLE;
		if (pLight->IsActive())
		{
			GatherVisibleObjects(pLight, pLink->m_type);
		}
		ppTail = &pLink->m_pNext;
		pLink = pLink->m_pNext;
	}
	if (ppTail)
	{
		ProcessPersonalizedProjectorRequests();
		TRndSceneLink* pPersonalizedLink = *ppTail;
		while (pPersonalizedLink)
		{
			TRndLight* pPersonalizedLight = static_cast<TRndLight*>(pPersonalizedLink->m_pData);
			pPersonalizedLight->m_flags &= ~RND_LIGHT_FLAG_SM_VISIBLE;
			GatherVisibleObjects(pPersonalizedLight, pPersonalizedLink->m_type);
			pPersonalizedLink = pPersonalizedLink->m_pNext;
		}
		SetExclusionFlagsForModelsThatHavePersonalizedProjectors();
	}





























}


void TRndShadowMapAgent::Execute() // FUNCTION: SHH 0x11133260
{
	ClearSharedShadowMap();

	if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOLIGHT))
	{
		TRndSceneLink* pLightLink = m_pInputLists[1]->m_lightList.GetHead();
		while (pLightLink)
		{
			TRndLight* pLight = static_cast<TRndLight*>(pLightLink->m_pData);
			if (pLight && pLight->IsActive())
			{
				OutputLightStatistics(pLight, pLightLink->m_type, m_pInputLists[0]->m_cameraList);

				if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
				{
					AssignShadowBuffer(static_cast<TRndProjectorLight*>(pLight));
				}
			}

			pLightLink = pLightLink->m_pNext;
		}
	}

	PackShadowMaps();

	if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOLIGHT))
	{
		TRndSceneLink* pLightLink = m_pInputLists[1]->m_lightList.GetHead();
		while (pLightLink)
		{
			TRndLight* pLight = static_cast<TRndLight*>(pLightLink->m_pData);
			if (pLight && pLight->IsActive())
			{
				if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
				{
					if ((pLight->m_flags & (RND_LIGHT_FLAG_SM_UPDATESTATIC | RND_LIGHT_FLAG_SM_UPDATEDYNAMIC | 0x40)) != 0x40)
					{
						ProcessProjectorLight(static_cast<TRndProjectorLight*>(pLight));
					}
				}
				else
				{
					ProcessPixelLight(pLight);
				}
			}

			pLightLink = pLightLink->m_pNext;
		}
	}

	UpdateGlobalProjector();
	m_sortingAgent.SetExclusionFlags(TRndSMData(0));

	TRndSceneLink* pLightLink = m_pInputLists[1]->m_lightList.GetHead();
	while (pLightLink)
	{
		TRndLight* pLight = static_cast<TRndLight*>(pLightLink->m_pData);
		if (pLight)
		{
			if (pLight->m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
			{
				static_cast<TRndProjectorLight*>(pLight)->ReleaseID();
			}
			else
			{
				static_cast<TRndPixelLight*>(pLight)->ReleaseID();
			}
		}

		pLightLink = pLightLink->m_pNext;
	}

	s_pPersonalizedProjectorGroups = 0;
	s_numPersonalizedProjectors = 0;
	s_totalRes = 0;




















}

// FUNCTION: SHH 0x11137220 ??0TBoxFace@?BK@??CalcClippedFrustumViewport@TRndShadowMapAgent@@AAEIPAUTRndCamera@@PAUTRndProjectorLight@@ABUTBoundSphere@@AAUTRectangle@@@Z@QAE@XZ


// Compiler-generated in this object:
// FUNCTION: SHH 0x111365e0 ??_ETRndShadowMapAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x11137040 ??_ETRndGridProj@@QAEPAXI@Z
// FUNCTION: SHH 0x11137d70 ??1TRndProjListGroup@@QAE@XZ
// FUNCTION: SHH 0x11138810 ??_G?$TArray@UTRndAtlasCache@@@@UAEPAXI@Z








// FUNCTION: SHH 0x111370d0 ?Reserve@TRndAtlasOverlay@@QAE_NIIII@Z
// STUB: SHH 0x11137290 ??KTVector4@@QBE?AU0@M@Z // The scalar TVector4 multiply needs its original helper body and a viewport-clipping use.
void TRndPersonalizedProjectorGroup::AddCandidate(TRndCamera* pCamera, TRndModel* pModel, float heightRatio) // FUNCTION: SHH 0x11137390
{
	TCandidateLink* pNewLink = static_cast<TCandidateLink*>(TRndStackPool::Alloc(sizeof(TCandidateLink), RND_MEM_ALIGN_4));
	if (pNewLink)
	{
		pNewLink->m_heightRatio = heightRatio;
		pNewLink->m_pCamera = pCamera;
		pNewLink->m_pModel = pModel;

		TCandidateLink** ppCandidate = &m_pCandidate;
		TCandidateLink* pNext = 0;
		while (*ppCandidate)
		{
			TCandidateLink* pCandidate = *ppCandidate;
			if (heightRatio < pCandidate->m_heightRatio)
			{
				pNext = pCandidate;
				break;
			}
			ppCandidate = &pCandidate->m_pNext;
		}
		*ppCandidate = pNewLink;
		pNewLink->m_pNext = pNext;
	}
}
// FUNCTION: SHH 0x11137450 ?ScaleAtlasToViewport@TRndAtlas@@QAEXABUTRectangle@@ABU1@@Z
// FUNCTION: SHH 0x111375e0 ?SetBit@TRndSMData@@QAEXI@Z
// FUNCTION: SHH 0x11137640 ??0TColor@@QAE@EEEE@Z
// FUNCTION: SHH 0x11137680 ??0TRndRectanglePrim@@QAE@XZ
inline bool TRndAtlasOverlay::Alloc(const unsigned int width, const unsigned int height, unsigned int& allocX, unsigned int& allocY, bool bTopToBottom) // FUNCTION: SHH 0x111377c0
{
	unsigned int widthBits = width >> m_texUnitsShift;
	unsigned int heightBits = height >> m_texUnitsShift;
	if (!widthBits)
	{
		widthBits = 1;
	}
	if (!heightBits)
	{
		heightBits = 1;
	}
	const unsigned int widthMask = (1 << widthBits) - 1;
	unsigned int allocMask = widthMask;

	if (bTopToBottom)
	{
		for (unsigned int xoffset = 0; xoffset < m_numTexUnitsX; xoffset += widthBits)
		{
			for (unsigned int yoffset = 0; yoffset < m_numTexUnitsY; yoffset += heightBits)
			{
				unsigned int y;
				for (y = yoffset; y < yoffset + heightBits; ++y)
				{
					if (m_allocFlag[y] & allocMask)
					{
						break;
					}
				}
				if (y == yoffset + heightBits)
				{
					for (unsigned int y = yoffset; y < yoffset + heightBits; ++y)
					{
						m_allocFlag[y] |= allocMask;
					}
					allocX = (xoffset << m_texUnitsShift) + m_xOffset;
					allocY = (yoffset << m_texUnitsShift) + m_yOffset;
					return true;
				}
			}
			allocMask <<= widthBits;
		}
	}
	else
	{
		unsigned int newBits = 1 << (m_numTexUnitsX - 1);
		unsigned int oldBits = allocMask;
		allocMask = 0;
		while (oldBits)
		{
			allocMask |= newBits;
			newBits >>= 1;
			oldBits >>= 1;
		}

		// RULE-EXCEPTION: R36, retail uses unsigned offsets with a zero lower bound, allowing wraparound.
		for (unsigned int xoffset = m_numTexUnitsX - widthBits; xoffset >= 0; xoffset -= widthBits)
		{
			for (unsigned int yoffset = m_numTexUnitsY - heightBits; yoffset >= 0; yoffset -= heightBits)
			{
				unsigned int y;
				for (y = yoffset; y > yoffset - heightBits; --y)
				{
					if (m_allocFlag[y] & allocMask)
					{
						break;
					}
				}
				if (y == yoffset - heightBits)
				{
					for (unsigned int y = yoffset; y > yoffset - heightBits; --y)
					{
						m_allocFlag[y] |= allocMask;
					}
					allocX = (xoffset << m_texUnitsShift) + m_xOffset;
					allocY = (yoffset << m_texUnitsShift) + m_yOffset;
					return true;
				}
			}
			allocMask >>= widthBits;
		}
	}
	return false;
}
// STUB: SHH 0x11137b40 ?GetBuffer@TRndShadowMapCache@@QAEPAUTRndTexture@@W4eRndShadowMapID@@@Z // The shared cache accessor currently inlines at the reconstructed call sites.





// FUNCTION: SHH 0x11138380 ??1?$TRndStructPool@UTRndShadowMap@@@@QAE@XZ
// FUNCTION: SHH 0x111383a0 ?Shutdown@?$TRndStructPool@UTRndShadowMap@@@@QAEXXZ
// FUNCTION: SHH 0x11138480 ??1?$TArray@UTRndAtlasCache@@@@UAE@XZ
// FUNCTION: SHH 0x11138590 ?OnHeapSwitch@?$TArray@UTRndAtlasCache@@@@UAEXXZ
// FUNCTION: SHH 0x111385d0 ?OnHeapReset@?$TArray@UTRndAtlasCache@@@@UAEXXZ
// FUNCTION: SHH 0x111386b0 ?Add@?$TArray@UTRndAtlasCache@@@@QAEHABUTRndAtlasCache@@@Z
// FUNCTION: SHH 0x11138850 ?At@?$TArray@UTRndAtlasCache@@@@QAEAAUTRndAtlasCache@@H@Z
// FUNCTION: SHH 0x11138940 ?SetAllocLength@?$TArray@UTRndAtlasCache@@@@QAEXH@Z
// FUNCTION: SHH 0x11138b70 ?Expand@?$TArray@UTRndAtlasCache@@@@AAEXH@Z
// FUNCTION: SHH 0x11138c10 ?MoveToNewBuffer@?$TArray@UTRndAtlasCache@@@@AAEXXZ
// FUNCTION: SHH 0x11138cf0 ?Erase@?$TArray@UTRndAtlasCache@@@@QAEXPAUTRndAtlasCache@@0@Z
// FUNCTION: SHH 0x11138df0 ?Allocate@?$TArray@UTRndAtlasCache@@@@CAPAUTRndAtlasCache@@H@Z


template TArray<TRndAtlasCache>::~TArray();
template void TArray<TRndAtlasCache>::OnHeapSwitch();
template void TArray<TRndAtlasCache>::OnHeapReset();
template int TArray<TRndAtlasCache>::Add(const TRndAtlasCache&);
template TRndAtlasCache& TArray<TRndAtlasCache>::At(int);
template void TArray<TRndAtlasCache>::SetAllocLength(int);
template void TArray<TRndAtlasCache>::Expand(int);
template void TArray<TRndAtlasCache>::MoveToNewBuffer();
template void TArray<TRndAtlasCache>::Erase(TRndAtlasCache*, TRndAtlasCache*);
template TRndAtlasCache* TArray<TRndAtlasCache>::Allocate(int);
