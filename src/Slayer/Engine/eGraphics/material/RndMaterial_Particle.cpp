#include "RenderAPI.h"
#include "RndMaterial_Particle.h"
#include "Geometry/RndImm.h"
#include "../Geometry/RndVtxFormat.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "RndMaterial_Particle_PointSprite.h"
#include "RndDriver_DX9.hpp"
#include "System/RndCameraState.hpp"
#include "RndMaterial.hpp"
#include "../VisualHints/RndVisualHint_AddLight.h"
#include "../VisualHints/RndVisualHint_Texture.h"
#include "../VisualHints/RndVisualHint_Tint.h"
#include "../VisualHints/RndVisualHint_UVMod.h"
#include "../VisualHints/RndVisualHint_RainSplash.h"
#include "System/RndDisplayManager.h"
#include "Scene/RndCamera.hpp"
#include "Scene/rndLight.h"
#include "../Geometry/RndParticleGeom.h"
inline void TRndMaterial_Particle::ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic) // FUNCTION: SHH 0x110c53d0
{
#define RND_VISUALHINT_PROCESS_PARTICLE
#include "RndVisualHintProcess.hpp"
#undef RND_VISUALHINT_PROCESS_PARTICLE
}



































// Starts without a material; TRndParticleMaterialGroup::Create() fills it in.
inline TRndParticleMaterial::TRndParticleMaterial() // FUNCTION: SHH 0x110c6a70
{
}

// Drops the material's references to its textures, then frees the material itself.
inline void TRndParticleMaterial::Destroy() // FUNCTION: SHH 0x110c4df0
{
	if (m_pMaterial.IsPtrValid())
	{
		for (int i = 0; i < m_pMaterial->m_numTextures; ++i)
		{
			TResource<TRndTexture> emptyTexture;
			m_pMaterial->m_pTextures[i] = emptyTexture;
		}
	}
	if (m_pMaterial.IsPtrValid())
	{
		m_pMaterial.Free(false);
	}
}






// Frees the shared particle materials for every combination of depth test, blend mode and shader.
inline void TRndParticleMaterialGroup::Destroy() // FUNCTION: SHH 0x110c4d50
{
	for (unsigned int depth = 0; depth < RND_PARTICLE_DEPTH_NUM_CASES; ++depth)
	{
		for (unsigned int blend = 0; blend < RND_PARTICLE_BLEND_NUM_CASES; ++blend)
		{
			for (unsigned int shader = 0; shader < RND_PARTICLE_SHADER_NUM_CASES; ++shader)
			{
				m_materialCase[depth][blend][shader].Destroy();
			}
		}
	}
}











// Clears all shader pointers and lookup tables.
inline TRndParticleShader::TRndParticleShader() // FUNCTION: SHH 0x110c6a90
{
	for (int i = 0; i < 2; ++i)
	{
		m_pVShader[i] = 0;
	}
	for (int j = 0; j < 12; ++j)
	{
		m_pPShader[j] = 0;
	}
	for (int lighting = 0; lighting < 3; ++lighting)
	{
		for (int mode = 0; mode < RND_PARTICLE_SHADER_NUM_CASES; ++mode)
		{
			m_pVShaderTable[mode][lighting] = 0;
			m_pPShaderTable[mode][lighting] = 0;
		}
	}
}
// Looks up a file's 2 vertex and 12 pixel shaders and sorts them by shader case and lighting mode.
inline void TRndParticleShader::Create(const char* name) // FUNCTION: SHH 0x110c4ed0
{
	m_pVShader[0] = TRndShaderLib::GetVShaderByName(name, "VS_Particle");
	m_pVShader[1] = TRndShaderLib::GetVShaderByName(name, "VS_ParticleLit");
	m_pPShader[0] = TRndShaderLib::GetPShaderByName(name, "PS_Particle");
	m_pPShader[1] = TRndShaderLib::GetPShaderByName(name, "PS_RefParticle");
	m_pPShader[2] = TRndShaderLib::GetPShaderByName(name, "PS_VParticle");
	m_pPShader[3] = TRndShaderLib::GetPShaderByName(name, "PS_VRefParticle");
	m_pPShader[4] = TRndShaderLib::GetPShaderByName(name, "PS_AParticle");
	m_pPShader[5] = TRndShaderLib::GetPShaderByName(name, "PS_ARefParticle");
	m_pPShader[6] = TRndShaderLib::GetPShaderByName(name, "PS_AVParticle");
	m_pPShader[7] = TRndShaderLib::GetPShaderByName(name, "PS_AVRefParticle");
	m_pPShader[8] = TRndShaderLib::GetPShaderByName(name, "PS_LParticle");
	m_pPShader[9] = TRndShaderLib::GetPShaderByName(name, "PS_LRefParticle");
	m_pPShader[10] = TRndShaderLib::GetPShaderByName(name, "PS_LVParticle");
	m_pPShader[11] = TRndShaderLib::GetPShaderByName(name, "PS_LVRefParticle");

	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL][0] = m_pVShader[0];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION][0] = m_pVShader[0];
	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][0] = m_pVShader[0];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][0] = m_pVShader[0];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL][0] = m_pPShader[0];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION][0] = m_pPShader[1];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][0] = m_pPShader[2];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][0] = m_pPShader[3];

	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL][1] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION][1] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][1] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][1] = m_pVShader[1];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL][1] = m_pPShader[4];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION][1] = m_pPShader[5];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][1] = m_pPShader[6];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][1] = m_pPShader[7];

	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL][2] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION][2] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][2] = m_pVShader[1];
	m_pVShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][2] = m_pVShader[1];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL][2] = m_pPShader[8];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION][2] = m_pPShader[9];
	m_pPShaderTable[RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC][2] = m_pPShader[10];
	m_pPShaderTable[RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC][2] = m_pPShader[11];
}


// Releases the shaders. The lookup tables keep their old pointers until the next Create().
inline void TRndParticleShader::Destroy() // FUNCTION: SHH 0x110c51f0
{
	for (int i = 0; i < 2; ++i)
	{
		if (m_pVShader[i])
		{
			TRndShaderLib::ReleaseVShader(m_pVShader[i]);
			m_pVShader[i] = 0;
		}
	}
	for (int j = 0; j < 12; ++j)
	{
		if (m_pPShader[j])
		{
			TRndShaderLib::ReleasePShader(m_pPShader[j]);
			m_pPShader[j] = 0;
		}
	}
}









static TRndParticleMaterialGroup s_materialGroup[RND_MATERIAL_NUMTYPES];
static TRndParticleShader s_shaders[RND_MATERIAL_NUMTYPES];
static bool s_depthCase[RND_PARTICLE_DEPTH_NUM_CASES];
static TRndFinalBlendType s_blendCase[RND_PARTICLE_BLEND_NUM_CASES]; static float s_screenScale[4];
static unsigned int gNumTimesRun = 0;

// Creates one shared material of the given type for each combination of depth test, blend mode and shader. They
// are drawn from both sides, never write depth and cast no shadows.
void TRndParticleMaterialGroup::Create(const TRndMaterialType matType) // FUNCTION: SHH 0x110c3200
{
	for (unsigned int iDepth = 0; iDepth < RND_PARTICLE_DEPTH_NUM_CASES; ++iDepth)
	{
		for (unsigned int iBlend = 0; iBlend < RND_PARTICLE_BLEND_NUM_CASES; ++iBlend)
		{
			for (unsigned int iShader = 0; iShader < RND_PARTICLE_SHADER_NUM_CASES; ++iShader)
			{
				TRndMaterial* pMaterial = TRndMaterial::CreateMaterialByType(matType);
				pMaterial->SetNumTextures(1);
				pMaterial->m_alphaTestThreshold = 0.0f;
				pMaterial->m_alphaTestMode = RND_ALPHATEST_GREATER;
				pMaterial->m_zWrite = false;
				pMaterial->m_backfaceCull = false;
				pMaterial->m_pUAddressModes[0] = RND_UVADDRESS_WRAP;
				pMaterial->m_pVAddressModes[0] = RND_UVADDRESS_WRAP;
				pMaterial->m_zTest = s_depthCase[iDepth];
				pMaterial->m_finalBlendMode = s_blendCase[iBlend];
				pMaterial->m_shadowmapCastEnable = false;
				m_materialCase[iDepth][iBlend][iShader].m_pMaterial.Allocate(pMaterial, RESOURCETYPE_MATERIAL);
				switch (matType)
				{
				case RND_MATERIAL_PARTICLE_BILLBOARD:
				case RND_MATERIAL_PARTICLE_NORMAL:
				case RND_MATERIAL_PARTICLE_VELOCITY:
				case RND_MATERIAL_PARTICLE_RAIN:
					static_cast<TRndMaterial_Particle*>(pMaterial)->m_shaderMode = static_cast<TRndParticleShaderCase>(iShader);
					break;
				case RND_MATERIAL_PARTICLE_POINTSPRITE:
				case RND_MATERIAL_PARTICLE_RAINSPLASH:
				case RND_MATERIAL_PARTICLE_SNOW:
					static_cast<TRndMaterial_Particle_PointSprite*>(pMaterial)->m_shaderMode = static_cast<TRndParticleShaderCase>(iShader);
					break;
				}
			}
		}
	}
}


// Frees the shared particle materials of every type.
void TRndMaterial_Particle::ShutDown() // FUNCTION: SHH 0x110c3370
{
	for (unsigned int i = 0; i < RND_MATERIAL_NUMTYPES; ++i)
	{
		s_materialGroup[i].Destroy();
	}
}



// Creates the shared materials of the seven particle types, with and without depth test, and with alpha or
// additive blending.
void TRndMaterial_Particle::Init() // FUNCTION: SHH 0x110c33b0
{
	s_depthCase[RND_PARTICLE_DEPTH_DISABLED] = false;
	s_depthCase[RND_PARTICLE_DEPTH_ENABLED] = true;
	s_blendCase[RND_PARTICLE_BLEND_AVERAGE] = RND_FINALBLEND_ALPHA;
	s_blendCase[RND_PARTICLE_BLEND_ADD] = RND_FINALBLEND_ADD_ALPHA;

	for (unsigned int i = 0; i < RND_MATERIAL_NUMTYPES; ++i)
	{
		switch (i)
		{
		case RND_MATERIAL_PARTICLE_BILLBOARD:
		case RND_MATERIAL_PARTICLE_NORMAL:
		case RND_MATERIAL_PARTICLE_VELOCITY:
		case RND_MATERIAL_PARTICLE_POINTSPRITE:
		case RND_MATERIAL_PARTICLE_RAINSPLASH:
		case RND_MATERIAL_PARTICLE_RAIN:
		case RND_MATERIAL_PARTICLE_SNOW:
			s_materialGroup[i].Create(static_cast<TRndMaterialType>(i));
			break;
		}
	}
}

// Returns the shared material for a particle type and its depth, blend and shader settings.
TResource<TRndMaterial>& TRndMaterial_Particle::GetMaterial(TRndMaterialType type, TRndParticleDepthCase depth, TRndParticleBlendCase blend, TRndParticleShaderCase shader) // FUNCTION: SHH 0x110c3420
{
	TRndParticleMaterialGroup* pGroup = &s_materialGroup[type];
	TResource<TRndMaterial>& pMaterial = pGroup->m_materialCase[depth][blend][shader].m_pMaterial;





	ASSERTMSG(pMaterial.IsPtrValid(), "Invalid particle material type!\n");
	return pMaterial;
}




// Loads the shaders of all seven particle types the first time it is called; later calls only count another
// user.
void TRndMaterial_Particle::LoadShaders() // FUNCTION: SHH 0x110c3510
{
	if (gNumTimesRun)
	{
		++gNumTimesRun;
	}
	else
	{
		++gNumTimesRun;
		s_shaders[RND_MATERIAL_PARTICLE_BILLBOARD].Create("M_PART_B");
		s_shaders[RND_MATERIAL_PARTICLE_NORMAL].Create("M_PART_N");
		s_shaders[RND_MATERIAL_PARTICLE_VELOCITY].Create("M_PART_V");
		s_shaders[RND_MATERIAL_PARTICLE_POINTSPRITE].Create("M_PART_PSPRT");
		s_shaders[RND_MATERIAL_PARTICLE_RAINSPLASH].Create("M_PART_RSPLSH");
		s_shaders[RND_MATERIAL_PARTICLE_RAIN].Create("M_PART_RAIN");
		s_shaders[RND_MATERIAL_PARTICLE_SNOW].Create("M_PART_SNOW");
	}
}


// Gives up one use of the particle shaders; the last one releases them all.
void TRndMaterial_Particle::UnloadShaders() // FUNCTION: SHH 0x110c35b0
{
	if (--gNumTimesRun != 0)
	{
		return;
	}
	s_shaders[RND_MATERIAL_PARTICLE_BILLBOARD].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_NORMAL].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_VELOCITY].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_POINTSPRITE].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_RAINSPLASH].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_RAIN].Destroy();
	s_shaders[RND_MATERIAL_PARTICLE_SNOW].Destroy();
}


// Selects the vertex and pixel shader for this material's shader case. Despite its name, bIsLit has three
// values: 0 for unlit, 1 for ambient light plus one directional light, 2 for those plus point lights.
void TRndMaterial_Particle::SetShaders(unsigned int bIsLit) // FUNCTION: SHH 0x110c3620
{
	TRndDriver::SetVertexShader(s_shaders[m_type].m_pVShaderTable[m_shaderMode][bIsLit]);
	TRndDriver::SetPixelShader(s_shaders[m_type].m_pPShaderTable[m_shaderMode][bIsLit]);
}

// Selects the shaders of a point sprite material; bIsLit is 0 to 2, but every value gives the same look.
void TRndMaterial_Particle_PointSprite::SetShaders(unsigned int bIsLit) // FUNCTION: SHH 0x110c3690
{
	TRndDriver::SetVertexShader(s_shaders[m_type].m_pVShaderTable[m_shaderMode][bIsLit]);
	TRndDriver::SetPixelShader(s_shaders[m_type].m_pPShaderTable[m_shaderMode][bIsLit]);
}
// Describes the vertex data: the quad corners in stream 0 and one entry per particle in stream 1.
TRndMaterial_Particle::TRndMaterial_Particle() // FUNCTION: SHH 0x110c3700
{
	m_shaderMode = RND_PARTICLE_SHADER_NORMAL;
	TRndVtxFormat::Begin(9);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_4);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	TRndVtxFormat::AddStreamDelimiter(1);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_4);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, RND_VTXATTRIBUTESIZE_BYTE_4N);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, RND_VTXATTRIBUTESIZE_BYTE_4N);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_BYTE_4N);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_SHORT_2);
	m_pVtxFormat = TRndVtxFormat::EndAndRegister(true, false);
}




// Nothing to release beyond what the base class frees.
TRndMaterial_Particle::~TRndMaterial_Particle() // FUNCTION: SHH 0x110c37e0
{
}

// Loads the common material settings. The parameter block is read and ignored, and its memory is never freed.
void TRndMaterial_Particle::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110c3800
{
	TRndMaterial::LoadFromArchive(archive, ignoreTextures);
	// The PC implementation consumes the parameter block without using it.
	void* pParameterBlock = LoadParameterBlockFromArchive(archive); // RULE-EXCEPTION: R36, local retained by retail.
}



// Prepares the color pass; particles are not drawn in any other pass. Binds the scene depth so that soft
// particles can fade out where they meet solid surfaces.
void TRndMaterial_Particle::Enable() // FUNCTION: SHH 0x110c3830
{

	s_bAffectedBySunlight = false;

	if (TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
	{

		EnableCommon(RND_MODE_NORMAL, 0, 1, 211, 94);

		// Soft particles fade against the scene depth: register 108 holds one depth texel in UV space
		// and the fade distance, which Render fills in per renderable.
		TRndTexture* pDepthBuffer = TRndDisplayManager::m_pDefaultDepthBuffer;
		SetTextureDepth(4, pDepthBuffer);
		s_screenScale[0] = 1.0 / (static_cast<float>(pDepthBuffer->Width()) - 1.0);
		s_screenScale[1] = 1.0 / (static_cast<float>(pDepthBuffer->Height()) - 1.0);
		s_screenScale[2] = 0.0f;

		float depthCoefficients[4];
		TRndCameraState::GetDepthCoefficients(depthCoefficients[0], depthCoefficients[1], depthCoefficients[2], depthCoefficients[3]);
		TRndDriver::SetPixelShaderConstant(109, depthCoefficients, 0, 1, 1);
	}
}











// Sets the material's render flags on the renderable and, for an immediate-mode batch, the particle vertex
// format.
void TRndMaterial_Particle::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c3950
{
	AttachCommonToRenderable(pRenderable);
	if (pRenderable->GetRenderableType() == RND_RENDERABLE_IMMBATCH)
	{
		TRndImmGeometry* pImm = static_cast<TRndImmGeometry*>(pRenderable);
		pImm->SetVertexFormat(m_pVtxFormat);
	}
}



// Does nothing; attaching leaves no state that has to be undone.
void TRndMaterial_Particle::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c3990
{
}


// Does nothing.
void TRndMaterial_Particle_SetConstant() // FUNCTION: SHH 0x110c39a0
{
}






// Draws one batch of particles, in the color pass only. Particles with a normal map get ambient light and one
// directional light, which can be the sun; lights near them are added only when the effect allows it.
// Refracting particles also get a blurred copy of the back buffer to distort.
void TRndMaterial_Particle::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110c39b0
{
	if (TRndDriver::GetRenderMode() == RND_MODE_NORMAL)
	{

		TRndRenderableType renderableType = pRenderable->GetRenderableType();
		TRndParticleGeom* pParticleGeom;

		if (renderableType == RND_RENDERABLE_INSTANCEDIMMBATCH) pParticleGeom = static_cast<TRndParticleGeom*>(static_cast<TRndInstancedImmGeometry*>(pRenderable)->m_pTemplateGeometry);
		else pParticleGeom = static_cast<TRndParticleGeom*>(pRenderable);

		SetTexture2D(0, pParticleGeom->GetTexture().GetPtr(), RND_UVADDRESS_WRAP, RND_UVADDRESS_WRAP);
		SetTexture2D(2, pParticleGeom->GetNormalMap().GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
		SetTexture2D(3, pParticleGeom->GetDensityMap().GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);

		bool bUseSunlight = false;
		unsigned int numProjectors = 0;
		unsigned int numPerPixels = 0;
		bool bUseLightmaps = false;
		bool bLightAsStatic = false;


		m_pTextures[0] = pParticleGeom->GetTexture();

		ProcessVisualHints(pParticleGeom, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);


		TRndParticleInstanceAttributes& instanceAttributes = pParticleGeom->m_instanceAttributes;
		bool bIsNormalMapped = pParticleGeom->GetNormalMap().IsPtrValid();
		unsigned int pixLightingMode = bIsNormalMapped ? 1 : 0;



		bool dontCare;

		if (ApplyDebugHints(pRenderable, dontCare))
		{


			if (bIsNormalMapped && (bUseSunlight || numProjectors || numPerPixels))
			{

				if (pParticleGeom->m_bAffectedByLights)
					pixLightingMode = 2;
			}

			SetShaders(pixLightingMode);

			if (pixLightingMode)
			{

				TRndDriver::SetPixelShaderConstant(104, &pParticleGeom->m_diffuseMultiplier.r, 0, 1, 1);
				TRndDriver::SetPixelShaderConstant(105, &pParticleGeom->m_specularMultiplier.r, 0, 1, 1);


				float normalAndParallaxScale[2];

				normalAndParallaxScale[0] = pParticleGeom->m_normalMapScale;
				normalAndParallaxScale[1] = pParticleGeom->m_parallaxScale;
				TRndDriver::SetPixelShaderConstant(106, normalAndParallaxScale, 0, 1, 1);


				TRndDriver::SetPixelShaderConstant(107, &pParticleGeom->m_specularPower, 0, 1, 1);


				TRndDriver::SetPixelShaderConstant(110, &instanceAttributes.m_floorAmbientColor.r, 0, 1, 1);
				TRndDriver::SetPixelShaderConstant(111, &instanceAttributes.m_skyAmbientColor.r, 0, 1, 1);


				TVector localDirection;
				TRGB localColor(1.0f, 1.0f, 1.0f);

				if (pParticleGeom->m_bLocalLightIsSunlight && !instanceAttributes.m_bOverrideLocalSunlight)
				{

					if (s_bAffectedBySunlight)
					{
						localDirection = -s_sunLightDirection;
						localColor = TRGB(s_sunLightColor.r, s_sunLightColor.g, s_sunLightColor.b);
					}
					else
					{

						localDirection.Set(0.0f, 0.0f, 0.0f);
						localColor = TRGB(0.0f, 0.0f, 0.0f);
					}
				}
				else
				{

					localDirection = -instanceAttributes.m_localLightDirection;
					localColor = instanceAttributes.m_localLightColor;
				}

				TRndDriver::SetPixelShaderConstant(112, &localDirection.x, 0, 1, 1);
				TRndDriver::SetPixelShaderConstant(113, &localColor.r, 0, 1, 1);


				TRndDriver::SetVertexShaderMatrix4x3(234, &TRndCameraState::GetShaderCameraMatrix().rx.x, 0, 1);
			}

			TVector4 frameCount(1.0f / pParticleGeom->GetFrameCountAcross(), pParticleGeom->GetBrightness(), 1.0f / pParticleGeom->GetFrameCountDown(), pParticleGeom->GetFrameCountAcross());
			TVector4 spinOffset(pParticleGeom->GetSpinOffset(), 0.0f);

			TRndDriver::SetVertexShaderMatrix4x4(222, &TRndCameraState::GetShaderProjMatrix().rx.x, 0, 1);
			TRndDriver::SetVertexShaderMatrix4x4(230, &TRndCameraState::GetShaderViewMatrix().rx.x, 0, 1);
			TRndDriver::SetVertexShaderConstant(240, &TRndCameraState::GetCameraMatrix().rz.x, 0, 1, 1);
			TRndDriver::SetVertexShaderConstant(238, &frameCount.x, 0, 1, 1);
			TRndDriver::SetVertexShaderConstant(241, &spinOffset.x, 0, 1, 1);
			TRndDriver::SetVertexShaderMatrix4x3(218, &TRndCameraState::GetShaderWorldViewMatrix().rx.x, 0, 1);
			TRndDriver::SetVertexShaderMatrix4x4(226, &TRndCameraState::GetShaderInvWorldViewMatrix().rx.x, 0, 1);



			float ambGlobalWithFadeInAlpha[4];

			ambGlobalWithFadeInAlpha[0] = instanceAttributes.m_overallAmbientColor.r;
			ambGlobalWithFadeInAlpha[1] = instanceAttributes.m_overallAmbientColor.g;
			ambGlobalWithFadeInAlpha[2] = instanceAttributes.m_overallAmbientColor.b;

			ambGlobalWithFadeInAlpha[3] = pParticleGeom->GetFadeMult();

			TRndDriver::SetVertexShaderConstant(242, ambGlobalWithFadeInAlpha, 0, 1, 1);

			TRndDriver::SetVertexShaderMatrix4x3(249, &TRndCameraState::GetShaderCameraMatrix().rx.x, 0, 1);

			s_screenScale[2] = pParticleGeom->GetRefractionScale();

			TRndDriver::SetPixelShaderConstant(108, s_screenScale, 0, 1, 1);



			if (m_shaderMode == RND_PARTICLE_SHADER_REFRACTION || m_shaderMode == RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC)
			{
				TRndTexture* pBlurTexture = TRndDisplayManager::GetBlurredBackBuffer(0);

				if (pBlurTexture)

					SetTexture2D(1, pBlurTexture, RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
			}



			CommonRender(pRenderable, 0, 4, 14, 93);


			pRenderable->Render();
		}



		ResetDebugHints(pRenderable);
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110c52b0 ??_GTRndMaterial_Particle@@UAEPAXI@Z



