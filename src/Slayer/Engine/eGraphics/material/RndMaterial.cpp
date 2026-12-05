#include "RndMaterial.hpp"
#include "RndTextureProcedureManager.h"
#include "../Geometry/RndVtxFormat.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "../system/RndParser.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdMem_Track.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "../Geometry/RndRenderable.h"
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














































// GLOBAL: SHH 0x11900978
const char* gpMaterialTypeStrings[RND_MATERIAL_NUMTYPES] =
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







// GLOBAL: SHH 0x11900a10
static const char* s_sortingGroupNames[RND_MATERIAL_SORTGROUP_NUMTYPES] =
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































TIDString TRndMaterial::EnumToString(TRndMaterialType materialTypeEnum) // FUNCTION: SHH 0x1105d860
{
	ASSERTMSG(materialTypeEnum < RND_MATERIAL_NUMTYPES, TString("Material type num out of range"));
	return TIDString(gpMaterialTypeStrings[materialTypeEnum]);
}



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



TRndMaterial::~TRndMaterial() // STUB: SHH 0x1105dd00 // The resource unlock expansion and destructor exception frame still differ.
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
					TResourceManager* pRes = IStandard->base.pIF->Res();
					pRes->Unlock(m_pTextures[i].GetResourceBase(), false, false);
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




bool TRndMaterial::ApplyDebugHints(const TRndRenderable* pRenderable, bool& bDisableProjectors) // STUB: SHH 0x1105df30 // Debug hint application needs the retail camera, fill, blend and alpha state helpers.
{






















































































	return false;
}

void TRndMaterial::ResetDebugHints(const TRndRenderable* pRenderable) // STUB: SHH 0x1105e1e0 // The state-pop calls agree and their inline expansion leaves a different caller frame.
{
	TRndDriver::FillMode_Pop();
	TRndDriver::BlendEnable_Pop();
	TRndDriver::AlphaTestEnable_Pop();
}





void* TRndMaterial::LoadParameterBlockFromArchiveBinary(TArchive& archive) // FUNCTION: SHH 0x1105e200
{
	unsigned int blockSize;
	archive << blockSize;
	unsigned char* block = new unsigned char[blockSize];
	archive.Serialize(block, blockSize);
	return block;


}



void* TRndMaterial::LoadParameterBlockFromArchiveText(TArchive& archive) // STUB: SHH 0x1105e260 // The text parameter parser needs reconstruction and the shared declaration is private.
{











































































































































	return 0;
}



void* TRndMaterial::LoadParameterBlockFromArchive(TArchive& archive) // FUNCTION: SHH 0x1105f170
{
	return LoadParameterBlockFromArchiveText(archive);
}







void TRndMaterial::LoadFromArchiveBinary(TArchive& archive, bool ignoreTextures) // STUB: SHH 0x1105f190 // The binary material format needs reconstruction and the shared declaration is private.
{


































































}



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


void TRndMaterial::LoadFromArchiveTextInParsingBuffer(TArchive& archive) // FUNCTION: SHH 0x1105f4d0
{
	unsigned int bufferLength = archive.Length();
	char* buffer = new char[bufferLength + 1];
	archive.Serialize(buffer, bufferLength);
	buffer[bufferLength] = 0;
	TRndParser::SetCurrentBuffer(buffer);


}



void TRndMaterial::LoadFromArchiveText(TArchive& archive, bool ignoreTextures) // STUB: SHH 0x1105f540 // The text material loader still needs its parsing grammar and its retail public access declaration.
{





































































































































































































































































































































































































































































}



TRndMaterialType TRndMaterial::FindMaterialTypeFromParsingBuffer() // STUB: SHH 0x11061ae0 // The type parser needs its scanning loop and the retail public access declaration.
{
























	return RND_MATERIAL_NONE;
}



void TRndMaterial::FindMaterialSysAndClassVersionsFromParsingBuffer(unsigned int& sysVersion, unsigned int& classVersion) // STUB: SHH 0x11061c30 // Version parsing needs its scan and the retail public access declaration.
{





























}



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



TRndMaterial* TRndMaterial::CreateMaterialByTypeName(char* pMaterialTypeName) // FUNCTION: SHH 0x11062e70
{
	return CreateMaterialByType(StringToEnum(pMaterialTypeName));
}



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


void TRndMaterial::Resource_Unload(void* pData) // FUNCTION: SHH 0x11062f80
{
	TRndMaterial* pMaterial = static_cast<TRndMaterial*>(pData);
	if (pMaterial) { delete pMaterial; }
}

void TRndMaterial::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // STUB: SHH 0x11062fd0 // The material dependency reader still needs the parser and texture dependency traversal.
{



























































}


TResource<TRndMaterial> TRndMaterial::CreateFromAsset(const char* assetName) // STUB: SHH 0x11063330 // Asset creation still needs the resource-manager fast path and fallback-file lookup.
{







































































	return TResource<TRndMaterial>();
}

void TRndMaterial::SetupFogConstants(const unsigned int fogCoeffReg, const unsigned int fogColReg, TRndFinalBlendType finalBlendType) // STUB: SHH 0x11063b80 // Fog constants need their renderer state inputs and the retail public access declaration.
{
	// Multiplied and additive blends fog towards their own colours instead of s_fogColour.
	static TVector4 s_multiplyFogColour;
	static TVector4 s_additiveFogColour;
	const TVector4* pFogColour = &s_fogColour;
	switch (finalBlendType)
	{
	case RND_FINALBLEND_ADD:
	case RND_FINALBLEND_SUBTRACT:
	case RND_FINALBLEND_ADD_ALPHA:
		pFogColour = &s_additiveFogColour;
		break;
	case RND_FINALBLEND_MULTIPLY:
		pFogColour = &s_multiplyFogColour;
		break;
	}

	TRndDriver::SetVertexShaderConstant(fogCoeffReg, &s_fogCoeffs.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(fogColReg, &pFogColour->x, 0, 1, 1);
}





void TRndMaterial::EnableCommon(const unsigned int renderMode, const unsigned int eyePosReg, const unsigned int eyeDirReg, const unsigned int fogCoeffReg, const unsigned int fogColReg) // STUB: SHH 0x11063c30 // Common enable still needs render-state configuration and the retail public access declaration.
{





























































































}








void TRndMaterial::CommonRender(TRndRenderable* pRenderable, const unsigned int worldViewProjMtxConstID, const unsigned int worldMtxConstID, const unsigned int skinningMtxConstID, const unsigned int fogConstReg) // STUB: SHH 0x11064210 // Common rendering still needs transform, skinning and fog constant setup.
{









































































































































}





void TRndMaterial::PrepareForLightmapping(const TRndRenderable* pRenderable, TRndRenderableType renderableType, bool& bUseLightmaps) // STUB: SHH 0x11064760 // Lightmapping still needs the material flags and lightmap render state.
{
























}




void TRndMaterial::SetLights(TRndLightBatch* pLightBatch) // STUB: SHH 0x11064850 // Light setup still needs the per-pixel and projector data and the retail public declaration.
{




















































































}





const char* TRndMaterial::SortingGroupTypeToString(TRndMaterialSortingGroupType sortGroup) // FUNCTION: SHH 0x11064ea0
{
	ASSERT(sortGroup >= 0 && sortGroup < RND_MATERIAL_SORTGROUP_NUMTYPES);
	return s_sortingGroupNames[sortGroup];
}

TRndMaterialSortingGroupType TRndMaterial::StringToSortingGroupType(const char* str) // FUNCTION: SHH 0x11064ef0
{
	for (int i = 0; i < RND_MATERIAL_SORTGROUP_NUMTYPES; ++i)
	{
		if (StrICmp(str, s_sortingGroupNames[i]) == 0)
		{
			return static_cast<TRndMaterialSortingGroupType>(i);
		}
	}

	ASSERTMSG(FALSE, TString("Couldn't convert sort group %s to enum.", str));
	return RND_MATERIAL_SORTGROUP_DEFAULT;
}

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

// STUB: SHH 0x11066f50 ?InternalSet@TRndDriver@@CA_NII@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11066fa0 ?InternalPush@TRndDriver@@CAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x110670b0 ?GetCurrent@TRndCameraState@@SAPAUTRndCamera@@XZ // The PC camera-state accessor still needs its canonical inline body.
// STUB: SHH 0x110671a0 ?FillMode_Set@TRndDriver@@SAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067220 ?BlendEnable_Set@TRndDriver@@SAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x110672a0 ?AlphaTestEnable_Set@TRndDriver@@SAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067320 ?SetTexture@TRndDriver@@SAXIPAUTRndTexture@@@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067450 ?CalculateCurrentFrame@TRndTexture@@QAEXXZ // The texture animation accessor still needs its frame timing and stack shape.
// STUB: SHH 0x11067510 ?FillMode_Pop@TRndDriver@@SAXXZ // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067580 ?InternalPop@TRndDriver@@CA_NI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067690 ?BlendEnable_Pop@TRndDriver@@SAXXZ // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067700 ?AlphaTestEnable_Pop@TRndDriver@@SAXXZ // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067770 ?SetBlendMode@TRndMaterial@@SAXW4TRndFinalBlendType@@@Z // The blend wrapper still needs the PC blend-parameter table and renderer state implementation.
// STUB: SHH 0x110677d0 ?ProcessUVModMapper@TRndMaterial@@QAEXXZ // UV modulation still needs its texture-stage matrix update.
// STUB: SHH 0x11067a40 ?DepthTest_Set@TRndDriver@@SAXII@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067bf0 ?BlendFunc_Set@TRndDriver@@SAXIIIIII@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067e90 ?AlphaFunc_Set@TRndDriver@@SAXIM@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11067fa0 ?CullMode_Set@TRndDriver@@SAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11068050 ?ZBias_Set@TRndDriver@@SAXMM@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11068190 ?SetTexture2D@TRndMaterial@@SAXIPAUTRndTexture@@W4TRndUVAddressType@@1@Z // The texture setter needs the PC address-mode table and sampler-state calls.
// STUB: SHH 0x11068330 ?SetSamplerState@TRndDriver@@SAXIW4TRndSamplerState@@H@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11068410 ?SetShadowmap@TRndMaterial@@SAXIPAUTRndTexture@@@Z // Shadow-map binding still needs the PC sampler state wrapper.
// STUB: SHH 0x110684c0 ?DisableTexture@TRndDriver@@SAXI@Z // The PC state-stack or texture binding helper still needs its owning inline body.
// STUB: SHH 0x11068560 ?IsResourceValid@?$TResource@UTRndTexture@@@@QBE_NXZ // The texture-handle instance still needs the owning load or binding path.
// STUB: SHH 0x11068610 ?IsLoaded@?$TResource@UTRndTexture@@@@QBE_NXZ // The texture-handle instance still needs the owning load or binding path.
