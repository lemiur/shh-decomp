#include "RndRenderAgent.h"
#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../material/RndMaterial.h"
#include "../material/RndTexture.h"
#include "../system/RndDisplayManager.h"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "RndCamera.hpp"
#include "RndScene.h"
#include <d3d9.h>

static const char* s_renderPassNames[RND_NUM_RENDERAGENTLISTS] =
{
	"Render_GPU_ZPP_Opaque",
	"Render_GPU_ZPP_Transparent",
	"Render_GPU_Conditional",
	"Render_GPU_Opaque",
	"Render_GPU_Skybox_Opaque",
	"Render_GPU_Skybox_Transparent",
	"Render_GPU_Transparent",
	"Render_GPU_ZPP_Fading",
	"Render_GPU_Fading",
	0,
	0
};TRndRenderAgent::TRndRenderAgent() // FUNCTION: SHH 0x11127980
{
	InitLists(RND_NUM_RENDERAGENTLISTS, 0, 1);
	m_bRenderDataExists = false;
	m_cameraDepthMin = 0.0f;
	m_cameraDepthMax = 1.0f;
	m_pSavedRenderTarget = 0;
	for (unsigned int i = 0; i < RND_NUM_RENDERAGENTLISTS; ++i)
	{
		m_renderHint[i].m_mode = RND_MODE_NORMAL;
		m_renderHint[i].m_bSkyBoxFudge = false;
	}
}





TRndRenderAgent::~TRndRenderAgent() // FUNCTION: SHH 0x11127a50
{
}



void TRndRenderAgent::SetRenderableInputList(const unsigned int idx, TRndSceneList* pList, const TRndMode mode, const bool bSkyBoxFudge) // FUNCTION: SHH 0x11127a70
{
	SetInputList(static_cast<unsigned short>(idx), pList);
	m_renderHint[idx].m_mode = mode;
	m_renderHint[idx].m_bSkyBoxFudge = bSkyBoxFudge;
}




void TRndRenderAgent::PushRenderingMode(const TRenderHint& listRenderHint, unsigned int zprePassValidityFlag) // STUB: SHH 0x11127ab0 // The PC inline render target getter and render mode setter are unavailable in RndDriver_DX9.h.
{
	unsigned int depthCompare = D3DCMP_NEVER;
	unsigned int colorWrite = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
		D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA;

	if (listRenderHint.m_mode == RND_MODE_ZPREPASS || listRenderHint.m_mode == RND_MODE_ZPREPASS_ALPHA)
	{
		if (zprePassValidityFlag)
		{
			const TRndTexture* pColor = TRndCameraState::GetRenderTarget(0);
			if (pColor)
			{
				TRndTexture* pDepth = pColor->GetSharedDepthTexture();
				if (pDepth && (pDepth->GetUsageFlags() & RND_TEXTUREUSAGE_TEXTURE))
				{
					TRndCameraState::SetRenderTarget(TRndFrameBuffer(pDepth, true), false);
					TRndCameraState::SetViewport(m_cameraViewport, false, 0.0f, 1.0f);
					m_pSavedRenderTarget = const_cast<TRndTexture*>(pColor);
				}
			}
			colorWrite = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
				D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA;
		}
		else
			colorWrite = 0;
	}
	TRndDriver::StencilTestEnable_Set((m_executionHintFlags & RND_EXEC_FADING) != 0);
	TRndDriver::BlendEnable_Set(false);
	TRndDriver::AlphaTestEnable_Set(false);
	TRndDriver::ColorWrite_Set(0, colorWrite);
	TRndDriver::DepthTest_Set(true, depthCompare);

	float minz = m_cameraDepthMin;
	float maxz = m_cameraDepthMax;
	if (listRenderHint.m_bSkyBoxFudge)
	{
		minz = m_cameraDepthMax;
		maxz = 1.0f;
	}
	TRndCameraState::SetDepthMinMax(minz, maxz);
	TRndMaterial::InvalidateLights();
}









































































void TRndRenderAgent::PopRenderingMode(const TRenderHint& listRenderHint, unsigned int zprePassValidityFlag) // STUB: SHH 0x11127c80 // Render-state and viewport helper expansions need recovery.
{
	if (m_pSavedRenderTarget)
	{
		TRndFrameBuffer savedRenderTarget(m_pSavedRenderTarget, true);
		TRndCameraState::SetRenderTarget(savedRenderTarget, false);
		TRndCameraState::SetViewport(m_cameraViewport, false, m_cameraDepthMin, m_cameraDepthMax);
		m_pSavedRenderTarget = 0;
	}
	TRndMaterial::InvalidateLights();
}

















void TRndRenderAgent::Execute() // STUB: SHH 0x11127d30 // Body matches retail instructions (1104/1104), but retail reserves 0x20 more frame bytes.
{
	if (!(m_executionHintFlags & RND_EXEC_ZPREPASS))
		TRndCameraState::GetCurrent()->ActivateVisualFX(RND_CAMFXPASS_PRE);

	bool bAllowAntialiasing = (m_executionHintFlags & 0x10) != 0;
	const bool bAllowConditionalRendering = (m_executionHintFlags & 0x20) != 0 ? true : false;
	bool bAnythingToRender = false;

	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		TRndSceneList* pList = m_pInputLists[index];
		if (pList && pList->m_renderableList.GetHead())
		{
			bAnythingToRender = true;
			break;
		}
	}

	if (!bAnythingToRender)
	{
		bAllowAntialiasing = false;
		bAnythingToRender = (m_executionHintFlags & 0x40) != 0;
	}

	if (bAnythingToRender)
	{
		TRndCameraState::BeginContext(m_clearFlags, bAllowAntialiasing);
		m_cameraViewport = TRndCameraState::GetViewport();
		TRndCameraState::GetDepthMinMax(m_cameraDepthMin, m_cameraDepthMax);

		for (unsigned int index = 0; index < m_numInputLists; ++index)
		{
			TRndSceneList* pList = m_pInputLists[index];
			if (pList)
			{
				TRndSceneLink* runner = pList->m_renderableList.GetHead();
				if (runner)
				{
					unsigned int zprePassValidityFlag;
					if (index == RND_RENDERAGENTLIST_FADING_OPAQUE_ZPREPASS || index == RND_RENDERAGENTLIST_FADING_TRANSPARENT_ZPREPASS)
						zprePassValidityFlag = 0;
					else
						zprePassValidityFlag = 0x20000000;

					PushRenderingMode(m_renderHint[index], zprePassValidityFlag);

					TRndMode renderMode = m_renderHint[index].m_mode;
					if (renderMode < 5 || renderMode >= 9)
						TRndProfile::BeginGPUSample(s_renderPassNames[index]);

					TRndMaterial* material = 0;
					bool zprepass = (renderMode == RND_MODE_ZPREPASS || renderMode == RND_MODE_ZPREPASS_ALPHA);

					while (runner)
					{
						TRndSceneLink* pNext = runner->m_pNext;
						switch (runner->m_type)
						{
						case RND_SCENELINK_LIGHT_BATCH:
							if (TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
								TRndMaterial::SetLights(static_cast<TRndLightBatch*>(runner->m_pData));
							break;
						case RND_SCENELINK_MATERIAL:
							material = static_cast<TRndMaterial*>(runner->m_pData);
							if (zprepass)
							{
								if (material->m_alphaTestMode != RND_ALPHATEST_NONE)
									TRndDriver::SetRenderMode(RND_MODE_ZPREPASS_ALPHA);
								else
									TRndDriver::SetRenderMode(renderMode);
							}
							material->Enable();
							break;
						case RND_SCENELINK_RENDERABLE:
							{
								TRndRenderable* pRenderable = static_cast<TRndRenderable*>(runner->m_pData);
								if (!zprepass || !(pRenderable->m_stateFlags[0].m_sumFlags & zprePassValidityFlag))
								{
									pRenderable->PrepareRender();
									material->Render(pRenderable);
								}
							}
							break;
						case RND_SCENELINK_CONDITIONAL_NODE:
							if (bAllowConditionalRendering)
								TRndDisplayManager::EnableConditionalNode(static_cast<TRndConditionalNode*>(runner->m_pData));
							break;
						default:
							Abort("Unknown renderable, probably corruption!");
							break;
						}
						runner = pNext;
					}

					if (renderMode < 5 || renderMode >= 9)
						TRndProfile::EndGPUSample();

					PopRenderingMode(m_renderHint[index], zprePassValidityFlag);
				}
			}
		}

		TRndCameraState::SetDepthMinMax(m_cameraDepthMin, m_cameraDepthMax);
		TRndCameraState::EndContext();
	}

	if (!(m_executionHintFlags & RND_EXEC_COLOR))
		TRndCameraState::GetCurrent()->ActivateVisualFX(RND_CAMFXPASS_POST);

	m_executionHintFlags = 0;
	m_bRenderDataExists = bAnythingToRender;

	for (unsigned int index = 0; index < m_numInputLists; ++index)
	{
		m_pInputLists[index] = 0;
		m_renderHint[index].m_mode = RND_MODE_NORMAL;
		m_renderHint[index].m_bSkyBoxFudge = false;
	}
}





















































































































































































// FUNCTION: SHH 0x11128380
