#ifndef RNDDISPLAYMANAGER_H
#define RNDDISPLAYMANAGER_H

template <class T>
struct TRndMergeableFlags
{
	T m_sumFlags;
	T operator&(const T val) const { return m_sumFlags & val; }
	TRndMergeableFlags() { m_sumFlags = 0; }
	TRndMergeableFlags& operator+=(const T val) { m_sumFlags |= val; return *this; }
	TRndMergeableFlags& operator-=(const T val) { m_sumFlags &= ~val; return *this; }
	TRndMergeableFlags& operator=(const T val) { m_sumFlags = val; return *this; }
};

template <class T>
struct TRndThreadSafeMergeableFlags
{
	// The PC renderer has one render thread.
	TRndMergeableFlags<T> m_flags[1];
	T Flags() const { return m_flags[0].m_sumFlags; }
	T operator&(const T val) const { return m_flags[0].m_sumFlags & val; }
	TRndThreadSafeMergeableFlags& operator+=(const T val) { m_flags[0] += val; return *this; }
	TRndThreadSafeMergeableFlags& operator-=(const T val) { m_flags[0] -= val; return *this; }
	TRndMergeableFlags<T>& operator[](const T threadIndex) { return m_flags[threadIndex]; }
};

struct TRndThreadSafeFlags32
{
	// The PC renderer has one render thread.
	enum { NUM_THREAD_BUFFERS = 1 };
	unsigned int m_flags[1];
	unsigned int operator&(const unsigned int val) const;
	bool operator==(const unsigned int val) const;
	bool operator==(const TRndThreadSafeFlags32&) const;
	TRndThreadSafeFlags32& operator|=(const unsigned int val) { m_flags[0] |= val; return *this; }
	TRndThreadSafeFlags32& operator|=(const TRndThreadSafeFlags32&);
	TRndThreadSafeFlags32& operator&=(const unsigned int val) { m_flags[0] &= val; return *this; }
	TRndThreadSafeFlags32& operator&=(const TRndThreadSafeFlags32& other) { const unsigned int threadIdx = 0; m_flags[threadIdx] &= other.m_flags[threadIdx]; return *this; }
	unsigned int operator[](const unsigned int);
	unsigned int Flags() const { return m_flags[0]; }
	TRndThreadSafeFlags32& operator=(const unsigned int val) { m_flags[0] = val; return *this; }
	TRndThreadSafeFlags32()
	{
		for (int iThread = 0; iThread < NUM_THREAD_BUFFERS; iThread++)
			m_flags[iThread] = 0;
	}
};

enum TRndDebugMode
{
	RND_DEBUGMODE_INACTIVE = 0,
	RND_DEBUGMODE_WIREFRAME = 0x1,
	RND_DEBUGMODE_NOLIGHT = 0x2,
	RND_DEBUGMODE_NOTEXTURE = 0x4,
	RND_DEBUGMODE_NOSECTORMESH = 0x8,
	RND_DEBUGMODE_NOINSTANCEDMESH = 0x10,
	RND_DEBUGMODE_NOSKINNEDMESH = 0x20,
	RND_DEBUGMODE_NOSTANDARDMESH = 0x40,
	RND_DEBUGMODE_NOPARTICLES = 0x80,
	RND_DEBUGMODE_NULLSHADOWMAPS = 0x100,
	RND_DEBUGMODE_NOFULLSCREENFX = 0x200,
	RND_DEBUGMODE_NOFOG = 0x400,
	RND_DEBUGMODE_NOHDR = 0x800,
	RND_DEBUGMODE_NOCOLORCONTROL = 0x1000,
	RND_DEBUGMODE_SHOWPROJECTORCOMPLEXITY = 0x2000,
	RND_DEBUGMODE_SHOWPERPIXELCOMPLEXITY = 0x4000,
	RND_DEBUGMODE_NOBLENDSHAPES = 0x8000,
	RND_DEBUGMODE_PORTALS = 0x10000,
	RND_DEBUGMODE_SECTORBOUNDS = 0x20000,
	RND_DEBUGMODE_LIGHTFRUSTUMS = 0x40000,
	RND_DEBUGMODE_GPUPROFILER = 0x80000,
	RND_DEBUGMODE_CONVEXHULLS = 0x100000,
	RND_DEBUGMODE_DISABLEVSYNC = 0x200000,
	RND_DEBUGMODE_FORCEGPUFLUSH = 0x400000,
	RND_DEBUGMODE_DISABLEOPAQUES = 0x800000,
	RND_DEBUGMODE_DISABLETRANSPARENCIES = 0x1000000,
	RND_DEBUGMODE_SHOWOVERDRAW = 0x2000000,
	RND_DEBUGMODE_DISABLEZPREPASS = 0x4000000,
	RND_DEBUGMODE_DISABLE_SUNLIGHT_SHADER = 0x8000000,
	RND_DEBUGMODE_DISABLE_PROJECTOR_SHADER = 0x10000000,
	RND_DEBUGMODE_DISABLE_PERPIXEL_SHADER = 0x20000000,
	RND_DEBUGMODE_SHOWZPREPASS = 0x40000000,
	RND_DEBUGMODE_SHOWCULLDIRECTION = 0x80000000
};

enum TRndPixelFormat;
struct TFileName;
struct TRectangle;
inline bool TRndThreadSafeFlags32::operator==(const unsigned int val) const
{
	return m_flags[0] == val;
}

inline unsigned int TRndThreadSafeFlags32::operator&(const unsigned int val) const
{
	return m_flags[0] & val;
}

struct TRndTexture;
template <class T> struct TResource;
struct TRndPShader;
struct TRndVShader;
struct TColor;
struct TRndConditionalNode
{
	unsigned int m_id;
	bool m_bSurvey;
	bool m_bBegin;
};
class TRndRenderTargetGroup;
struct TRndCamera;
struct TRndDisplayManager
{
private:
	enum
	{
		GAME_THREAD_INDEX = 0,
		RENDER_THREAD_INDEX = 0,
		RND_MAX_BLURRED_BACKBUFFER_BANDS = 1
	};
	static bool s_bRequestedBlurredBackBufferBands[1];
	static TRndTexture* m_pBackBufferRenderTarget;
	static TRndTexture* m_pDefaultBackBuffer;
	static TRndTexture* m_pDefaultDepthBuffer; friend struct TRndMaterial_Particle; friend struct TRndMaterial_Particle_PointSprite; friend struct TRndVolumetricAgent; friend struct TRndVFXCinemaFilters;
	static TRndTexture* m_pDefaultFrontBuffer;
	static TRndPShader* s_pPShaderStencilMask;
	static TRndPShader* s_pPSDepthConvert;
	static TRndPShader* s_pPSRestoreHiZAndStencil;
	static TRndVShader* s_pVSRestoreHiZAndStencil;
	static TColor m_ClearColor;
	static TRndThreadSafeMergeableFlags<unsigned int> m_currentDebugRenderMode;
	static TRndTexture* m_pBlurredBackBufferBands[1];
	static bool s_bBlurredBandsDirty;
	static bool s_bBlurredBandsInitialized;
	static bool s_bIsRendering; static bool s_bAutoCacheRenderTarget; static TRndTexture* m_p2DBackBuffer; static TRndTexture* m_p2DDepthBuffer; static TRndTexture* m_p3DDepthBuffer;
	TRndDisplayManager();
	~TRndDisplayManager();

public:
	static TRndRenderTargetGroup* s_pRenderTargetGroup;
	static TResource<TRndTexture> m_pWhiteTexture;
	static TRndPShader* s_pBlurShader;
	static TRndTexture* s_pQtrResBackbuffer;
	static bool s_useLightmaps; static bool s_bRenderingSystemOverlay;
	static void Init(unsigned short xResolution, unsigned short yResolution, TRndPixelFormat bufferFmt, bool windowed, void* hWnd);
	static void ShutDown();
	static void InitDefaultCameras();
	static void CreateDebugTextures();
	static void DeleteDebugTextures();
	static void LoadShaders();
	static void UnloadShaders();
	static void PreAllocateTextures();
	static void DeallocateTextures();
	static void SynchronizeForMultithreading();
	static void CreateBlurredBackBufferBands();
	static void DeleteBlurredBackBufferBands();
	static void RenderPoissonBands(TRndTexture* pInitialSamplingTexture, TRndTexture** ppBandRenderTargets, unsigned int numBands);
	static void RenderBlurredBackBufferBands(); static TRndTexture* GetBlurredBackBuffer(unsigned int band);
	static void GenerateDepthContrastMask();
	static bool BeginRendering();
	static void Present();
	static bool SaveTGAToFile(unsigned char* pImage, unsigned int width, unsigned int height, const TFileName& name);
	static bool CaptureScreen(const TFileName& fn);
	static bool CaptureScreenHighResolution(const TFileName& name, unsigned int multiples);
	static unsigned int GetFrameDataSize();
	static void GetFrameBuffer(unsigned char* pData);
	static void SetLightmappingEnabled(bool enabled);
	static void OnMapUnload();
	static void EndRendering(void* pHWnd, TRectangle* pSourceRect, TRectangle* pDestRect);
	static bool IsRendering() { return s_bIsRendering; }
	static void EnableConditionalNode(TRndConditionalNode* pNode);
	static void RestoreHiDepthAndStencil();
	static void EnableDebugRenderMode(TRndDebugMode mode) { m_currentDebugRenderMode += mode; }
	static void DisableDebugRenderMode(TRndDebugMode mode) { m_currentDebugRenderMode -= mode; }
	static unsigned int DebugRenderModeEnabled(TRndDebugMode mode) { return m_currentDebugRenderMode & mode; }
	static TRndTexture* GetBackBufferRenderTarget() { return m_pBackBufferRenderTarget; } static TRndTexture* GetDefaultDepthBuffer() { return m_pDefaultDepthBuffer; } static TRndCamera* GetDefault2DCamera() { return &s_default2DCamera; } static TRndCamera* GetDefaultScreenFXCamera() { return &s_defaultScreenFXCamera; }
	static bool s_overrideSamplerFiltering; static unsigned int s_samplerStateMag; static unsigned int s_samplerStateMin; static unsigned int s_samplerStateMip; static float s_samplerMIPLODBias; static unsigned int s_samplerAnisotropy; static TResource<TRndTexture> m_pBlackCubeMap; static TResource<TRndTexture> m_pUpNormalMap; static TResource<TRndTexture> m_pBlackTexture; static TResource<TRndTexture> m_pWaterDebugTexture; static unsigned short s_currentFrameCount;
	static void RequestBlurredBackBufferBands()
	{
		s_bRequestedBlurredBackBufferBands[0] = true;
	}
private:
	static TRndCamera s_default2DCamera;
	static TRndCamera s_defaultScreenFXCamera;
};





















































#include "../../../Standard/StdAssert.h"
inline TRndTexture* TRndDisplayManager::GetBlurredBackBuffer(unsigned int band) { ASSERT(band < RND_MAX_BLURRED_BACKBUFFER_BANDS); ASSERT(s_bBlurredBandsInitialized); return m_pBlurredBackBufferBands[band]; } // FUNCTION: SHH 0x110c5340

#endif
