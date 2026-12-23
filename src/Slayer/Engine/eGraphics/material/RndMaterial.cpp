#include "RenderAPI.h"
#include "RndMaterial.hpp"
#include "Material/RndTextureProcedureManager.h"
#include "../Geometry/RndVtxFormat.h"
#include "RndDriver_DX9.hpp"
#include "../system/RndParser.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "Geometry/rndRenderable.h"
#include "StdMemory.h"
#include "../../../StdGlobal/EGInterface.h"
#include "RndMaterial_IMM.h"
#include "RndMaterial_SingleTexture.h"
#include "RndMaterial_BRDF.h"
#include "RndMaterial_Specular.h"
#include "RndMaterial_NormalMap.h"
#include "RndMaterial_DualNormalMap.h"
#include "RndMaterial_LerpNormalMap.h"
#include "RndMaterial_UVsOpacityNormalMap.h"
#include "RndMaterial_GroundFog.h"
#include "RndMaterial_DualTexturedNormalMapWithBlendTexture.h"
#include "RndMaterial_NormalMapWithDualBRDF.h"
#include "RndMaterial_LerpNormalMapWithBRDF.h"
#include "RndMaterial_DualRibbonNormalMapWithBRDF.h"
#include "RndMaterial_NormalMapWithBRDF.h"
#include "RndMaterial_DualTexturedNormalMap.h"
#include "RndMaterial_TripleTexturedNormalMap.h"
#include "RndMaterial_ReflCubeNormalMap.h"
#include "RndMaterial_ReflCubeNormalMapWithBRDF.h"
#include "RndMaterial_DualTexturedReflCubeNormalMap.h"
#include "RndMaterial_DynamicWater.h"
#include "RndMaterial_Skin.h"
#include "RndMaterial_Particle_Billboard.h"
#include "RndMaterial_Particle_Normal.h"
#include "RndMaterial_Particle_Velocity.h"
#include "RndMaterial_Particle_PointSprite.h"
#include "RndMaterial_Particle_RainSplash.h"
#include "RndMaterial_Particle_Rain.h"
#include "RndMaterial_Particle_Snow.h"
#include "RndMaterial_LerpMaskBRDF.h"
#include "RndMaterial_LerpMaskNormalMap.h"
#include "RndMaterial_DisplacedNormalMap.h"
#include "RndMaterial_LerpMaskNormalMapWithBRDF.h"
#include "RndMaterial_LerpMaskSkin.h"
#include "RndMaterial_Mirror.h"
#include "RndMaterial_MoviePlayback.h"
#include "Geometry/RndImm.h"
#include "Geometry/rndModel.h"
#include "StdFile.h"
#include "StdMathHomogeneousMatrix.h"
#include "../system/RndDirectory.h"
#include "StdFileError.h"
#include "StdStatistics.h"
#include "System/RndCameraState.hpp"
#include "../VisualHints/RndVisualHint_Debug.h"
#include "Scene/RndCamera.hpp"
#include "RndTextureProcedure.h"
#include "Scene/rndLight.h"

TRndColor TRndMaterial::s_ambientTint[2] = { TRndColorConvert(1.0f, 1.0f, 1.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f) };
TRndColor TRndMaterial::s_finalTint[2] = { TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f) };
TRndColor TRndMaterial::s_finalTintDebug[2] = { TRndColorConvert(1.0f, 1.0f, 1.0f, 1.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f) };
TRndColor TRndMaterial::s_ambientNode[6] = { TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f), TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f) };
TVector4 TRndMaterial::s_uvMtx[8] = { TVector4(1.0f, 0.0f, 0.0f, 0.0f), TVector4(0.0f, 1.0f, 0.0f, 0.0f), TVector4(1.0f, 0.0f, 0.0f, 0.0f), TVector4(0.0f, 1.0f, 0.0f, 0.0f), TVector4(1.0f, 0.0f, 0.0f, 0.0f), TVector4(0.0f, 1.0f, 0.0f, 0.0f), TVector4(1.0f, 0.0f, 0.0f, 0.0f), TVector4(0.0f, 1.0f, 0.0f, 0.0f) };
TVector4 TRndMaterial::s_fogColour(1.0f, 1.0f, 1.0f, 1.0f);
TVector4 TRndMaterial::s_fogCoeffs(0.0f, 0.0f, 0.0f, 0.0f);

TRndTexture* TRndMaterial::s_pLastTexture = 0;
TRndTexture* TRndMaterial::s_pSrcShadowmap = 0;
TRectangle* TRndMaterial::s_pSrcShadowArea = 0;
TRectangle* TRndMaterial::s_pDstShadowArea = 0;
float TRndMaterial::s_fogDensity = 0.0f;
float TRndMaterial::s_fogVolNearPlane = 0.0f;
bool TRndMaterial::s_bAffectedBySunlight = false;
bool TRndMaterial::s_bUseSunlight = false;
const TRndBoneData* TRndMaterial::s_pLastBoneData = 0;
unsigned int TRndMaterial::s_lastBoneGroup = 0;
unsigned int TRndMaterial::s_numProjectors = 0;
unsigned int TRndMaterial::s_numPerPixels = 0;
unsigned int TRndMaterial::s_numProjectorsUncapped = 0;
unsigned int TRndMaterial::s_numPerPixelsUncapped = 0;
TRndColor TRndMaterial::s_sunLightColor;
TVector TRndMaterial::s_sunLightDirection;
TVector4 TRndMaterial::s_lightShadowAttenuationFactors[5];
TRndMaterialBlendParams TRndMaterial::s_blendParams[7] = { TRndMaterialBlendParams(D3DBLEND_ONE, D3DBLEND_ZERO, D3DBLENDOP_ADD), TRndMaterialBlendParams(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA, D3DBLENDOP_ADD), TRndMaterialBlendParams(D3DBLEND_ZERO, D3DBLEND_SRCCOLOR, D3DBLENDOP_ADD), TRndMaterialBlendParams(D3DBLEND_ONE, D3DBLEND_ONE, D3DBLENDOP_ADD), TRndMaterialBlendParams(D3DBLEND_ONE, D3DBLEND_ONE, D3DBLENDOP_REVSUBTRACT), TRndMaterialBlendParams(D3DBLEND_SRCALPHA, D3DBLEND_ONE, D3DBLENDOP_ADD), TRndMaterialBlendParams(D3DBLEND_DESTCOLOR, D3DBLEND_ONE, D3DBLENDOP_ADD) };






// GLOBAL: SHH 0x11900978
unsigned int TRndMaterial::s_colWriteMask = 0xF; const char* gpMaterialTypeStrings[RND_MATERIAL_NUMTYPES] =
{
	"$$NULL$$",
	"IMM",
	"SingleTexture",
	"BRDF",
	"Specular",
	"NormalMap",
	"DualNormalMap",
	"NormalMapWithBRDF",
	"DualTexturedNormalMap",
	"TripleTexturedNormalMap",
	"LerpNormalMap",
	"UVsOpacityNormalMap",
	"GroundFog",
	"DualTexturedNormalMapWithBlendTexture",
	"NormalMapWithDualBRDF",
	"LerpNormalMapWithBRDF",
	"DualRibbonNormalMapWithBRDF",
	"ReflCubeNormalMap",
	"ReflCubeNormalMapWithBRDF",
	"DualTexturedReflCubeNormalMap",
	"Skin",
	"DynamicWater",
	"Mirror",
	"ParticleBillboard",
	"ParticleNormal",
	"ParticleVelocity",
	"ParticlePointSprite",
	"ParticlePointRainSplash",
	"ParticleRain",
	"ParticlePointSnow",
	"ScreenFog",
	"LerpMaskBRDF",
	"LerpMaskNormalMap",
	"DisplacedNormalMap",
	"LerpMaskNormalMapWithBRDF",
	"LerpMaskSkin",
	"MoviePlayback",
};






float TRndMaterial::s_fogVolFarPlane = 1000.0f;
// GLOBAL: SHH 0x11900a10
const char* gpMaterialSortGroupStrings[RND_MATERIAL_SORTGROUP_NUMTYPES] =
{
	"RND_MATERIAL_SORTGROUP_DEFAULT",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT",
	"RND_MATERIAL_SORTGROUP_DECAL0",
	"RND_MATERIAL_SORTGROUP_DECAL1",
	"RND_MATERIAL_SORTGROUP_DECAL2",
	"RND_MATERIAL_SORTGROUP_DECAL3",
	"RND_MATERIAL_SORTGROUP_DECAL4",
	"RND_MATERIAL_SORTGROUP_DECAL5",
	"RND_MATERIAL_SORTGROUP_DECAL6",
	"RND_MATERIAL_SORTGROUP_DECAL7",
	"RND_MATERIAL_SORTGROUP_HAIR0",
	"RND_MATERIAL_SORTGROUP_HAIR1",
	"RND_MATERIAL_SORTGROUP_HAIR2",
	"RND_MATERIAL_SORTGROUP_HAIR3",
	"RND_MATERIAL_SORTGROUP_HAIR4",
	"RND_MATERIAL_SORTGROUP_HAIR5",
	"RND_MATERIAL_SORTGROUP_HAIR6",
	"RND_MATERIAL_SORTGROUP_HAIR7",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT0",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT1",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT2",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT3",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT4",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT5",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT6",
	"RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT7",
	"RND_MATERIAL_SORTGROUP_OVERLAY0",
	"RND_MATERIAL_SORTGROUP_OVERLAY1",
	"RND_MATERIAL_SORTGROUP_OVERLAY2",
	"RND_MATERIAL_SORTGROUP_OVERLAY3",
	"RND_MATERIAL_SORTGROUP_OVERLAY4",
	"RND_MATERIAL_SORTGROUP_OVERLAY5",
	"RND_MATERIAL_SORTGROUP_OVERLAY6",
	"RND_MATERIAL_SORTGROUP_OVERLAY7",
};

// GLOBAL: SHH 0x11900a98
unsigned int gpUVAddressConversionTable[RND_UVADDRESS_NUMTYPES] = { D3DTADDRESS_WRAP, D3DTADDRESS_CLAMP, D3DTADDRESS_MIRROR, D3DTADDRESS_BORDER, D3DTADDRESS_CLAMP };






























// Returns the class name that material files use for a material type, such as "NormalMap".
TIDString TRndMaterial::EnumToString(TRndMaterialType materialTypeEnum) // FUNCTION: SHH 0x1105d860
{
	ASSERTMSG(materialTypeEnum < RND_MATERIAL_NUMTYPES, TString("Material type num out of range"));
	return TIDString(gpMaterialTypeStrings[materialTypeEnum]);
}

// Returns the material type for a class name from a material file. Asserts and returns RND_MATERIAL_NONE when
// the name is unknown.
TRndMaterialType TRndMaterial::StringToEnum(char* materialTypeString) // FUNCTION: SHH 0x1105d960
{
	TIDString matName(materialTypeString);

	for (unsigned short i = 0; i < RND_MATERIAL_NUMTYPES; ++i)
	{
		if (matName == TIDString(gpMaterialTypeStrings[i]))
			return static_cast<TRndMaterialType>(i);
	}
	ASSERTMSG(NULL, TString("Could not find material type string in table!"));
	return RND_MATERIAL_NONE;
}

// Starts as an opaque material without textures that casts shadows and culls back faces. Depth test and depth
// write are not set here; the derived class or the loaded file sets them.
TRndMaterial::TRndMaterial() // FUNCTION: SHH 0x1105db30
{
	m_name = TIDString("TRndMaterial base class");
	m_type = RND_MATERIAL_NONE;
	m_numTextures = 0;
	m_pTextures = 0;
	m_bUsingProceduralTextures = false;
	m_pResourceHandle = 0;
	m_pUAddressModes = 0;
	m_pVAddressModes = 0;
	m_pVtxFormat = 0;
	m_pVtxFormatStatic = 0;
	m_pVtxFormatStaticLightmapped = 0;
	m_pVtxFormatSkinned = 0;
	for (unsigned int i = 0; i < sizeof(m_uvVelocity) / sizeof(m_uvVelocity[0]); ++i)
	{
		m_uvVelocity[i] = 0.0f;
	}
	m_zBias = 0.0f;
	m_backfaceCull = true;
	m_alphaTestMode = RND_ALPHATEST_NONE;
	m_alphaTestThreshold = 0.004f;
	m_shadowmapCastEnable = true;
	m_shadowmapAlphaTestMode = RND_ALPHATEST_NONE;
	m_shadowmapAlphaTestThreshold = 0.004f;
	m_finalBlendMode = RND_FINALBLEND_REPLACE;
	m_flags = 0;
	m_sortingGroup = RND_MATERIAL_SORTGROUP_DEFAULT;
	m_pSortNode = 0;
	m_systemVersion = 1;
	m_classVersion = 1;






}

// Releases the textures, the procedural texture template, and the vertex formats that were created when the
// material was loaded.
TRndMaterial::~TRndMaterial() // FUNCTION: SHH 0x1105dd00
{
	TRndTextureProcedureManager::ReleaseTextureProcedureXMLTemplate(this);

	if (m_pTextures)
	{
		for (unsigned int i = 0; i < m_numTextures; ++i)
		{
			if (m_pTextures[i].IsPtrValid())
			{
				if (m_pTextures[i].GetResourceBase()->m_flags & RESOURCEFLAG_UNLOCK_DURING_MAP_UNLOAD)
				{
					m_pTextures[i].Free(false);
				}
				else if (TResourceManager::s_bUseResourceManager)
				{
					IStandard->base.pIF->Res()->Unlock(m_pTextures[i], false, false);

				}
			}
		}
		delete[] m_pTextures;
	}


	if (m_pUAddressModes)
	{
		delete[] m_pUAddressModes;
		m_pUAddressModes = 0;
	}

	if (m_pVAddressModes)
	{
		delete[] m_pVAddressModes;
		m_pVAddressModes = 0;
	}

	if (m_pVtxFormat)
	{
		TRndVtxFormat::Destroy(m_pVtxFormat);
		m_pVtxFormat = 0;
	}

	if (m_pVtxFormatStatic)
	{
		TRndVtxFormat::Destroy(m_pVtxFormatStatic);
		m_pVtxFormatStatic = 0;
	}

	if (m_pVtxFormatStaticLightmapped)
	{
		TRndVtxFormat::Destroy(m_pVtxFormatStaticLightmapped);
		m_pVtxFormatStaticLightmapped = 0;
	}

	if (m_pVtxFormatSkinned)
	{
		TRndVtxFormat::Destroy(m_pVtxFormatSkinned);
		m_pVtxFormatSkinned = 0;
	}

	m_numTextures = 0;
}

// Applies the wireframe, white texture and no-light debug settings that come from the object's hints or the
// global debug modes. Returns false if the object must be skipped: a wireframe object is left out of the depth
// pre-pass. ResetDebugHints() must follow each call.
bool TRndMaterial::ApplyDebugHints(const TRndRenderable* pRenderable, bool& bDisableProjectors) // FUNCTION: SHH 0x1105df30
{
	bool bShouldRender = true;
	TRndCamera* pCamera = TRndCameraState::GetCurrent();


	TRndDriver::FillMode_Push();
	TRndDriver::BlendEnable_Push();
	TRndDriver::AlphaTestEnable_Push();

	if (pCamera && !pCamera->IsUnk8() && TRndDriver::GetRenderMode() < RND_MODE_SHADOWMAP_BEGIN)
	{
		bool bStatesChanged = false;




		TRndVisualHint* pHint = pRenderable->m_visualHints[0].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext;
		while (pHint)
		{
			if (pHint->GetType() == RND_VISUALHINT_DEBUG)
			{



				TRndVisualHintP_Debug* pDebugHint = static_cast<TRndVisualHintP_Debug*>(pHint);

				if (pDebugHint->IsWireFrame())
				{
					if (TRndDriver::GetRenderMode() != RND_MODE_NORMAL)
						bShouldRender = false;
					else
					{
						TRndDriver::FillMode_Set(D3DFILL_WIREFRAME);
						bStatesChanged = true;
					}
				}
				if (pDebugHint->IsNoTexture())
				{
					TResource<TRndTexture>& debugTexture = TRndVisualHintP_Debug::GetDebugTexture();
					if (debugTexture.IsPtrValid())
						TRndDriver::SetTexture(0, debugTexture.GetPtr());
				}

				if (pDebugHint->IsNoLight())
				{
					bDisableProjectors = true;
				}
			}
			pHint = pHint->m_pNext;
		}


		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_WIREFRAME))
		{
			if (TRndDriver::GetRenderMode() != RND_MODE_NORMAL)
				bShouldRender = false;
			else
			{
				TRndDriver::FillMode_Set(D3DFILL_WIREFRAME);
				bStatesChanged = true;
			}
		}
		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOTEXTURE))
		{
			TResource<TRndTexture>& debugTexture = TRndVisualHintP_Debug::GetDebugTexture();
			if (debugTexture.IsPtrValid())
				TRndDriver::SetTexture(0, debugTexture.GetPtr());
		}

		if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOLIGHT))
		{

			if (pRenderable->GetRenderableType() != RND_RENDERABLE_IMMBATCH && pRenderable->GetRenderableType() != RND_RENDERABLE_PARTICLEGROUP)
			{
				bDisableProjectors = true;
			}
		}


		if (bStatesChanged)
		{
			TRndDriver::BlendEnable_Set(false);
			TRndDriver::AlphaTestEnable_Set(false);
		}
	}


	return bShouldRender;
}
// Restores the fill, blend and alpha test states that ApplyDebugHints() saved.
void TRndMaterial::ResetDebugHints(const TRndRenderable* pRenderable) // FUNCTION: SHH 0x1105e1e0
{
	TRndDriver::FillMode_Pop();
	TRndDriver::BlendEnable_Pop();
	TRndDriver::AlphaTestEnable_Pop();
}



// Reads a block of material parameters in binary form: its size, then the bytes. The caller must delete[] the
// result.
void* TRndMaterial::LoadParameterBlockFromArchiveBinary(TArchive& archive) // FUNCTION: SHH 0x1105e200
{
	unsigned int blockSize;
	archive << blockSize;
	unsigned char* block = new unsigned char[blockSize];
	archive.Serialize(block, blockSize);
	return block;


}

// Reads the parameters at the end of a material file into one packed block, in file order, and frees the
// parsing buffer. The caller must delete[] the block.
void* TRndMaterial::LoadParameterBlockFromArchiveText(TArchive& archive) // FUNCTION: SHH 0x1105e260
{

	const char* buffer = TRndParser::GetCurrentBuffer();

	TRndParserTokenType token = TRndParser::NextToken(buffer);

	ASSERTMSG(token == TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for parameter block byte length"));

	int parameterBlockByteLength = TRndParser::GetLastInteger();

	unsigned char* pParameterBlock = new unsigned char[parameterBlockByteLength];


	unsigned char* pCurrent = pParameterBlock;

	token = TRndParser::NextToken(buffer);

	while (token != TOKEN_EOF)
	{
		if (token == TOKEN_PARAMETER)
		{
			token = TRndParser::NextToken(buffer);
			switch (token)
			{
			case TOKEN_STRING:
			{	token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_STRING_CONSTANT, TString("Was expecting string constant"));


				const char* pString = TRndParser::GetLastString();
				unsigned int stringLength = strlen(pString) + 1;

				*(unsigned int*)pCurrent = stringLength;
				pCurrent += sizeof(unsigned int);
				strcpy((char*)pCurrent, pString);

				pCurrent += stringLength;

			}
				break;


			case TOKEN_ENUM:
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant"));

				*(int*)pCurrent = TRndParser::GetLastInteger();
				pCurrent += sizeof(int);

				break;




			case TOKEN_BOOL:
				token = TRndParser::NextToken(buffer);

				ASSERTMSG(token == TOKEN_TRUE || token == TOKEN_FALSE, TString("Was expecting TRUE or FALSE"));


				if (token == TOKEN_TRUE)

					*(bool*)pCurrent = true;
				else
					*(bool*)pCurrent = false;

				pCurrent += sizeof(bool);
				break;


			case TOKEN_FLOAT:
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));

				*(float*)pCurrent = TRndParser::GetLastFloat();
				pCurrent += sizeof(float);

				break;




			case TOKEN_INTEGER:
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant"));

				*(int*)pCurrent = TRndParser::GetLastInteger();
				pCurrent += sizeof(int);

				break;




			case TOKEN_COLOR:
			{	token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));
				TRndColor color;	color.r = TRndParser::GetLastFloat();
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));
				color.g = TRndParser::GetLastFloat();
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));
				color.b = TRndParser::GetLastFloat();
				token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));
				color.a = TRndParser::GetLastFloat();

				if (m_systemVersion > 1)
				{
					token = TRndParser::NextToken(buffer);
					ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant"));
					float intensity = TRndParser::GetLastFloat();
					color.r *= intensity;
					color.g *= intensity;
					color.b *= intensity;
				}




				((float*)pCurrent)[0] = color.r;
				((float*)pCurrent)[1] = color.g;
				((float*)pCurrent)[2] = color.b;
				((float*)pCurrent)[3] = color.a;

				pCurrent += sizeof(TRndColor);
			}
				break;
			}
		}





		token = TRndParser::NextToken(buffer);
	}
	delete[] buffer;
	TRndParser::SetCurrentBuffer(0);
	return pParameterBlock;
}

// Reads the class-specific parameters of a material file; only the text form is used. The caller must delete[]
// the block.
void* TRndMaterial::LoadParameterBlockFromArchive(TArchive& archive) // FUNCTION: SHH 0x1105f170
{
	return LoadParameterBlockFromArchiveText(archive);
}




// Reads the common part of a material from a binary archive: textures with their address modes, vertex formats,
// and the depth, culling, alpha test and blend settings. With ignoreTextures, the texture names are skipped
// over.
void TRndMaterial::LoadFromArchiveBinary(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1105f190
{
	archive << m_numTextures;
	SetNumTextures(m_numTextures);

	for (unsigned int i = 0; i < m_numTextures; ++i)
	{
		unsigned int textureNameLength;
		archive << textureNameLength;

		char* textureName = new char[textureNameLength];
		archive.Serialize(textureName, textureNameLength);
		if (!ignoreTextures)
		{
			m_pTextures[i] = TRndTexture::CreateFromAsset(textureName);
		}

		unsigned int uAddressModeUlong;
		archive << uAddressModeUlong;
		m_pUAddressModes[i] = static_cast<TRndUVAddressType>(uAddressModeUlong);

		unsigned int vAddressModeUlong;
		archive << vAddressModeUlong;
		m_pVAddressModes[i] = static_cast<TRndUVAddressType>(vAddressModeUlong);
	}

	m_pVtxFormat = TRndVtxFormat::LoadFromArchive(archive, true);
	m_pVtxFormatStatic = TRndVtxFormat::CreateStaticVtxFormat(m_pVtxFormat);
	m_pVtxFormatStaticLightmapped = TRndVtxFormat::CreateStaticLightmappedVtxFormat(m_pVtxFormat);
	m_pVtxFormatSkinned = TRndVtxFormat::CreateSkinnedVtxFormat(m_pVtxFormat);

	archive << m_sortingGroup;
	archive << m_zTest;
	archive << m_zWrite;
	archive << m_zBias;
	archive << m_backfaceCull;

	unsigned int alphaTestModeUlong;
	archive << alphaTestModeUlong;
	m_alphaTestMode = static_cast<TRndAlphaTestType>(alphaTestModeUlong);

	archive << m_alphaTestThreshold;

	unsigned int finalBlendModeUlong;
	archive << finalBlendModeUlong;
	m_finalBlendMode = static_cast<TRndFinalBlendType>(finalBlendModeUlong);

	if (m_alphaTestThreshold == 0.0)
		m_alphaTestThreshold = 0.004f;
	if (m_shadowmapAlphaTestThreshold == 0.0)
		m_shadowmapAlphaTestThreshold = 0.004f;

















}

// Marks the object as opaque if this material does not blend, and keeps it out of the depth pre-pass if the
// material blends or does not test or write depth.
void TRndMaterial::AttachCommonToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x1105f3f0
{

	enum { NO_Z_PREPASS = 0x20000000, OPAQUE_MATERIAL = 0x10000000 };
	pRenderable->m_stateFlags -= NO_Z_PREPASS;
	pRenderable->m_stateFlags -= OPAQUE_MATERIAL;



	if (!m_zTest)
	{
		pRenderable->DisableZPrePass();
	}




	if (!m_zWrite)
	{
		pRenderable->DisableZPrePass();
	}





	if (m_finalBlendMode != RND_FINALBLEND_REPLACE)
	{
		pRenderable->DisableZPrePass();
	}
	if (IsOpaque())
	{
		pRenderable->m_stateFlags += OPAQUE_MATERIAL;
	}
}

// Reads the whole archive into a new zero-terminated buffer and makes it the parser's current buffer.
void TRndMaterial::LoadFromArchiveTextInParsingBuffer(TArchive& archive) // FUNCTION: SHH 0x1105f4d0
{
	unsigned int bufferLength = archive.Length();
	char* buffer = new char[bufferLength + 1];
	archive.Serialize(buffer, bufferLength);
	buffer[bufferLength] = 0;
	TRndParser::SetCurrentBuffer(buffer);


}

// Reads the common part of a material from its text form, up to the parameter block. In files that do not say
// whether the material casts shadows, only an opaque material does.
void TRndMaterial::LoadFromArchiveText(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x1105f540
{
	unsigned int numUVChannels = 0;
	unsigned int currentUChannel = 0;
	unsigned int currentVChannel = 0;

	const char* buffer = TRndParser::GetCurrentBuffer();
	if (!buffer)
	{


		LoadFromArchiveTextInParsingBuffer(archive);
		buffer = TRndParser::GetCurrentBuffer();
	}

	TRndParser::Init();
	bool bLegacyShadowMap = true;

	TRndParserTokenType token = TRndParser::NextToken(buffer);
	while (token != TOKEN_PARAMETERBLOCKBYTELENGTH) {
		switch (token) {
		case TOKEN_NAME: {
			TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_STRING_CONSTANT, TString("Was expecting string constant for the material name"));

			char* pString = TRndParser::GetLastString();
			m_name = TIDString(pString);
		}
			break;


		case TOKEN_CLASS:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_STRING_CONSTANT, TString("Was expecting string constant for the material class"));
			char* pString = TRndParser::GetLastString();
			TRndMaterialType type = StringToEnum(pString);
			ASSERTMSG(type == m_type, TString("Material data loaded is for different material class!"));
		}
			break;

		case TOKEN_CLASSVERSION:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);


			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for the class version"));
			m_classVersion = TRndParser::GetLastInteger();
		}
			break;


		case TOKEN_SYSTEMVERSION:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);


			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for the system version"));
			m_systemVersion = TRndParser::GetLastInteger();
		}
			break;


		case TOKEN_USINGPROCTEXTURES:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_TRUE || token==TOKEN_FALSE, TString("Was expecting TRUE or FALSE for USING_PROCTEXTURES value"));

			if (token == TOKEN_TRUE)
				m_bUsingProceduralTextures = true;
			else
				m_bUsingProceduralTextures = false;
		}
			break;


		case TOKEN_PROCTEXTURE:
		{

			ASSERT(m_bUsingProceduralTextures);


			int sharingMode = 0;
			TRndParserTokenType token = TRndParser::NextToken(buffer);
			switch (token)
			{
			case TOKEN_PROCTEXTURE_GLOBAL:
				sharingMode = 1;
				break;
			case TOKEN_PROCTEXTURE_MATERIAL:
				sharingMode = 2;
				break;
			case TOKEN_PROCTEXTURE_MODEL:
				sharingMode = 3;
				break;
			case TOKEN_PROCTEXTURE_MESH:
				sharingMode = 4;
				break;



			default:

				ASSERTMSG(NULL, TString("Was expecting sharing mode for procedural texture"));
				break;
			}

			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token == TOKEN_STRING_CONSTANT, TString("Was expecting string constant for procedure type"));
			TRndTextureProcedure::ProcedureType procedureType = TRndTextureProcedure::GetProcedureTypeFromString(TRndParser::GetLastString());


			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token == TOKEN_STRING_CONSTANT, TString("Was expecting string constant for texture procedure path"));


			const char* pPath = TRndParser::GetLastString();
			TRndTextureProcedureManager::LoadTextureProcedureXMLTemplate(pPath, this);
		}
			break;


		case TOKEN_NUMTEXTURES:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for num textures"));
			SetNumTextures(TRndParser::GetLastInteger());
		}
			break;


		case TOKEN_TEXTURE:
		{

			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for texture ID"));
			unsigned short textureID = TRndParser::GetLastInteger();
			ASSERTMSG(textureID < m_numTextures, TErrorString("Material references texture index outside of texture range!"));

			TRndParserTokenType token = TRndParser::NextToken(buffer);
			switch (token)
			{
			case TOKEN_WRAP:
				m_pUAddressModes[textureID] = RND_UVADDRESS_WRAP;
				break;

			case TOKEN_CLAMP:
				m_pUAddressModes[textureID] = RND_UVADDRESS_CLAMP;
				break;

			case TOKEN_MIRROR:
				m_pUAddressModes[textureID] = RND_UVADDRESS_MIRROR;
				break;

			case TOKEN_BORDER:
				m_pUAddressModes[textureID] = RND_UVADDRESS_BORDER;
				break;

			case TOKEN_NONE:
				m_pUAddressModes[textureID] = RND_UVADDRESS_NONE;
				break;

			default:
				ASSERTMSG(NULL, TString("Was expecting U address mode"));
				break;
			}
			token = TRndParser::NextToken(buffer);
			switch (token)
			{
			case TOKEN_WRAP:
				m_pVAddressModes[textureID] = RND_UVADDRESS_WRAP;
				break;

			case TOKEN_CLAMP:
				m_pVAddressModes[textureID] = RND_UVADDRESS_CLAMP;
				break;

			case TOKEN_MIRROR:
				m_pVAddressModes[textureID] = RND_UVADDRESS_MIRROR;
				break;

			case TOKEN_BORDER:
				m_pVAddressModes[textureID] = RND_UVADDRESS_BORDER;
				break;

			case TOKEN_NONE:
				m_pVAddressModes[textureID] = RND_UVADDRESS_NONE;
				break;

			default:
				ASSERTMSG(NULL, TString("Was expecting V address mode"));
				break;
			}
			token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_STRING_CONSTANT, TString("Was expecting string constant for texture path"));

			if (!ignoreTextures)
				m_pTextures[textureID] = TRndTexture::CreateFromAsset(TRndParser::GetLastString());
		}
			break;


		case TOKEN_SORTINGGROUP:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for sorting group"));
			m_sortingGroup = TRndParser::GetLastInteger();
		}
			break;

		case TOKEN_NUMREQUIREDUVCHANNELS:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for num UV channels"));

			numUVChannels = TRndParser::GetLastInteger();
		}
			break;

		case TOKEN_UVELOCITY:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant for U velocity"));
			m_uvVelocity[currentUChannel * 2] = TRndParser::GetLastFloat();
			currentUChannel++;
		}
			break;


		case TOKEN_VVELOCITY:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant for V velocity"));
			m_uvVelocity[currentVChannel * 2 + 1] = TRndParser::GetLastFloat();
			currentVChannel++;
		}
			break;


		case TOKEN_ZTEST:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_TRUE || token==TOKEN_FALSE, TString("Was expecting TRUE or FALSE for ztest value"));


			if (token == TOKEN_TRUE)
				m_zTest = true;
			else
				m_zTest = false;
		}
			break;


		case TOKEN_ZWRITE:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_TRUE || token==TOKEN_FALSE, TString("Was expecting TRUE or FALSE for zwrite value"));


			if (token == TOKEN_TRUE)
				m_zWrite = true;
			else
				m_zWrite = false;
		}
			break;


		case TOKEN_ZBIAS:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant for zbias threshold"));
			m_zBias = TRndParser::GetLastFloat();

			m_zBias *= -1.0;
		}
			break;



		case TOKEN_BACKFACECULL:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_TRUE || token==TOKEN_FALSE, TString("Was expecting TRUE or FALSE for backfacecull value"));


			if (token == TOKEN_TRUE)
				m_backfaceCull = true;
			else
				m_backfaceCull = false;
		}
			break;


		case TOKEN_ALPHATESTMODE:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			switch (token)
			{
			case TOKEN_GREATER:
				m_alphaTestMode = RND_ALPHATEST_GREATER;
				break;

			case TOKEN_LESS:
				m_alphaTestMode = RND_ALPHATEST_LESS;
				break;

			case TOKEN_NONE:
				m_alphaTestMode = RND_ALPHATEST_NONE;
				break;

			default:
				ASSERTMSG(NULL, TString("Unrecognized alpha test mode"));
				break;
			}
		}
			break;

		case TOKEN_ALPHATESTTHRESHOLD:
			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant for alpha test threshold"));
			m_alphaTestThreshold = TRndParser::GetLastFloat();
			if (m_alphaTestThreshold > 1.0)
				m_alphaTestThreshold = 1.0f;
			break;



		case TOKEN_SHADOWMAPCASTENABLE:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_TRUE || token==TOKEN_FALSE, TString("Was expecting TRUE or FALSE for shadowmap cast enable value"));


			if (token == TOKEN_TRUE)
				m_shadowmapCastEnable = true;
			else
				m_shadowmapCastEnable = false;
			bLegacyShadowMap = false;
		}
			break;


		case TOKEN_SHADOWMAPALPHATESTMODE:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			switch (token)
			{
			case TOKEN_GREATER:
				m_shadowmapAlphaTestMode = RND_ALPHATEST_GREATER;
				break;

			case TOKEN_LESS:
				m_shadowmapAlphaTestMode = RND_ALPHATEST_LESS;
				break;

			case TOKEN_NONE:
				m_shadowmapAlphaTestMode = RND_ALPHATEST_NONE;
				break;

			default:
				ASSERTMSG(NULL, TString("Unrecognized shadowmap alpha test mode"));
				break;
			}
		}
			break;

		case TOKEN_SHADOWMAPALPHATESTTHRESHOLD:
			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_FLOAT_CONSTANT, TString("Was expecting float constant for shadowmap alpha test threshold"));
			m_shadowmapAlphaTestThreshold = TRndParser::GetLastFloat();
			if (m_shadowmapAlphaTestThreshold > 1.0)
				m_shadowmapAlphaTestThreshold = 1.0f;
			break;



		case TOKEN_FINALBLEND:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);

			switch (token)
			{
			case TOKEN_REPLACE:
				m_finalBlendMode = RND_FINALBLEND_REPLACE;
				break;

			case TOKEN_MULTIPLY:
				m_finalBlendMode = RND_FINALBLEND_MULTIPLY;
				break;

			case TOKEN_ADD:
				m_finalBlendMode = RND_FINALBLEND_ADD;
				break;

			case TOKEN_SUBTRACT:
				m_finalBlendMode = RND_FINALBLEND_SUBTRACT;
				break;

			case TOKEN_ALPHA:
				m_finalBlendMode = RND_FINALBLEND_ALPHA;
				break;

			case TOKEN_MULTIPLYADD:
				m_finalBlendMode = RND_FINALBLEND_MULTIPLY_ADD;
				break;

			case TOKEN_ADDALPHA:
				m_finalBlendMode = RND_FINALBLEND_ADD_ALPHA;
				break;

			default:
				ASSERTMSG(NULL, TString("Unrecognized final blend mode"));
				break;
			}
		}
			break;

		case TOKEN_VTXFORMATBLOCKSIZE:
		{	TRndParserTokenType token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for vtx format block size"));



			unsigned int vtxFormatBlockSize = TRndParser::GetLastInteger();

			const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

			TArchiveWriteFile writeArchive(fileHandle, false);
			for (unsigned int i = 0; i < vtxFormatBlockSize; i++)
			{	token = TRndParser::NextToken(buffer);
				ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant while reading vtx format block"));
				unsigned char byte = TRndParser::GetLastInteger();
				writeArchive << byte;
			}
			const TStdFileHandle* fileHandle2 = StdFile::MemoryFileOpen(ReadAccess, StdFile::MemoryFileQueryData(fileHandle), StdFile::Length(fileHandle));
			TArchiveReadFile readArchive(fileHandle2, false);



			m_pVtxFormat = TRndVtxFormat::LoadFromArchive(readArchive, true);
			m_pVtxFormatStatic = TRndVtxFormat::CreateStaticVtxFormat(m_pVtxFormat);
			m_pVtxFormatStaticLightmapped = TRndVtxFormat::CreateStaticLightmappedVtxFormat(m_pVtxFormat);
			m_pVtxFormatSkinned = TRndVtxFormat::CreateSkinnedVtxFormat(m_pVtxFormat);
			StdFile::MemoryFileClose(fileHandle2);
			StdFile::MemoryFileClose(fileHandle);
		}
			break;
		}
		token = TRndParser::NextToken(buffer);
	}


	if (bLegacyShadowMap && m_finalBlendMode != RND_FINALBLEND_REPLACE)
		m_shadowmapCastEnable = false;

	if (m_alphaTestThreshold == 0.0)
		m_alphaTestThreshold = 0.004f;



	if (m_shadowmapAlphaTestThreshold == 0.0)
		m_shadowmapAlphaTestThreshold = 0.004f;


}

// Returns the material type named in the parser's current buffer, or RND_MATERIAL_NONE if the header names
// none.
TRndMaterialType TRndMaterial::FindMaterialTypeFromParsingBuffer() // FUNCTION: SHH 0x11061ae0
{
	TRndMaterialType type = RND_MATERIAL_NONE;

	const char* buffer = TRndParser::GetCurrentBuffer();


	TRndParser::Init();

	TRndParserTokenType token = TRndParser::NextToken(buffer);
	while (token != TOKEN_PARAMETERBLOCKBYTELENGTH)
	{
		switch (token)
		{
		case TOKEN_CLASS:
		{	token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_STRING_CONSTANT, TString("Was expecting string constant for the material class"));
			char* pString = TRndParser::GetLastString();
			type = StringToEnum(pString);
		}	break;
		}

		token = TRndParser::NextToken(buffer);
	}

	return type;
}

// Finds the system and class version in the parser's current buffer. A version that the file does not contain
// is left unchanged.
void TRndMaterial::FindMaterialSysAndClassVersionsFromParsingBuffer(unsigned int& sysVersion, unsigned int& classVersion) // FUNCTION: SHH 0x11061c30
{
	const char* buffer = TRndParser::GetCurrentBuffer();


	TRndParser::Init();

	TRndParserTokenType token = TRndParser::NextToken(buffer);
	while (token != TOKEN_PARAMETERBLOCKBYTELENGTH)
	{
		switch (token)
		{
		case TOKEN_SYSTEMVERSION:
			token = TRndParser::NextToken(buffer);

			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for the material system version"));
			sysVersion = TRndParser::GetLastInteger();
			break;

		case TOKEN_CLASSVERSION:


			token = TRndParser::NextToken(buffer);
			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for the material class version"));
			classVersion = TRndParser::GetLastInteger();
			break;
		}


		token = TRndParser::NextToken(buffer);
	}
}

// Loads the common part of the material and warns about probable mistakes: an opaque material that does not
// write depth, or one that shows back faces although it has no alpha test.
void TRndMaterial::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11061e30
{

	LoadFromArchiveText(archive, ignoreTextures);




	if (m_finalBlendMode == RND_FINALBLEND_REPLACE && !m_zWrite)
	{


		Warning(WARNING_MiscArt, TErrorString("**** Material '%s' has potentially incorrect zWrite mode!!!! ****", archive.GetName()));
	}

	if (m_finalBlendMode == RND_FINALBLEND_REPLACE && m_alphaTestMode == RND_ALPHATEST_NONE && m_backfaceCull != true)
	{


		Warning(WARNING_MiscArt, TErrorString("**** Material '%s' has back-face culling disabled!!!! This will break lighting AND make rendering inefficient! ****", archive.GetName()));
	}
}

// Creates an empty material object of the class that belongs to the type. Asserts and returns null for a type
// without a class, such as RND_MATERIAL_SCREENFOG.
TRndMaterial* TRndMaterial::CreateMaterialByType(TRndMaterialType materialType) // FUNCTION: SHH 0x11061f70
{
	switch (materialType)
	{
		case RND_MATERIAL_IMM:
			return new TRndMaterial_IMM;

		case RND_MATERIAL_SINGLETEXTURE:
			return new TRndMaterial_SingleTexture;

		case RND_MATERIAL_BRDF:
			return new TRndMaterial_BRDF;

		case RND_MATERIAL_SPECULAR:
			return new TRndMaterial_Specular;

		case RND_MATERIAL_NORMALMAP:
			return new TRndMaterial_NormalMap;

		case RND_MATERIAL_DUALNORMALMAP:
			return new TRndMaterial_DualNormalMap;

		case RND_MATERIAL_LERPNORMALMAP:
			return new TRndMaterial_LerpNormalMap;

		case RND_MATERIAL_UVSOPACITYNORMALMAP:
			return new TRndMaterial_UVsOpacityNormalMap;

		case RND_MATERIAL_GROUNDFOG:
			return new TRndMaterial_GroundFog;

		case RND_MATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE:
			return new TRndMaterial_DualTexturedNormalMapWithBlendTexture;

		case RND_MATERIAL_NORMALMAPWITHDUALBRDF:
			return new TRndMaterial_NormalMapWithDualBRDF;

		case RND_MATERIAL_LERPNORMALMAPWITHBRDF:
			return new TRndMaterial_LerpNormalMapWithBRDF;

		case RND_MATERIAL_DUALRIBBONNORMALMAPWITHBRDF:
			return new TRndMaterial_DualRibbonNormalMapWithBRDF;

		case RND_MATERIAL_NORMALMAPWITHBRDF:
			return new TRndMaterial_NormalMapWithBRDF;

		case RND_MATERIAL_DUALTEXTUREDNORMALMAP:
			return new TRndMaterial_DualTexturedNormalMap;

		case RND_MATERIAL_TRIPLETEXTUREDNORMALMAP:
			return new TRndMaterial_TripleTexturedNormalMap;

		case RND_MATERIAL_REFLCUBENORMALMAP:
			return new TRndMaterial_ReflCubeNormalMap;

		case RND_MATERIAL_REFLCUBENORMALMAPWITHBRDF:
			return new TRndMaterial_ReflCubeNormalMapWithBRDF;

		case RND_MATERIAL_DUALTEXTUREDREFLCUBENORMALMAP:
			return new TRndMaterial_DualTexturedReflCubeNormalMap;

		case RND_MATERIAL_DYNAMICWATER:
			return new TRndMaterial_DynamicWater;

		case RND_MATERIAL_SKIN:
			return new TRndMaterial_Skin;

		case RND_MATERIAL_PARTICLE_BILLBOARD:
			return new TRndMaterial_Particle_Billboard;

		case RND_MATERIAL_PARTICLE_NORMAL:
			return new TRndMaterial_Particle_Normal;

		case RND_MATERIAL_PARTICLE_VELOCITY:
			return new TRndMaterial_Particle_Velocity;

		case RND_MATERIAL_PARTICLE_POINTSPRITE:
			return new TRndMaterial_Particle_PointSprite;

		case RND_MATERIAL_PARTICLE_RAINSPLASH:
			return new TRndMaterial_Particle_RainSplash;

		case RND_MATERIAL_PARTICLE_RAIN:
			return new TRndMaterial_Particle_Rain;

		case RND_MATERIAL_PARTICLE_SNOW:
			return new TRndMaterial_Particle_Snow;

		case RND_MATERIAL_LERPMASKBRDF:
			return new TRndMaterial_LerpMaskBRDF;

		case RND_MATERIAL_LERPMASKNORMALMAP:
			return new TRndMaterial_LerpMaskNormalMap;

		case RND_MATERIAL_DISPLACEDNORMALMAP:
			return new TRndMaterial_DisplacedNormalMap;

		case RND_MATERIAL_LERPMASKNORMALMAPWITHBRDF:
			return new TRndMaterial_LerpMaskNormalMapWithBRDF;

		case RND_MATERIAL_LERPMASKSKIN:
			return new TRndMaterial_LerpMaskSkin;

		case RND_MATERIAL_MIRROR:
			return new TRndMaterial_Mirror;

		case RND_MATERIAL_MOVIEPLAYBACK:
			return new TRndMaterial_MoviePlayback;

	}
	ASSERTMSG(NULL, TString("Unrecognized material type"));

	return 0;
}


// Creates an empty material object from the class name used in material files.
TRndMaterial* TRndMaterial::CreateMaterialByTypeName(char* pMaterialTypeName) // FUNCTION: SHH 0x11062e70
{
	return CreateMaterialByType(StringToEnum(pMaterialTypeName));
}


// Creates a material of the class that the file names and loads it, textures included.
TRndMaterial* TRndMaterial::CreateMaterialFromArchive(TArchive& archive) // FUNCTION: SHH 0x11062e90
{





	LoadFromArchiveTextInParsingBuffer(archive);
	TRndMaterialType materialType = FindMaterialTypeFromParsingBuffer();

























	TRndMaterial* newMaterial = CreateMaterialByType(materialType);









	unsigned int sysVersion, classVersion;
	FindMaterialSysAndClassVersionsFromParsingBuffer(sysVersion, classVersion);
	newMaterial->LoadFromArchive(archive, false);

	return newMaterial;
}


// Resource manager callback: loads a material file and counts its memory under "Materials".
void* TRndMaterial::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x11062ef0
{
	TMemoryGroup group;
	bool bHeapPushed = false; // R36: Retail sets this flag for FX/UI resources and never reads it.
	const bool bPushNewGroup = IStandard->base.pIF->Res()->QueryResourceMemCategory(filename.GetPath(), "Materials", group);
	if (bPushNewGroup) Mem_PushCategory("Materials", group);
	switch (group) { case MEMORYGROUP_FX_UI: bHeapPushed = true; break; }
	TRndMaterial* material = CreateMaterialFromArchive(archive);
	if (bPushNewGroup) Mem_PopCategory("Materials");
	return material;
}

// Resource manager callback: deletes a loaded material; null is allowed.
void TRndMaterial::Resource_Unload(void* pData) // FUNCTION: SHH 0x11062f80
{
	TRndMaterial* pMaterial = static_cast<TRndMaterial*>(pData);
	if (pMaterial) { delete pMaterial; }
}
// Resource manager callback: lists the textures that a material file needs, without loading the material.
void TRndMaterial::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x11062fd0
{
	unsigned int fileSize = archive.Length();
	char* buffer = new char[fileSize + 1];
	archive.Serialize(buffer, fileSize);
	buffer[fileSize] = 0;

	TRndParser::SetCurrentBuffer(buffer);
	TRndParser::Init();

	bool foundTexture = false;
	bool finished = false;
	TRndParserTokenType token = TRndParser::NextToken(buffer);

	while (token != TOKEN_PARAMETERBLOCKBYTELENGTH && !finished)
	{
		switch (token)
		{
		case TOKEN_TEXTURE:
		{
			foundTexture = true;
			token = TRndParser::NextToken(buffer);




			ASSERTMSG(token==TOKEN_INTEGER_CONSTANT, TString("Was expecting integer constant for texture ID"));

			TRndParserTokenType tokenInternal = TRndParser::NextToken(buffer);
			tokenInternal = TRndParser::NextToken(buffer);
			tokenInternal = TRndParser::NextToken(buffer);



			ASSERTMSG(tokenInternal==TOKEN_STRING_CONSTANT, TString("Was expecting string constant for texture path"));

			TFileDependency& fileDep = fileDependencies.AddAndGet(TFileDependency());
			fileDep.m_iStreamGroup = IStandard->base.pIF->Res()->QueryStreamingGroup();
			fileDep.m_iFileType = RESOURCETYPE_TEXTURE;
			fileDep.m_strFileName = TIDString(TRndParser::GetLastString());
		}
			break;
		default:
			if (foundTexture)
				finished = true;
			break;
		}
		token = TRndParser::NextToken(buffer);
	}

	delete[] buffer;
	TRndParser::SetCurrentBuffer(0);









}

// Returns the named material, locked in the resource manager; a missing one becomes "__missingMaterial.mat".
TResource<TRndMaterial> TRndMaterial::CreateFromAsset(const char* assetName) // FUNCTION: SHH 0x11063330
{
	TResource<TRndMaterial> pMaterial;
	if (TResourceManager::s_bUseResourceManager)
	{
		IStandard->base.pIF->Res()->GetResource(pMaterial, assetName, RESOURCETYPE_MATERIAL);
		IStandard->base.pIF->Res()->Lock(pMaterial.m_pResBase, 0);
	}
	else
	{
		TString materialPath;
		TString materialFilename;
		TString materialName(assetName);
		bool found = TRndDirectory::GetPathOfFilename(materialPath, materialName);
		if (found)
		{
			materialFilename = materialPath + materialName;
			const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, *materialFilename, false);



			ASSERTMSG(StdFile::GetError(fileHandle) == STDFILE_SUCCESS, TString("Couldnt open material file"));
			TArchiveReadFile tArchive(fileHandle, false);
			pMaterial.Allocate(CreateMaterialFromArchive(tArchive), RESOURCETYPE_MATERIAL);
			StdFile::Close(fileHandle);
		}
	}

	if (!pMaterial.IsPtrValid())
	{
		Warning(WARNING_MiscArt, TString("Missing material: %s\n", assetName));
		TString defaultMaterialName("__missingMaterial.mat");
		if (TResourceManager::s_bUseResourceManager)
		{
			IStandard->base.pIF->Res()->BeginStreamGroup(-1);
			IStandard->base.pIF->Res()->GetResource(pMaterial, defaultMaterialName, RESOURCETYPE_MATERIAL);
			IStandard->base.pIF->Res()->Lock(pMaterial.m_pResBase, 0);
			IStandard->base.pIF->Res()->EndStreamGroup();
		}
		else
		{
			TString materialPath;
			TString materialFilename;
			bool found = TRndDirectory::GetPathOfFilename(materialPath, TString(defaultMaterialName));
			if (found)
			{
				materialFilename = materialPath + defaultMaterialName;
				const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, *materialFilename, false);







				ASSERTMSG(StdFile::GetError(fileHandle) == STDFILE_SUCCESS, TString("Couldnt open default material file"));
				TArchiveReadFile tArchive(fileHandle, false);
				pMaterial.Allocate(CreateMaterialFromArchive(tArchive), RESOURCETYPE_MATERIAL);
				StdFile::Close(fileHandle);
			}
		}


		ASSERTMSG(pMaterial.IsPtrValid(), TString("Failed to load default material (to replace missing material)"));
	}

	pMaterial->m_pResourceHandle = pMaterial;
	return pMaterial;






}
static const TVector4 s_fogBodgeAdditive(0.0f, 0.0f, 0.0f, 0.0f);
static const TVector4 s_fogBodgeMultiplicative(1.0f, 1.0f, 1.0f, 1.0f);
void TRndMaterial::SetupFogConstants(const unsigned int fogCoeffReg, const unsigned int fogColReg, TRndFinalBlendType finalBlendType) // FUNCTION: SHH 0x11063b80
{
	// Multiplied and additive blends fog towards their own colours instead of s_fogColour.
	const float* pFogColour = &s_fogColour.x;
	switch (finalBlendType)
	{
	case RND_FINALBLEND_ADD:
	case RND_FINALBLEND_SUBTRACT:
	case RND_FINALBLEND_ADD_ALPHA:
		pFogColour = &s_fogBodgeAdditive.x;
		break;
	case RND_FINALBLEND_MULTIPLY:
		pFogColour = &s_fogBodgeMultiplicative.x;
		break;
	}

	TRndDriver::SetVertexShaderConstant(fogCoeffReg, &s_fogCoeffs.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(fogColReg, pFogColour, 0, 1, 1);

}


// Sets the render states that all material classes share. The normal pass gets the material's culling, alpha
// test, blending and depth settings, the camera position and the fog; all other passes just cull back faces.
// Also moves the scrolling UVs on and counts the material switch for the statistics.
void TRndMaterial::EnableCommon(const unsigned int renderMode, const unsigned int eyePosReg, const unsigned int eyeDirReg, const unsigned int fogCoeffReg, const unsigned int fogColReg) // FUNCTION: SHH 0x11063c30
{
	switch (renderMode)
	{
	case 0:
	{
		static TStatisticsManager::TStatisticsNode* pStatNode = 0;
		static TIDString statName("Normal Rendering - Material Switches");
		pStatNode = TStatisticsManager::Increment(pStatNode, statName, ESTATCATEGORY_RENDER_MATERIALS, 1);
		if (m_finalBlendMode == RND_FINALBLEND_REPLACE)
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("Normal Rendering - Opaque");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
		else
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("Normal Rendering - Transparent");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
	}
		break;
	case 5:
	case 6:
	{
		static TStatisticsManager::TStatisticsNode* pStatNode = 0;
		static TIDString statName("Shadowmap Rendering - Material Switches");
		pStatNode = TStatisticsManager::Increment(pStatNode, statName, ESTATCATEGORY_RENDER_MATERIALS, 1);
		if (m_finalBlendMode == RND_FINALBLEND_REPLACE)
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("Shadowmap Rendering - Opaque");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
		else
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("Shadowmap Rendering - Transparent");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
	}
		break;
	case 2:
	case 3:
	{
		static TStatisticsManager::TStatisticsNode* pStatNode = 0;
		static TIDString statName("ZPrepass Rendering - Material Switches");
		pStatNode = TStatisticsManager::Increment(pStatNode, statName, ESTATCATEGORY_RENDER_MATERIALS, 1);
		if (m_finalBlendMode == RND_FINALBLEND_REPLACE && m_alphaTestMode == RND_ALPHATEST_NONE)
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("ZPrepass Rendering - Opaque");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
		else
		{
			static TStatisticsManager::TStatisticsNode* pStatNode2 = 0;
			static TIDString statName2("ZPrepass Rendering - Transparent/Alpha");
			pStatNode2 = TStatisticsManager::Increment(pStatNode2, statName2, ESTATCATEGORY_RENDER_MATERIALS, 1);
		}
	}
		break;
	}

	if (renderMode == 0)
	{
		TRndDriver::CullMode_Set(m_backfaceCull ? 2 : 1);

		const TMatrix4& camMtx = TRndCameraState::GetCameraMatrix();
		TRndDriver::SetPixelShaderConstant(eyePosReg, reinterpret_cast<const float*>(&camMtx.rl), 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(eyeDirReg, reinterpret_cast<const float*>(&camMtx.rz), 0, 1, 1);

		SetupFogConstants(fogCoeffReg, fogColReg, m_finalBlendMode);

		TRndDriver::AlphaTestEnable_Set(m_alphaTestMode != RND_ALPHATEST_NONE);
		if (m_alphaTestMode == RND_ALPHATEST_LESS)
		{
			TRndDriver::AlphaFunc_Set(2, m_alphaTestThreshold);
		}
		else if (m_alphaTestMode == RND_ALPHATEST_GREATER)
		{
			TRndDriver::AlphaFunc_Set(7, m_alphaTestThreshold);
		}

		SetBlendMode(m_finalBlendMode); static float s_zBiasSlope = -1.0f; // GLOBAL: SHH 0x11900b00
		TRndDriver::DepthTest_Set(m_zTest, m_zWrite);
		TRndDriver::ZBias_Set(m_zBias, m_zBias != 0.0 ? s_zBiasSlope : 0.0f);
	}
	else
	{
		TRndDriver::CullMode_Set(2);
	}

	ProcessUVModMapper();
}





// Sets the shader constants for one object: the camera matrix, its world matrix (identity for geometry that is
// already in world space), its bone matrices and its fog density. Bone matrices are uploaded only when the bone
// group differs from the last one.
void TRndMaterial::CommonRender(TRndRenderable* pRenderable, const unsigned int worldViewProjMtxConstID, const unsigned int worldMtxConstID, const unsigned int skinningMtxConstID, const unsigned int fogConstReg) // FUNCTION: SHH 0x11064210
{
	bool bIgnoreTransform = false;
	if (!(pRenderable->m_stateFlags & 0x1000))
		bIgnoreTransform = (pRenderable->m_stateFlags & 0x4000800) != 0;

	TRndDriver::SetVertexShaderConstant(worldViewProjMtxConstID, reinterpret_cast<const float*>(&TRndCameraState::GetShaderScreenMatrix()), 0, 1, 4);

	const TRndDynamicRenderable* pTransformParent = pRenderable->GetTransformParent();
	if (pTransformParent && !bIgnoreTransform)
	{
		const TMatrix4* pWorldMtx = &pTransformParent->GetWorldTransform();
		static TMatrix4x4 worldMtx;
		worldMtx.rx.x = pWorldMtx->rx.x;
		worldMtx.rx.y = pWorldMtx->ry.x;
		worldMtx.rx.z = pWorldMtx->rz.x;
		worldMtx.rx.w = pWorldMtx->rl.x;
		worldMtx.ry.x = pWorldMtx->rx.y;
		worldMtx.ry.y = pWorldMtx->ry.y;
		worldMtx.ry.z = pWorldMtx->rz.y;
		worldMtx.ry.w = pWorldMtx->rl.y;
		worldMtx.rz.x = pWorldMtx->rx.z;
		worldMtx.rz.y = pWorldMtx->ry.z;
		worldMtx.rz.z = pWorldMtx->rz.z;
		worldMtx.rz.w = pWorldMtx->rl.z;

		TRndDriver::SetVertexShaderConstant(worldMtxConstID, reinterpret_cast<const float*>(&worldMtx), 0, 1, 3);

		unsigned int boneGroupID = pRenderable->GetBoneGroupID();
		if (boneGroupID != 0xffffffff)
		{
			const TRndBoneData* pBoneData = pTransformParent->m_pBoneData;
			unsigned int numBones = pBoneData->m_pBoneGroupIndexCounts[boneGroupID];
			const unsigned int* pBoneIndices = pBoneData->m_pBoneGroupIndices[boneGroupID];
			if (s_pLastBoneData != pBoneData || s_lastBoneGroup != boneGroupID)
			{
				s_pLastBoneData = pBoneData;
				s_lastBoneGroup = boneGroupID;
				const TMatrix4* pBoneMatrices = pBoneData->m_pBoneMatrices[0];
				for (unsigned int i = 0; i < numBones; ++i)
				{
					unsigned int boneIndex = *pBoneIndices++;
					const TMatrix4* pBoneMtx = &pBoneMatrices[boneIndex];
					TMatrix4x4 boneMtx;
					boneMtx.rx.x = pBoneMtx->rx.x;
					boneMtx.rx.y = pBoneMtx->ry.x;
					boneMtx.rx.z = pBoneMtx->rz.x;
					boneMtx.rx.w = pBoneMtx->rl.x;
					boneMtx.ry.x = pBoneMtx->rx.y;
					boneMtx.ry.y = pBoneMtx->ry.y;
					boneMtx.ry.z = pBoneMtx->rz.y;
					boneMtx.ry.w = pBoneMtx->rl.y;
					boneMtx.rz.x = pBoneMtx->rx.z;
					boneMtx.rz.y = pBoneMtx->ry.z;
					boneMtx.rz.z = pBoneMtx->rz.z;
					boneMtx.rz.w = pBoneMtx->rl.z;
					TRndDriver::SetVertexShaderConstant(skinningMtxConstID, reinterpret_cast<const float*>(&boneMtx), i * 3, 3, 1);
				}
			}
		}
	}
	else
	{
		static TMatrix4x4 identityMtx(true);
		TRndDriver::SetVertexShaderConstant(worldMtxConstID, reinterpret_cast<const float*>(&identityMtx), 0, 1, 3);
	}

	float fogConstants[4] = { 0.0f, s_fogDensity };
	if (!(pRenderable->m_stateFlags & 0x2000))
		fogConstants[1] = 0.0f;

	TRndDriver::SetPixelShaderConstant(fogConstReg, fogConstants, 0, 1, 1);



































































}



// Binds the lightmap of an object that has one to texture slot 9 and then sets bUseLightmaps to true; otherwise
// the flag is left unchanged. Mesh geometry uses the lightmap of its model.
void TRndMaterial::PrepareForLightmapping(const TRndRenderable* pRenderable, TRndRenderableType renderableType, bool& bUseLightmaps) // FUNCTION: SHH 0x11064760
{
	if (pRenderable->GetLightmappedSortFlag() && TRndDisplayManager::s_useLightmaps)
	{
		TResource<TRndTexture> pLightmap;
		if (renderableType == RND_RENDERABLE_IMMBATCH)
		{
			pLightmap = static_cast<const TRndImmGeometry*>(pRenderable)->GetLightmap();

		}
		else
		{
			const TRndStaticRenderable* pParentRenderable = pRenderable->m_pParent;
			const TRndModel* pParentModel = static_cast<const TRndModel*>(pParentRenderable->m_pParent);
			pLightmap = pParentModel->GetLightmap();
		}

		if (pLightmap.IsResourceValid())
		{
			SetTexture2D(9, pLightmap.GetPtr(), RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
			bUseLightmaps = true;
		}
	}



}


// Uploads the lights of a batch to the pixel shader and binds the shadow map of the first projector. Up to 4
// projectors and one sunlight are used, plus up to 5 per-pixel lights; the sunlight always gets slot 0.
void TRndMaterial::SetLights(TRndLightBatch* pLightBatch) // FUNCTION: SHH 0x11064850
{

	s_numProjectorsUncapped = pLightBatch->m_numProjectorsUncapped;
	s_numPerPixelsUncapped = pLightBatch->m_numPerPixelsUncapped;

	s_numProjectors = 0;
	s_numPerPixels = pLightBatch->m_numPerPixels;
	s_bUseSunlight = false;




	if (pLightBatch->m_numProjectors)
	{
		TRndProjectorLight* pProjectorLight = pLightBatch->m_pProjectorLights[0]->m_pLight;
		const TRndAtlas& atlasData = pProjectorLight->m_atlas;
		TRndTexture* pShadowMap = pProjectorLight->GetRenderTarget();

		SetShadowmap(12, pShadowMap);
		SetTexture2D(15, atlasData.m_pColorTexture, RND_UVADDRESS_CLAMP, RND_UVADDRESS_CLAMP);
	}

	for (unsigned int i = 0; i < pLightBatch->m_numProjectors; ++i)
	{
		TRndProjectorLightShaderConstants* pConstants = pLightBatch->m_pProjectorLights[i];
		TRndProjectorLight* pProjectorLight = pConstants->m_pLight;
		unsigned int projectorIndex = s_numProjectors + 1;




		if (pProjectorLight->m_flags & (RND_LIGHT_FLAG_FAKE_SUNLIGHT | RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT))
		{
			projectorIndex = 0;

			s_bUseSunlight = true;
			s_sunLightDirection = pProjectorLight->GetMatrix().rz;
			s_sunLightColor = pProjectorLight->GetColor();
			s_bAffectedBySunlight = true;
		}
		else
		{

			if (projectorIndex == 5)
				break;

			++s_numProjectors;
		}

		TRndDriver::SetPixelShaderConstant(75, pConstants->m_pShaderAtlasMappingConstants, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(80, &pConstants->m_shaderAttenuationConstants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(85, &pConstants->m_shaderShadowAtlasConstants.x, projectorIndex, 1, 1);

		const TMatrix4x4& lightMatrix = pProjectorLight->GetShaderTextureMatrix();

		TRndDriver::SetPixelShaderConstant(5, &pConstants->m_shaderColPlusBorderScaleConstants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(15, &pConstants->m_shaderPosPlusDPMinConstants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(25, &pConstants->m_shaderDirPlusIsSunlightConstants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(55, reinterpret_cast<const float*>(&lightMatrix), projectorIndex, 1, 4);
		TRndDriver::SetPixelShaderConstant(35, &pConstants->m_shaderLightInfo1Constants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(45, &pConstants->m_shaderLightInfo2Constants.x, projectorIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(90, &pConstants->m_shaderFilterConstants.x, 0, 1, 1);


		s_lightShadowAttenuationFactors[projectorIndex] = pConstants->m_shaderLightShadowAttenuationFactors;
	}




	for (unsigned int i = 0; i < pLightBatch->m_numPerPixels; ++i)
	{
		TRndPixelLight* pPixelLight = pLightBatch->m_pPerPixelLights[i];
		unsigned int perPixelIndex = i + 5;


		TRndDriver::SetPixelShaderConstant(5, &pPixelLight->GetColor().r, perPixelIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(15, &pPixelLight->GetPosition().x, perPixelIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(25, &pPixelLight->GetDirection().x, perPixelIndex, 1, 1);

		TRndDriver::SetPixelShaderConstant(35, &pPixelLight->m_shaderLightInfo1Constants.x, perPixelIndex, 1, 1);
		TRndDriver::SetPixelShaderConstant(45, &pPixelLight->m_shaderLightInfo2Constants.x, perPixelIndex, 1, 1);
	}

	{ static TIDString __s_statName("Light Combo Batches"); static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_SCENE_MANAGEMENT, 1); }
}




// Returns the name of a sorting group as text; sortGroup must be a valid one.
const char* TRndMaterial::SortingGroupTypeToString(TRndMaterialSortingGroupType sortGroup) // FUNCTION: SHH 0x11064ea0
{
	ASSERT(sortGroup >= 0 && sortGroup < RND_MATERIAL_SORTGROUP_NUMTYPES);
	return gpMaterialSortGroupStrings[sortGroup];
}
// Returns the sorting group with the given name, ignoring case; asserts and returns the default if unknown.
TRndMaterialSortingGroupType TRndMaterial::StringToSortingGroupType(const char* str) // FUNCTION: SHH 0x11064ef0
{
	for (int i = 0; i < RND_MATERIAL_SORTGROUP_NUMTYPES; ++i)
	{
		if (StrICmp(str, gpMaterialSortGroupStrings[i]) == 0)
		{
			return static_cast<TRndMaterialSortingGroupType>(i);
		}
	}

	ASSERTMSG(FALSE, TString("Couldn't convert sort group %s to enum.", str));
	return RND_MATERIAL_SORTGROUP_DEFAULT;
}
// Returns the names of all sorting groups; the list is built on the first call.
const TArray<char const *>& TRndMaterial::GetSortingGroupTypeStrings() // FUNCTION: SHH 0x11065010
{
	static TArray<const char*> strings;

	if (strings.Length() == 0)
	{
		for (int i = 0; i < RND_MATERIAL_SORTGROUP_NUMTYPES; ++i)
		{
			strings.Add(SortingGroupTypeToString(static_cast<TRndMaterialSortingGroupType>(i)));
		}
	}
	return strings;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x11066f10 ??_ETRndMaterial@@UAEPAXI@Z

// Out-of-line instances owned by this object.

// FUNCTION: SHH 0x11066f50 ?InternalSet@TRndDriver@@CA_NII@Z
// FUNCTION: SHH 0x11066fa0 ?InternalPush@TRndDriver@@CAXI@Z
// FUNCTION: SHH 0x110670b0 ?GetCurrent@TRndCameraState@@SAPAUTRndCamera@@XZ


// FUNCTION: SHH 0x110672a0 ?AlphaTestEnable_Set@TRndDriver@@SAXI@Z



// FUNCTION: SHH 0x11067580 ?InternalPop@TRndDriver@@CA_NI@Z









// FUNCTION: SHH 0x11068190 ?SetTexture2D@TRndMaterial@@SAXIPAUTRndTexture@@W4TRndUVAddressType@@1@Z
// Binds a shadow map without filtering and with clamped edges, or nothing in the null shadow map debug mode.
inline void TRndMaterial::SetShadowmap(unsigned int textureID, TRndTexture* pTexture) // FUNCTION: SHH 0x11068410
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NULLSHADOWMAPS))
		TRndDriver::DisableTexture(textureID);
	else
		TRndDriver::SetTexture(textureID, pTexture);

	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MAGFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MINFILTER, D3DTEXF_POINT);
	TRndDriver::SetSamplerState(textureID, RND_SMP_MIPFILTER, D3DTEXF_NONE);
}

// FUNCTION: SHH 0x11068560 ?IsResourceValid@?$TResource@UTRndTexture@@@@QBE_NXZ
// FUNCTION: SHH 0x11068610 ?IsLoaded@?$TResource@UTRndTexture@@@@QBE_NXZ
