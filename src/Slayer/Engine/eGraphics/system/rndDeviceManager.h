// rndDeviceManager.h -- the renderer's device manager, a class of static members.
#ifndef RNDDEVICEMANAGER_H
#define RNDDEVICEMANAGER_H

#include "../../../Standard/StdSimple.h"
#include "../material/RndDynamicTexture.h"

struct TVector;
struct TRndRenderable;
struct TRndLight;
enum TRndPixelFormat;
struct TRndDeviceManagerParams
{
	unsigned int m_screenWidth;
	unsigned int m_screenHeight;
	unsigned int m_virtualWidth;
	unsigned int m_virtualHeight;
	TRndPixelFormat m_buffFmt;
	bool m_verticalSync;
	bool m_enableSunlight;
	bool m_enableBlendShapes;
	bool m_convertTriStripsIntoTriLists;
	bool m_disableVSync;
	int m_skipFirstTextureMIP;
	int m_autoDownResTextures;
	unsigned int m_maxStackPoolMem;
	unsigned int m_maxStackPoolPreAllocMem;
	unsigned int m_maxImmPreAllocMaterials;
	unsigned int m_maxImmPreAllocHandles;
	unsigned int m_maxImmHandles;
	unsigned int m_maxImmMem;
	unsigned int m_maxSortingNodes;
	unsigned int m_maxParticles;
	unsigned int m_reservedFXMemory;
	unsigned int m_preAllocRndHeapHandles;
	TRndDeviceManagerParams();
};
// Defaults to a 1280x720 screen with vertical sync, sunlight and blend shapes on.
inline TRndDeviceManagerParams::TRndDeviceManagerParams() // FUNCTION: SHH 0x10f688a0
{
	m_screenWidth = 1280;
	m_screenHeight = 720;
	m_virtualWidth = 1280;
	m_virtualHeight = 720;
	m_buffFmt = RND_PIXELFORMAT_64BIT_HALF;
	m_verticalSync = true;
	m_enableSunlight = true;
	m_enableBlendShapes = true;
	m_skipFirstTextureMIP = 0x2000;
	m_autoDownResTextures = 0;
	m_convertTriStripsIntoTriLists = false;
	m_disableVSync = false;
	m_maxStackPoolMem = 0x20000;
	m_maxStackPoolPreAllocMem = 0;
	m_maxImmPreAllocHandles = 0xe0;
	m_maxImmPreAllocMaterials = 0xe0;
	m_maxImmHandles = 0x200;
	m_maxImmMem = 0x400000;
	m_maxSortingNodes = 0x400;
	m_maxParticles = 0x1000;
	m_reservedFXMemory = 0;
	m_preAllocRndHeapHandles = 0;
}
struct TRndWindowManager
{
	void* m_hWnd;
	void* m_hInst;
	TRectangle m_winPos;
	bool m_fullscreen;
};
struct TRndTexture;
struct TRndCamera;
struct TRndGammaRamp;
struct TRndDeviceManager {
	static bool s_bInitialized;
private:
	friend struct TRndShaderLib;
	friend struct TRndParticleGeom;
	friend struct TRndParticleGroup; friend struct TRndTexture; friend struct TRndMaterial;
	static char s_shaderPath[272];
	static float s_absToVirtualWidthScale;
	static float s_absToVirtualHeightScale;
	static float s_currentTimeMs;
	static float s_currentTimeSecs;
	static float s_currentTimeDeltaMs;
	static float s_currentTimeDeltaSecs;
	static float s_gammaAdjustment;
	static float s_lastGammaAdjNeg1To1;
	static volatile bool s_renderTargetsWereReset; // volatile: retail decorated name (0_NC)
	static volatile bool s_resetRenderTargets; // volatile: retail decorated name (0_NC)
	static unsigned int s_renderThreadID;
	static unsigned int s_ownerThreadID;
	static bool s_bDoingSafeDelete;
	static bool s_bReadyForRendering;
	static bool s_bEnableMovieSynchronization;
	static volatile bool s_bActivated; // volatile: retail decorated name and X360 type
public: static void EnableMovieSynchronization(bool bEnable) { s_bEnableMovieSynchronization = bEnable; } private:
































































































































	static void SetReadyForRendering(bool enabled); // rnddevicemanager.h:169
public: static bool (*RayTrace)(const TVector&, const TVector&);
	static void (*s_EndFrameCallbacks[3])();
	static int s_numEndFrameCallbacks;
public:
	static void AddDeadRenderable(TRndRenderable* pRenderable); // rnddevicemanager.cpp:472

	static void DeleteDeadRenderables(); // rnddevicemanager.cpp:480
	static void AddDeadLight(TRndLight*);






	static void SetRenderThreadID(unsigned int id); // rnddevicemanager.h:182
	static bool IsReadyForRendering() { return s_bReadyForRendering; } // rnddevicemanager.h:183
	static void LoadShaders(); // rnddevicemanager.cpp:1657
	static void UnloadShaders(); // rnddevicemanager.cpp:1706
public:
	static TRndDeviceManagerParams s_clientParams;
	static volatile bool s_bHandleMapShutdown; // the decorated name records volatile (@@2_NC); rules.exe passes a volatile only as // hardware
	static bool Init(const TRndDeviceManagerParams& params, TRndWindowManager* pWinMgr, bool useResourceManager); // rnddevicemanager.cpp:300
	static bool BeginFrame(); // rnddevicemanager.cpp:582
	static bool EndFrame(); // rnddevicemanager.cpp:778
	static void OnMapLoad(); // rnddevicemanager.cpp:877
	static void OnMapUnload(); // rnddevicemanager.cpp:883
	static bool ShutDown(); // rnddevicemanager.cpp:1220
	static bool IsActivated(); // rnddevicemanager.cpp:1362
	static void ShutdownMovieThread(); // rnddevicemanager.cpp:1192
	static void ShutdownMovieSystem(); // rnddevicemanager.cpp:1212










	static void SetEnableSynchronizeMovieSystem(bool enable); // rnddevicemanager.h:208
	static void AddManagedTexture(TRndTexture* texture); // rnddevicemanager.cpp:1630
	static void RemoveManagedTexture(TRndTexture* texture); // rnddevicemanager.cpp:1635
	static void OnActivate(bool bForce = false); // rnddevicemanager.cpp:1640
	static void OnDeactivate(); // rnddevicemanager.cpp:1645
	static void ScanManagedTexturesForConsistency(); // rnddevicemanager.cpp:1650



	static float GetTimeMs(); // rnddevicemanager.h:217
	static float GetTimeSecs() { return s_currentTimeSecs; } // rnddevicemanager.h:218
	static float GetTimeDeltaMs(); // rnddevicemanager.h:219
	static float GetTimeDeltaSecs(); // rnddevicemanager.h:220
	static void SetTimeDeltaMs(float currentTimeDeltaMs); // rnddevicemanager.cpp:729

	static bool RenderTargetsWereReset(); // rnddevicemanager.h:223
	static void GetDisplayResolution(float& width, float& height, TRndCamera* pCamera); // rnddevicemanager.cpp:1372
	static void GetCanvasResolution(float& width, float& height, TRndCamera* pCamera); // rnddevicemanager.cpp:1391


	static void SetShaderFilePath(const char* pPath); // rnddevicemanager.h:228
	static const char* GetShaderFilePath(); // rnddevicemanager.h:229
	static void SetRayTraceCallback(bool (*pCallback)(const TVector&, const TVector&)); // rnddevicemanager.cpp:1411
	static void AddEndFrameCallback(void (*pCallback)()); // rnddevicemanager.cpp:738
	static void RemoveEndFrameCallback(void (*pCallback)()); // rnddevicemanager.cpp:753
	static void SetGammaAdjustment(float adjNeg1To1); // rnddevicemanager.cpp:1426


	static float GetGammaAdjustment() { return s_lastGammaAdjNeg1To1; } // rnddevicemanager.h:236
	static void GetGammaRamp(TRndGammaRamp& output); // rnddevicemanager.cpp:1440
	static unsigned int GetRenderThreadID();

	static bool CanSafelyDeleteRenderable() { return s_bDoingSafeDelete; } // rnddevicemanager.h:240
	static void NotifyForSafeRenderableDeletion(bool);
	static void SetOwnerThread(); // rnddevicemanager.cpp:541
	static unsigned int GetOwnerThread() { return s_ownerThreadID; } // rnddevicemanager.h:243
	static bool IsCurrentlyRendering();
	static bool CreateShaderPak(); // rnddevicemanager.cpp:1765
	static void LoadStartupShaders(); // rnddevicemanager.cpp:1755
	static void UnloadStartupShaders(); // rnddevicemanager.cpp:1760
}; // sizeof 0x1
// A gamma table per color channel: 128 entries, each a 16-bit value and the step to the next entry.
struct TRndGammaRamp
{
	struct TRndGammaRampEntry
	{
		TRndGammaRampEntry() : m_base(0), m_delta(0) {}
		unsigned short m_base;
		unsigned short m_delta;
	};
	TRndGammaRamp() : m_generatedFromGamma(0.0f) {}
	TRndGammaRamp(float gamma);
	TRndGammaRamp::TRndGammaRampEntry m_red[128];
	TRndGammaRamp::TRndGammaRampEntry m_green[128];
	TRndGammaRamp::TRndGammaRampEntry m_blue[128];
	float GetGeneratedFromGamma() const { return (m_generatedFromGamma); }
protected:
	float m_generatedFromGamma;
};
// Returns the length of the current frame in milliseconds.
inline float TRndDeviceManager::GetTimeDeltaMs()
{
	return s_currentTimeDeltaMs;
}
// Returns the length of the current frame in seconds.
inline float TRndDeviceManager::GetTimeDeltaSecs()
{
	return s_currentTimeDeltaSecs;
}
// Returns true if the render targets were lost and recreated, so that their old contents are gone.
inline bool TRndDeviceManager::RenderTargetsWereReset() { return s_renderTargetsWereReset; }

extern unsigned int g_loadingThreadID;

#endif
