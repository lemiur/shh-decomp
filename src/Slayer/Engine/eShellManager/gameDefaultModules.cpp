#include "gamemanager.h"
#include "gamemodules.h"
#include "../ENet/networkimplement.h"
#include "../eGraphics/system/rndDeviceManager.h"
#include "../eGraphics/system/RndDisplayManager.h"
#include "../../Standard/StdArchive.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdPack.h"
#include "../../Standard/StdSimple.h"
#include "../../StdGlobal/StdGlobalResource.h"
#include "../../StdGlobal/StdGlobalStream.h"
#include "../../StdOS/StdThreading.h"
#include "input/input.h"
#include "../../StdGlobal/StdGlobalShell.h"
#include "../../../SrcCore/GCore/gameexec.h"
#include "../../Standard/StdTimer.h"
#include "../eGraphics/particles/rndParticleSynthImplement.h"
#include "../../Tools/HavokTools/HavokSerialization.h"
#include "../../../SrcCore/GScriptCore/ScriptBind.h"




















// GLOBAL: SHH 0x11df4d9c
bool g_ShuttingDown;


































void GAMEMODULES::GameInitInput(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66d80
{
	IStandard->base.pIF->pInput = Input_ConstructInterface();





	ASSERT(IStandard->base.pIF->pInput);
	IStandard->base.pIF->pInput->Init(TShellInterface::GetInterface()->GetWindowHandle());
}








void GAMEMODULES::GameInitNetwork(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66e10
{
	TNetwork::Allocate();
}


void GAMEMODULES::GameUnInitNetwork(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66e20
{
	TNetwork::Deallocate();
}



// STUB: SHH 0x10f66e30 // The loading-screen branches need the resource, font and immediate renderer call chains. (void GAMEMODULES::GameInitLoadingScreen(float& elapse, unsigned int& flags))

























































































































// STUB: SHH 0x10f676c0 // The asset registration callback types and resource-manager construction remain open. (void GAMEMODULES::GameInitResourceManager(float& elapse, unsigned int& flags))












































































void GAMEMODULES::GameUnInitResourceManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67970
{
	if (IStandard->base.pIF->pRes)
	{
		delete IStandard->base.pIF->pRes;
		IStandard->base.pIF->pRes = 0;
	}
}

void GAMEMODULES::GameInitPackMode(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f679d0
{


}



// STUB: SHH 0x10f679e0 // Streaming setup needs the PC resource callback and configuration types. (void GAMEMODULES::GameInitStreamManager(float& elapse, unsigned int& flags))



























void GAMEMODULES::GameUnInitStreamManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67c10
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		TGameManager::CloseThreads();
		IStandard->base.pIF->pStreamMgr->ForceShutDownImmediate();
		delete IStandard->base.pIF->pStreamMgr;
		IStandard->base.pIF->pStreamMgr = 0;
	}
}





void GAMEMODULES::GameInitFileSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67c90
{




}


// STUB: SHH 0x10f67ca0 // Window and graphics device initialization needs the PC device-parameter layout. (void GAMEMODULES::GameInitResolution(float& elapse, unsigned int& flags))








































































































































































































































































































void GAMEMODULES::GameUnInitResolution(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fb0
{
	g_ShuttingDown = true;
	TRndDeviceManager::ShutDown();


}



void GAMEMODULES::GameInitConsole(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fd0
{







}


void GAMEMODULES::GameInitSystemComponent(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fe0
{



	TTimerManager::SetTimer("GameInit");








	IStandard->base.pIF->pParticleSynth = new TParticleSynthSlayerInterface;

	physics::import::Init();


	TScriptBindSystem::GetSingleton()->Deserialize();
}


void GAMEMODULES::GameUnInitSystemComponent(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68080
{










	delete IStandard->base.pIF->pParticleSynth;
	IStandard->base.pIF->pParticleSynth = 0;


}


void GAMEMODULES::GameInitFirstMap(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f680d0
{
	gGame->LoadFirstMap();
}






void GAMEMODULES::GameUpdateResourceManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f680e0
{
	if (IStandard->base.pIF->pRes)
		IStandard->base.pIF->pRes->Tick(elapse, flags);
}

void GAMEMODULES::GameUpdateStreaming(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68110
{
	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->Tick(elapse, flags);
}
void GAMEMODULES::GameUpdateInput(float& elapse, unsigned int& flags) // STUB: SHH 0x10f68140 // The PC update has one fewer virtual call and a different input-state frame.
{
	const float inputFrameInterval = 1.0f / 60.0f;
	float accumulated = TGameManager::GetPrevInputElapsed() + TGameManager::GetElapsed();
	int frames = int(accumulated / inputFrameInterval);
	accumulated -= float(frames) * inputFrameInterval;
	IStandard->base.pIF->pInput->Update(frames);
	TGameManager::SetPrevInputElapsed(accumulated);
}



































void GAMEMODULES::GameUpdateConsole(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f681e0
{




}


void GAMEMODULES::GameUpdateDisplay(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f681f0
{
	static unsigned __int64 previousClocks;
	bool bVsync = false;
	TRndDisplayManager::Present();

	// PC target frame interval in milliseconds.
	unsigned __int64 desiredClocks = TTimerManager::ConvertMsToClocks(33.323333740234375f);
	unsigned __int64 currentClocks = TTimerManager::GetClocks();
	unsigned __int64 elapsedClocks = currentClocks - previousClocks;
	if (!bVsync && desiredClocks > elapsedClocks)
	{
		unsigned __int64 sleepClocks = desiredClocks - elapsedClocks;
		Threading_Sleep(TTimerManager::ConvertClocksToMs(sleepClocks), false);
		while (TTimerManager::GetClocks() - currentClocks < sleepClocks)
			Threading_Sleep(0.0f, false);
	}
	previousClocks = TTimerManager::GetClocks();
}

void* TPackFile::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10f68820
{
	TPackFile* pPack = reinterpret_cast<TPackFile*>(new unsigned char[archiveLength]);
	archive.Serialize(pPack, archiveLength);
	pPack->VerifyData();
	return pPack;
}

void TPackFile::Resource_Unload(void* pData) // FUNCTION: SHH 0x10f68880
{
	delete[] static_cast<unsigned char*>(pData);
}

// STUB: SHH 0x10f688a0 ??0TRndDeviceManagerParams@@QAE@XZ // The PC device parameters need their original member initializers.
