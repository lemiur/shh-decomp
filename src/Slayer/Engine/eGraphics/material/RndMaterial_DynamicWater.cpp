#include "RenderAPI.h"
#include "RndMaterial_DynamicWater.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndTexture.h"
#include "RndMaterial.hpp"
#include "Scene/RndCamera.hpp"
#include "../Scene/RndReflectionPlane.h"
#include "../system/RndDriver.hpp"
const int TRndMaterial_DynamicWater::DampeningTextureSlotIndex = 3; // GLOBAL: SHH 0x1175cd28
const int TRndMaterial_DynamicWater::SimulationPixelTextureSlotIndex = 7; // GLOBAL: SHH 0x1175cd2c
const int TRndMaterial_DynamicWater::SimulationVertexTextureSlotIndex = 0; // GLOBAL: SHH 0x1175cd30
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "System/RndDisplayManager.h"
#include "System/RndCameraState.hpp"























// Starts with default wave, ripple, foam and reflection settings, casts no shadows, and loads the textures that
// stand in for a missing water simulation or planar reflection. m_UsePlanarReflection is left unset until a
// file of class version 4 or newer is loaded.
TRndMaterial_DynamicWater::TRndMaterial_DynamicWater() : // FUNCTION: SHH 0x11095c50
	m_diffuseMultiplier(TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f)),
	m_specularMultiplier(TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f)),
	m_normalMapScale(1.0f),
	m_parallaxScale(0.0f),
	m_specularPower(1.0f),
	m_vertexDisplacement(0.5f),
	m_vertexDisplacementScale(10.0f),
	m_refractionDisplacement(0.7f),
	m_FoamColor(TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f)),
	m_FoamMagnitude(1.0f),
	m_ContrastPower(2.0f),
	m_ContrastScale(1.0f),
	m_ReflectionFresnelPower(2.0f),
	m_PlanarReflectionBlurPower(3.0f),
	m_PlanarReflectionBlurScale(3.0f),
	m_PlanarReflectionDisplacementScale(0.1f)
{
	m_type = RND_MATERIAL_DYNAMICWATER;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);

	m_FoamScrollSpeed[0] = 0.05f;
	m_FoamScrollSpeed[1] = 0.05f;
	m_NormalScrollSpeed[0] = 0.02f;
	m_NormalScrollSpeed[1] = 0.02f;
	m_Normal2ScrollSpeed[0] = 0.02f;
	m_Normal2ScrollSpeed[1] = 0.02f;
	m_FoamScale[0] = 25.0f;
	m_FoamScale[1] = 25.0f;
	m_NormalScale[0] = 10.0f;
	m_NormalScale[1] = 10.0f;
	m_Normal2Scale[0] = 10.0f;
	m_Normal2Scale[1] = 10.0f;
	m_NormalAttenuationMinMax[0] = 0.0f;
	m_NormalAttenuationMinMax[1] = 0.1f;
	m_FoamAttenuationMinMax[0] = 0.0f;
	m_FoamAttenuationMinMax[1] = 0.3f;
	m_NormalDisplacement = 0.1f;
	m_FoamDisplacement = 0.5f;

	m_DefaultSimTexture = TRndTexture::CreateFromAsset("waterdebug");
	m_DefaultReflectionTexture = TRndTexture::CreateFromAsset("black");
	m_shadowmapCastEnable = false;
}
// Leaves the two default textures from the constructor locked; the base class releases the material's own.
TRndMaterial_DynamicWater::~TRndMaterial_DynamicWater() // FUNCTION: SHH 0x11096100
{
}
// Loads the "M_DYNWATER" shader variants on the first call; later calls only add a reference.
void TRndMaterial_DynamicWater::LoadShaders() // FUNCTION: SHH 0x11096120
{
	LoadMaterialShaders("M_DYNWATER");
}
// Drops one reference to the water shaders and releases them with the last one.
void TRndMaterial_DynamicWater::UnloadShaders() // FUNCTION: SHH 0x11096cd0
{
	UnloadMaterialShaders();
}



// Loads the water settings: colors, refraction, foam, scrolling ripples, contrast and reflection. Files older
// than class version 4 keep the defaults, and version 5 added the second ripple map. Shadow casting is always
// switched off, whatever the file says.
void TRndMaterial_DynamicWater::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11096ed0
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const char* pData = static_cast<const char*>(pParameterBlock);

	if (m_classVersion >= 4)
	{
		m_diffuseMultiplier = TRndColorConvert(reinterpret_cast<const float*>(pData));
		pData += sizeof(TRndColor);
		m_specularMultiplier = TRndColorConvert(reinterpret_cast<const float*>(pData));
		pData += sizeof(TRndColor);
		m_specularPower = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_refractionDisplacement = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamColor = TRndColorConvert(reinterpret_cast<const float*>(pData));
		pData += sizeof(TRndColor);
		m_FoamAttenuationMinMax[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamAttenuationMinMax[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamDisplacement = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamScale[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamScale[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamScrollSpeed[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_FoamScrollSpeed[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_normalMapScale = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalAttenuationMinMax[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalAttenuationMinMax[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalDisplacement = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalScale[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalScale[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalScrollSpeed[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_NormalScrollSpeed[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_ContrastPower = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_ContrastScale = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_ReflectionFresnelPower = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_PlanarReflectionBlurPower = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_PlanarReflectionBlurScale = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_PlanarReflectionDisplacementScale = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		if (m_classVersion < 5)
		{
			m_UsePlanarReflection = *reinterpret_cast<const bool*>(pData);
			pData += sizeof(bool);
		}
	}

	if (m_classVersion >= 5)
	{
		m_Normal2Scale[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_Normal2Scale[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_Normal2ScrollSpeed[0] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_Normal2ScrollSpeed[1] = *reinterpret_cast<const float*>(pData);
		pData += sizeof(float);
		m_UsePlanarReflection = *reinterpret_cast<const bool*>(pData);
		pData += sizeof(bool);
	}

	m_shadowmapCastEnable = false;
	delete[] static_cast<char*>(pParameterBlock);
}










































// Makes this the active material. The normal pass gets the water's textures, point sampling for the simulation
// texture, and the settings for waves, ripples and reflections, with ripples scrolled by the current time. The
// foam and contrast settings are passed on too, but the water shaders do not use them.
void TRndMaterial_DynamicWater::Enable() // FUNCTION: SHH 0x110973a0
{
	const TRndMode mode = TRndDriver::GetRenderMode();

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		float planarReflection[3];
		float mEnableParallaxSelfIllum[4];
		float normal2UVParameters[4];
		float contrast[2];
		float foamUVParameters[4];
		float vertexDisplacementCombinedScale;
		float usePlanar[1];
		float normalScaleParameters[2];
		static float heightClamp = 0.25f;

		enum { PLANAR_REFLECTION_SAMPLER = 8, REFLECTION_CUBE_SAMPLER = 2 };
		for (int i = 0; i < 9; ++i)
		{
			if (i == PLANAR_REFLECTION_SAMPLER)
				continue;
			if (i == SimulationPixelTextureSlotIndex)
				continue;
			if (i >= m_numTextures)
				continue;
			if (m_pTextures[i].IsPtrValid())
			{
				if (i != REFLECTION_CUBE_SAMPLER)
					SetTexture2D(i, m_pTextures[i].GetPtr(), m_pUAddressModes[i], m_pVAddressModes[i]);
				else
					SetTextureCube(i, m_pTextures[i].GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
			}
			TRndDriver::SetSamplerState(i, RND_SMP_MIPFILTER, D3DTEXF_LINEAR);
			TRndDriver::SetSamplerState(i, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
			TRndDriver::SetSamplerState(i, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		}

		TRndDriver::SetSamplerState(SimulationPixelTextureSlotIndex, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(SimulationPixelTextureSlotIndex, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(SimulationPixelTextureSlotIndex, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetSamplerState(SimulationPixelTextureSlotIndex, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(SimulationPixelTextureSlotIndex, RND_SMP_MINFILTER, D3DTEXF_POINT);

		TRndDriver::SetVertexSamplerState(SimulationVertexTextureSlotIndex, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetVertexSamplerState(SimulationVertexTextureSlotIndex, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetVertexSamplerState(SimulationVertexTextureSlotIndex, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetVertexSamplerState(SimulationVertexTextureSlotIndex, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetVertexSamplerState(SimulationVertexTextureSlotIndex, RND_SMP_MINFILTER, D3DTEXF_POINT);

		TRndDriver::SetSamplerState(PLANAR_REFLECTION_SAMPLER, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(PLANAR_REFLECTION_SAMPLER, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);

		vertexDisplacementCombinedScale = m_vertexDisplacement * m_vertexDisplacementScale;
		TRndDriver::SetVertexShaderConstant(218, &vertexDisplacementCombinedScale, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(104, &m_vertexDisplacementScale, 0, 1, 1);
		TRndDriver::SetVertexShaderConstant(219, &heightClamp, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &heightClamp, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(106, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(107, &m_specularMultiplier.r, 0, 1, 1);

		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
		TRndDriver::SetPixelShaderConstant(108, &m_specularPower, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(109, &m_refractionDisplacement, 0, 1, 1);

		TRndDriver::SetPixelShaderVPOSToUVScaleConstant(110, TRndDriver::GetRenderTarget(0)->Height(), TRndDriver::GetRenderTarget(0)->Width(), TRndDriver::GetRenderTarget(0)->Height());
		const TMatrix4x4& transViewMatrix = TRndCameraState::GetShaderViewMatrix();
		TRndDriver::SetPixelShaderMatrix4x3(111, &transViewMatrix.rx.x, 0, 1);
		TRndDriver::SetPixelShaderConstant(115, &m_FoamColor.r, 0, 1, 1);

		normalScaleParameters[0] = m_NormalDisplacement;
		normalScaleParameters[1] = m_normalMapScale;
		TRndDriver::SetPixelShaderConstant(120, normalScaleParameters, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(117, &m_FoamDisplacement, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(119, m_NormalAttenuationMinMax, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(116, m_FoamAttenuationMinMax, 0, 1, 1);

		foamUVParameters[0] = m_FoamScale[0];
		foamUVParameters[1] = m_FoamScale[1];
		foamUVParameters[2] = TRndDeviceManager::GetTimeSecs() * m_FoamScrollSpeed[0];
		foamUVParameters[3] = TRndDeviceManager::GetTimeSecs() * m_FoamScrollSpeed[1];
		TRndDriver::SetPixelShaderConstant(118, foamUVParameters, 0, 1, 1);

		float normalUVParameters[4];
		normalUVParameters[0] = m_NormalScale[0];
		normalUVParameters[1] = m_NormalScale[1];
		normalUVParameters[2] = TRndDeviceManager::GetTimeSecs() * m_NormalScrollSpeed[0];
		normalUVParameters[3] = TRndDeviceManager::GetTimeSecs() * m_NormalScrollSpeed[1];
		TRndDriver::SetPixelShaderConstant(121, normalUVParameters, 0, 1, 1);

		normal2UVParameters[0] = m_Normal2Scale[0];
		normal2UVParameters[1] = m_Normal2Scale[1];
		normal2UVParameters[2] = TRndDeviceManager::GetTimeSecs() * m_Normal2ScrollSpeed[0];
		normal2UVParameters[3] = TRndDeviceManager::GetTimeSecs() * m_Normal2ScrollSpeed[1];
		TRndDriver::SetPixelShaderConstant(122, normal2UVParameters, 0, 1, 1);

		contrast[0] = m_ContrastPower;
		contrast[1] = m_ContrastScale;
		TRndDriver::SetPixelShaderConstant(123, contrast, 0, 1, 1);

		planarReflection[0] = m_PlanarReflectionDisplacementScale;
		planarReflection[1] = m_PlanarReflectionBlurPower;
		planarReflection[2] = m_PlanarReflectionBlurScale;
		TRndDriver::SetPixelShaderConstant(124, planarReflection, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(125, &m_ReflectionFresnelPower, 0, 1, 1);

		usePlanar[0] = m_UsePlanarReflection ? 0.0f : 1.0f;
		TRndDriver::SetPixelShaderConstant(126, usePlanar, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
	}
	else
	{
		TRndDriver::DisableVertexTexture(SimulationVertexTextureSlotIndex);
		for (int i = 0; i < 9; ++i)
			TRndDriver::DisableTexture(i);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}
// Marks the water as opaque only if the material does not blend; always keeps it out of the depth pre-pass.
void TRndMaterial_DynamicWater::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11098000
{
	AttachCommonToRenderable(pRenderable);
	pRenderable->DisableZPrePass();
}
// Does nothing; the object stays out of the depth pre-pass.
void TRndMaterial_DynamicWater::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11098040
{
}












// Applies the object's hints and returns the light counts to use. The water simulation arrives as a texture
// hint for slot 7; without one, the default simulation texture is used. Also tells the pixel shader how large
// that texture is.
inline void TRndMaterial_DynamicWater::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x11098d40
{
	SetTexture2D(SimulationPixelTextureSlotIndex, m_DefaultSimTexture.GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
#include "RndVisualHintProcess.hpp"

	TRndTexture* pSimTexture = TRndDriver::GetTexture(SimulationPixelTextureSlotIndex);
	float simTextureWidth = 512.0f;
	float simTextureHeight = 512.0f;
	if (pSimTexture)
	{
		simTextureWidth = pSimTexture->m_width;
		simTextureHeight = pSimTexture->m_height;
	}
	float simTextureSizes[4];
	simTextureSizes[0] = simTextureWidth;
	simTextureSizes[1] = simTextureHeight;
	simTextureSizes[2] = 1.0 / simTextureWidth;
	simTextureSizes[3] = 1.0 / simTextureHeight;
	TRndDriver::SetPixelShaderConstant(127, simTextureSizes, 0, 1, 1);
}







// Draws a water surface in the current render pass, but never into a reflection. With planar reflection on, it
// uses the texture of the object's reflection plane, or black if there is none or if it is being rendered to
// right now.
void TRndMaterial_DynamicWater::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11098050
{
	if (TRndCameraState::GetCurrent()->IsReflection())
		return;

	const TRndRenderableType renderableType = pRenderable->GetRenderableType();
	const TRndMode mode = TRndDriver::GetRenderMode();

	bool bUseSunlight = false;
	unsigned int numProjectors = 0;
	unsigned int numPerPixels = 0;
	bool bUseLightmaps = false;
	bool bLightAsStatic = false;

	if (mode == RND_MODE_NORMAL)
	{
		ProcessVisualHints(pRenderable, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);
		PrepareForLightmapping(pRenderable, renderableType, bUseLightmaps);
	}

	if (m_UsePlanarReflection)
	{
		enum { PLANAR_REFLECTION_SAMPLER = 8 };
		if (pRenderable->m_pReflectionPlane && pRenderable->m_pReflectionPlane->m_pTexture != TRndDriver::GetRenderTarget(0))
		{
			TRndTexture* pTexture = pRenderable->m_pReflectionPlane->m_pTexture;
			SetTexture2D(PLANAR_REFLECTION_SAMPLER, pTexture, RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		}
		else
			SetTexture2D(PLANAR_REFLECTION_SAMPLER, m_DefaultReflectionTexture.GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
	}

	bool bDisableLighting = false;
	if (ApplyDebugHints(pRenderable, bDisableLighting))
	{
		ApplyDebugLighting(bDisableLighting, MATERIAL_PS_AMBIENT_TINT_AND_LERP, MATERIAL_PS_AMBIENT_ADD, bUseSunlight, numProjectors, numPerPixels);
		const TRndMaterialGeomHint objectMode = ObjectMode(pRenderable);
		SetMaterialShaders(mode, objectMode, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);
		CommonRender(pRenderable, MATERIAL_VS_WORLD_VIEW_PROJ, MATERIAL_VS_WORLD, MATERIAL_VS_SKINNING, MATERIAL_VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
}


























































// FUNCTION: SHH 0x11098d00 ??_GTRndMaterial_DynamicWater@@UAEPAXI@Z

// FUNCTION: SHH 0x11096140 static LoadMaterialShaders
// FUNCTION: SHH 0x11096ce0 static UnloadMaterialShaders
// FUNCTION: SHH 0x11098270 static SetMaterialShaders
