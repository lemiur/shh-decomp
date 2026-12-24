#include "RenderAPI.h"
#include "gamemanager.h"
#include "gamemodules.h"
#include "../ENet/networkimplement.h"
#include "../eGraphics/system/rndDeviceManager.h"
#include "System/RndDisplayManager.h"
#include "../../Standard/StdArchive.h"
#include "../../Standard/StdMem_Track.h"
#include "StdPack.h"
#include "../../Standard/StdSimple.h"
#include "StdGlobalResource.h"
#include "../../StdGlobal/StdGlobalStream.h"
#include "../../StdOS/StdThreading.h"
#include "input.h"
#include "../../StdGlobal/StdGlobalShell.h"
#include "../../../SrcCore/GCore/gameexec.h"
#include "../../Standard/StdTimer.h"
#include "../eGraphics/particles/rndParticleSynthImplement.h"
#include "../../Tools/HavokTools/HavokSerialization.h"
#include "../../../SrcCore/GScriptCore/ScriptBind.h"
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../StdGlobal/StdCinematics.h"
#include "../../StdAudio/Compat/TSoundAPI.h"
#include "SceneBoneAnimAPI.h"
#include "../eGraphics/material/RndDynamicTexture.h"
#include "../eGraphics/material/RndTexture.h"
#include "Material/RndMaterial.h"
#include "Geometry/rndModel.h"
#include "../eGraphics/Scene/RndSector.h"
#include "../eGraphics/Scene/rndWorld.h"
#include "Scene/RndScene.h"
#include "../eGraphics/MoviePlayer/RndMovieFile.h"
#include "../eGraphics/Helpers/Rnd2DPrim.h"
#include "../eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Standard/StdMemory.h"
#include <windows.h>
#include "Geometry/RndImm.h"
#include "VisualHints/RndVisualHint.h"
#include "../../../SrcCore/GCore/GObjects/GO.h"
#include "../../../SrcCore/GCore/IUIManager.h"
#include "../../../SrcCore/GCore/GameLoadLog.h"



// GLOBAL: SHH 0x11df4d9c
bool g_ShuttingDown;




























// Creates the input system and connects it to the game window.
void GAMEMODULES::GameInitInput(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66d80
{
	IStandard->base.pIF->pInput = Input_ConstructInterface();





	ASSERT(IStandard->base.pIF->pInput);
	IStandard->base.pIF->pInput->Init(TShellInterface::GetInterface()->GetWindowHandle());
}







// Would start the network layer, but TNetwork::Allocate() is empty here.
void GAMEMODULES::GameInitNetwork(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66e10
{
	TNetwork::Allocate();
}

// Would shut the network layer down, but TNetwork::Deallocate() is empty here.
void GAMEMODULES::GameUnInitNetwork(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66e20
{
	TNetwork::Deallocate();
}

// Starts the loading screen from the XML file, if one is given; otherwise turns on the text load log, unless
// "loadparams" names a picture. That has six tiles and is drawn once, centered only if ScreenResWidth is 1280.
void GAMEMODULES::GameInitLoadingScreen(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f66e30
{
	TRndVisualHintManager::BeginFrame();
	TGO::CreateFontManager();

	Mem_PushCategory("Loading Screen", MEMORYGROUP_FX_UI);
	bool bPakMode = IStandard->base.pIF->pStaticParams->strLoadingParams.IsEmpty()
		|| !IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty();

	if (IStandard->base.pIF->pStaticParams->strLoadingScreenXmlName.Length())
	{
		TGameLoadLog::SetEnabled(false);
		_UI::ILoadingScreenManager::LoadingScreen_Start();
	}
	else
	{
		TGameLoadLog::SetEnabled(IStandard->base.pIF->pStaticParams->strLoadingParams.Length() == 0);
		TGameLoadLog::Clear();
	}

	if (bPakMode)
	{
		Mem_PopCategory("Loading Screen");
		return;
	}

	const char* pSuffix[] = { "_topleft", "_topcenter", "_topright", "_bottomleft", "_bottomcenter", "_bottomright", 0 };
	TResource<TRndTexture> pTexture[6];
	for (int i = 0; i < 6; ++i)
	{
		TString str("%s%s", *IStandard->base.pIF->pStaticParams->strLoadingParams, pSuffix[i]);
		IStandard->base.pIF->pRes->PreCache(pTexture[i], str, RESOURCETYPE_TEXTURE);

		if (!IStandard->base.pIF->pRes->Lock(pTexture[i]))
		{
			Warning(WARNING_Programming, TString("Couldn't load loadingscreen texture '%s'", *str));
			IStandard->base.pIF->pStaticParams->strLoadingParams = "";
			return;
		}
	}

	int totalWidth = 0;
	int totalHeight = 0;
	for (int i = 0; i < 3; ++i)
		totalWidth += pTexture[i]->CreationWidth();
	totalHeight = pTexture[0]->CreationHeight() + pTexture[3]->CreationHeight();
	if (totalHeight == 768)
		totalHeight = 720;

	int screenW = IStandard->base.pIF->pDynamicParams->ScreenResWidth;
	int screenH = IStandard->base.pIF->pDynamicParams->ScreenResWidth * 9 / 16;
	int xStart = (screenW - totalWidth) / 2;
	int yStart = (screenH - totalHeight) / 2;

	TColor color(255, 255, 255, 255);
	for (int i = 0; i < 6; ++i)
	{
		TRndImm::SetMaterial(pTexture[i], 0xf, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
		TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::Get2DDebugList(), 1, 4, RND2DCOORD_VIRTUAL, 3);
		const int group_x = i % 3;
		const int group_y = i / 3;
		int x = xStart;
		int y = yStart;
		for (int j = 0; j < i % 3; ++j)
			x += pTexture[j]->CreationWidth();
		if (i >= 3)
			y += pTexture[i - 3]->CreationHeight();

		pVtx->SetColor(color);
		pVtx->SetPosition(x, y, 0.0f);
		pVtx->SetUV(0.0f, 0.0f);
		pVtx->Next();

		pVtx->SetColor(color);
		pVtx->SetPosition(x, y + pTexture[i]->CreationHeight(), 0.0f);
		pVtx->SetUV(0.0f, 1.0f);
		pVtx->Next();

		pVtx->SetColor(color);
		pVtx->SetPosition(x + pTexture[i]->CreationWidth(), y, 0.0f);
		pVtx->SetUV(1.0f, 0.0f);
		pVtx->Next();

		pVtx->SetColor(color);
		pVtx->SetPosition(x + pTexture[i]->CreationWidth(), y + pTexture[i]->CreationHeight(), 0.0f);
		pVtx->SetUV(1.0f, 1.0f);
		pVtx->Next();
		TRndImm::End();
	}

	TRndDisplayManager::Present();
	TRndVisualHintManager::EndFrame();
	Mem_PopCategory("Loading Screen");
}


























// Creates the resource manager, registers how each type of asset is loaded and released, and, unless the game
// runs from pak files, requests the global resources.
void GAMEMODULES::GameInitResourceManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f676c0
{
	Mem_PushCategory("ResourceManagerAlloc", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->pRes = new TResourceManager(TResourceManager::eGame, 0);
	Mem_PopCategory("ResourceManagerAlloc");

	TResourceManager::RegisterAssetTypeAsStandardText(RESOURCETYPE_STANDARDTEXT);
	TResourceManager::RegisterAssetTypeAsStandardText(RESOURCETYPE_PINTEXT);
	TResourceManager::RegisterAssetTypeAsStandardText(RESOURCETYPE_CSVFILE);
	TResourceManager::RegisterAssetTypeAsStandardText(RESOURCETYPE_STRINGTABLE);
	TResourceManager::RegisterAssetTypeAsRawData(RESOURCETYPE_XML);
	TResourceManager::RegisterAssetTypeAsRawData(RESOURCETYPE_BINARY_XML);
	TResourceManager::RegisterAssetType(RESOURCETYPE_OGG_VORBIS, true, TSoundAPI::Resource_LoadOggVorbis, 0, TSoundAPI::Resource_UnloadOggVorbis, 0, 0, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_AUDIO_CONFIGURATION, true, TSoundAPI::Resource_LoadConfiguration, 0, TSoundAPI::Resource_UnloadConfiguration, 0, TSoundAPI::Resource_GetConfigurationDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_TEXTURE, true, TRndTexture::Resource_Load, 0, TRndTexture::Resource_Unload, TRndTexture::Resource_Stat, 0, TRndTexture::Resource_MapUnload);
	TResourceManager::RegisterAssetType(RESOURCETYPE_MATERIAL, true, TRndMaterial::Resource_Load, 0, TRndMaterial::Resource_Unload, 0, TRndMaterial::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_MODEL, true, TRndModel::Resource_Load, 0, TRndModel::Resource_Unload, TRndModel::Resource_Stat, TRndModel::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_SECTOR, true, TRndSector::Resource_Load, 0, TRndSector::Resource_Unload, 0, TRndSector::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_RENDERSCENE, true, TRndWorld::Resource_Load, TRndWorld::Resource_Init, TRndWorld::Resource_Unload, 0, TRndWorld::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_SKELETON_MODEL, true, TAnimationAPI::Resource_LoadSkel, TAnimationAPI::Resource_InitSkel, TAnimationAPI::Resource_UnloadSkel, TAnimationAPI::Resource_StatSkel, TAnimationAPI::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_SKELETON_ANIM, true, TAnimationAPI::Resource_LoadAnim, TAnimationAPI::Resource_InitAnim, TAnimationAPI::Resource_UnloadAnim, TAnimationAPI::Resource_StatAnim, 0, TAnimationAPI::Resource_AnimMapUnload);
	TResourceManager::RegisterAssetType(RESOURCETYPE_CINEMATIC, true, TAnimatedCinematicData::Resource_Load, TAnimatedCinematicData::Resource_Init, TAnimatedCinematicData::Resource_Unload, 0, TAnimatedCinematicData::Resource_GetDependencies, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_BINK_MOVIE, true, TRndMovieFile::Resource_Load, 0, TRndMovieFile::Resource_Unload, 0, 0, 0);
	TResourceManager::RegisterAssetType(RESOURCETYPE_PHONEME_PACKFILE, true, TPackFile::Resource_Load, 0, TPackFile::Resource_Unload, 0, 0, 0);













































	TTimerManager::PushTimer(__FILE__, __LINE__, "PrecacheGlobalResources");
	IStandard->base.pIF->pRes->PreCacheGlobalResources();
	TTimerManager::PopTimer(__FILE__, __LINE__);
}



// Deletes the resource manager.
void GAMEMODULES::GameUnInitResourceManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67970
{
	if (IStandard->base.pIF->pRes)
	{
		delete IStandard->base.pIF->pRes;
		IStandard->base.pIF->pRes = 0;
	}
}
// Does nothing; pack files need no setup here.
void GAMEMODULES::GameInitPackMode(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f679d0
{


}

// Creates the stream manager, applies the streaming settings, and registers how textures, models and sectors
// are loaded and released while streaming.
void GAMEMODULES::GameInitStreamManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f679e0
{
	if (!IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr = new TStreamManager;

	bool bEnable = IStandard->base.pIF->pStaticParams ? IStandard->base.pIF->pStaticParams->enableStreaming : 0;
	bool bEmulate = IStandard->base.pIF->pStaticParams ? IStandard->base.pIF->pStaticParams->emulateStreaming : 0;
	bool bUsePak = IStandard->base.pIF->pStaticParams ? (IStandard->base.pIF->pStaticParams->setPackMode != 0) : 0;
	bool bLog = IStandard->base.pIF->pStaticParams ? !IStandard->base.pIF->pStaticParams->noLog : 0;

	IStandard->base.pIF->pStreamMgr->EnableStreaming(bEnable, bEmulate, bUsePak, bLog);

	IStandard->base.pIF->pStreamMgr->RegisterLoadCallback(TRndTexture::Resource_Load, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->pStreamMgr->RegisterLoadCallback(TRndModel::Resource_Load, RESOURCETYPE_MODEL);
	IStandard->base.pIF->pStreamMgr->RegisterLoadCallback(TRndSector::Resource_Load, RESOURCETYPE_SECTOR);

	IStandard->base.pIF->pStreamMgr->RegisterUnloadCallback(TRndTexture::Resource_Unload, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->pStreamMgr->RegisterUnloadCallback(TRndModel::Resource_Unload, RESOURCETYPE_MODEL);
	IStandard->base.pIF->pStreamMgr->RegisterUnloadCallback(TRndSector::Resource_UnloadStreaming, RESOURCETYPE_SECTOR);

	IStandard->base.pIF->pStreamMgr->RegisterInitCallback(TRndSector::Resource_InitStreaming, RESOURCETYPE_SECTOR);
}




// Stops the thread that reads files and all streaming, then deletes the stream manager.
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




// Does nothing; the file system needs no setup here.
void GAMEMODULES::GameInitFileSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67c90
{




}

// Starts the renderer at the configured resolution and assigns the scene lists for world, UI and effects.
void GAMEMODULES::GameInitResolution(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67ca0
{
	Mem_PushCategory("GraphicsAgents", MEMORYGROUP_PROGRAMMING);

	TRndWindowManager window;
	window.m_fullscreen = IStandard->base.pIF->pDynamicParams->FullScreen;
	window.m_hWnd = TShellInterface::GetInterface()->GetWindowHandle();
	window.m_hInst = TShellInterface::GetInterface()->GetInstanceHandle();
	TShellInterface::GetInterface()->GetWindowRectangle(window.m_winPos);
	if (window.m_fullscreen)
	{
		SetWindowLong((HWND)window.m_hWnd, GWL_STYLE, WS_POPUP | WS_SYSMENU | WS_VISIBLE);
	}

	int w = IStandard->base.pIF->pDynamicParams->ScreenResWidth;
	int h = IStandard->base.pIF->pDynamicParams->ScreenResHeight;
	if (IStandard->base.pIF->pStaticParams->relaunch)
	{
		w = IStandard->base.pIF->pStaticParams->reloadVidResWidth;
		h = IStandard->base.pIF->pStaticParams->reloadVidResHeight;
	}

	TRndDeviceManagerParams params;
	params.m_screenWidth = w;
	params.m_screenHeight = h;
	params.m_virtualWidth = 1280;
	params.m_virtualHeight = 720;
	params.m_enableSunlight = !IStandard->base.pIF->pStaticParams->disableSunlight;
	params.m_enableBlendShapes = !IStandard->base.pIF->pStaticParams->disableBlendShapes;
	params.m_skipFirstTextureMIP = IStandard->base.pIF->pStaticParams->skipFirstTextureMIP;
	params.m_autoDownResTextures = IStandard->base.pIF->pDynamicParams->AutoDownResTextures;
	params.m_convertTriStripsIntoTriLists = IStandard->base.pIF->pStaticParams->convertTriStripsIntoTriLists;
	params.m_disableVSync = IStandard->base.pIF->pStaticParams->disableVSync;
	params.m_maxStackPoolPreAllocMem = 0x40000;

	bool bLowQualityShaders = false;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pDynamicParams)
	{
		bLowQualityShaders = IStandard->base.pIF->pDynamicParams->LowQualityShaders;
	}
	if (IStandard->base.pIF->pStaticParams->relaunch)
	{
		bLowQualityShaders = IStandard->base.pIF->pStaticParams->reloadLowQualityShaders;
	}
	if (bLowQualityShaders)
	{
		params.m_buffFmt = RND_PIXELFORMAT_32BIT_INTEGER;
	}
	else
	{
		params.m_buffFmt = RND_PIXELFORMAT_64BIT_HALF;
	}

	TRndDeviceManager::Init(params, &window, true);

	// Original quirk: set after TRndDeviceManager::Init.
	params.m_maxImmHandles = 1024;

	TRndScene::SetNumActiveLists(6);
	TRndScene::AssignAgent(0, 0, true);
	TRndScene::AssignAgent(2, 2, true);
	TRndScene::AssignAgent(3, 1, true);
	TRndScene::AssignAgent(4, 2, true);
	TRndScene::AssignAgent(1, 1, true);
	TRndScene::AssignAgent(5, 2, false);
	TRndScene::SetDefaultWorldListID(0);
	TRndScene::SetDefaultUI2DListID(2);
	TRndScene::SetDefaultUI3DListID(3);
	TRndScene::SetDefaultUI2DPost3DListID(4);
	TRndScene::SetDefaultScreenFXListID(1);
	TRndScene::SetLoadingScreenListID(5);
	TRnd3DPrim::SetDefaultRenderList(TRndScene::Get3DDebugList());
	TRnd2DPrim::SetDefaultRenderList(TRndScene::Get2DDebugList());

	Mem_PopCategory("GraphicsAgents");
}





























































































































































































































// Marks the game as shutting down and shuts the renderer down.
void GAMEMODULES::GameUnInitResolution(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fb0
{
	g_ShuttingDown = true;
	TRndDeviceManager::ShutDown();


}


// Does nothing; the console is created earlier, before the modules start.
void GAMEMODULES::GameInitConsole(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fd0
{







}

// Creates the particle system, prepares the Havok data loader and reads the script binds.
void GAMEMODULES::GameInitSystemComponent(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f67fe0
{



	TTimerManager::SetTimer("GameInit");








	IStandard->base.pIF->pParticleSynth = new TParticleSynthSlayerInterface;

	physics::import::Init();


	TScriptBindSystem::GetSingleton()->Deserialize();
}

// Deletes the particle system.
void GAMEMODULES::GameUnInitSystemComponent(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68080
{










	delete IStandard->base.pIF->pParticleSynth;
	IStandard->base.pIF->pParticleSynth = 0;


}

// Loads the first map of the game.
void GAMEMODULES::GameInitFirstMap(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f680d0
{
	gGame->LoadFirstMap();
}





// Gives the resource manager its time slice for this frame, if it exists.
void GAMEMODULES::GameUpdateResourceManager(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f680e0
{
	if (IStandard->base.pIF->pRes)
		IStandard->base.pIF->pRes->Tick(elapse, flags);
}
// Gives the stream manager its time slice for this frame, if it exists.
void GAMEMODULES::GameUpdateStreaming(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68110
{
	if (IStandard->base.pIF->pStreamMgr)
		IStandard->base.pIF->pStreamMgr->Tick(elapse, flags);
}
void GAMEMODULES::GameUpdateInput(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f68140
{
	float time = TGameManager::GetPrevInputElapsed() + TGameManager::GetElapsed();
	int tickCount = int(time / (1.0f / 60.0f));
	time -= float(tickCount) * (1.0f / 60.0f);
	IStandard->base.pIF->Input()->Update(tickCount);
	TGameManager::SetPrevInputElapsed(time);
}


































// Does nothing; the console is updated elsewhere.
void GAMEMODULES::GameUpdateConsole(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f681e0
{




}

// Renders and shows a frame, then waits so that the game runs at no more than 30 frames per second.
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
// Reads a pack file into memory and checks it. Resource_Unload() frees it.
inline void* TPackFile::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x10f68820
{
	TPackFile* pPack = reinterpret_cast<TPackFile*>(new unsigned char[archiveLength]);
	archive.Serialize(pPack, archiveLength);
	pPack->VerifyData();
	return pPack;
}
// Frees a pack file that Resource_Load() read.
inline void TPackFile::Resource_Unload(void* pData) // FUNCTION: SHH 0x10f68880
{
	delete[] static_cast<unsigned char*>(pData);
}


