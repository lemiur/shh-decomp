#include "rndDeviceManager.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include "../MoviePlayer/RndMoviePlayer.h"
#include "../material/RndMaterial_SingleTexture.h"
#include "../../../StdOS/StdThreading.h"
#include "../../../StdOS/PC/StdThreading_PCXbox.h"
#include "../../../Standard/StdAssert.h"
#include <windows.h>
#include "../Geometry/RndRenderable.h"
bool (*TRndDeviceManager::RayTrace)(const TVector&, const TVector&);
float TRndDeviceManager::s_currentTimeMs;
float TRndDeviceManager::s_currentTimeSecs;
float TRndDeviceManager::s_currentTimeDeltaMs;
float TRndDeviceManager::s_currentTimeDeltaSecs;
float TRndDeviceManager::s_gammaAdjustment;
float TRndDeviceManager::s_lastGammaAdjNeg1To1;
unsigned int TRndDeviceManager::s_renderThreadID;
unsigned int TRndDeviceManager::s_ownerThreadID;
volatile bool TRndDeviceManager::s_bActivated; // volatile: retail decorated name and X360 type

unsigned int g_mainThreadID;
static bool s_bOwnerThreadIsMainThread;
static TSynchronizationEvent* s_pThreadSync;
static TThread* s_pMovieThreadHandle;
static TSynchronizationEvent* s_pMovieThreadStart;
static TSynchronizationEvent* s_pMovieThreadSync;
static bool s_bMovieThreadActive;
static volatile bool s_bShuttingDownMoviePlayer; // volatile: X360 PDB

enum { RND_MAX_END_FRAME_CALLBACKS = 3 };
void (*TRndDeviceManager::s_EndFrameCallbacks[3])();
int TRndDeviceManager::s_numEndFrameCallbacks;
#include "../../../Standard/StdCriticalSection.h"
#include "../../../Standard/StdDynArray.h"
static TArray<TRndRenderable*> s_deadRenderables;
static TArray<TRndRenderable*> s_deferredDeadRenderables[1];
static unsigned int s_deferredDeadRenderableIndex;
// The PC renderer reserves category 25 for the dead-renderable queue.
static const STD_CRITSEC_CATEGORY STD_CRITSEC_RENDERABLEDEADLIST_PC = static_cast<STD_CRITSEC_CATEGORY>(25);

























































































bool DummyCollisionCallback(const TVector& srcPos, const TVector& destPos) // FUNCTION: SHH 0x11145d70
{
	return false;
}



void VerifyStructSizesCorrect() // STUB: SHH 0x11145d80 // The debug check requires all of the renderer types referenced by its sizeof assertions.
{




























































































































































}




bool TRndDeviceManager::Init(const TRndDeviceManagerParams& params, TRndWindowManager* pWinMgr, bool useResourceManager) // STUB: SHH 0x111470f0 // Device startup still needs the window, Direct3D, and renderer subsystem initialization sequence.
{
	return false;






































































































































































}


void TRndDeviceManager::AddDeadRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x111476d0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_RENDERABLEDEADLIST_PC));
	s_deadRenderables.Add(pRenderable);

}


void TRndDeviceManager::DeleteDeadRenderables() // STUB: SHH 0x11147740 // The existing private declaration emits a different symbol from the retail public entry point.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_RENDERABLEDEADLIST_PC));


	s_deferredDeadRenderableIndex = (s_deferredDeadRenderableIndex + 1) % (sizeof(s_deferredDeadRenderables) / sizeof(s_deferredDeadRenderables[0]));



	unsigned int numRenderables = s_deadRenderables.Length();
	unsigned int numRemoved = 0;
	unsigned int numSeen = 0;
	for (unsigned int i = 0; i < numRenderables; ++i)
	{
		TRndRenderable* pRenderable = s_deadRenderables.At(i);

		if (pRenderable)
		{
			++numSeen;


			if (pRenderable->RemoveFromAllRenderLists())
			{
				++numRemoved;

				s_deferredDeadRenderables[s_deferredDeadRenderableIndex].Add(pRenderable);
				s_deadRenderables.At(i) = 0;
			}
		}
	}




	if (numRemoved == numSeen)
		s_deadRenderables.Clear();
}


static void DeleteDeferredDeadRenderables() // static: not in the PC map
{

















}


void TRndDeviceManager::SetOwnerThread() // FUNCTION: SHH 0x11147870
{
	s_renderThreadID = Threading_GetCurrentThreadId();
	s_ownerThreadID = Threading_GetCurrentThreadId();
	if (s_ownerThreadID == g_mainThreadID)
	{
		s_bOwnerThreadIsMainThread = true;
	}
	else
	{
		s_bOwnerThreadIsMainThread = false;
	}


























}


bool TRndDeviceManager::BeginFrame() // STUB: SHH 0x111478b0 // Frame setup still needs activation handling, frame timing and renderer startup.
{
	return false;













































































































































}


void TRndDeviceManager::SetTimeDeltaMs(float currentTimeDeltaMs) // FUNCTION: SHH 0x11147a90
{
	s_currentTimeDeltaMs = currentTimeDeltaMs;
	s_currentTimeDeltaSecs = currentTimeDeltaMs * 0.001f;
	s_currentTimeMs += currentTimeDeltaMs;
	s_currentTimeSecs = s_currentTimeMs * 0.001f;
}


void TRndDeviceManager::AddEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147b00
{







	ASSERT(s_numEndFrameCallbacks < RND_MAX_END_FRAME_CALLBACKS);
	ASSERT(pCallback != NULL);

	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		ASSERT(pCallback != s_EndFrameCallbacks[i]);
	}
	s_EndFrameCallbacks[s_numEndFrameCallbacks] = pCallback;
	++s_numEndFrameCallbacks;
}

void TRndDeviceManager::RemoveEndFrameCallback(void (*pCallback)()) // FUNCTION: SHH 0x11147be0
{


	ASSERT(pCallback != NULL);
	int removeCallbackAt = -1;

	for (int i = 0; i < s_numEndFrameCallbacks; ++i)
	{
		if (s_EndFrameCallbacks[i] == pCallback)
		{
			removeCallbackAt = i;
			break;
		}
	}


	ASSERT(removeCallbackAt != -1);
	if (removeCallbackAt == -1)
	{
		return;
	}
	for (int i = removeCallbackAt; i < RND_MAX_END_FRAME_CALLBACKS; ++i)
	{
		s_EndFrameCallbacks[i] = (i == RND_MAX_END_FRAME_CALLBACKS - 1) ? NULL : s_EndFrameCallbacks[i + 1];
	}
}

bool TRndDeviceManager::EndFrame() // STUB: SHH 0x11147cd0 // Frame teardown still needs synchronization, callback traversal and the frame counter update.
{
	return false;
}












































static void SyncRenderThreads() // static: not in the PC map
{





















}


bool RenderablesPendingDeletion() // STUB: SHH 0x11147e20 // The deletion query still needs the locked checks of both deletion queues.
{
	return false;











}


void TRndDeviceManager::OnMapLoad() // FUNCTION: SHH 0x11147ef0
{
	TRndMoviePlayer::OnMapLoad();
}



void TRndDeviceManager::OnMapUnload() // STUB: SHH 0x11147f00 // Map unload still needs the renderer-thread barrier and scene resource teardown.
{





































































}


unsigned long XboxRenderThread(void* pData) // FUNCTION: SHH 0x11147ff0
{
	s_pThreadSync->Set();
	return 1;


















































































































}



unsigned long BinkVideoThread(void* pData) // FUNCTION: SHH 0x11148010
{
	return 1;










































































































}



void TRndDeviceManager::ShutdownMovieThread() // FUNCTION: SHH 0x11148020
{
	if (s_pMovieThreadHandle)
	{
		s_pMovieThreadStart->Set();
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bShuttingDownMoviePlayer = true;
		s_pMovieThreadStart->Set();
		s_pMovieThreadSync->WaitDone();
		s_pMovieThreadSync->Reset();
		s_bMovieThreadActive = false;
	}



}
























































void TRndDeviceManager::ShutdownMovieSystem() // FUNCTION: SHH 0x11148080
{
	ASSERT(s_bMovieThreadActive == FALSE);
	TRndPlaybackInterface::Shutdown();
	TRndMoviePlayer::Shutdown();
}

bool TRndDeviceManager::ShutDown() // STUB: SHH 0x111480d0 // Device shutdown still needs the resource-release and thread teardown sequence.
{
	return false;
}























































































bool TRndDeviceManager::IsActivated() // FUNCTION: SHH 0x11148300
{
	return s_bActivated;




}


void TRndDeviceManager::GetDisplayResolution(float& width, float& height, TRndCamera* pCamera) // STUB: SHH 0x11148310 // Display resolution requires the camera and window output fallback paths.
{














}


void TRndDeviceManager::GetCanvasResolution(float& width, float& height, TRndCamera* pCamera) // STUB: SHH 0x111483b0 // Canvas resolution requires camera, window and device-configuration fallbacks.
{















}


void TRndDeviceManager::SetRayTraceCallback(bool (*pCallback)(const TVector&, const TVector&)) // FUNCTION: SHH 0x11148470
{
	RayTrace = pCallback;
}











void TRndDeviceManager::SetGammaAdjustment(float adjNeg1To1) // FUNCTION: SHH 0x11148480
{
	if (adjNeg1To1 < -1.0)
	{
		adjNeg1To1 = -1.0f;
	}
	if (adjNeg1To1 > 1.0)
	{
		adjNeg1To1 = 1.0f;
	}
	if (adjNeg1To1 < 0.0)
	{
		s_gammaAdjustment = adjNeg1To1 * -1.0f * -0.3f;
	}
	else
	{
		s_gammaAdjustment = adjNeg1To1 * 3.0f;
	}

	TRndGammaRamp ramp(s_gammaAdjustment + 1.0f);
	TRndPlatformDriver::m_lastGammaRamp = ramp;
	TRndPlatformDriver::m_gammaRampChanged = true;
	s_lastGammaAdjNeg1To1 = adjNeg1To1;
}

void TRndDeviceManager::GetGammaRamp(TRndGammaRamp& output) // FUNCTION: SHH 0x11148570
{
	output = TRndPlatformDriver::m_lastGammaRamp;
}






















































































































































































































void TRndDeviceManager::LoadShaders() // STUB: SHH 0x11148590 // The shared declaration's access differs from retail, and the shader load sequence is incomplete.
{













































}

void TRndDeviceManager::UnloadShaders() // STUB: SHH 0x11148670 // The shared declaration's access differs from retail, and the shader release sequence is incomplete.
{













































}

void TRndDeviceManager::LoadStartupShaders() // FUNCTION: SHH 0x11148750
{
	TRndMaterial_SingleTexture::LoadShaders();
}


void TRndDeviceManager::UnloadStartupShaders() // FUNCTION: SHH 0x11148760
{
	TRndMaterial_SingleTexture::UnloadShaders();
}


bool TRndDeviceManager::CreateShaderPak() // FUNCTION: SHH 0x11148770
{
	return true;
}
