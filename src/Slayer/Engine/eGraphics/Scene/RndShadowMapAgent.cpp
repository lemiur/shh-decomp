#include "RndShadowMapAgent.h"
#include "RndLight.hpp"
#include "RndProcGeometryAgent.h"
#include "../material/RndTexture.h"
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

static TRndPersonalizedProjectorGroup* GetPersonalizedProjectorGroup(TRndProjectorLight* pProjector) // STUB: SHH 0x1112d8e0 static GetPersonalizedProjectorGroup // The lookup and allocation body needs a reconstructed request path to emit its file-static symbol.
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


void TRndShadowMapAgent::SynchronizeRegisteredProjectors() // STUB: SHH 0x11128e00 // The texture lookup inlines still reserve 0x50 bytes for the frame instead of 0x5c.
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

unsigned int TRndShadowMapAgent::UpdateGridProjectors(TRndCamera* pCamera, TRndProjectorLight* pMasterLight, TRndProjectorLight** ppLight, bool sunLightStatusHasChanged) // STUB: SHH 0x1112a0b0 // The global sunlight projector update and grid selection paths are incomplete.
{
	return 0;



































































































































































































































}


void TRndShadowMapAgent::UpdateGlobalProjector() // FUNCTION: SHH 0x1112a940
{
	s_bUpdateGlobalProjector = false;
























}


void TRndShadowMapAgent::ClearSharedShadowMap() // STUB: SHH 0x1112a950 // The named framebuffer is recovered. The PC inline setup still reserves a larger frame.
{






	if (s_bClearSharedShadowmaps && s_bAllocatedSharedShadowMap)
	{
		TRndCameraState::PushCurrent(0);
		TRndCameraState::BeginContext(0, false);

		TRndTexture* frameBuffers[] =
		{
			s_gridProjCache[0].GetBuffer(RND_SHADOWMAP_STATIC),
			s_gridProjCache[1].GetBuffer(RND_SHADOWMAP_STATIC),
			s_gridProjCache[2].GetBuffer(RND_SHADOWMAP_STATIC)
		};
		for (unsigned int i = 0; i < sizeof(frameBuffers) / sizeof(frameBuffers[0]); ++i)
		{
			TRndTexture* pFrameBuffer = frameBuffers[i];
			pFrameBuffer->SetAutoFlush(false);
			pFrameBuffer->SetDiscardFlag();
			TRndFrameBuffer frameBuffer(pFrameBuffer, true);
			TRndCameraState::SetRenderTarget(frameBuffer, true);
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


void TRndShadowMapAgent::SetReservedSunAtlasData(TRndProjectorLight* pSunProjector) // STUB: SHH 0x1112ab60 // Cache lookup and texture-size conversions still expand differently.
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













	TRndTexture* pRenderTarget = s_gridProjCache[2].GetBuffer(RND_SHADOWMAP_STATIC);
	TRectangle shadowTexelViewport(xpos, ypos, width, height);
	shadowTexelViewport.x += 0.5;
	shadowTexelViewport.y += 0.5;
	shadowTexelViewport.width -= 1.0;
	shadowTexelViewport.height -= 1.0;
	pSunProjector->m_atlas.m_shadowViewportTexelCorrected = shadowTexelViewport;
	TRectangle textureViewport;
	textureViewport.x = static_cast<double>(shadowTexelViewport.x) / static_cast<float>(pRenderTarget->Width());
	textureViewport.y = static_cast<double>(shadowTexelViewport.y) / static_cast<float>(pRenderTarget->Height());
	textureViewport.width = static_cast<double>(shadowTexelViewport.width) / static_cast<float>(pRenderTarget->Width());
	textureViewport.height = static_cast<double>(shadowTexelViewport.height) / static_cast<float>(pRenderTarget->Height());
	pSunProjector->TRndCamera::SetTextureViewport(textureViewport);
	pSunProjector->TRndCamera::SetRenderTarget(pRenderTarget);
	pSunProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
	pSunProjector->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
}
void TRndShadowMapAgent::CreateGridPool() // STUB: SHH 0x1112add0 // The grid pool setup, projector creation, and atlas reservations are incomplete.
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
		s_pSunlightNearProjector->m_color[0] = TRndColorConvert(10.0f, 1.0f, 1.0f, 1.0f);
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


unsigned int TRndShadowMapAgent::CalcClippedFrustumViewport(TRndCamera* pCamera, TRndProjectorLight* pProjector, const TBoundSphere& bound, TRectangle& viewport) // STUB: SHH 0x1112b390 // The frustum clipping passes and local box-face construction are incomplete.
{
	return 0;















































































































































































































}


bool TRndShadowMapAgent::RequestPersonalizedProjector(TRndModel* pModel, TRndProjectorLight* pProjector, TRndCamera* pCamera) // STUB: SHH 0x1112cff0 // The personalized-projector request still needs its visibility and projected-size tests.
{
	return false;



















































































}


bool TRndShadowMapAgent::CalculateProjectionForPersonalizedProjector(TRndCamera* pCamera, TRndProjectorLight* pOriginalProjector, TRndProjectorLight* pPersonalizedProjector, const TBoundSphere& focusBound, const TRndAtlas& srcAtlas) // STUB: SHH 0x1112d970 // The personalized projection still needs the focus-bound crop and viewport math.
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


static void RenderTextureToColorAtlas(bool bAllocateFromAtlas, TArray<TRndAtlasCache>& atlasCache, TRndAtlas& projAtlas, TResource<TRndTexture>& pProjTexture, bool bAllocateFromTop) // STUB: SHH 0x1112faa0 static RenderTextureToColorAtlas // The texture-to-atlas draw, placement, and cache-reuse paths are incomplete.
{






































































































































}


void TRndShadowMapAgent::PackProjectorTextures() // STUB: SHH 0x1112ef90 // Color-atlas packing still needs texture iteration, reservation, and rendering.
{



































































































































































































































}


void TRndShadowMapAgent::PackShadowMaps() // STUB: SHH 0x11130940 // Projector admission is recovered. The static and dynamic atlas placement passes are still incomplete.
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








































































































































	}
}


inline void TRndShadowMapAgent::BodgeNonShadowCasterAtlas(TRndProjectorLight* pLight) // STUB: SHH 0x11137da0 // Viewport normalization and shared cache borrowing still expand with a different stack frame.
{
	float xpos = 0.0f;
	float ypos = 0.0f;
	float width = 8.0f;
	float height = 8.0f;
	pLight->m_atlas.m_shadowViewport.x = xpos;
	pLight->m_atlas.m_shadowViewport.y = ypos;
	pLight->m_atlas.m_shadowViewport.width = width;
	pLight->m_atlas.m_shadowViewport.height = height;
	TRndTexture* pRenderTarget = s_gridProjCache[2].GetBuffer(RND_SHADOWMAP_STATIC);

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
	if (!pLight->m_shadowMap.GetBuffer(RND_SHADOWMAP_STATIC))
	{
		pLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_STATIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
		pLight->m_shadowMap.BorrowBuffer(RND_SHADOWMAP_DYNAMIC, s_gridProjCache[2], RND_SHADOWMAP_STATIC);
	}













}


void TRndShadowMapAgent::AssignShadowBuffer(TRndProjectorLight* pLight) // STUB: SHH 0x11131410 // The emitted assignment and bias writes agree, but the atlas fallback reserves a different inline frame.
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





TVector4 GetShadowToColorAtlasScales(const TRectangle& shadowViewportTexelSpace, const TRndTexture* pShadowMap, const TRectangle& colvp, const TRndTexture* pColorMap, bool bIsPersonalized) // STUB: SHH 0x11131540 // Matches only with TVector4's constructors, which change TArray frames in other units.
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
	float scalex = (cwidth * static_cast<double>(rcojWidth)) / (shadowViewportTexelSpace.width * static_cast<double>(rprojWidth));
	float scaley = (cheight * static_cast<double>(rcojHeight)) / (shadowViewportTexelSpace.height * static_cast<double>(rprojHeight));
	float offsetTo0x = shadowViewportTexelSpace.x * static_cast<double>(rprojWidth);
	float offsetTo0y = shadowViewportTexelSpace.y * static_cast<double>(rprojHeight);
	float offsetx = cxpos * static_cast<double>(rcojWidth);
	float offsety = cypos * static_cast<double>(rcojHeight);

	TVector4 result;
	result.Set(offsetx - static_cast<double>(scalex) * offsetTo0x, offsety - static_cast<double>(scaley) * offsetTo0y, scalex, scaley);
	return result;










}


inline void TRndShadowMapAgent::GenerateAtlasScales(TRndProjectorLight* pProjectorLight) // STUB: SHH 0x111380e0 // The color-atlas branches are recovered, but scalar and vector copies reserve different temporaries.
{
	TRndAtlas& atlasData = pProjectorLight->m_atlas;
	if (pProjectorLight->m_flags & (RND_LIGHT_FLAG_SUNLIGHT | RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT))
	{
		atlasData.m_pColorTexture = s_whiteTextureAtlas.m_pColorTexture;
		atlasData.m_colViewport = s_whiteTextureAtlas.m_colViewport;
		atlasData.m_whiteViewport = s_whiteTextureAtlas.m_whiteViewport;
	}

	const TRndTexture* pColorMap = atlasData.m_pColorTexture;
	const TRndTexture* pShadowMap = pProjectorLight->m_shadowMap.GetBuffer(RND_SHADOWMAP_STATIC);
	if (pShadowMap && pColorMap)
	{
		atlasData.m_shadowMapToColorMapFactors = GetShadowToColorAtlasScales(atlasData.m_shadowViewportTexelCorrected,
			pShadowMap, atlasData.m_colViewport, atlasData.m_pColorTexture, (pProjectorLight->m_flags & RND_LIGHT_FLAG_PERSONALIZED) != 0);
		atlasData.m_shadowMapToWhiteColorMapFactors = GetShadowToColorAtlasScales(atlasData.m_shadowViewportTexelCorrected,
			pShadowMap, atlasData.m_whiteViewport, atlasData.m_pColorTexture, (pProjectorLight->m_flags & RND_LIGHT_FLAG_PERSONALIZED) != 0);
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



void TRndShadowMapAgent::ProcessProjectorLight(TRndProjectorLight* pProjectorLight) // STUB: SHH 0x11131930 // Projector rendering still needs the portal, shadow render, and sorting passes.
{







































































































































































































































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


void TRndShadowMapAgent::GatherVisibleObjects(TRndLight* pLight, const TRndSceneLinkType) // STUB: SHH 0x11132680 // Sector and object traversal for static and dynamic light visibility is incomplete.
{





























































































































































































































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

// STUB: SHH 0x11137220 ??0TBoxFace@?BK@??CalcClippedFrustumViewport@TRndShadowMapAgent@@AAEIPAUTRndCamera@@PAUTRndProjectorLight@@ABUTBoundSphere@@AAUTRectangle@@@Z@QAE@XZ // The box-face type is scoped inside the unreconstructed viewport clipper.


// Compiler-generated in this object:
// FUNCTION: SHH 0x111365e0 ??_ETRndShadowMapAgent@@UAEPAXI@Z
// FUNCTION: SHH 0x11137040 ??_ETRndGridProj@@QAEPAXI@Z
// FUNCTION: SHH 0x11137d70 ??1TRndProjListGroup@@QAE@XZ
// FUNCTION: SHH 0x11138810 ??_G?$TArray@UTRndAtlasCache@@@@UAEPAXI@Z








// FUNCTION: SHH 0x111370d0 ?Reserve@TRndAtlasOverlay@@QAE_NIIII@Z
// STUB: SHH 0x11137290 ??KTVector4@@QBE?AU0@M@Z // The scalar TVector4 multiply needs its original helper body and a viewport-clipping use.
// STUB: SHH 0x11137390 ?AddCandidate@TRndPersonalizedProjectorGroup@@QAEXPAUTRndCamera@@PAUTRndModel@@M@Z // The sorted candidate insertion needs its personalized-projector request caller.
// FUNCTION: SHH 0x11137450 ?ScaleAtlasToViewport@TRndAtlas@@QAEXABUTRectangle@@ABU1@@Z
// FUNCTION: SHH 0x111375e0 ?SetBit@TRndSMData@@QAEXI@Z
// STUB: SHH 0x11137640 ??0TColor@@QAE@EEEE@Z // The existing color constructor needs a reconstructed atlas rendering caller to emit it in this unit.
// STUB: SHH 0x11137680 ??0TRndRectanglePrim@@QAE@XZ // The quad position and texture coordinate initialization needs the atlas rendering path.
// STUB: SHH 0x111377c0 ?Alloc@TRndAtlasOverlay@@QAE_NIIAAI0_N@Z // The directional atlas search and occupancy marking are incomplete.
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
