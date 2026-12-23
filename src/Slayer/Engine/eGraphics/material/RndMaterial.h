// RndMaterial.h -- the base class of the renderer's materials. The inline members' bodies are not recovered yet,
// except GetTexture and SetTexture. The original reaches this file as "Material/RndMaterial.h" through the include directory
// c:\slayer\pc\slayer\engine\egraphics: SetTexture's assert embeds that path.
#ifndef RNDMATERIAL_H
#define RNDMATERIAL_H

#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdIDString.hpp"
#include "StdGlobalResource.h"
#include "Scene/RndScene.h"
// The material classes; gpMaterialTypeStrings holds the name of each one as used in material files.
enum TRndMaterialType {
	RND_MATERIAL_NONE = 0,
	RND_MATERIAL_IMM = 1,
	RND_MATERIAL_SINGLETEXTURE = 2,
	RND_MATERIAL_BRDF = 3,
	RND_MATERIAL_SPECULAR = 4,
	RND_MATERIAL_NORMALMAP = 5,
	RND_MATERIAL_DUALNORMALMAP = 6,
	RND_MATERIAL_NORMALMAPWITHBRDF = 7,
	RND_MATERIAL_DUALTEXTUREDNORMALMAP = 8,
	RND_MATERIAL_TRIPLETEXTUREDNORMALMAP = 9,
	RND_MATERIAL_LERPNORMALMAP = 10,
	RND_MATERIAL_UVSOPACITYNORMALMAP = 11,
	RND_MATERIAL_GROUNDFOG = 12,
	RND_MATERIAL_DUALTEXTUREDNORMALMAPWITHBLENDTEXTURE = 13,
	RND_MATERIAL_NORMALMAPWITHDUALBRDF = 14,
	RND_MATERIAL_LERPNORMALMAPWITHBRDF = 15,
	RND_MATERIAL_DUALRIBBONNORMALMAPWITHBRDF = 16,
	RND_MATERIAL_REFLCUBENORMALMAP = 17,
	RND_MATERIAL_REFLCUBENORMALMAPWITHBRDF = 18,
	RND_MATERIAL_DUALTEXTUREDREFLCUBENORMALMAP = 19,
	RND_MATERIAL_SKIN = 20,
	RND_MATERIAL_DYNAMICWATER = 21,
	RND_MATERIAL_MIRROR = 22,
	RND_MATERIAL_PARTICLE_BILLBOARD = 23,
	RND_MATERIAL_PARTICLE_NORMAL = 24,
	RND_MATERIAL_PARTICLE_VELOCITY = 25,
	RND_MATERIAL_PARTICLE_POINTSPRITE = 26,
	RND_MATERIAL_PARTICLE_RAINSPLASH = 27,
	RND_MATERIAL_PARTICLE_RAIN = 28,
	RND_MATERIAL_PARTICLE_SNOW = 29,
	RND_MATERIAL_SCREENFOG = 30,
	RND_MATERIAL_LERPMASKBRDF = 31,
	RND_MATERIAL_LERPMASKNORMALMAP = 32,
	RND_MATERIAL_DISPLACEDNORMALMAP = 33,
	RND_MATERIAL_LERPMASKNORMALMAPWITHBRDF = 34,
	RND_MATERIAL_LERPMASKSKIN = 35,
	RND_MATERIAL_MOVIEPLAYBACK = 36,
	RND_MATERIAL_NUMTYPES = 37,
}; // sizeof 0x4
extern const char* gpMaterialTypeStrings[RND_MATERIAL_NUMTYPES];
// How texture coordinates outside the range 0 to 1 are treated.
enum TRndUVAddressType {
	RND_UVADDRESS_WRAP = 0,
	RND_UVADDRESS_CLAMP = 1,
	RND_UVADDRESS_MIRROR = 2,
	RND_UVADDRESS_BORDER = 3,
	RND_UVADDRESS_NONE = 4,
	RND_UVADDRESS_NUMTYPES = 5,
}; // sizeof 0x4
enum TRndAlphaTestType {
	RND_ALPHATEST_NONE = 0,
	RND_ALPHATEST_LESS = 1,
	RND_ALPHATEST_GREATER = 2,
	RND_ALPHATEST_NUMTYPES = 3,
}; // sizeof 0x4
enum TRndFinalBlendType {
	RND_FINALBLEND_REPLACE = 0,
	RND_FINALBLEND_ALPHA = 1,
	RND_FINALBLEND_MULTIPLY = 2,
	RND_FINALBLEND_ADD = 3,
	RND_FINALBLEND_SUBTRACT = 4,
	RND_FINALBLEND_ADD_ALPHA = 5,
	RND_FINALBLEND_MULTIPLY_ADD = 6,
	RND_FINALBLEND_NUMTYPES = 7,
	RND_FINALBLEND_INVALID = 8,
}; // sizeof 0x4
enum TRndMaterialGeomHint {
	RND_MATERIALGEOM_UNSKINNED_DYNAMIC = 0,
	RND_MATERIALGEOM_SKINNED_DYNAMIC = 1,
	RND_MATERIALGEOM_UNSKINNED_STATIC = 2,
	RND_MATERIALGEOM_NUM_TYPES = 3,
}; // sizeof 0x4
enum TRndMaterialSortingGroupType {
	RND_MATERIAL_SORTGROUP_DEFAULT = 0,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT = 1,
	RND_MATERIAL_SORTGROUP_DECAL0 = 2,
	RND_MATERIAL_SORTGROUP_DECAL1 = 3,
	RND_MATERIAL_SORTGROUP_DECAL2 = 4,
	RND_MATERIAL_SORTGROUP_DECAL3 = 5,
	RND_MATERIAL_SORTGROUP_DECAL4 = 6,
	RND_MATERIAL_SORTGROUP_DECAL5 = 7,
	RND_MATERIAL_SORTGROUP_DECAL6 = 8,
	RND_MATERIAL_SORTGROUP_DECAL7 = 9,
	RND_MATERIAL_SORTGROUP_HAIR0 = 10,
	RND_MATERIAL_SORTGROUP_HAIR1 = 11,
	RND_MATERIAL_SORTGROUP_HAIR2 = 12,
	RND_MATERIAL_SORTGROUP_HAIR3 = 13,
	RND_MATERIAL_SORTGROUP_HAIR4 = 14,
	RND_MATERIAL_SORTGROUP_HAIR5 = 15,
	RND_MATERIAL_SORTGROUP_HAIR6 = 16,
	RND_MATERIAL_SORTGROUP_HAIR7 = 17,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT0 = 18,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT1 = 19,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT2 = 20,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT3 = 21,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT4 = 22,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT5 = 23,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT6 = 24,
	RND_MATERIAL_SORTGROUP_SKYBOX_TRANSPARENT7 = 25,
	RND_MATERIAL_SORTGROUP_OVERLAY0 = 26,
	RND_MATERIAL_SORTGROUP_OVERLAY1 = 27,
	RND_MATERIAL_SORTGROUP_OVERLAY2 = 28,
	RND_MATERIAL_SORTGROUP_OVERLAY3 = 29,
	RND_MATERIAL_SORTGROUP_OVERLAY4 = 30,
	RND_MATERIAL_SORTGROUP_OVERLAY5 = 31,
	RND_MATERIAL_SORTGROUP_OVERLAY6 = 32,
	RND_MATERIAL_SORTGROUP_OVERLAY7 = 33,
	RND_MATERIAL_SORTGROUP_NUMTYPES = 34,
	RND_MATERIAL_SORTGROUP_MAXNUMTYPES = 255,
}; // sizeof 0x4

struct TRndSortNodeCategorized;
struct TArchive;
struct TRndColor;
struct TVector4;
struct TRndTexture;
struct TRndMaterialBlendParams { unsigned int srcColBlend, destColBlend, colBlendOp, srcAlphaBlend, destAlphaBlend, alphaBlendOp; TRndMaterialBlendParams(unsigned int s, unsigned int d, unsigned int o, unsigned int sa, unsigned int da, unsigned int ao) : srcColBlend(s), destColBlend(d), colBlendOp(o), srcAlphaBlend(sa), destAlphaBlend(da), alphaBlendOp(ao) {} TRndMaterialBlendParams(unsigned int s, unsigned int d, unsigned int o) { srcColBlend = s; destColBlend = d; colBlendOp = o; srcAlphaBlend = srcColBlend; destAlphaBlend = destColBlend; alphaBlendOp = colBlendOp; } };
struct TRectangle;
struct TVector;
struct TRndBoneData;
struct TRndVtxFormat;
struct TRndRenderable;
struct TRndVShader;
struct TRndPShader;
struct TRndLightBatch;
struct TFileName;
struct TArchiveReadFile;
template <class T> struct TArray;
struct TFileDependency;
struct TVector2;
struct TRndMaterial {
	// vfptr /* +0x000 */, 8-slot vtable
private:
	friend struct TRndDecalInterface;
	friend struct TRndRenderAgent;
	friend struct TRndParticleMaterial;
	friend struct TRndParticleMaterialGroup;
	friend struct TRndFont;
	friend struct TRndMesh;
	friend struct TRndMeshStatic;
	friend struct TRndMeshDynamic;
	friend struct TRndMeshRef; friend struct TRndImmGeometry; friend struct TRndSortingAgent;
	TRndSortNodeCategorized* m_pSortNode; /* +0x004 */
public:
	TRndMaterial(); // rndmaterial.cpp:239
	virtual ~TRndMaterial(); // vtbl slot 0, rndmaterial.cpp:280

	static void LoadFromArchiveTextInParsingBuffer(TArchive& archive); // rndmaterial.cpp:728
	static TRndMaterialType FindMaterialTypeFromParsingBuffer(); // rndmaterial.cpp:1200
	static void FindMaterialSysAndClassVersionsFromParsingBuffer(unsigned int& sysVersion, unsigned int& classVersion); // rndmaterial.cpp:1231
	void LoadFromArchiveText(TArchive& archive, bool ignoreTextures); // rndmaterial.cpp:741
	void LoadFromArchiveBinary(TArchive& archive, bool ignoreTextures); // rndmaterial.cpp:619
	void* LoadParameterBlockFromArchiveText(TArchive& archive); // rndmaterial.cpp:462
	void* LoadParameterBlockFromArchiveBinary(TArchive& archive); // rndmaterial.cpp:449
public:
	static TRndColor s_finalTintDebug[2];
	static TRndColor s_ambientTint[2];
	static TRndColor s_finalTint[2];
	static TRndColor s_ambientNode[6];
	static TVector4 s_uvMtx[8];
	static TRndTexture* s_pLastTexture;
	static unsigned int s_colWriteMask;
	static float s_fogDensity;
	static TVector4 s_fogColour;
	static TVector4 s_fogCoeffs;
	static float s_fogVolFarPlane;
	static float s_fogVolNearPlane;
	static TRndMaterialBlendParams s_blendParams[7];
	static TRndTexture* s_pSrcShadowmap;
	static TRectangle* s_pSrcShadowArea;
	static TRectangle* s_pDstShadowArea;
	static TVector s_sunLightDirection;
	static TRndColor s_sunLightColor;
	static bool s_bAffectedBySunlight;
	static const TRndBoneData* s_pLastBoneData;
	static unsigned int s_lastBoneGroup;
	static unsigned int s_numProjectors;
	static unsigned int s_numPerPixels;
	static bool s_bUseSunlight;
	static TVector4 s_lightShadowAttenuationFactors[5];
	static unsigned int s_numProjectorsUncapped;
	static unsigned int s_numPerPixelsUncapped;
	TRndMaterialType m_type; /* +0x008 */
	unsigned short m_subTypeID; /* +0x00C */
	unsigned int m_classVersion; /* +0x010 */
	unsigned int m_systemVersion; /* +0x014 */
	float m_uvVelocity[8]; /* +0x018 */
	unsigned short m_numTextures; /* +0x038 */
	TResource<TRndTexture>* m_pTextures; /* +0x03C */
	TRndUVAddressType* m_pUAddressModes; /* +0x040 */
	TRndUVAddressType* m_pVAddressModes; /* +0x044 */
	TRndVtxFormat* m_pVtxFormat; /* +0x048 */
	TRndVtxFormat* m_pVtxFormatStatic; /* +0x04C */
	TRndVtxFormat* m_pVtxFormatStaticLightmapped; /* +0x050 */
	TRndVtxFormat* m_pVtxFormatSkinned; /* +0x054 */
	unsigned int m_flags; /* +0x058 */
	unsigned char m_sortingGroup; /* +0x05C */
	bool m_zTest; /* +0x05D */
	bool m_zWrite; /* +0x05E */
	union { float m_zBias; unsigned int m_zBias_Ulong; }; /* +0x060 */
	bool m_backfaceCull; /* +0x064 */
	TRndAlphaTestType m_alphaTestMode; /* +0x068 */
	float m_alphaTestThreshold; /* +0x06C */
	bool m_shadowmapCastEnable; /* +0x070 */
	TRndAlphaTestType m_shadowmapAlphaTestMode; /* +0x074 */
	float m_shadowmapAlphaTestThreshold; /* +0x078 */
	TRndFinalBlendType m_finalBlendMode; /* +0x07C */
protected:	void AttachCommonToRenderable(TRndRenderable* pRenderable); // rndmaterial.cpp:691
private:
	bool m_bUsingProceduralTextures; /* +0x080 */
	bool IsUsingProceduralTextures();
	TResource<TRndMaterial> m_pResourceHandle; /* +0x084 */
	void SetTextureInternal(TRndTexture*, unsigned int);
public:
	bool ApplyDebugHints(const TRndRenderable* pRenderable, bool& bDisableProjectors); // rndmaterial.cpp:347
	void ResetDebugHints(const TRndRenderable* pRenderable); // rndmaterial.cpp:438
public:
	void EnableCommon(const unsigned int renderMode, const unsigned int eyePosReg, const unsigned int eyeDirReg, const unsigned int fogCoeffReg, const unsigned int fogColReg); // rndmaterial.cpp:1653
	void PrepareForShadowMappingRender(const unsigned int mode, const unsigned int const_shadowScale, const unsigned int const_shadowBias, const unsigned int const_shadowPixTest, const unsigned int const_uvBias); // rndmaterial.hpp:53
	void SetCommonDepthCoefficients(const unsigned int commonDepthCoefficientsReg); // rndmaterial.hpp:116

	void PrepareForLightmapping(const TRndRenderable* pRenderable, TRndRenderableType renderableType, bool& bUseLightmaps); // rndmaterial.cpp:1902
	void ProcessUVModMapper(); // rndmaterial.hpp:24
private:
	static void InitializeShaderList(const char*, TRndVShader**, const char**, TRndPShader**, const char**);






















	friend struct TRndShadowMapAgent;
	static void SetSourceShadowmap(TRndTexture* pShadowmap, TRectangle* pSrcArea, TRectangle* pDstArea)
	{
		s_pSrcShadowmap = pShadowmap;
		s_pSrcShadowArea = pSrcArea;
		s_pDstShadowArea = pDstArea;
	}

	static TRndTexture* GetSourceShadowmap(TRectangle*&, TRectangle*&);
public:	static void SetupFogConstants(const unsigned int fogCoeffReg, const unsigned int fogColReg, TRndFinalBlendType finalBlendType); // rndmaterial.cpp:1627
public:
	void* LoadParameterBlockFromArchive(TArchive& archive); // rndmaterial.cpp:608
public:
	static void SetTexture2D(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType); // rndmaterial.hpp:188
	static void SetShadowmap(unsigned int textureID, TRndTexture* pTexture); // rndmaterial.hpp:214
	static void SetShadowmapAtlas(unsigned int, TRndTexture*, TRndUVAddressType, TRndUVAddressType);
	static void SetStaticShadowmap(unsigned int, TRndTexture*);
	static void SetTexture3D(unsigned int, TRndTexture*, TRndUVAddressType, TRndUVAddressType, TRndUVAddressType);
	static void SetTextureCube(unsigned int textureID, TRndTexture* pTexture, TRndUVAddressType uAddressType, TRndUVAddressType vAddressType, TRndUVAddressType wAddressType); // rndmaterial.hpp:308
	static void SetTextureDepth(unsigned int textureID, TRndTexture* pTexture); // rndmaterial.hpp:335
	static void SetTextureDynamicCubemap(unsigned int textureID, TRndRenderable* pRenderable); // rndmaterial.hpp:343
	static void SetBlendMode(const TRndFinalBlendType); // rndmaterial.hpp:14

	TRndMaterialGeomHint ObjectMode(TRndRenderable* pRenderable); // rndmaterial.hpp:126
	static void CommonRender(TRndRenderable* pRenderable, const unsigned int worldViewProjMtxConstID, const unsigned int worldMtxConstID, const unsigned int skinningMtxConstID, const unsigned int fogConstReg); // rndmaterial.cpp:1757
	void ApplyDebugLighting(const bool bDisableLighting, const unsigned int ambientTintAndLerp, const unsigned int ambientAdd, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels); // rndmaterial.hpp:162
private:
	static void InvalidateLights()
	{
		s_numProjectors = 0;
		s_numPerPixels = 0;
		s_bUseSunlight = false;
		s_numProjectorsUncapped = 0;
		s_numPerPixelsUncapped = 0;
	}
public:
	static void SetLights(TRndLightBatch* pLightBatch); // rndmaterial.cpp:1933
	TIDString m_name; /* +0x088 */
	static TResource<TRndMaterial> CreateFromAsset(const char* assetName); // rndmaterial.cpp:1551
	static TRndMaterial* CreateMaterialByType(TRndMaterialType materialType); // rndmaterial.cpp:1291
	static TRndMaterial* CreateMaterialByTypeName(char* pMaterialTypeName); // rndmaterial.cpp:1408
	static TRndMaterial* CreateMaterialFromArchive(TArchive& archive); // rndmaterial.cpp:1415
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData); // rndmaterial.cpp:1468
	static void Resource_Unload(void* pData); // rndmaterial.cpp:1481
	static void Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies); // rndmaterial.cpp:1487
	static TIDString EnumToString(TRndMaterialType materialTypeEnum); // rndmaterial.cpp:216
	static TRndMaterialType StringToEnum(char* materialTypeString); // rndmaterial.cpp:224








	const TIDString& GetNameID() { return m_name; } // rndmaterial.h:302

	TRndMaterialType GetType() { return m_type; } // rndmaterial.h:304
	const TRndVtxFormat* GetVtxFormat() { return m_pVtxFormat; } // rndmaterial.h:305
	const TRndVtxFormat* GetVtxFormatStatic() { return m_pVtxFormatStatic; } // rndmaterial.h:306
	const TRndVtxFormat* GetVtxFormatStaticLightmapped() { return m_pVtxFormatStaticLightmapped; } // rndmaterial.h:307
	const TRndVtxFormat* GetVtxFormatSkinned();
	TRndFinalBlendType GetFinalBlendMode() { return m_finalBlendMode; } // rndmaterial.h:309

	bool IsOpaque() { return m_finalBlendMode == RND_FINALBLEND_REPLACE; } // rndmaterial.h:311
	void SetUVVelocity(int, const TVector2&);
	TVector2 GetUVVelocity(int) const;


	unsigned short GetNumTextures() const { return m_numTextures; } // rndmaterial.h:316
	TResource<TRndTexture>& GetTexture(unsigned short textureIdx) const; // rndmaterial.h:347
	void SetNumTextures(unsigned short numTextures); // rndmaterial.h:363
	void SetTexture(unsigned short textureIdx, TResource<TRndTexture> pTexture); // rndmaterial.h:355
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures) = 0; // vtbl slot 1, rndmaterial.cpp:1266
	virtual void AttachToRenderable(TRndRenderable*) = 0; // vtbl slot 2
	virtual void DetachFromRenderable(TRndRenderable*) = 0; // vtbl slot 3
	virtual unsigned int GetVersion() = 0; // vtbl slot 4
	static const char* SortingGroupTypeToString(TRndMaterialSortingGroupType sortGroup); // rndmaterial.cpp:2025
	static TRndMaterialSortingGroupType StringToSortingGroupType(const char* str); // rndmaterial.cpp:2031
	static const TArray<char const *>& GetSortingGroupTypeStrings(); // rndmaterial.cpp:2045
	virtual bool PreProcessVisualHints(TRndRenderable* pRenderable); // vtbl slot 5, rndmaterial.hpp:7
private: friend struct TRndImm;
	virtual void Render(TRndRenderable*) = 0; // vtbl slot 6
	virtual void Enable() = 0; // vtbl slot 7
}; // sizeof 0x94
// Returns the texture in the given slot; asserts if the material has no such slot.
inline TResource<TRndTexture>& TRndMaterial::GetTexture(unsigned short textureIdx) const // FUNCTION: SHH 0x102e1e70
{
	ASSERTMSG(textureIdx < m_numTextures, TString("Out of range texture slot while trying to get texture"));
	return m_pTextures[textureIdx];
}


// Replaces the texture in the given slot; asserts if the material has no such slot.
inline void TRndMaterial::SetTexture(unsigned short textureIdx, TResource<TRndTexture> pTexture) // FUNCTION: SHH 0x103835d0
{
	ASSERTMSG(textureIdx < m_numTextures, TString("Out of range texture slot while trying to set texture"));
	m_pTextures[textureIdx] = pTexture;
}
// Allocates empty texture slots with wrapping address modes. Does nothing for 0; old slots are not freed.
inline void TRndMaterial::SetNumTextures(unsigned short numTextures)
{
	if (numTextures)
	{
		m_numTextures = numTextures;
		m_pTextures = new TResource<TRndTexture>[numTextures];
		m_pUAddressModes = new TRndUVAddressType[numTextures];
		m_pVAddressModes = new TRndUVAddressType[numTextures];
		for (unsigned short i = 0; i < m_numTextures; ++i)
		{
			m_pTextures[i] = NULL;
			m_pUAddressModes[i] = RND_UVADDRESS_WRAP;
			m_pVAddressModes[i] = RND_UVADDRESS_WRAP;
		}
	}
}

#endif
