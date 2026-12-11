#include "RndMaterial_DynamicWater.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "RndTexture.h"
#include "RndMaterial.hpp"
#include "../Scene/RndCamera.hpp"
#include "../Scene/RndReflectionPlane.h"
#include "../system/RndDriver.hpp"
const int TRndMaterial_DynamicWater::DampeningTextureSlotIndex = 3; // GLOBAL: SHH 0x1175cd28
const int TRndMaterial_DynamicWater::SimulationPixelTextureSlotIndex = 7; // GLOBAL: SHH 0x1175cd2c
const int TRndMaterial_DynamicWater::SimulationVertexTextureSlotIndex = 0; // GLOBAL: SHH 0x1175cd30
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../system/RndDisplayManager.h"
#include "../system/RndCameraState.hpp"



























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
























TRndMaterial_DynamicWater::~TRndMaterial_DynamicWater() // FUNCTION: SHH 0x11096100
{
}




void TRndMaterial_DynamicWater::LoadShaders() // FUNCTION: SHH 0x11096120
{
	LoadMaterialShaders("M_DYNWATER");
}




void TRndMaterial_DynamicWater::UnloadShaders() // FUNCTION: SHH 0x11096cd0
{
	UnloadMaterialShaders();
}

























































































































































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










void TRndMaterial_DynamicWater::Render(TRndRenderable* pRenderable) // STUB: SHH 0x11098050 // Code-exact; frame 0xa8 vs 0x94: the declined SetTexture2D sites reserve 12 and 8 bytes more than retail (/Ob1 budget).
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










































void TRndMaterial_DynamicWater::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11098000
{
	AttachCommonToRenderable(pRenderable);
	pRenderable->DisableZPrePass();
}





void TRndMaterial_DynamicWater::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11098040
{
}

// STUB: SHH 0x110973a0 ?Enable@TRndMaterial_DynamicWater@@UAEXXZ // The shader setup needs typed access to the texture's color-only flag and device-time inline.

// FUNCTION: SHH 0x11098d00 ??_GTRndMaterial_DynamicWater@@UAEPAXI@Z

// FUNCTION: SHH 0x11096140 static LoadMaterialShaders
// FUNCTION: SHH 0x11096ce0 static UnloadMaterialShaders
// FUNCTION: SHH 0x11098270 static SetMaterialShaders
