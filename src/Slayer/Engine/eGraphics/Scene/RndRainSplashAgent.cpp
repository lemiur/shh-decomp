#include "RenderAPI.h"
#include "RndRainSplashAgent.h"
#include "../material/RndDynamicTexture.h"
#include "../../../Standard/StdMem_Track.h"
#include "Scene/RndLight.hpp"
#include "Geometry/RndImm.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "System/RndCameraState.hpp"
static unsigned int s_ReferenceCount; // GLOBAL: SHH 0x11e56154
static TRndTexture* s_pSharedDepthBuffer = 0; // GLOBAL: SHH 0x11e56158
static TRndTexture* s_pRenderTarget = 0; // GLOBAL: SHH 0x11e5615c
static TRndProjectorLight* s_pGridProjector = 0; // GLOBAL: SHH 0x11e56160















// Creates the 512x512 colour and depth textures for the view from above that shows where rain can land.
void TRndRainSplashAgent::PreAllocateTextures() // FUNCTION: SHH 0x11123e20
{
	const unsigned int width = 512;
	const unsigned int height = 512;

	s_pSharedDepthBuffer = new TRndTexture;
	s_pSharedDepthBuffer->Allocate("WeatherDepth", width, height, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_D24S8, RND_TEXTUREUSAGE_DEPTHBUFFER, 1);

	s_pRenderTarget = new TRndTexture;
	s_pRenderTarget->Allocate("WeatherColor", width, height, 0, ST_TEXTUREDIMENSION_2D,
		RND_PIXELFORMAT_32BIT_FLOAT, RND_TEXTUREUSAGE_TEXTURE | RND_TEXTUREUSAGE_RENDERTARGET, 1);

	s_pRenderTarget->BindDepth(s_pSharedDepthBuffer);
}









// Reserves one input list. The first agent also creates the shared light that looks straight down on the rain
// area (1024 units wide, without perspective) and renders into the weather texture.
TRndRainSplashAgent::TRndRainSplashAgent() // FUNCTION: SHH 0x11123f50
{
	InitLists(1, 0, 1);

	if (s_ReferenceCount == 0)
	{
		s_pGridProjector = new TRndProjectorLight(false);
		s_pGridProjector->SetFOV(1024.0f);
		s_pGridProjector->SetAspectRatio(1.0f);
		s_pGridProjector->SetLightType(RND_LIGHT_PARALLEL);
		s_pGridProjector->SetNearClip(1.0f);
		s_pGridProjector->SetFarClip(5000.0f);
		s_pGridProjector->m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
		s_pGridProjector->SetRenderTarget(s_pRenderTarget);
		enum { WEATHER_CLEAR_FLAGS = 0x31 }; // Name inferred from the weather depth pass.
		s_pGridProjector->SetClearFunction(WEATHER_CLEAR_FLAGS, TColor(255, 255, 255, 255), 1.0f, 0);
		s_pGridProjector->SetTextureViewport(TRectangle(0.0f, 0.0f, 1.0f, 1.0f));

	}

	++s_ReferenceCount;
}

// The last agent frees the shared weather textures and the downward-looking light.
TRndRainSplashAgent::~TRndRainSplashAgent() // FUNCTION: SHH 0x111241a0
{
	if (--s_ReferenceCount == 0)
	{
		if (s_pSharedDepthBuffer)
		{
			delete s_pSharedDepthBuffer;
			s_pSharedDepthBuffer = 0;
		}
		if (s_pRenderTarget)
		{
			delete s_pRenderTarget;
			s_pRenderTarget = 0;
		}
		delete s_pGridProjector;
		s_pGridProjector = 0;
	}
}























// Does nothing and always returns true.
bool TRndRainSplashAgent::SetupRainSplashDepthTexture(TRndSceneList* pSceneList) // FUNCTION: SHH 0x11124310
{
	return true;
}



// Renders the depth of the scene from above the weather area and hands it to all rain, snow and splash effects
// in the list. The shaders use it to hide rain and snow under cover and to place splashes on the topmost
// surface. If the first effect can't be blocked by scenery, the depth texture is not drawn. All effects share
// the grid centre of the first one.
void TRndRainSplashAgent::Execute() // FUNCTION: SHH 0x11124320
{
	static TRndVisualHintT_WeatherData* s_pCeilingHint[8];
	unsigned int numHints = 0;

	if (m_pInputLists[0])
	{
		TRndSceneLink* runner = m_pInputLists[0]->m_renderableList.GetHead();
		while (runner)
		{
			TRndRenderable* pRenderable = (TRndRenderable*)runner->m_pData;
			TRndRenderableType renderableType = pRenderable->GetRenderableType();
			if (renderableType == RND_RENDERABLE_IMMBATCH || renderableType == RND_RENDERABLE_INSTANCEDIMMBATCH)
			{
				TRndRenderable* pTemplateRenderable = pRenderable;
				if (renderableType == RND_RENDERABLE_INSTANCEDIMMBATCH)
					pTemplateRenderable = ((TRndInstancedImmGeometry*)pRenderable)->m_pTemplateGeometry;
				TRndVisualHint* pHint = pTemplateRenderable->m_visualHints[0].GetFirstHintOfType(RND_VISUALHINT_WEATHER_DATA, RND_VISUALHINTLIFE_TEMPORARY);
				if (pHint)
				{
					TRndVisualHintT_WeatherData* pSplashHint = (TRndVisualHintT_WeatherData*)pHint;
					unsigned int i;
					for (i = 0; i < numHints; ++i)
					{
						if (s_pCeilingHint[i] == pSplashHint)
							break;
					}
					if (i == numHints)
					{
						s_pCeilingHint[i] = pSplashHint;
						++numHints;
					}
				}
			}
			runner = runner->m_pNext;
		}
	}
	else
	{
		return;
	}

	if (numHints == 0)
		return;

	TVector cameraPosition;
	cameraPosition.x = s_pCeilingHint[0]->GetGridCenter().x;
	cameraPosition.y = TRndPortalAgent::GetAllSectorsTop().y;
	cameraPosition.z = s_pCeilingHint[0]->GetGridCenter().z;

	TVector lookAtVector;
	lookAtVector.x = s_pCeilingHint[0]->GetGridCenter().x;
	lookAtVector.y = TRndPortalAgent::GetAllSectorsBottom().y;
	lookAtVector.z = s_pCeilingHint[0]->GetGridCenter().z;

	s_pGridProjector->SetLookAtMatrix(cameraPosition, lookAtVector);
	TRndCameraState::PushCurrent(s_pGridProjector);
	s_pGridProjector->GetRenderTarget()->SetDiscardFlag();

	if (s_pCeilingHint[0]->IsBlockable())
	{
		m_portalAgent.SetInputList(0, m_pInputLists[0]);
		m_portalAgent.SetExecutionHints(0x78);
		m_portalAgent.Execute();

		unsigned int sortingAgentDiscardFlags = 0x10c740;
		unsigned int blockerFlags = s_pCeilingHint[0]->GetBlockableFlags();
		if (!(blockerFlags & 1))
			sortingAgentDiscardFlags |= 0x800;
		if (!(blockerFlags & 2))
			sortingAgentDiscardFlags |= 0x1000;
		if (!(blockerFlags & 4))
			sortingAgentDiscardFlags |= 0x2000;
		if (!(blockerFlags & 1))
			sortingAgentDiscardFlags |= 0x800;

		m_sortingAgent.SetExecutionHints(sortingAgentDiscardFlags | 0x8 | 0x80000 | 0x10000);
		m_sortingAgent.SetInputList(0, m_portalAgent.GetOutputList(1, 0));
		m_sortingAgent.SetInputList(1, m_portalAgent.GetOutputList(2, 0));
		m_sortingAgent.Execute();

		m_renderAgent.SetExecutionHints(3);
		m_renderAgent.SetRenderableInputList(0, m_sortingAgent.GetOutputList(7, 0), (TRndMode)4, false);
		m_renderAgent.SetRenderableInputList(1, m_sortingAgent.GetOutputList(1, 0), (TRndMode)4, false);
		m_renderAgent.Execute();
	}
	else
	{
		TRndCameraState::BeginContext(0, false);
		TRndCameraState::EndContext();
	}

	float depthToWorldCoefficients[4];
	float projToDepthCoefficients[4];
	TRndCameraState::GetDepthCoefficients(depthToWorldCoefficients[0], depthToWorldCoefficients[1], depthToWorldCoefficients[2], depthToWorldCoefficients[3]);
	TRndCameraState::GetDepthCoefficientsForDepthTextureRendering(projToDepthCoefficients[0], projToDepthCoefficients[1], projToDepthCoefficients[2], projToDepthCoefficients[3]);

	for (unsigned int i = 0; i < numHints; ++i)
	{
		s_pCeilingHint[i]->SetCameraHeight(cameraPosition.y);
		s_pCeilingHint[i]->SetProjectorLight(s_pGridProjector);
		s_pCeilingHint[i]->SetDepthTexture(s_pRenderTarget);
		s_pCeilingHint[i]->SetDepthToWorldCoefficients(depthToWorldCoefficients);
		s_pCeilingHint[i]->SetProjToDepthCoefficients(projToDepthCoefficients);
	}

	TRndCameraState::PopCurrent();
	TRndFrameBuffer fb(0, true);
	TRndCameraState::SetRenderTarget(fb, true);
}
















































































































































// FUNCTION: SHH 0x11124c30
