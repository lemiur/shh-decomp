#include "RndRenderAgent.h"
#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../material/RndMaterial.h"
#include "../material/RndTexture.h"
#include <d3d9.h>














TRndRenderAgent::TRndRenderAgent() // FUNCTION: SHH 0x11127980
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

















void TRndRenderAgent::Execute() // STUB: SHH 0x11127d30 // Renderable traversal, state changes and assertions need reconstruction.
{
}





















































































































































































// FUNCTION: SHH 0x11128380
