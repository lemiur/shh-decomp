#include "RenderAPI.h"
#include "RndMaterial_GroundFog.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "Geometry/rndRenderable.h"
#include "RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../VisualHints/RndVisualHint_GroundFogHole.h"
#include "Scene/RndCamera.hpp"
#include "System/RndDisplayManager.h"














// Starts without a hole: alpha blended, no depth writes, no shadows, and fully dense at 100 units of depth.
TRndMaterial_GroundFog::TRndMaterial_GroundFog() // FUNCTION: SHH 0x1109a300
{
	m_type = RND_MATERIAL_GROUNDFOG;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_maxViewDistance = 100.0f;
	m_maxFogAlpha = 1.0f;
	m_edgeSofteningThreshold = 0.9f;
	m_heightFieldDepthScale = 20.0f;
	m_zTest = true;
	m_zWrite = false;
	m_alphaTestMode = RND_ALPHATEST_GREATER;
	m_alphaTestThreshold = 0.0f;
	m_finalBlendMode = RND_FINALBLEND_ALPHA;
	m_shadowmapCastEnable = false;
	m_size = 0.0f;
	m_rotation = 0.0f;
}





// Nothing to release beyond the base material.
TRndMaterial_GroundFog::~TRndMaterial_GroundFog() // FUNCTION: SHH 0x1109a4c0
{
}



// Loads the "M_GF" shader variants on the first call; later calls only add a reference.
void TRndMaterial_GroundFog::LoadShaders() // FUNCTION: SHH 0x1109a4e0
{
	LoadMaterialShaders("M_GF");
}



// Drops one reference to the ground fog shaders and releases them with the last one.
void TRndMaterial_GroundFog::UnloadShaders() // FUNCTION: SHH 0x1109b090
{
	UnloadMaterialShaders();
}

// Loads the fog's color, normal map strength, view distance, maximum opacity and edge softening. Blending,
// depth and alpha test settings in the file are overruled, because fog is always transparent.
void TRndMaterial_GroundFog::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1109b290
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;
	m_maxViewDistance = *pData++;
	m_maxFogAlpha = *pData++;
	m_edgeSofteningThreshold = *pData++;

	m_zTest = true;
	m_zWrite = false;
	m_alphaTestMode = RND_ALPHATEST_GREATER;
	m_alphaTestThreshold = 0.0f;
	m_finalBlendMode = RND_FINALBLEND_ALPHA;
	m_shadowmapCastEnable = false;

	delete[] static_cast<char*>(pParameterBlock);
}

// Makes this the active material; the normal pass also gets the scene depth and the placement of the fog hole.
void TRndMaterial_GroundFog::Enable() // FUNCTION: SHH 0x1109b430
{
	const TRndMode mode = TRndDriver::GetRenderMode();
	EnableCommon(mode, 0, 1, 211, 94);

	if (mode == RND_MODE_NORMAL && m_pTextures)
	{
		s_pLastTexture = m_pTextures[0].GetPtr();
		SetTexture2D(0, m_pTextures[0].GetPtr(), m_pUAddressModes[0], m_pVAddressModes[0]);
		SetTexture2D(1, m_pTextures[1].GetPtr(), m_pUAddressModes[1], m_pVAddressModes[1]);
		SetTexture2D(2, m_pTextures[2].GetPtr(), m_pUAddressModes[2], m_pVAddressModes[2]);
		SetTexture2D(3, m_pTextures[3].GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

		TRndTexture* pDepthMap = TRndDisplayManager::GetDefaultDepthBuffer();
		TRndDriver::SetDepthTexture(4, pDepthMap, false);

		TRndDriver::SetPixelShaderConstant(104, &m_diffuseMultiplier.r, 0, 1, 1);
		float depthCoefficients[4];
		TRndCameraState::GetDepthCoefficients(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
		float invViewDistMaxAlpha[4];
		invViewDistMaxAlpha[0] = 1.0 / m_maxViewDistance;
		invViewDistMaxAlpha[1] = m_maxFogAlpha;
		TRndDriver::SetPixelShaderConstant(105, invViewDistMaxAlpha, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(106, depthCoefficients, 0, 1, 1);

		float normalParallaxScreenScale[4];
		normalParallaxScreenScale[0] = m_normalMapScale;
		normalParallaxScreenScale[1] = m_parallaxScale;
		normalParallaxScreenScale[2] = 1.0 / (static_cast<float>(pDepthMap->Width()) - 1.0);
		normalParallaxScreenScale[3] = 1.0 / (static_cast<float>(pDepthMap->Height()) - 1.0);
		TRndDriver::SetPixelShaderConstant(107, normalParallaxScreenScale, 0, 1, 1);

		TMatrix4x4 transInvHole;
		if (m_size > 0.0)
		{
			TMatrix4 holeMatrix;
			Matrix4Construct(holeMatrix, 0.0f, m_rotation, 0.0f, TVector(0.0f, 0.0f, 0.0f));

			TMatrix4x4 parallaxRotationHole;
			parallaxRotationHole.rx = TVector4(holeMatrix.rx.x, holeMatrix.ry.x, holeMatrix.rz.x, holeMatrix.rl.x);
			parallaxRotationHole.ry = TVector4(holeMatrix.rx.y, holeMatrix.ry.y, holeMatrix.rz.y, holeMatrix.rl.y);
			parallaxRotationHole.rz = TVector4(holeMatrix.rx.z, holeMatrix.ry.z, holeMatrix.rz.z, holeMatrix.rl.z);
			TRndDriver::SetPixelShaderMatrix4x3(112, &parallaxRotationHole.rx.x, 0, 1);

			holeMatrix.rl = TVector(m_x, 0.0f, m_y);
			TMatrix4 holeInvMatrix;
			Matrix4Inverse(&holeInvMatrix, &holeMatrix);

			TMatrix4 textureProjectionMtx(true);
			textureProjectionMtx.rx.x = 1.0 / m_size;
			textureProjectionMtx.rz.z = -1.0 / m_size;
			textureProjectionMtx.rl = TVector(0.5f, 0.0f, 0.5f);
			holeInvMatrix = holeInvMatrix * textureProjectionMtx;

			transInvHole.rx = TVector4(holeInvMatrix.rx.x, holeInvMatrix.ry.x, holeInvMatrix.rz.x, holeInvMatrix.rl.x);
			transInvHole.ry = TVector4(holeInvMatrix.rx.y, holeInvMatrix.ry.y, holeInvMatrix.rz.y, holeInvMatrix.rl.y);
			transInvHole.rz = TVector4(holeInvMatrix.rx.z, holeInvMatrix.ry.z, holeInvMatrix.rz.z, holeInvMatrix.rl.z);
			transInvHole.rl.x = transInvHole.rl.y = transInvHole.rl.z = 0.0f;
		}
		else
		{
			transInvHole.Identity();
		}
		TRndDriver::SetPixelShaderMatrix4x3(108, &transInvHole.rx.x, 0, 1);

		float holeDepthEdge[4];
		if (m_size > 0.0)
			holeDepthEdge[0] = m_heightFieldDepthScale;
		else
			holeDepthEdge[0] = 0.0f;
		holeDepthEdge[1] = m_edgeSofteningThreshold;
		TRndDriver::SetPixelShaderConstant(116, holeDepthEdge, 0, 1, 1);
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






















































// Sets the object's flags; as fog is always blended, this keeps it out of the depth pre-pass.
void TRndMaterial_GroundFog::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c1f0
{
	AttachCommonToRenderable(pRenderable);
}



// Does nothing; the object keeps the flags from AttachToRenderable().
void TRndMaterial_GroundFog::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c210
{
}









// Applies the object's hints and returns the light counts to use. A fog hole hint is only stored in the
// material here: the shader gets it at the next Enable(), and the hole stays until another hint replaces it.
inline void TRndMaterial_GroundFog::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x1109cd10
{
#define RND_VISUALHINT_PROCESS_GROUNDFOG
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_GROUNDFOG
}
// Draws a ground fog surface in the current render pass; the normal pass applies its visual hints first.
void TRndMaterial_GroundFog::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1109c220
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


// FUNCTION: SHH 0x1109cc40 ??_ETRndMaterial_GroundFog@@UAEPAXI@Z

// FUNCTION: SHH 0x1109a500 static LoadMaterialShaders
// FUNCTION: SHH 0x1109b0a0 static UnloadMaterialShaders
// FUNCTION: SHH 0x1109c330 static SetMaterialShaders
