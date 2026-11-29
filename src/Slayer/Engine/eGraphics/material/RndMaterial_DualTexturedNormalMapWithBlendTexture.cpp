#include "RndMaterial_DualTexturedNormalMapWithBlendTexture.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"















TRndMaterial_DualTexturedNormalMapWithBlendTexture::TRndMaterial_DualTexturedNormalMapWithBlendTexture() // FUNCTION: SHH 0x1108f510
{
	m_type = RND_MATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_DualTexturedNormalMapWithBlendTexture::~TRndMaterial_DualTexturedNormalMapWithBlendTexture() // FUNCTION: SHH 0x1108f670
{
}




void TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadShaders() // FUNCTION: SHH 0x1108f690
{
	LoadMaterialShaders("M_DTNMWBT");
}




void TRndMaterial_DualTexturedNormalMapWithBlendTexture::UnloadShaders() // FUNCTION: SHH 0x11090240
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualTexturedNormalMapWithBlendTexture::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11090440
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_specularMultiplier = TRndColorConvert(pData);
	m_specularMultiplier.a = 1.0f;
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}


































































void TRndMaterial_DualTexturedNormalMapWithBlendTexture::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a60
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DualTexturedNormalMapWithBlendTexture::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a80
{
}











void TRndMaterial_DualTexturedNormalMapWithBlendTexture::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11090a90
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

// STUB: SHH 0x110905e0 ?Enable@TRndMaterial_DualTexturedNormalMapWithBlendTexture@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x11091250 ??_GTRndMaterial_DualTexturedNormalMapWithBlendTexture@@UAEPAXI@Z
// STUB: SHH 0x11091290 ?ProcessVisualHints@TRndMaterial_DualTexturedNormalMapWithBlendTexture@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x1108f6b0 static LoadMaterialShaders
// FUNCTION: SHH 0x11090250 static UnloadMaterialShaders
// FUNCTION: SHH 0x11090ba0 static SetMaterialShaders
