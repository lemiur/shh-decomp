#ifndef RNDWORLDAGENT_H
#define RNDWORLDAGENT_H

#include "RndPortalAgent.h"
#include "RndReflectionAgent.h"
#include "RndRadianceAgent.h"
#include "RndShadowMapAgent.h"
#include "RndSortingAgent.h"
#include "RndProcGeometryAgent.h"
#include "RndProcTextureAgent.h"
#include "RndRenderAgent.h"
#include "RndDecalAgent.h"
#include "RndRainSplashAgent.h"
#include "RndVolumetricAgent.h"
#include "RndWeatherAgent.h"
#include "RndMotionBlurAgent.h"

struct TRndCamera;
struct TRndCameraCache;
struct TRndSceneLinkManager;
struct TRndWorldAgent : public TRndAgent
{
private:
	TRndPortalAgent m_portalAgent;
	TRndReflectionAgent m_reflectionAgent;
	TRndRadianceAgent m_radianceAgent;
	TRndShadowMapAgent m_shadowMapAgent;
	TRndSortingAgent m_sortingAgent;
	TRndProcGeometryAgent m_procGeometryAgent;
	TRndDynamicTextureAgent m_procTextureAgent;
	TRndRenderAgent m_renderAgent;
	TRndDecalAgent m_decalAgent;
	TRndRainSplashAgent m_rainSplashAgent;
	TRndVolumetricAgent m_volumetricAgent;
	TRndWeatherAgent m_weatherAgent;
	TRndMotionBlurAgent m_motionBlurAgent; // check alignment (holds TRndMotionBlurAgent::CameraInfo)
	void PrepareForLightFrustumConditionalRendering(TRndCamera* pCamera, TRndCameraCache* pCache, TRndSceneLinkManager& lightLinks);
	void ExecuteZPrePassAndLightFrustumConditionalRendering(TRndCameraCache* pCameraCacheRunner);
public:
	TRndWorldAgent();
	virtual ~TRndWorldAgent();
	virtual void Execute();
	TRndMotionBlurAgent* GetMotionBlurAgent() { return &m_motionBlurAgent; }
};

#endif
