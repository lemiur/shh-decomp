#include "RenderAPI.h"
#include "RndMaterial_Specular.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"

#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"

#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"


// Starts with white tints and a full parallax scale. The specular power is not set here; it comes from the
// material file.
TRndMaterial_Specular::TRndMaterial_Specular() // FUNCTION: SHH 0x110d45e0
{
	m_type = RND_MATERIAL_SPECULAR;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_parallaxScale = 1.0f;


}


// The textures are released by the base class; there is nothing else to free.
TRndMaterial_Specular::~TRndMaterial_Specular() // FUNCTION: SHH 0x110d4730
{

}


// Loads the M_S shaders the first time it is called; later calls only count another user.
void TRndMaterial_Specular::LoadShaders() // FUNCTION: SHH 0x110d4750
{
	LoadMaterialShaders("M_S");
}



// Gives up one use of the M_S shaders; the last one releases them.
void TRndMaterial_Specular::UnloadShaders() // FUNCTION: SHH 0x110d5300
{
	UnloadMaterialShaders();
}


// Loads the common material settings, then the diffuse and specular tints, parallax scale and specular power.
void TRndMaterial_Specular::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110d5500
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
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}
// Binds the diffuse and specular maps for the color pass, or sets up a depth or shadow map pass.
void TRndMaterial_Specular::Enable() // FUNCTION: SHH 0x110d5680
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	float normalAndParallaxScale[2];
	float mEnableParallaxSelfIllum[4];

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();

		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(105, &m_specularMultiplier.r, 0, 1, 1);

		normalAndParallaxScale[1] = m_parallaxScale;
		TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);

		if (m_specularPower < 1.0)
			m_specularPower = 1.0f;
		TRndDriver::SetPixelShaderConstant(107, &m_specularPower, 0, 1, 1);

		if (!m_pTextures[1]->m_containsOnlyColor)
			mEnableParallaxSelfIllum[0] = 1.0f;
		else
			mEnableParallaxSelfIllum[0] = 0.0f;
		TRndDriver::SetPixelShaderConstant(99, mEnableParallaxSelfIllum, 0, 1, 1);
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		TRndDriver::DisableTexture(1);
		TRndDriver::DisableTexture(2);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}














// Sets the material's render flags on the renderable.
void TRndMaterial_Specular::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d59f0
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; attaching leaves no state that has to be undone.
void TRndMaterial_Specular::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d5a10
{

}


// Uploads the tints, UV transforms and light counts for one renderable, taking its visual hints into account.
inline void TRndMaterial_Specular::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110d61d0
{
#include "RndVisualHintProcess.hpp"
}


// Draws one renderable with the shaders that fit its geometry type, its lightmap and the lights that reach it.
void TRndMaterial_Specular::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d5a20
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

















// FUNCTION: SHH 0x110d6190 ??_GTRndMaterial_Specular@@UAEPAXI@Z

// FUNCTION: SHH 0x110d4770 static LoadMaterialShaders
// FUNCTION: SHH 0x110d5310 static UnloadMaterialShaders
// FUNCTION: SHH 0x110d5b30 static SetMaterialShaders
