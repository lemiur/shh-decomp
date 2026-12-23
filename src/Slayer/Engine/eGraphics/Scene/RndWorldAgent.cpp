#include "RenderAPI.h"
#include "RndWorldAgent.h"
// path: Slayer\Engine\eGraphics\scene\RndWorldAgent.cpp
#include "rndWorld.h"
#include "../system/RndCameraState.h"
#include "../Components/rndWeatherParticleFog.h"
#include "../../../Standard/StdTimer.h"
TRndWorldAgent::TRndWorldAgent() // FUNCTION: SHH 0x11142380
{
	InitLists(1, 0, 1);
	m_shadowMapAgent.SetProceduralGeometryAgent(&m_procGeometryAgent);
}




// Nothing to release beyond the agents it contains.
TRndWorldAgent::~TRndWorldAgent() // FUNCTION: SHH 0x111424e0
{
}



// Does nothing: there are no occlusion queries for light frustums.
void TRndWorldAgent::PrepareForLightFrustumConditionalRendering(TRndCamera* pCamera, TRndCameraCache* pCache, TRndSceneLinkManager& lightLinks) // FUNCTION: SHH 0x11142610
{
}

































































// Does nothing: Execute() draws the depth pre-pass itself.
void TRndWorldAgent::ExecuteZPrePassAndLightFrustumConditionalRendering(TRndCameraCache* pCameraCacheRunner) // FUNCTION: SHH 0x11142620
{
}










































#include "RndReflectionPlane.h"
#include "Scene/RndCamera.hpp"
#include "../ViewportFX/RndVFXManager.h"
// Draws the world for every camera and its reflections: visibility, shadows, objects, fog and effects.
void TRndWorldAgent::Execute() // FUNCTION: SHH 0x11142630 // MATCH-PENDING: R17, constant-false debug condition (X360 tests TRndPortalAgent::s_debugEnabledConditionalCull; PC compiled it out) and a zero sorting flag (X360 0x20); owner ruling pending
{
	TRndSceneLink* camera = m_pInputLists[0]->m_cameraList.GetHead();

	if (!camera)
		return;

	TRndWorld* pWorld = TRndWorld::GetWorld().GetPtr();
	if (pWorld)
		pWorld->PrepareForRendering();


	m_portalAgent.SetInputList(0, m_pInputLists[0]);
	m_portalAgent.PreCacheStatic();

	m_decalAgent.SetInputList(0, m_pInputLists[0]);
	m_decalAgent.Execute();


	m_portalAgent.PreCacheDynamic();






	TRndReflectionPlaneSectorInfo* pReflectionPlaneSectorInfo = 0;
	TRndCameraCache* pCameraCache = 0;
	TRndCameraCache** ppCameraCache = &pCameraCache;
	TRndSceneList lightList;
	TRndSMData eyeCameraFlags(0);


	while (camera)
	{
		TRndCamera* pCamera = static_cast<TRndCamera*>(camera->m_pData);


		TRndCameraState::PushCurrent(pCamera);

		{
			eyeCameraFlags.SetBit(pCamera->GetID());

			TTimerManager::PushTimer(__FILE__, __LINE__, "PortalAgent_World");

			m_portalAgent.Execute();
			TTimerManager::PopTimer(__FILE__, __LINE__);


			TRndCameraCache* pCache = static_cast<TRndCameraCache*>(TRndStackPool::Alloc(sizeof(TRndCameraCache), RND_MEM_ALIGN_4));

			pCache->m_pCamera = pCamera;
			pCache->m_pDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
			pCache->m_pStatic = *m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0);
			pCache->m_pSkybox = *m_portalAgent.GetOutputList(RND_PORTALLIST_SKYBOX, 0);
			pCache->m_pVolumetric = *m_portalAgent.GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0);
			pCache->m_pStaticAndDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_ALL, 0);
			pCache->m_pMotionBlur = *m_portalAgent.GetOutputList(RND_PORTALLIST_MOTIONBLUR, 0);
			pCache->m_pNext = 0;
			pCache->m_complete = true;


			m_procGeometryAgent.AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));


			lightList.m_lightList.AppendList(m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_lightList);





			*ppCameraCache = pCache;
			ppCameraCache = &pCache->m_pNext;
		}
		TRndCameraState::PopCurrent();

		camera = camera->m_pNext;
	}


	pCameraCache = m_reflectionAgent.InsertReflectionCameras(pCameraCache, &pReflectionPlaneSectorInfo);






	TRndSMData reflectionCameraFlags(0);
	unsigned int currentReflectionPlaneID = 0;
	TRndCameraCache* pCameraCacheRunner = pCameraCache;
	while (pCameraCacheRunner)
	{

		if (!pCameraCacheRunner->m_complete)
		{
			TRndCamera* pCamera = pCameraCacheRunner->m_pCamera;


			TRndCameraState::PushCurrent(pCamera);


			reflectionCameraFlags.SetBit(pCamera->GetID());






			m_portalAgent.SetCameraOverride(&pReflectionPlaneSectorInfo[currentReflectionPlaneID].m_pReflectionPlane->m_pParentSector, 1, &pReflectionPlaneSectorInfo[currentReflectionPlaneID].m_convexHull);
			currentReflectionPlaneID++;


			TTimerManager::PushTimer(__FILE__, __LINE__, "PortalAgent_World");
			m_portalAgent.Execute();
			TTimerManager::PopTimer(__FILE__, __LINE__);

			pCameraCacheRunner->m_pDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0);
			pCameraCacheRunner->m_pStatic = *m_portalAgent.GetOutputList(RND_PORTALLIST_STATIC, 0);
			pCameraCacheRunner->m_pSkybox = *m_portalAgent.GetOutputList(RND_PORTALLIST_SKYBOX, 0);
			pCameraCacheRunner->m_pVolumetric = *m_portalAgent.GetOutputList(RND_PORTALLIST_VOLUMETRIC, 0);
			pCameraCacheRunner->m_pStaticAndDynamic = *m_portalAgent.GetOutputList(RND_PORTALLIST_ALL, 0);
			pCameraCacheRunner->m_complete = true;


			m_procGeometryAgent.AddList(m_portalAgent.GetOutputList(RND_PORTALLIST_PROCGEOMETRY, 0));


			lightList.m_lightList.AppendList(m_portalAgent.GetOutputList(RND_PORTALLIST_DYNAMIC, 0)->m_lightList);

			TRndCameraState::PopCurrent();
		}

		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}






	TTimerManager::PushTimer(__FILE__, __LINE__, "ShadowMapAgent_SceneManagement");
	m_shadowMapAgent.SetInputList(0, m_pInputLists[0]);
	m_shadowMapAgent.SetInputList(1, &lightList);
	m_shadowMapAgent.SetCameraFlags(eyeCameraFlags, reflectionCameraFlags);
	m_shadowMapAgent.ExecuteSceneManagement();
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "ProcGeometryAgent");

	m_procGeometryAgent.Execute();
	TTimerManager::PopTimer(__FILE__, __LINE__);













	TTimerManager::PushTimer(__FILE__, __LINE__, "ShadowMapAgent_Execute");

	m_shadowMapAgent.Execute();

	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "RadianceAgent");

	m_radianceAgent.SetInputList(0, m_pInputLists[0]);
	m_radianceAgent.SetInputList(1, m_portalAgent.GetOutputList(RND_PORTALLIST_ALLDYNAMIC, 0));
	m_radianceAgent.Execute();
	TTimerManager::PopTimer(__FILE__, __LINE__);


	pCameraCacheRunner = pCameraCache;
	while (pCameraCacheRunner)
	{
		TRndCamera* pCamera = pCameraCacheRunner->m_pCamera;


		TRndCameraState::PushCurrent(pCamera);



		TTimerManager::PushTimer(__FILE__, __LINE__, "RainSplashAgent");
		m_rainSplashAgent.SetInputList(0, m_pInputLists[0]);
		m_rainSplashAgent.Execute();
		TTimerManager::PopTimer(__FILE__, __LINE__);


		TTimerManager::PushTimer(__FILE__, __LINE__, "SortingAgent_World");


		unsigned int sortingHints = 0x23000b;





		sortingHints |= 0x100000;

		if (!pCamera->IsReflection())
			sortingHints |= 0; // X360 ORs 0x20 here; the PC flag is zero (R36)

		m_sortingAgent.SetExecutionHints(sortingHints);

		if (false && TRndPortalAgent::s_debugEnabledConditionalCull)
		{

			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, &pCameraCacheRunner->m_pStatic);
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL1, &pCameraCacheRunner->m_pDynamic);
		}
		else
			m_sortingAgent.SetInputList(RND_SORTINPUTLIST_NORMAL0, &pCameraCacheRunner->m_pStaticAndDynamic);

		m_sortingAgent.SetInputList(RND_SORTINPUTLIST_SKYBOX, &pCameraCacheRunner->m_pSkybox);
		m_sortingAgent.Execute();

		TTimerManager::PopTimer(__FILE__, __LINE__);



		TTimerManager::PushTimer(__FILE__, __LINE__, "ProcTextureAgent_World");
		m_procTextureAgent.SetInputList(0, &pCameraCacheRunner->m_pStaticAndDynamic);
		m_procTextureAgent.Execute();
		TTimerManager::PopTimer(__FILE__, __LINE__);



		unsigned int renderingFlags = RND_EXEC_COLOR;






		if (!TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEZPREPASS))

			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_ZPREPASS_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_CONCATENATED_ZPREPASS, 0), RND_MODE_ZPREPASS, false);












		if (!pCamera->IsReflection() && !TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_DISABLEZPREPASS))
		{
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_CONDITIONALS, m_sortingAgent.GetOutputList(RND_SORTLIST_CONDITIONALPASS, 0), RND_MODE_CONDITIONALPASS, false);

			renderingFlags |= 0x30;
		}


		TTimerManager::PushTimer(__FILE__, __LINE__, "RenderAgent_World");



		m_renderAgent.SetExecutionHints(renderingFlags | 0x40);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_OPAQUES, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 0), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_SKYBOXOPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_SKYBOX_OPAQUE, 0), RND_MODE_NORMAL, true);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_SKYBOXTRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_SKYBOX_TRANSLUCENT, 0), RND_MODE_NORMAL, true);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 0), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();




		renderingFlags = (renderingFlags & ~0x10) | 1;


		m_renderAgent.SetExecutionHints(renderingFlags);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 1), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();




		m_renderAgent.SetExecutionHints(renderingFlags);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 2), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 2), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_OPAQUE, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_OPAQUE, 2), RND_MODE_NORMAL, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT_ZPREPASS, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 2), RND_MODE_ZPREPASS, false);
		m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_FADING_TRANSPARENT, m_sortingAgent.GetOutputList(RND_SORTLIST_FADING_TRANSPARENT, 2), RND_MODE_NORMAL, false);
		m_renderAgent.Execute();

		TTimerManager::PopTimer(__FILE__, __LINE__);


		m_motionBlurAgent.ReadCameraData();



		TRndCameraState::GetDepthCoefficients(TRndVFX::s_currentDepthCoeffs[0], TRndVFX::s_currentDepthCoeffs[1], TRndVFX::s_currentDepthCoeffs[2], TRndVFX::s_currentDepthCoeffs[3]);



		m_volumetricAgent.SetInputList(0, &pCameraCacheRunner->m_pVolumetric);
		m_volumetricAgent.Execute();




		m_motionBlurAgent.SetInputList(0, &pCameraCacheRunner->m_pMotionBlur);
		m_motionBlurAgent.Execute();




		TTimerManager::PushTimer(__FILE__, __LINE__, "ReflectionAgent_World");

		m_reflectionAgent.Execute();

		TTimerManager::PopTimer(__FILE__, __LINE__);

		if (!pCamera->IsReflection())
		{

			TRndDisplayManager::RenderBlurredBackBufferBands();



			m_weatherAgent.SetInputList(0, m_pInputLists[0]);
			m_weatherAgent.Execute();



			TRndWeatherParticleFog::DoAllRendering(pCamera);



			m_renderAgent.SetExecutionHints(1);
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_OPAQUES, m_sortingAgent.GetOutputList(RND_SORTLIST_OPAQUE, 3), RND_MODE_NORMAL, false);
			m_renderAgent.SetRenderableInputList(RND_RENDERAGENTLIST_TRANSPARENTS, m_sortingAgent.GetOutputList(RND_SORTLIST_TRANSLUCENT, 3), RND_MODE_NORMAL, false);
			m_renderAgent.Execute();
		}


		TRndCameraState::PopCurrent();

		pCameraCacheRunner = pCameraCacheRunner->m_pNext;
	}


	m_reflectionAgent.CleanupData(pCameraCache, &pReflectionPlaneSectorInfo);


	CleanTemporaryRenderableFlags();
}
// FUNCTION: SHH 0x11143a70
