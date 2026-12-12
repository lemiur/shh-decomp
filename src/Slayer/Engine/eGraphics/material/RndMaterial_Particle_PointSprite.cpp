#include "RndMaterial_Particle_PointSprite.h"
#include "../../../Standard/StdMem_Track.h"
#include "../Geometry/RndVtxFormat.h"
#include "../Geometry/RndIMM.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../Scene/RndLight.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "../VisualHints/RndVisualHint_Texture.h"









TRndMaterial_Particle_PointSprite::TRndMaterial_Particle_PointSprite() // FUNCTION: SHH 0x110c6e30
{
	m_type = RND_MATERIAL_PARTICLE_POINTSPRITE;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_shaderMode = RND_PARTICLE_SHADER_NORMAL;
	TRndVtxFormat::Begin(4);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, RND_VTXATTRIBUTESIZE_D3DCOLOR);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	m_pVtxFormat = TRndVtxFormat::EndAndRegister(true, false);
	m_shadowmapCastEnable = false;




}



TRndMaterial_Particle_PointSprite::~TRndMaterial_Particle_PointSprite() // FUNCTION: SHH 0x110c6f30
{
}



void TRndMaterial_Particle_PointSprite::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c6f50
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	// NOTE: The original reads the parameter block although it never uses the result.
	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
}



void TRndMaterial_Particle_PointSprite::Enable() // STUB: SHH 0x110c6f80 // X360 _d name scaleQ1Q2 is byte-neutral. Frame 0x34 vs 0x4c: retail reserves 24 bytes for the declined SetTexture2D and SetDepthTexture inlines; every instruction matches. // /Ob1: matches with `if (samplerStage & VERTEX_TEXTURE_STAGE)` (no `!= 0`, one IL unit less) in RndDriver_DX9.hpp GetDriverTextureStageIndex, but that undoes the sampler lever (61 claims lost) // /Ob1 probe: frame 0x3c vs retail 0x4c; retail frame with a 32-store inline call first in the body (+32 IL charged before the first site)
{
	if (TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
	{
		ASSERTMSG(m_pTextures, "No Texture!");

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);

		EnableCommon(TRndDriver::GetRenderMode(), 0, 1, 211, 94);

		// Soft particles fade against the scene depth; register 108 gets the size of one depth texel in UV space.
		TRndTexture* pDepthBuffer = TRndDisplayManager::m_pDefaultDepthBuffer;
		TRndDriver::SetDepthTexture(4, pDepthBuffer, false);

		float scaleQ1Q2[4];
		scaleQ1Q2[0] = 1.0 / (static_cast<float>(pDepthBuffer->Width()) - 1.0);
		scaleQ1Q2[1] = 1.0 / (static_cast<float>(pDepthBuffer->Height()) - 1.0);
		TRndDriver::SetPixelShaderConstant(108, scaleQ1Q2, 0, 1, 1);
	}
}
















void TRndMaterial_Particle_PointSprite::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c7160
{
	AttachCommonToRenderable(pRenderable);
	if (pRenderable->GetRenderableType() == RND_RENDERABLE_IMMBATCH)
	{
		TRndImmGeometry* pImm = static_cast<TRndImmGeometry*>(pRenderable);
		pImm->SetVertexFormat(m_pVtxFormat);
	}
}





void TRndMaterial_Particle_PointSprite::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c71a0
{

}










void TRndMaterial_PSprt_SetConstant() // FUNCTION: SHH 0x110c71b0
{

}



void TRndMaterial_Particle_PointSprite::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110c71c0 // X360 _d body (names, wrappers, GetNearFarClip); /Ob1 budget: retail calls the SetVertexShaderConstant nested in the first (4x3) wrapper and expands the second, ours expands both (frame 0xa0 vs 0x90, 221 vs 210 instructions).
{
	if (TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
	{
		// An instanced batch takes its visual hints from the template it instances.
		TRndRenderableType renderableType = pRenderable->GetRenderableType();
		TRndRenderable* pParticleGeom;
		if (renderableType == RND_RENDERABLE_INSTANCEDIMMBATCH)
			pParticleGeom = static_cast<TRndInstancedImmGeometry*>(pRenderable)->m_pTemplateGeometry;
		else
			pParticleGeom = pRenderable;
		unsigned int pixLightingMode = 0;
		unsigned int vtxLightingMode = 0;
		ProcessVisualHints(pParticleGeom, pixLightingMode, vtxLightingMode);
		bool dontCare;
		if (ApplyDebugHints(pParticleGeom, dontCare))
		{
			SetShaders(pixLightingMode);
			TRndDriver::SetVertexShaderMatrix4x3(218, reinterpret_cast<const float*>(&TRndCameraState::GetShaderWorldViewMatrix()), 0, 1);
			TRndDriver::SetVertexShaderMatrix4x4(222, reinterpret_cast<const float*>(&TRndCameraState::GetShaderProjMatrix()), 0, 1);
			TRndCamera* camera = TRndCameraState::GetCurrent();
			float nearClip;
			float farClip;
			TRectangle view;
			if (camera)
			{
				camera->GetNearFarClip(nearClip, farClip);
				camera->GetViewport(view);
			}
			else
			{
				nearClip = 1.0f;
				view = TRectangle(0.0f, 0.0f, 0.0f, 0.0f);
			}


			TVector4 const_v(0.0f, 1.0f, 0.5f, nearClip);
			TRndDriver::SetVertexShaderConstant(238, &const_v.x, 0, 1, 1);
			const_v = TVector4(view.width, view.height, 0.0f, 0.0f);
			TRndDriver::SetVertexShaderConstant(239, &const_v.x, 0, 1, 1);

			CommonRender(pRenderable, 0, 4, 14, 93);
			TRndDriver::PointSpriteEnable_Set(TRUE);
			pRenderable->Render();
			TRndDriver::PointSpriteEnable_Set(FALSE);
		}
		ResetDebugHints(pRenderable);
	}
}


































































// FUNCTION: SHH 0x110c7720 ??_GTRndMaterial_Particle_PointSprite@@UAEPAXI@Z

void TRndMaterial_Particle_PointSprite::ProcessVisualHints(TRndRenderable* pRenderable, unsigned int& pixLightingMode, unsigned int& vtxLightingMode) // STUB: SHH 0x110c77e0 // The weather sampler helper and shader-constant inline frames still differ.
{
	enum { VS_WEATHER_OFFSETS = 243, VS_WEATHER_PROJECTION = 244, VS_WEATHER_DEPTH_TO_WORLD = 248, WEATHER_TEXTURE_STAGE = 0 };
	TResource<TRndTexture> pTexture = m_pTextures ? m_pTextures[0] : TResource<TRndTexture>::Null;
	TRndVisualHint* pHint = pRenderable->m_visualHints[0].GetTemporaryHintHead();
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_TEXTURE:
		{
			TRndVisualHintP_Texture* pTextureHint = static_cast<TRndVisualHintP_Texture*>(pHint);
			if (pTextureHint->m_bSetVertexSampler)
				TRndDriver::SetVertexTexture(pTextureHint->m_samplerIndex, pTextureHint->m_pTexture.GetPtr());
			else
			{
				TRndDriver::SetTexture(pTextureHint->m_samplerIndex, pTextureHint->m_pTexture.GetPtr());
				// Retail records the override even though point sprites never read it back.
				if (pTextureHint->m_samplerIndex == 0)
					pTexture = pTextureHint->m_pTexture;
			}
			break;
		}
		case RND_VISUALHINT_WEATHER_DATA:
		{
			TRndVisualHintT_WeatherData* pRainSplash = static_cast<TRndVisualHintT_WeatherData*>(pHint);
			const float* pDepthToWorldCoeffs = pRainSplash->m_depthToWorldCoefficients;
			const float* pProjToDepthCoeffs = pRainSplash->m_projToDepthCoefficients;
			float offsets[4];
			offsets[0] = pProjToDepthCoeffs[0];
			offsets[1] = pProjToDepthCoeffs[1];
			offsets[2] = pRainSplash->m_cameraHeight;
			offsets[3] = 0.0f;
			TRndDriver::SetVertexShaderConstant(VS_WEATHER_PROJECTION, reinterpret_cast<const float*>(&pRainSplash->m_pProjectorLight->GetShaderTextureMatrix()), 0, 1, 4);
			TRndDriver::SetVertexTexture(WEATHER_TEXTURE_STAGE, pRainSplash->m_pDepthTexture);

			enum { VERTEX_TEXTURE_STAGE = 0x80000000 };
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_BORDERCOLOR, 0);
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_ADDRESSU, D3DTADDRESS_BORDER);
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_ADDRESSV, D3DTADDRESS_BORDER);
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_MAGFILTER, D3DTEXF_POINT);
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_MINFILTER, D3DTEXF_POINT);
			TRndDriver::SetSamplerState(WEATHER_TEXTURE_STAGE | VERTEX_TEXTURE_STAGE, RND_SMP_MIPFILTER, D3DTEXF_NONE);
			TRndDriver::SetVertexShaderConstant(VS_WEATHER_OFFSETS, offsets, 0, 1, 1);
			TRndDriver::SetVertexShaderConstant(VS_WEATHER_DEPTH_TO_WORLD, pDepthToWorldCoeffs, 0, 1, 1);
			break;
		}
		}
		pHint = pHint->m_pNext;
	}
}


