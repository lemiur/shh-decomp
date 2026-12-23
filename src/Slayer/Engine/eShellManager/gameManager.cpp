#include "RenderAPI.h"
#include "gamemanager.h"
#include "gamemodules.h"
#include "../../../SrcOptionalLibs/TSaxParser/TSaxParser.h"
#include "StdFile.h"
#include "../../Standard/TXMLPropertyArchiveHandler.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include "input.h"
#include "gameconstants.h"
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../StdGlobal/EGlobalConsoleInterface.h"
#include "../../Standard/StdTimer.h"
#include "../../StdGlobal/StdGlobalShell.h"
#include "../../../SrcCore/GCore/GObjects/GO.h"
#include "../../Standard/StdAssert.h"
#include <stdlib.h>
#include "../../Standard/StdFileName.h"
#include "../../StdOS/PC/pcStdFile.h"
#include <string.h>
#include "XMLHeader.h"

// Retail inlines this into the atexit destructors of the three static managers below.
inline TGameLinkManager::~TGameLinkManager() { TGameLink* link = m_head; while (link) { TGameLink* next = link->m_next; delete link; link = next; } }
unsigned int TGameManager::m_flags;
float TGameManager::m_timeElapsed = 0.0f;
unsigned __int64 TGameManager::m_previousFrameMiliseconds = 0;
float TGameManager::m_timePrevElapsedInput = 0.0f;
TGameLinkManager TGameManager::m_loaders;
TGameLinkManager TGameManager::m_unLoaders;
TGameLinkManager TGameManager::m_tickers;
int TGameManager::m_argc = 0;
char** TGameManager::m_argv = 0;
void* TGameManager::m_ScriptExportInterface = 0;
TArray<TString> TGameManager::m_parameters;
TConstantContainer TGameManager::m_constants;
TArray<TString> TGameManager::m_dCustomConstantCommand;






// Does nothing; only the game's own implementation can convert Havok files.
inline void THavokUtilInterface::CreateHavokNativeFile(int type, TString, TString, bool, bool) // FUNCTION: SHH 0x10f6a510
{
}





// Converts a Havok animation or skeleton file to a console's native format. The last two flags are misnamed:
// the first one selects the Xbox 360 and the second one the PlayStation 3.
inline void THavokUtilInterfaceGame::CreateHavokNativeFile(int type, TString source, TString destination, bool overwrite, bool compress) // FUNCTION: SHH 0x10f6aa90
{
	_CreateHavokNativeFile(type, source, destination, overwrite, compress);
}

// Registers the engine's modules in the order in which they start, stop and run every frame.
void TGameManager::InitDefaultModules() // FUNCTION: SHH 0x10f691b0
{


	m_loaders.Add("INPUT", GAMEMODULES::GameInitInput, GAME_LINK_SYSTEM, "Init_Input", TIMERCAT_INIT);
	m_loaders.Add("NETWORK", GAMEMODULES::GameInitNetwork, GAME_LINK_SYSTEM, "Init_Network", TIMERCAT_INIT);
	m_loaders.Add("RESOURCEMANAGER", GAMEMODULES::GameInitResourceManager, GAME_LINK_SYSTEM, "Init_ResMgr", TIMERCAT_INIT);
	m_loaders.Add("MAPSEQUENCE", GAMEMODULES::GameInitMapSequence, GAME_LINK_NORMAL, "Init_MapSequence", TIMERCAT_INIT);
	m_loaders.Add("INITRESOLUTION", GAMEMODULES::GameInitResolution, GAME_LINK_SYSTEM, "Init_Resolution", TIMERCAT_INIT);
	m_loaders.Add("INITCONSOLE", GAMEMODULES::GameInitConsole, GAME_LINK_SYSTEM, "Init_Console", TIMERCAT_INIT);
	m_loaders.Add("READPAKFILE", GAMEMODULES::GameInitPackMode, GAME_LINK_SYSTEM, "Init_ReadPAK", TIMERCAT_INIT);
	m_loaders.Add("STREAMMANAGER", GAMEMODULES::GameInitStreamManager, GAME_LINK_SYSTEM, "Init_StreamMgr", TIMERCAT_INIT);
	m_loaders.Add("STRING", GAMEMODULES::GameInitString, GAME_LINK_NORMAL, "Init_String", TIMERCAT_INIT);
	m_loaders.Add("LOADINGSCREEN", GAMEMODULES::GameInitLoadingScreen, GAME_LINK_SYSTEM, "Loadingscreen", TIMERCAT_INIT);
	m_loaders.Add("WEATHER", GAMEMODULES::GameInitWeatherSystem, GAME_LINK_SYSTEM, "Init_Weather", TIMERCAT_INIT);
	m_loaders.Add("SYSTEMCOMPONENTS", GAMEMODULES::GameInitSystemComponent, GAME_LINK_SYSTEM, "Init_Components", TIMERCAT_INIT);
	m_loaders.Add("GAME", 0, GAME_LINK_NORMAL, "Init_Game", TIMERCAT_INIT);
	m_loaders.Add("FIRSTMAP", GAMEMODULES::GameInitFirstMap, GAME_LINK_NORMAL, "Init_FirstMap", TIMERCAT_INIT);
	m_loaders.Add("COMPLETELOAD", 0, GAME_LINK_NORMAL, "Init_Completed", TIMERCAT_INIT);
	m_loaders.Add("FILESYSTEM", GAMEMODULES::GameInitFileSystem, GAME_LINK_SYSTEM, "Init_FileSystem", TIMERCAT_INIT);


	m_unLoaders.Add("GAME", 0, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("SYSTEMCOMPONENTS", GAMEMODULES::GameUnInitSystemComponent, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("WEATHER", GAMEMODULES::GameUnInitWeatherSystem, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("INITRESOLUTION", GAMEMODULES::GameUnInitResolution, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("RESOURCEMANAGER", GAMEMODULES::GameUnInitResourceManager, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("STREAMMANAGER", GAMEMODULES::GameUnInitStreamManager, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("STRING", GAMEMODULES::GameUnInitString, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);
	m_unLoaders.Add("NETWORK", GAMEMODULES::GameUnInitNetwork, GAME_LINK_NORMAL, 0, TIMERCAT_UNCATEGORIZED);


	m_tickers.Add("RESOURCEMANAGER", GAMEMODULES::GameUpdateResourceManager, GAME_LINK_SYSTEM, "Tick_ResMgr", TIMERCAT_SYSTEM);
	m_tickers.Add("STREAMMANAGER", GAMEMODULES::GameUpdateStreaming, GAME_LINK_SYSTEM, "Tick_StreamMgr", TIMERCAT_SYSTEM);
	m_tickers.Add("INPUT", GAMEMODULES::GameUpdateInput, GAME_LINK_SYSTEM, "SysUpdate_Input", TIMERCAT_SYSTEM);
	m_tickers.Add("CONSOLE", GAMEMODULES::GameUpdateConsole, GAME_LINK_SYSTEM, "SysUpdate_Console", TIMERCAT_SYSTEM);
	m_tickers.Add("GAME", 0, GAME_LINK_NORMAL, "SysUpdate_Game", TIMERCAT_SYSTEM);
	m_tickers.Add("DISPLAY", GAMEMODULES::GameUpdateDisplay, GAME_LINK_SYSTEM, "SysUpdate_Render", TIMERCAT_RENDERING);
}

// Creates the console, reads the settings from command line and files, and registers the modules.
void TGameManager::Init(int argc, const char** argv) // FUNCTION: SHH 0x10f69500
{
	typedef bool Bool;



	ASSERTMSG(sizeof( Bool ) == 1, "sizeof( Bool ) is not eqaul 1.  TArchive assumes that sizeof( Bool ) == 1.  Please fix immediately!");

	IStandard->base.pIF->pHavokUtilInterface = new THavokUtilInterfaceGame;
	IStandard->base.pIF->bEngineMode = true;

	m_argc = argc;
	m_argv = const_cast<char**>(argv);
	m_flags = GAME_MANAGEMENT_FIRSTFRAME;
	m_parameters.Clear();

	TTimerManager::Init();
	unsigned int seed = static_cast<unsigned int>(TTimerManager::GetClocks());
	TGO::RandSeed(seed);









	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_INIT);
	TTimerManager::LockGroup(true);

	Mem_PushCategory("Console", MEMORYGROUP_PROGRAMMING);
	IStandard->base.pIF->lpConsole = CreateConsole();

	IStandard->base.pIF->pStaticParams = new TStaticParams;
	IStandard->base.pIF->pDynamicParams = new TDynamicParams;

	IStandard->base.pIF->pStaticParams->version_major = 6;
	IStandard->base.pIF->pStaticParams->version_minor = 28;
	IStandard->base.pIF->pStaticParams->pVersion_Name = "Silent Hill";
	IStandard->base.pIF->pStaticParams->pVersion_SubString = "Changelist: #633214";
	AddConstants();

	for (int i = 0; i < argc; ++i)
		m_parameters.Add(argv[i]);

	IStandard->base.pIF->lpConsole->ParseCommandLine(m_parameters);
	Mem_PopCategory("Console");
	IStandard->base.pIF->pStaticParams->sessionName.ReplaceCharacter('_', ' ');

	char executablePath[256];
	strcpy(executablePath, __argv[0]);
	TString exeDir = executablePath;
	exeDir.Path_GetPath();
	Dir_Change(*exeDir);
	if (IStandard->base.pIF->pStaticParams->rootDir.Length())
	{
		char root[256];
		_fullpath(root, IStandard->base.pIF->pStaticParams->rootDir.GetBufPtr(), sizeof(root));
		StrCat(root, "\\");
		TFileName::InitRoot(root, true);
		StdFile::SetRoot(root);
		Dir_SetRoot(root);
	}
	else
	{
		Dir_SetRoot(*(exeDir + "..\\Engine\\"));
	}

	IStandard->base.pIF->pDynamicParams->InitConsole();
	LoadConstants();
	IStandard->base.pIF->lpConsole->ParseCommandLine(m_parameters);
	IStandard->base.pIF->lpConsole->LoadVariables();

	if (IStandard->base.pIF->pDynamicParams->AutoDownResTextures == 0
		&& IStandard->base.pIF->pDynamicParams->LowQualityShaders)
		IStandard->base.pIF->pDynamicParams->AutoDownResTextures = 512;
	if (IStandard->base.pIF->pDynamicParams->AutoDownResTextures == 512
		&& !IStandard->base.pIF->pDynamicParams->LowQualityShaders)
		IStandard->base.pIF->pDynamicParams->AutoDownResTextures = 0;

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		IStandard->base.pIF->pStaticParams->genBinaryXML = false;
		IStandard->base.pIF->pStaticParams->forceGenBinaryXML = false;
	}
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->forceGenBinaryXML)
		IStandard->base.pIF->pStaticParams->enableBinaryXML = false;

	IStandard->base.pIF->pStaticParams->levelName = IStandard->base.pIF->pStaticParams->strLevelName;
	IStandard->base.pIF->pStaticParams->inToolMode = false;

	// This launch option waits indefinitely for a debugger.
	if (IStandard->base.pIF->pStaticParams->detectDirectLaunch)
	{
		while (true)
		{
			int wait = 0; // R36: the original stores 0 to a local on every spin
		}
	}

	TShellInterface::GetInterface()->SetLogName(TString("%s", "Message.log"),
		!IStandard->base.pIF->pStaticParams->preserveLogFile, IStandard->base.pIF->pStaticParams->noLog);
	InitDefaultModules();
	SetupGameSpecificModules();

	if (IStandard->base.pIF->pDynamicParams->ScreenResWidth < 640)
		IStandard->base.pIF->pDynamicParams->ScreenResWidth = 640;
	int w = IStandard->base.pIF->pDynamicParams->ScreenResWidth;
	int h = IStandard->base.pIF->pDynamicParams->ScreenResWidth * 9 / 16;
	IStandard->base.pIF->pShellInterface->SetWindowSize(w, h);
}
























































// Connects the game's own functions to the "GAME" and "COMPLETELOAD" modules again.
void TGameManager::ReInit() // FUNCTION: SHH 0x10f69d70
{
	SetupGameSpecificModules();
}

// Deletes the parameters, the console and the input system and shuts the timers down.
void TGameManager::Destroy() // FUNCTION: SHH 0x10f69d80
{
	if (IStandard->base.pIF->pStaticParams)
	{
		delete IStandard->base.pIF->pStaticParams;
		IStandard->base.pIF->pStaticParams = 0;
	}

	if (IStandard->base.pIF->pDynamicParams)
	{
		delete IStandard->base.pIF->pDynamicParams;
		IStandard->base.pIF->pDynamicParams = 0;
	}

	if (IStandard->base.pIF->lpConsole)
	{
		DestroyConsole(IStandard->base.pIF->lpConsole);
		IStandard->base.pIF->lpConsole = 0;
	}

	delete IStandard->base.pIF->pHavokUtilInterface;
	IStandard->base.pIF->pHavokUtilInterface = 0;
	TTimerManager::Shutdown();

	if (IStandard->base.pIF->pInput)
	{
		delete IStandard->base.pIF->pInput;
		IStandard->base.pIF->pInput = 0;
	}

	m_ScriptExportInterface = 0;
}





































// Creates the XML parser and starts all modules in order, which also loads the first map. Always returns true.
bool TGameManager::Load(bool firstTime, const bool firstTimeLoad) // FUNCTION: SHH 0x10f69f00
{
	IStandard->base.pIF->pSaxParser = TSaxParser::CreateParser(SAX_PARSIFAL);
	IStandard->base.pIF->pXMLPropertySystem = new TXMLPropertyArchiveHandler;

	m_loaders.Exec(m_timeElapsed, m_flags);


	TTimerManager::LockGroup(false);
	TTimerManager::PopGroup(TIMERCAT_INIT);


	LogTimer();





	return true;
}


// Deletes the XML parser and stops all modules in order. Always returns true.
bool TGameManager::Unload(bool done) // FUNCTION: SHH 0x10f69fd0
{
	TSaxParser::DestroyParser(IStandard->base.pIF->pSaxParser);
	IStandard->base.pIF->pSaxParser = 0;

	delete IStandard->base.pIF->pXMLPropertySystem;
	IStandard->base.pIF->pXMLPropertySystem = 0;

	m_unLoaders.Exec(m_timeElapsed, m_flags);
	return true;
}


// Runs one frame by calling every module once. Returns false when the game wants to exit or to be reloaded.
bool TGameManager::Frame() // FUNCTION: SHH 0x10f6a060
{
	enum { quitRequested = 0x01, stopFrameLoop = 0x20 };

	float elapsed = 1.0f / 60.0f;

	unsigned __int64 curClocks = TTimerManager::GetClocks();
	if (m_previousFrameMiliseconds)
		elapsed = TTimerManager::ConvertDeltaClocksToSec(curClocks, m_previousFrameMiliseconds);
	m_previousFrameMiliseconds = curClocks;

	m_timeElapsed = elapsed;
	m_tickers.Exec(m_timeElapsed, m_flags);

	if (m_flags & quitRequested)
	{
		IStandard->base.pIF->pStaticParams->quit = true;
		return false;
	}

	if (m_flags & stopFrameLoop)
		return false;
	return true;
}








// Stops the thread that reads files in the background. Always returns true.
bool TGameManager::CloseThreads() // FUNCTION: SHH 0x10f6a120
{
	StdFile::ShutdownAsyncDiscAccessThread();
	return true;
}
inline TDynamicParams::TDynamicParams() // FUNCTION: SHH 0x10f6a570
{
	Defaults();
}
inline TStaticParams::TStaticParams() // FUNCTION: SHH 0x10f6a620
	: pMathLib(0), pDataShare(0)
{
	pVersion_Name = 0;
	pVersion_SubString = 0;
	version_major = 1;
	version_minor = 0;
	movie_firstTime = false;
	bEnterButtonIsX = true;
	for (int i = 0; i < WARNING_Count; ++i)
		warnCategories[i] = true;
	strRenderDriver.Set("D3D");
	streamingMemoryScale = 2.4f;
}
inline TStaticParams::~TStaticParams() // FUNCTION: SHH 0x10f6ab50
{
}
// FUNCTION: SHH 0x10f6aed0 ??_GTDynamicParams@@IAEPAXI@Z
