#include "RenderAPI.h"
#include "RndMaterial_IMM.h"
#include "../../../Standard/StdMem_Track.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "Geometry/rndRenderable.h"
#include "RndMaterial.hpp"
// The record groups the textured and untextured vertex shaders for each geometry mode.
struct TRndImmVertexShaderBatch
{
	TRndVShader* m_pVShaderTextured;
	TRndVShader* m_pVShaderUntextured; TRndImmVertexShaderBatch() : m_pVShaderTextured(0), m_pVShaderUntextured(0) {}
};

// GLOBAL: SHH 0x11e01dc8
unsigned int refCount;
// GLOBAL: SHH 0x11e01dc0
TRndPShader* pPShaderTextured;
// GLOBAL: SHH 0x11e01dc4
TRndPShader* pPShaderUntextured;
static TRndImmVertexShaderBatch s_immVertexShaders[1];

































// Starts with a white diffuse multiplier and takes a reference to the immediate-mode shaders, loading them if
// needed.
TRndMaterial_IMM::TRndMaterial_IMM() // FUNCTION: SHH 0x1109e130
{
	m_type = RND_MATERIAL_IMM;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	LoadShaders();
}





// Gives up the reference to the shaders that the constructor took.
TRndMaterial_IMM::~TRndMaterial_IMM() // FUNCTION: SHH 0x1109e220
{
	UnloadShaders();
}


// Loads the textured and the untextured shader pair on the first call; later calls only add a reference.
void TRndMaterial_IMM::LoadShaders() // FUNCTION: SHH 0x1109e270
{
	if (refCount == 0)
	{
		s_immVertexShaders[0].m_pVShaderTextured = TRndShaderLib::GetVShaderByName("M_IMM", "VS_T");
		s_immVertexShaders[0].m_pVShaderUntextured = TRndShaderLib::GetVShaderByName("M_IMM", "VS_U");
		pPShaderTextured = TRndShaderLib::GetPShaderByName("M_IMM", "PS_T");
		pPShaderUntextured = TRndShaderLib::GetPShaderByName("M_IMM", "PS_U");
	}
	++refCount;
}











// Drops one reference to the shaders and releases both shader pairs with the last one.
void TRndMaterial_IMM::UnloadShaders() // FUNCTION: SHH 0x1109e2f0
{
	if (--refCount == 0)
	{
		for (unsigned int i = 0; i < 1; ++i)
		{
			TRndShaderLib::ReleaseVShader(s_immVertexShaders[i].m_pVShaderTextured);
			TRndShaderLib::ReleaseVShader(s_immVertexShaders[i].m_pVShaderUntextured);
		}
		TRndShaderLib::ReleasePShader(pPShaderTextured);
		TRndShaderLib::ReleasePShader(pPShaderUntextured);
	}
}





// Loads the common settings and the diffuse color, whose alpha is forced to 1.
void TRndMaterial_IMM::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1109e370
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;

	delete[] static_cast<char*>(pParameterBlock);
}
void TRndMaterial_IMM::Enable() // FUNCTION: SHH 0x1109e440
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











// Sets the geometry's opaque and depth pre-pass flags to suit this material.
void TRndMaterial_IMM::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109e690
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the geometry keeps the flags from AttachToRenderable().
void TRndMaterial_IMM::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109e6b0
{
}


// FUNCTION: SHH 0x1109ea10 ??_GTRndMaterial_IMM@@UAEPAXI@Z


#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"
// Applies the hints of the geometry; the light counts it returns do not matter, as this material is unlit.
inline void TRndMaterial_IMM::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x1109ea50
{
#include "RndVisualHintProcess.hpp"
}
// Draws immediate-mode geometry with the textured shaders, or the untextured ones if no texture is set.
void TRndMaterial_IMM::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109e6c0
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
		enum { PS_AMBIENT_TINT_AND_LERP = 96, PS_AMBIENT_ADD = 97 };
		ApplyDebugLighting(bDisableLighting, PS_AMBIENT_TINT_AND_LERP, PS_AMBIENT_ADD, bUseSunlight, numProjectors, numPerPixels);
		// The immediate material always binds the first geometry mode's shaders.
		const TRndMaterialGeomHint objectMode = ObjectMode(pRenderable);

		if (m_pTextures && m_pTextures[0].IsPtrValid())
		{
			TRndDriver::SetVertexShader(s_immVertexShaders[0].m_pVShaderTextured);
			TRndDriver::SetPixelShader(pPShaderTextured);
		}
		else
		{
			TRndDriver::SetVertexShader(s_immVertexShaders[0].m_pVShaderUntextured);
			TRndDriver::SetPixelShader(pPShaderUntextured);
		}

		enum { VS_WORLD_VIEW_PROJ = 0, VS_WORLD = 4, VS_SKINNING = 14, VS_FOG = 93 };
		CommonRender(pRenderable, VS_WORLD_VIEW_PROJ, VS_WORLD, VS_SKINNING, VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
}
