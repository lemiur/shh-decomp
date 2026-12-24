#include "RenderAPI.h"
#include "RndMaterial_SingleTexture.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"

#include "RndDriver_DX9.hpp"
#include "System/RndDisplayManager.h"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"




// Starts with a white tint.
TRndMaterial_SingleTexture::TRndMaterial_SingleTexture() // FUNCTION: SHH 0x110ce680
{
	m_type = RND_MATERIAL_SINGLETEXTURE;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;


}


// The texture is released by the base class; there is nothing else to free.
TRndMaterial_SingleTexture::~TRndMaterial_SingleTexture() // FUNCTION: SHH 0x110ce770
{

}


// Loads the M_ST shaders the first time it is called; later calls only count another user.
void TRndMaterial_SingleTexture::LoadShaders() // FUNCTION: SHH 0x110ce790
{
	LoadMaterialShaders("M_ST");
}



// Gives up one use of the M_ST shaders; the last one releases them.
void TRndMaterial_SingleTexture::UnloadShaders() // FUNCTION: SHH 0x110cf340
{
	UnloadMaterialShaders();
}


// Loads the common material settings and the tint; the tint's alpha is always set to 1.
void TRndMaterial_SingleTexture::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110cf540
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;

	delete[] static_cast<char*>(pParameterBlock);
}


// Binds the texture and tint for the color pass, or sets up a depth or shadow map pass. A material without a
// texture gets a plain white one here, but Render() puts a hint's texture or none at all in its place.
void TRndMaterial_SingleTexture::Enable() // FUNCTION: SHH 0x110cf610
{
	const TRndMode mode = TRndDriver::GetRenderMode();

	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL)
	{
		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);

		if (m_pTextures)
		{
			s_pLastTexture = m_pTextures[0].GetPtr();
			if (s_pLastTexture)
				SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
			else
				SetTexture2D(0, TRndDisplayManager::m_pWhiteTexture.GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		}
		else if (!m_pTextures)
		{
			s_pLastTexture = 0;
			SetTexture2D(0, TRndDisplayManager::m_pWhiteTexture.GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
		}
	}
	else
	{
		s_pLastTexture = 0;
		TRndDriver::DisableTexture(0);
		PrepareForShadowMappingRender(mode, 91, 92, 95, 195);
		SetCommonDepthCoefficients(98);
	}
}









// Sets the material's render flags on the renderable.
void TRndMaterial_SingleTexture::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf860
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; attaching leaves no state that has to be undone.
void TRndMaterial_SingleTexture::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf880
{

}


// Uploads the tints, UV transforms and light counts for one renderable, taking its visual hints into account.
inline void TRndMaterial_SingleTexture::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110cffb0
{
#include "RndVisualHintProcess.hpp"
}

// Draws one renderable. The shaders use only its baked or ambient light, so sunlight and projected lights have
// no effect on it.
void TRndMaterial_SingleTexture::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cf890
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

















// FUNCTION: SHH 0x110cff70 ??_ETRndMaterial_SingleTexture@@UAEPAXI@Z

// FUNCTION: SHH 0x110ce7b0 static LoadMaterialShaders
// FUNCTION: SHH 0x110cf350 static UnloadMaterialShaders
// FUNCTION: SHH 0x110cf9a0 static SetMaterialShaders
