#include "RndMaterial_LerpMaskNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_Lerp.h"





















TRndMaterial_LerpMaskNormalMap::TRndMaterial_LerpMaskNormalMap() // FUNCTION: SHH 0x110a3760
{
	m_type = RND_MATERIAL_LERPMASKNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_parallaxScale[i] = 1.0f;
		m_normalMapScale[i] = 1.0f;
		m_specularPower[i] = 10.0f;
	}
	SetLerpThreshold(0.0f, 1.0f);
}








TRndMaterial_LerpMaskNormalMap::~TRndMaterial_LerpMaskNormalMap() // FUNCTION: SHH 0x110a3950
{
}

void TRndMaterial_LerpMaskNormalMap::LoadShaders() // FUNCTION: SHH 0x110a3970
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKNM", "M_LMASKNM_S", "M_LMASKNM_ZPP");
}











void TRndMaterial_LerpMaskNormalMap::UnloadShaders() // FUNCTION: SHH 0x110a47a0
{
	UnloadMaterialShaders();
}



void TRndMaterial_LerpMaskNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110a49a0
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(pData);
		m_diffuseMultiplier[i].a = 1.0f;
		pData += 4;
		m_specularMultiplier[i] = TRndColorConvert(pData);
		m_specularMultiplier[i].a = 1.0f;
		pData += 4;
		m_normalMapScale[i] = *pData++;
		m_parallaxScale[i] = *pData++;
		m_specularPower[i] = *pData++;
	}
	const float min = *pData++;
	const float range = *pData++;
	SetLerpThreshold(min, range);

	delete[] static_cast<char*>(pParameterBlock);
}














void TRndMaterial_LerpMaskNormalMap::SetLerpThreshold(float min, float range) // FUNCTION: SHH 0x110a4be0
{
	if (range < 0.0)
		range = 0.0f;

	m_range = range;
	m_lerpThresholdMinRange[0] = min;
	if ((range < 0.0 ? -range : range) > 0.000001f)
		m_lerpThresholdMinRange[1] = 1.0 / range;
	else
	{
		m_lerpThresholdMinRange[1] = 256.0f;
		if (min == 0.0)
			m_lerpThresholdMinRange[1] = 1.0f / 256.0f;
	}
}
































































































void TRndMaterial_LerpMaskNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5360
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_LerpMaskNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5380
{
}

inline void TRndMaterial_LerpMaskNormalMap::ProcessLerpVisualHint(TRndVisualHint* pHint, float* lerpValues)
{
	TRndVisualHint_Lerp* pLerpHint = static_cast<TRndVisualHint_Lerp*>(pHint);
	const float startThreshold = 1.0f;
	const float targetThreshold = 0.0 - m_range;
	lerpValues[0] = startThreshold + (targetThreshold - startThreshold) * pLerpHint->m_percentile;
}
























inline void TRndMaterial_LerpMaskNormalMap::ProcessVisualHintsShadowPass(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a7260
{
	float lerpValues[2] = { m_lerpThresholdMinRange[0], m_lerpThresholdMinRange[1] };

	TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].GetHead();
	while (pHint)
	{
		switch (pHint->GetType())
		{
		case RND_VISUALHINT_LERP:
			ProcessLerpVisualHint(pHint, lerpValues);
			break;
		}
		pHint = pHint->m_pNext;
	}

	enum { LERP_THRESHOLD_REGISTER = 113 };
	TRndDriver::SetPixelShaderConstant(LERP_THRESHOLD_REGISTER, lerpValues, 0, 1, 1);
}



void TRndMaterial_LerpMaskNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110a5390
{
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
	else if (mode == RND_MODE_ZPREPASS_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC)
	{
		ProcessVisualHintsShadowPass(pRenderable);
	}

	bool bDisableLighting = false;
	if (ApplyDebugHints(pRenderable, bDisableLighting))
	{
		ApplyDebugLighting(bDisableLighting, MATERIAL_PS_AMBIENT_TINT_AND_LERP, MATERIAL_PS_AMBIENT_ADD,
			bUseSunlight, numProjectors, numPerPixels);

		const TRndMaterialGeomHint geomMode = ObjectMode(pRenderable);
		SetMaterialShaders(mode, geomMode, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);

		CommonRender(pRenderable, MATERIAL_VS_WORLD_VIEW_PROJ, MATERIAL_VS_WORLD,
			MATERIAL_VS_SKINNING, MATERIAL_VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
}

// STUB: SHH 0x110a4cd0 ?Enable@TRndMaterial_LerpMaskNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x110a5d50 ??_ETRndMaterial_LerpMaskNormalMap@@UAEPAXI@Z
// STUB: SHH 0x110a5d90 ?ProcessVisualHints@TRndMaterial_LerpMaskNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x110a3c10 static LoadMaterialShaders
// FUNCTION: SHH 0x110a47b0 static UnloadMaterialShaders
// FUNCTION: SHH 0x110a54e0 static SetMaterialShaders
