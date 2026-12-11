// RndTexture.h -- a texture. The class has a virtual destructor and platform-specific members.
#ifndef RNDTEXTURE_H
#define RNDTEXTURE_H

#define ST_IMAGE_NAME_LEN 32
#include "../../../StdGlobal/StdGlobalResource.h"
#include "../platform_specific/dx9/RndTexture_DX9.h"

enum TRndPixelFormat;
struct TArchive;
struct TArchiveReadFile;
struct TFileName;
struct TRectangle; struct TRndAtlas; struct TRndAtlasCache;
enum
{
	RND_TEXTUREUSAGE_TEXTURE = 0x1,
	RND_TEXTUREUSAGE_RENDERTARGET = 0x2, RND_TEXTUREUSAGE_COLORBUFFER = 0x2,
	RND_TEXTUREUSAGE_DEPTHBUFFER = 0x4, RND_TEXTUREUSAGE_NORELEASEONDEACTIVATE = 0x8,
	RND_TEXTUREUSAGE_DISCARD = 0x200, RND_TEXTUREUSAGE_ASSIGNEDTOATLAS = 0x800, RND_TEXTUREUSAGE_DISABLETILING = 0x1000000, RND_TEXTUREUSAGE_ALLOC_TEMPORARY = 0x2000000,
	RND_TEXTUREUSAGE_DATABLOCKEXTERNALLYALLOCATED = 0x04000000
};

enum TImageDimensionType
{
	ST_TEXTUREDIMENSION_NONE = 0,
	ST_TEXTUREDIMENSION_1D = 1,
	ST_TEXTUREDIMENSION_2D = 2,
	ST_TEXTUREDIMENSION_3D = 3,
	ST_TEXTUREDIMENSION_CUBE = 4,
	ST_TEXTURECOLOR_NUMTYPES = 5,
};

enum TImageCompressionType
{
	ST_TEXTURECOMPRESSION_NONE = 0,
	ST_TEXTURECOMPRESSION_DXT1 = 1,
	ST_TEXTURECOMPRESSION_DXT2 = 2,
	ST_TEXTURECOMPRESSION_DXT3 = 3,
	ST_TEXTURECOMPRESSION_DXT4 = 4,
	ST_TEXTURECOMPRESSION_DXT5 = 5,
	ST_TEXTURECOMPRESSION_DXN = 6,
	ST_TEXTURECOMPRESSION_NUMTYPES = 7
};

struct TRndTexture
{
	static TResource<TRndTexture> CreateFromAsset(const char* assetName); // rndtexture.cpp:319
	void SetAutoplay(bool bAuto) { m_bAutoplayAnimation = bAuto; }
	void SetFrame(unsigned int frame) { m_bAutoplayAnimation = false; m_prevFrame = m_curFrame; m_curFrame = frame; }
	void CalculateCurrentFrame();
	TRndTexture();
	virtual ~TRndTexture();
	unsigned short Width() const { return m_width; } unsigned short CreationWidth() const { return (unsigned short)m_CreationWidth; }
	unsigned short Height() const { return m_height; } unsigned short CreationHeight() const { return (unsigned short)m_CreationHeight; }
	unsigned short Depth() const { return m_depth; } TImageDimensionType Dimension() const { return m_dimensionType; } unsigned char UsageFlags() const { return m_flags; }
	unsigned short NumFrames() const { return m_numFrames; } unsigned int GetFPS() const { return m_fps; }
	void Allocate(const char* name, unsigned short width, unsigned short height, unsigned short depth,
		TImageDimensionType dimType, TRndPixelFormat pixelFormat, unsigned int usageFlags, unsigned short mipLevels);
	void Deallocate();
	void BindDepth(TRndTexture* pDepth); void ReAllocate(unsigned short width, unsigned short height);
	bool LoadFromArchive(TArchiveReadFile& archive);
	bool LoadFromArchivePrivate(TArchiveReadFile& archive, bool bReadingFromFileMemoryBlock);
	bool LoadFromFileMemoryBlock(void* pFileMemoryBlock, unsigned int memBlockSize);
	bool LoadFromFilename(const char* filename);
	bool LoadFromTGA(const char* filename);
	static void* Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData);
	static void Resource_Unload(void* pData);
	static const char* Resource_Stat(void* pData, int bytes, int iter, char* output);
	static void Resource_MapUnload(void* pData);
	static TRndTexture* CreateFromFile(const char* filename);
	void SetDiscardFlag();
	TRndPixelFormat PixelFormat() const;
	void RawCopyToBuffer(unsigned int* destBuffer);
	unsigned short MipCount() const { return m_numMipmaps; }
	// These accessor names are inferred from the texture fields and their use in the depth pass.
	TRndTexture* GetSharedDepthTexture() const { return m_pSharedDepth; }
	unsigned int GetUsageFlags() const { return m_flags; }
	TImageCompressionType GetCompressionType() { return m_compressionType; }
	void CopyBuffer(TRndTexture* pBuffer, TRectangle* pSrcArea, TRectangle* pDestArea);
	void SetAutoFlush(const bool isEnabled);
	static void CreateVolumeFromAssets(TArray<TString>& fileNames, TRndTexture* pVolumeTexture);
	static void RawCopyTextureToVolumeSlice(const TRndTexture* pSourceTexture, TRndTexture* pDestTexture, unsigned short slice); void SaveToFilename(const char* filename); void SaveToTGA(const char* filename); void SaveCubemapToDisk(const char* filename, const char* extension); unsigned short IsRenderTarget() const { return (unsigned short)(m_flags & 6); } const TRndTexture_PlatformSpecific& GetPlatformSpecific() const { return m_platformSpecific; } const char* GetName() const { return m_pName; }
private:
	friend struct TRndPlatformDriver; friend struct TRndDriver; friend struct TRndFrameBuffer; friend struct TRndMoviePlayerPlatformSpecificData; friend struct TRndReflectionAgent; friend struct TRndVFX; friend struct TRndVFXCinemaFilters; friend struct TRndDeviceManager; friend struct TRndDisplayManager; friend struct TFXMeshInstance;
	friend struct TRndShadowMapAgent; friend struct TRndMaterial_BRDF; friend struct TRndMaterial; friend struct TRndMaterial_NormalMap; friend struct TRndMaterial_DualNormalMap; friend struct TRndMaterial_DualTexturedNormalMap; friend struct TRndMaterial_TripleTexturedNormalMap; friend struct TRndMaterial_DualTexturedNormalMapWithBlendTexture; friend struct TRndMaterial_UVsOpacityNormalMap; friend struct TRndMaterial_NormalMapWithBRDF; friend struct TRndMaterial_Skin; friend struct TRndMaterial_ReflCubeNormalMap; friend struct TRndMaterial_DualTexturedReflCubeNormalMap; friend struct TRndMaterial_ReflCubeNormalMapWithBRDF; friend struct TRndMaterial_NormalMapWithDualBRDF; friend struct TRndMaterial_Specular; friend struct TRndMaterial_LerpNormalMapWithBRDF; friend struct TRndMaterial_LerpNormalMap; friend struct TRndMaterial_LerpMaskNormalMap; friend struct TRndMaterial_LerpMaskBRDF; friend struct TRndMaterial_LerpMaskNormalMapWithBRDF; friend struct TRndMaterial_LerpMaskSkin; friend struct TRndMaterial_DualRibbonNormalMapWithBRDF; friend struct TRndMaterial_DisplacedNormalMap; friend void RenderTextureToColorAtlas(bool bAllocateFromAtlas, TArray<TRndAtlasCache>& atlasCache, TRndAtlas& projAtlas, TResource<TRndTexture>& pProjTexture, bool bAllocateFromTop); friend struct TRndMaterial_DynamicWater;
	friend struct TFXParticleInstance;
	friend struct TRndCameraState;
	friend struct TRndRenderAgent;
	char m_pName[32];
	unsigned int m_flags;
	unsigned short m_width;
	unsigned short m_height;
	unsigned short m_depth;
	unsigned short m_numFrames;
	unsigned short m_numMipmaps;
	TRndPixelFormat m_pixelFormat;
	TImageDimensionType m_dimensionType;
	TImageCompressionType m_compressionType;
	float m_mipLODBias;
	unsigned int m_maxAnistropy;
	unsigned int m_magFilter;
	unsigned int m_minFilter;
	unsigned int m_mipFilter;
	bool m_containsOnlyColor;
	bool m_bSharesDepth;
	bool m_bAutoplayAnimation;
	short m_curFrame;
	short m_prevFrame;
	unsigned int m_fps;
	unsigned int m_CreationWidth;
	unsigned int m_CreationHeight;
	unsigned int m_memorySize;
	TRndTexture* m_pSharedDepth;
	TRndTexture_PlatformSpecific m_platformSpecific;
	void* m_pFileMemoryBlock;
};

inline TRndPixelFormat TRndTexture::PixelFormat() const
{
	return m_pixelFormat;
}

inline void TRndTexture::SetDiscardFlag()
{
	m_flags |= RND_TEXTUREUSAGE_DISCARD;
}

inline void TRndTexture::SetAutoFlush(const bool isEnabled)
{
	enum { DISABLE_AUTO_FLUSH = 0x1000 };
	if (isEnabled)
		m_flags &= ~DISABLE_AUTO_FLUSH;
	else
		m_flags |= DISABLE_AUTO_FLUSH;
}

#endif
