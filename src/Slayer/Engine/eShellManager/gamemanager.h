#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "gamelink.h"
#include "../../StdGlobal/EGInterface.h"

enum
{
	GAME_MANAGEMENT_EXIT = 1,
	GAME_MANAGEMENT_INACTIVE = 2,
	GAME_MANAGEMENT_PAUSED = 4,
	GAME_MANAGEMENT_FIRSTFRAME = 8,
	GAME_MANAGEMENT_RELOAD = 32
};

struct TConstantContainer;
struct TFileName;

struct TGameManager
{
private:
	static unsigned __int64 m_previousFrameMiliseconds;
	static float m_timeElapsed;
	static float m_timePrevElapsedInput;
	static int m_argc;
	static char** m_argv;
	static TConstantContainer m_constants;
	static TArray<TString> m_dCustomConstantCommand;
	static TArray<TString> m_parameters;
	static void InitDefaultModules();

public:
	static unsigned int m_flags;
	static TGameLinkManager m_loaders;
	static TGameLinkManager m_unLoaders;
	static TGameLinkManager m_tickers;
	static void* m_ScriptExportInterface;

	static void Init(int argc, const char* argv[]);
	static void ReInit();
	static void Destroy();
	static bool Load(bool firstTime, const bool firstTimeLoad);
	static bool Unload(bool done);
	static bool Frame();
	static bool Activate(bool active);
	static bool Pause(bool pause);
	static bool ReportBug(const char* description);
	static bool CloseThreads();
	static bool SetupGameSpecificModules();
	static void LogTimer();
	static void AddConstants();
	static void LoadConstants();
	static void ParseConstantParams(const TArray<TString>& dArg);
	static TConstantContainer& Constants() { return m_constants; }
	static TArray<TString>& GetCurrentParameterList() { return m_parameters; } // gamemanager.h:126

	static float GetElapsed() { return m_timeElapsed; }
	static float GetPrevInputElapsed() { return m_timePrevElapsedInput; }
	static void SetPrevInputElapsed(float elapsed) { m_timePrevElapsedInput = elapsed; }
};

struct THavokUtilInterfaceGame : public THavokUtilInterface
{
	virtual void CreateHavokNativeFile(int type, TString source, TString destination, bool overwrite, bool compress);
};

void _CreateHavokNativeFile(int type, TString source, TString destination, bool overwrite, bool compress);

#endif
