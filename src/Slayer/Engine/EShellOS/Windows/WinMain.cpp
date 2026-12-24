// flags: /O2 /Ob2
// include: c:\slayer\pc\slayer\engine\eshellos\windows
#include <WinMain.h>
#include <float.h>
#include <direct.h>
#include <string.h>
#include "StdGlobalResource.h"
#include "StdContainerManager.h"
#include "../../eShellManager/gamemanager.h"
#include "../../../StdGlobal/StdGlobalShell.h"
#include "StdSimple.h"
#include "../../../StdGlobal/EGInterface.h"
#include <stdio.h>
#include "StdMemory.h"
#include "StdMem_Manager.h"
#include "StdFile.h"
#include "StdThreadMgr.h"
#include "StdDynArray.hpp"
#include "../../../StdOS/PC/Exceptions.h"
#include "../../../StdOS/PC/pcStdFile.h"
#include "../../../../_unplaced/StdRegistry.h"
#include "StdTrivialMemoryPool.h"
#include "StdMem_util.h"
#include "../../../StdGlobal/StdGlobalParams.h"
#include "../../ENet/networkimplement.h"
#include <intrin.h>
// The Windows version of the shell: the game's window, its log file and its warnings.
struct TShellImplementation : public TShellInterface
{
	virtual void GetEngineWindowHandle(void* pwnd); // override, xmain.h:42
	virtual void SetMode(ShellModeType mode); // override, xmain.h:43
	virtual void GetEngineWindowPos(long& X, long& Y); // override, xmain.h:44
	virtual void GetEngineWindowRect(long& X, long& Y, long& width, long& height); // override, xmain.h:45
	virtual bool DoesPlatformReboot(); // override, xmain.h:47
	virtual int QueryBaseMemory(); // override, xmain.h:48
	virtual bool PasteToClipboard(const TString& text); // override, xmain.h:49
	virtual void DisplayQueuedWarnings(); // override, xmain.h:50
	virtual void SetFloatingPointState(); // override, xmain.h:51
	virtual bool GetMemory(int& allocated, int& available); // override, xmain.h:52
	virtual void SetTitle(const TString& title); // override, xmain.h:53
	virtual void Relaunch(const TString& parameters); // override, xmain.h:54
	virtual void SetLogName(const TString& name, bool clear, bool disable); // override, xmain.cpp:238
	virtual void* GetWindowHandle(); // override, xmain.h:56
	virtual void GetWindowRectangle(TRectangle& rectangle); // override, xmain.h:57
	virtual void* GetInstanceHandle(); // override, xmain.h:58
	virtual TRectangle GetWindowPlacement(); // override, xmain.h:59
	virtual void Message(const TString& name); // override, xmain.h:60
	virtual void SetWindowSize(int width, int height); // override, xmain.h:61
	virtual void ChangedResolution(); // override, xmain.h:62
	virtual void RestoreFocus(); // override, xmain.h:63
	virtual void Quit(); // override, xmain.h:64
	virtual void LostContext(); // override, xmain.h:65
}; // sizeof 0x4




// The Windows shell's file statics. The map does not name them, so their names are invented.
static HWND hwndApp;
static HINSTANCE hInstance = 0;
static bool bActive = false;
static bool bAborting = false;
static bool bLostContext = false;
static bool bLogDisabled = false;
static ShellModeType shellMode = SHELLMODE_NORMAL;

static bool bShowMouseCursor = true;
static bool bQueueWarnings = true;
static int windowWidth = 1280;
static int windowHeight = 720;
static TParameterList s_parameterList;
static TArray<TString> g_dPanic[WARNING_Count];

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void ShellUserWarning(TWarningCategory category, const char* lpszBuf);
bool ShellAbort(const char* lpszBuf);
void ErrorToUser(TErrorToUser errorCode, bool checkStandardFileCodes, const TString& userMessage);

// GLOBAL: SHH 0x11eb1b28
TShellImplementation* gShell = 0; int g_RelaunchGame = 0; static char szLogName[256] = { 0 };

enum TGameManagerFlags
{
	GAME_INACTIVE = 0x02,
	GAME_PAUSED = 0x04
};

// FUNCTION: SHH 0x1118bf50 ??_GTEInterface@@UAEPAXI@Z
// Default for shells without their own version: says that the platform reboots.
inline bool TShellInterface::DoesPlatformReboot() // FUNCTION: SHH 0x1118bc10
{
	return true;
}
// By default, the amount of base memory is not known and reported as 0.
inline int TShellInterface::QueryBaseMemory() // FUNCTION: SHH 0x1118bc20
{
	return 0;
}
// By default, copies nothing but still reports success.
inline bool TShellInterface::PasteToClipboard(const TString& text) // FUNCTION: SHH 0x1118bc30
{
	return true;
}
// By default, a shell collects no warnings, so there are none to show.
inline void TShellInterface::DisplayQueuedWarnings() // FUNCTION: SHH 0x1118bc40
{
}
// By default, the floating point settings stay as they are.
inline void TShellInterface::SetFloatingPointState() // FUNCTION: SHH 0x1118bc50
{
}
// By default, returns true but leaves both amounts unset.
inline bool TShellInterface::GetMemory(int& allocated, int& available) // FUNCTION: SHH 0x1118bc60
{
	return true;
}
// By default, there is no window title to change.
inline void TShellInterface::SetTitle(const TString& title) // FUNCTION: SHH 0x1118bc70
{
}
// By default, the game cannot be started again from here.
inline void TShellInterface::Relaunch(const TString& parameters) // FUNCTION: SHH 0x1118bc80
{
}
// By default, the shell keeps no log file of its own.
inline void TShellInterface::SetLogName(const TString& name, bool clear, bool disable) // FUNCTION: SHH 0x1118bc90
{
}
// By default, there is no window and the handle is NULL.
inline void* TShellInterface::GetWindowHandle() // FUNCTION: SHH 0x1118bca0
{
	return 0;
}
// By default, leaves the rectangle unchanged.
inline void TShellInterface::GetWindowRectangle(TRectangle& rectangle) // FUNCTION: SHH 0x1118bcb0
{
}
// By default, there is no program instance and the handle is NULL.
inline void* TShellInterface::GetInstanceHandle() // FUNCTION: SHH 0x1118bcc0
{
	return 0;
}
// By default, leaves the text in pDst unchanged.
inline void TShellInterface::GetDirectory(char* pDst, unsigned int pDirType) // FUNCTION: SHH 0x1118bcd0
{
}
// By default, returns an empty rectangle.
inline TRectangle TShellInterface::GetWindowPlacement() // FUNCTION: SHH 0x1118bce0
{
	return TRectangle(0.0f, 0.0f, 0.0f, 0.0f);
}
// By default, the message is not shown anywhere.
inline void TShellInterface::Message(const TString& name) // FUNCTION: SHH 0x1118bd10
{
}
// By default, the window size is fixed and the request is ignored.
inline void TShellInterface::SetWindowSize(int width, int height) // FUNCTION: SHH 0x1118bd20
{
}
// By default, a change of resolution needs no reaction.
inline void TShellInterface::ChangedResolution() // FUNCTION: SHH 0x1118bd30
{
}
// By default, there is no input focus to restore.
inline void TShellInterface::RestoreFocus() // FUNCTION: SHH 0x1118bd40
{
}
// By default, a request to quit is ignored.
inline void TShellInterface::Quit() // FUNCTION: SHH 0x1118bd50
{
}
// By default, returns NULL: there is no movie to play while the game is idle.
inline const char* TShellInterface::GetAttractModeMoviePath() // FUNCTION: SHH 0x1118bd60
{
	return 0;
}
// By default, the start parameters are ignored.
inline void TShellInterface::SetLaunchParameterList(const TString& params) // FUNCTION: SHH 0x1118bd70
{
}
// By default, the text is dropped.
inline void TShellInterface::AddPanicCondition(const TString& string) // FUNCTION: SHH 0x1118bd80
{
}
// By default, a lost graphics device needs no reaction.
inline void TShellInterface::LostContext() // FUNCTION: SHH 0x1118bd90
{
}
// Marks the game as active or inactive when its window gains or loses the focus. Always returns true.
inline bool TGameManager::Activate(bool active) // FUNCTION: SHH 0x1118bf80
{
	if (active)
	{
		m_flags &= ~GAME_INACTIVE;
	}
	else
	{
		m_flags |= GAME_INACTIVE;
	}
	return true;
}
// Sets or clears the pause flag, for example while a window menu is open. Always returns true.
inline bool TGameManager::Pause(bool pause) // FUNCTION: SHH 0x1118bfa0
{
	if (pause)
	{
		m_flags |= GAME_PAUSED;
	}
	else
	{
		m_flags &= ~GAME_PAUSED;
	}
	return true;
}
// Ignores the bug report and returns true.
bool TGameManager::ReportBug(const char* description) // FUNCTION: SHH 0x1118bfc0
{
	return true;
}
// Notes in the log that the game is shutting down.
void ShellUserMessageDone() // FUNCTION: SHH 0x1118caa0
{
	ShellUserMessage("Shutting down\n");
}
// Does nothing: network messages are not logged.
void ShellNetLog(const char* category, const char* log) // FUNCTION: SHH 0x1118cab0
{
}
// Writes a bug report to the log. With fTerminate, the game is also aborted with the bug's number and text.
void ShellBug(const char* lpszBuf, int nID, bool fTerminate) // FUNCTION: SHH 0x1118cac0
{
	TString bug("ID[%d]: %s", nID, lpszBuf);
	if (fTerminate)
		Abort(bug.GetBufPtr());
	ShellUserMessage(TString("<Buglog> %s", lpszBuf).GetBufPtr());
}

namespace
{
	struct TStartupData
	{
		HINSTANCE hInstance;
		HWND hWndApp;
		unsigned int unk08;
		void* scriptCreateFunc;
		unsigned char unk10[16];
	};
}
// Gives access to the program instance in the launcher's startup data.
inline HINSTANCE& startup::win::HInstance(Data& data) // FUNCTION: SHH 0x1118c370
{
	return reinterpret_cast<TStartupData&>(data).hInstance;
}
// Gives access to the main window handle in the launcher's startup data.
inline HWND& startup::win::HWndApp(Data& data) // FUNCTION: SHH 0x1118c380
{
	return reinterpret_cast<TStartupData&>(data).hWndApp;
}
// Gives access to the script interface pointer in the launcher's startup data.
inline void*& startup::win::ScriptCreateFunc(Data& data) // FUNCTION: SHH 0x1118c390
{
	return reinterpret_cast<TStartupData&>(data).scriptCreateFunc;
}
// Nothing to do when Windows loads or unloads this library.
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID) // FUNCTION: SHH 0x1118c3a0
{
	return TRUE;
}
// Returns false: leaving the game does not restart a PC.
bool TShellImplementation::DoesPlatformReboot() // FUNCTION: SHH 0x1118c670
{
	return false;
}
// Makes floating point calculations round down.
void TShellImplementation::SetFloatingPointState() // FUNCTION: SHH 0x1118c680
{
	_control87(_RC_DOWN, _MCW_RC);
	_control87(0, 0);
}
// Always returns 0: the base memory is not measured on the PC.
int TShellImplementation::QueryBaseMemory() // FUNCTION: SHH 0x1118c6b0
{
	return 0;
}
// Copies text to the Windows clipboard. Always returns true; the memory is not freed if copying fails.
bool TShellImplementation::PasteToClipboard(const TString& text) // FUNCTION: SHH 0x1118c720 // Verify the optimized clipboard cleanup path.
{
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT | GMEM_DDESHARE, text.Length() + 1);
	if (hMem)
	{
		char* pText = static_cast<char*>(GlobalLock(hMem));
		if (pText)
		{
			StrCpy(pText, text.GetBufPtr());
			GlobalUnlock(hMem);
			if (OpenClipboard(0))
			{
				if (EmptyClipboard())
				{
					SetClipboardData(CF_TEXT, hMem);
					hMem = 0;
				}
				CloseClipboard();
			}
		}
		// BUG: The original frees the handle only after clearing it.
		if (!hMem)
			GlobalFree(hMem);
	}
	return true;
}
// Returns false: memory use is not reported on the PC, and both outputs are left unchanged.
bool TShellImplementation::GetMemory(int& allocated, int& available) // FUNCTION: SHH 0x1118c7c0
{
	return false;
}
// Shows a title behind the game's name in the window's title bar.
void TShellImplementation::SetTitle(const TString& title) // FUNCTION: SHH 0x1118c7d0
{
	Log(TString("Game is set to '%s'", title.GetBufPtr()));
	TString windowTitle("%s - %s", "Silent Hill: Homecoming", title.GetBufPtr());
	SetWindowTextA(hwndApp, windowTitle.GetBufPtr());
}
// Does nothing. Use ShellRelaunch() to request a restart.
void TShellImplementation::Relaunch(const TString& parameters) // FUNCTION: SHH 0x1118c8e0
{
}
// Sets the log file and writes a header to it. clear empties the file first; disable turns the log off.
void TShellImplementation::SetLogName(const TString& name, bool clear, bool disable) // FUNCTION: SHH 0x1118c8f0
{
	bLogDisabled = disable;
	if (disable)
		return;
	StrCpy(szLogName, name.GetBufPtr());
	FILE* pFile = fopen(szLogName, clear ? "w" : "a");
	if (pFile)
	{
		fprintf(pFile, "****** INITIALIZING ********************************\n\n");
		fprintf(pFile, "\n    --- PC BUILD ---\n\n");
		fclose(pFile);
	}
}
// Returns the position on the screen and the size of the window's inner area, in pixels.
void TShellImplementation::GetWindowRectangle(TRectangle& rectangle) // FUNCTION: SHH 0x1118c980
{
	RECT rect;
	GetClientRect(hwndApp, &rect);
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	rectangle.x = (float)origin.x;
	rectangle.y = (float)origin.y;
	rectangle.width = (float)rect.right;
	rectangle.height = (float)rect.bottom;
}
// Returns the game's main window.
void* TShellImplementation::GetWindowHandle() // FUNCTION: SHH 0x1118ca00
{
	return hwndApp;
}
// Returns the program instance that the window belongs to.
void* TShellImplementation::GetInstanceHandle() // FUNCTION: SHH 0x1118ca10
{
	return hInstance;
}
// Writes a line to the log file, if one is in use, and to the debugger's output window.
void ShellUserMessage(const char* lpszBuf) // FUNCTION: SHH 0x1118ca20
{
	if (szLogName[0] && !bLogDisabled)
	{
		FILE* pFile = fopen(szLogName, "a");
		if (pFile)
		{
			fprintf(pFile, "%s\n", lpszBuf);
			fclose(pFile);
		}
	}
	OutputDebugStringA(lpszBuf);
	OutputDebugStringA("\n");
}


// Requests that the game is started again after it quits. The parameters are ignored.
void ShellRelaunch(const TString& parameters) // FUNCTION: SHH 0x1118ce80
{
	g_RelaunchGame = 1;
}
// Returns the position on the screen and the size of the window's inner area, in pixels.
TRectangle TShellImplementation::GetWindowPlacement() // FUNCTION: SHH 0x1118ce90
{
	RECT rect;
	GetClientRect(hwndApp, &rect);
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	return TRectangle((float)origin.x, (float)origin.y, (float)rect.right, (float)rect.bottom);
}
// Stores a window size that is never used: only ExecuteGame() creates a window, with a size of its own.
void TShellImplementation::SetWindowSize(int width, int height) // FUNCTION: SHH 0x1118cf60
{
	windowWidth = width;
	windowHeight = height;
}
// Brings the game window to the front and gives it the keyboard focus.
void TShellImplementation::RestoreFocus() // FUNCTION: SHH 0x1118cf80
{
	SetFocus(hwndApp);
	SetForegroundWindow(hwndApp);
}
// Notes that the graphics device was lost. The game is then minimized when a frame fails, not ended.
void TShellImplementation::LostContext() // FUNCTION: SHH 0x1118cfa0
{
	bLostContext = true;
}
// Asks the window to close, which ends the message loop and with it the game.
void TShellImplementation::Quit() // FUNCTION: SHH 0x1118cfb0
{
	PostMessageA(hwndApp, WM_CLOSE, 0, 0);
}
// Stores the game's main window in the HWND that pwnd points to.
void TShellImplementation::GetEngineWindowHandle(void* pwnd) // FUNCTION: SHH 0x1118cfd0
{
	*static_cast<HWND*>(pwnd) = hwndApp;
}
// Switches between normal play and menu editing, which leaves the mouse free and visible.
void TShellImplementation::SetMode(ShellModeType mode) // FUNCTION: SHH 0x1118cff0
{
	shellMode = mode;
}
// Returns the screen position of the top left corner of the window's inner area.
void TShellImplementation::GetEngineWindowPos(long& X, long& Y) // FUNCTION: SHH 0x1118d000
{
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	X = origin.x;
	Y = origin.y;
}
// Returns the size of the window's inner area. X and Y are always 0, as they are relative to the window.
void TShellImplementation::GetEngineWindowRect(long& X, long& Y, long& width, long& height) // FUNCTION: SHH 0x1118d050
{
	RECT rect = { 0, 0, 0, 0 };
	GetClientRect(hwndApp, &rect);
	X = rect.left;
	Y = rect.top;
	width = rect.right - rect.left;
	height = rect.bottom - rect.top;
}
// Returns a folder with a closing backslash: 1 is the current folder, 2 the folder of the program.
void ShellGetDirectory(char* lpszDir, unsigned int ulDirType) // FUNCTION: SHH 0x1118d400
{
	// Directory selectors inferred from the two PC paths.
	enum { SHELL_DIR_CURRENT = 1, SHELL_DIR_MODULE = 2 };


	switch (ulDirType)
	{
	case SHELL_DIR_CURRENT:
		_getcwd(lpszDir, 256);
		strcat(lpszDir, "\\");
		break;

	case SHELL_DIR_MODULE:
		strcpy(lpszDir, __argv[0]);
		char* pSlash = lpszDir + strlen(lpszDir) - 1;
		while (*pSlash != '\\')
			--pSlash;
		pSlash[1] = '\0';
		break;
	}
}
// Does nothing: the text is not kept.
void ShellAddPanicCondition(const TString& string) // FUNCTION: SHH 0x1118d4b0
{
}

// The style of the game's window when it does not run full screen.
#define WINDOWED_STYLE (WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX)
// Centers the window on one monitor and limits its size. right and bottom hold the width and height.
RECT ComputeInitialRect(int width, int height) // FUNCTION: SHH 0x1118d4c0
{
	RECT rect = { 0, 0, width, height };
	AdjustWindowRect(&rect, WINDOWED_STYLE, FALSE);
	rect.right -= rect.left;
	rect.bottom -= rect.top;
	int numMonitors = GetSystemMetrics(SM_CMONITORS);
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);
	if ((float)screenWidth / (float)screenHeight > 2.5)
		screenWidth /= 2;
	if (screenWidth < rect.right)
		rect.right = screenWidth;
	if (screenHeight < rect.bottom)
		rect.bottom = screenHeight;
	rect.left = screenWidth / 2 - rect.right / 2;
	rect.top = screenHeight / 2 - rect.bottom / 2;
	if (numMonitors > 1)
	{
		int virtualWidth = GetSystemMetrics(SM_CXVIRTUALSCREEN);
		int virtualHeight = GetSystemMetrics(SM_CYVIRTUALSCREEN); // NOTE: the original reads it and never uses it
		if (virtualWidth == screenWidth)
		{
			rect.right -= screenWidth / 2;
			rect.left -= screenWidth / 2;
		}
	}
	return rect;
}
// Aborts the game with the message, unless checkStandardFileCodes is set; then nothing happens.
void ErrorToUser(TErrorToUser errorCode, bool checkStandardFileCodes, const TString& userMessage) // FUNCTION: SHH 0x1118d610
{
	if (!checkStandardFileCodes)
		IStandard->base.pAbort(TErrorString("Abort: Can't continue executing!!! (%s)", userMessage.GetBufPtr()).GetBuffer());
}

namespace
{
	void ChangeToModuleDirectory() // FUNCTION: SHH 0x1118d6a0
	{
		char szDrive[_MAX_DRIVE];
		char szPath[MAX_PATH];
		GetModuleFileNameA(0, szPath, MAX_PATH);
		TRegistryEdit::SetModuleShortcut(szPath, "%s map:\"%%1\"", ".sls", "TheCollective.Slayer");
		char szDir[_MAX_DIR];
		_splitpath(szPath, szDrive, szDir, 0, 0);
		_makepath(szPath, szDrive, szDir, 0, 0);
		char szDirectory[MAX_PATH];
		StrCpy(szDirectory, szPath);
		Dir_Change(szDirectory);

	}
	// Registers the game's window class, with its icon, its cursor and a black background.
	void RegisterWindowClass(HINSTANCE hInst) // FUNCTION: SHH 0x1118d770
	{
		// Resource ids of the game's icon and cursor.
		enum
		{
			IDC_GAMECURSOR = 101,
			IDI_GAMEICON = 102
		};

		WNDCLASSA wc;
		wc.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC;
		wc.lpfnWndProc = WndProc;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		wc.hInstance = hInst;
		wc.hIcon = LoadIconA(hInst, MAKEINTRESOURCEA(IDI_GAMEICON));
		wc.hCursor = LoadCursorA(hInst, MAKEINTRESOURCEA(IDC_GAMECURSOR));
		wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
		wc.lpszMenuName = 0;
		wc.lpszClassName = "Silent Hill: Homecoming";
		RegisterClassA(&wc);
	}
}
// Always returns false: the map editor is not part of this program, so no map is being edited.
bool Editor_GetMapName(TString& name) // FUNCTION: SHH 0x1118d870
{
	return false;
}

struct TRndTexture;
struct TRndMaterial;

// FUNCTION: SHH 0x1118d880 ??0?$TResource@UTRndTexture@@@@QAE@PAUTResource_Base@@@Z
template TResource<TRndTexture>::TResource(TResource_Base* pData);

// FUNCTION: SHH 0x1118d890 ??0?$TResource@UTRndMaterial@@@@QAE@PAUTResource_Base@@@Z
template TResource<TRndMaterial>::TResource(TResource_Base* pData);
// Stores a new command line that nobody reads: ExecuteGame() replaces it with the program's own arguments.
void ShellSetLaunchParameterList(const TString& params) // FUNCTION: SHH 0x1118db70
{
	s_parameterList.Set(params.GetBufPtr());
}
// Shows a message box and waits until the player closes it.
void TShellImplementation::Message(const TString& name) // FUNCTION: SHH 0x1118cf10
{
	MessageBoxA(0, name.GetBufPtr(), "Message", MB_OK);
}
// Describes what the game was doing (area, text and number), for the text of an abort message.
void CrashLog_GetString(char* pBuffer) // FUNCTION: SHH 0x1118c600
{
	if (!IStandard->base.pIF->context.m_pCrashData)
		StrCpy(pBuffer, "[no game crash info]\n");
	else
	{
		sprintf(pBuffer, "[%d, %s, 0x%08X]\r\n",
			IStandard->base.pIF->context.m_crashArea, IStandard->base.pIF->context.m_pCrashData, IStandard->base.pIF->context.m_crashId);
	}
}
// Writes a warning to the log and, while queueing is on, keeps it for the summary.
void ShellUserWarning(TWarningCategory category, const char* lpszBuf) // FUNCTION: SHH 0x1118eb40
{
	TString message("<WARNING: %s> %s", WARNING_CATEGORY_NAMES[category], lpszBuf);
	ShellUserMessage(message.GetBufPtr());
	if (bQueueWarnings)
		g_dPanic[category].Add(TString(lpszBuf));
}

namespace
{
	void InitStdInterface() // FUNCTION: SHH 0x1118ec10
	{
		TIF_BaseGlobal base;
		base.pLog = ShellUserMessage;
		base.pWarning = ShellUserWarning;
		base.pNetLog = ShellNetLog;
		base.pAbort = ShellAbort;
		base.pRelaunch = ShellRelaunch;
		base.ErrorToUser = ErrorToUser;
		StdInterfaceAssign(base);
	}
}

int ExecuteGame(bool showTitleScreen, HINSTANCE hInst);
// Sets up memory, threads and files, runs the game and shuts down. In practice always returns false.
bool ExecuteImpl(bool showTitleScreen, startup::win::Data& data, char (&commandLine)[4096]) // FUNCTION: SHH 0x1118ec80
{
	bool result = true;
	Mem_EnableDualHeapScheme();
	StdMem::MemSystemInit(0x4000000, true, 16);
	TStdContainerManager::CreateInstance();
	TSlayerDefaultExceptionHandler::InitDefaultExceptionHandler();
	TThreadManager::Init();
	StdFile::Init("");

	// Carries the window handles between the launcher's startup data and the shell's statics.
	struct PersistentData
	{
		startup::win::Data& m_data;
		PersistentData(startup::win::Data& data) // FUNCTION: SHH 0x1118d800
			: m_data(data)
		{
			hInstance = startup::win::HInstance(data);
			hwndApp = startup::win::HWndApp(data);
			TGameManager::m_ScriptExportInterface = startup::win::ScriptCreateFunc(data);
		}
		~PersistentData() // FUNCTION: SHH 0x1118d830
		{
			startup::win::HInstance(m_data) = hInstance;
			startup::win::HWndApp(m_data) = hwndApp;
		}
	} persistentData(data);

	StdFile::Init("");
	gShell = new TShellImplementation;
	if (showTitleScreen)
	{
		gShell->SetFloatingPointState();
		InitStdInterface();
		ChangeToModuleDirectory();
		RegisterWindowClass(hInstance);
	}
	int exitCode = ExecuteGame(showTitleScreen, hInstance);
	StdFile::ShutDown();
	TThreadManager::Shutdown();
	if (exitCode != 1)
	{
		ShellUserMessage("Shutting down\n");
		result = false;
	}
	TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler();
	return result;
}
// FUNCTION: SHH 0x1118d850 ??0TShellImplementation@@QAE@XZ
// FUNCTION: SHH 0x1118d5f0 ??1TShellImplementation@@QAE@XZ
// FUNCTION: SHH 0x1118db90 ??_GTShellImplementation@@QAEPAXI@Z
// Runs game frames between window messages while the game is active. True if the window was closed.
static bool MessageLoop()
{
	MSG msg;
	do
	{
		if (PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE))
		{
			if (!GetMessageA(&msg, NULL, 0, 0))
				break;
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}
		else if (bActive || IStandard->base.pIF->pStaticParams->useLiveMode || TNetwork::IsActive())
		{
			if (!TGameManager::Frame())
			{
				if (IStandard->base.pIF->pStaticParams->quit)
					gShell->Quit();
				if (!bLostContext)
					break;
				ShowWindow(hwndApp, SW_MINIMIZE);
				bLostContext = false;
			}
		}
	} while (msg.message != WM_QUIT);
	return msg.message == WM_QUIT;
}
// Locks the mouse to the window and activates the game, or releases both when the focus is lost.
static void ActivateApp(bool bActivate)
{
	if (bAborting)
		return;
	switch (shellMode)
	{
	case SHELLMODE_NORMAL:
		SetCursor(NULL);
		if (bActivate)
		{
			if (IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
			{
				POINT pt = { 0, 0 };
				ClientToScreen(hwndApp, &pt);
				RECT rect;
				GetClientRect(hwndApp, &rect);
				rect.left = pt.x;
				rect.top = pt.y;
				rect.right += pt.x;
				rect.bottom += pt.y;
				ClipCursor(&rect);
			}
			TGameManager::Activate(true);
		}
		else
		{
			ClipCursor(NULL);
			TGameManager::Activate(false);
		}
		bActive = bActivate;
		if (bActive)
			gShell->RestoreFocus();
		break;
	case SHELLMODE_MENUEDIT:
		ClipCursor(NULL);
		TGameManager::Activate(true);
		bActive = true;
		break;
	}
}
// Shows a warning in a message box, unless the start options turn such messages off.
void DisplayWarningMessage(const char* pMessage, const char* pTitle) // FUNCTION: SHH 0x1118c6c0
{
	if (IStandard->base.pIF)
	{
		if (!IStandard->base.pIF->pStaticParams || IStandard->base.pIF->pStaticParams->minimizeWarnings || IStandard->base.pIF->pStaticParams->ignoreAborts)
			return;
	}
	ClipCursor(NULL);
	MessageBoxA(GetActiveWindow(), pMessage, pTitle, MB_OK);
}
// Reports a fatal error; the user can quit, debug or ignore it (true). With ignoreAborts, the game just quits.
bool ShellAbort(const char* lpszBuf) // FUNCTION: SHH 0x1118cbd0
{
	TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler();
	if (bAborting)
	{
		if (TExceptionHandler::IsDebuggerPresent())
			__debugbreak();
		else
			exit(0);
	}
	TTrivialMemoryPool::PushMemoryPool(0);
	if (gShell)
		gShell->DisplayQueuedWarnings();
	bool bReturn = false;
	bAborting = true;
	ClipCursor(NULL);
	char version[256];
	char szBuffer[1024];
	char buffer[4096];
	char* pBuf;
	if (StrLen(lpszBuf) > sizeof(buffer) - 400)
		pBuf = new char[StrLen(lpszBuf) + 400];
	else
		pBuf = buffer;
	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pStaticParams)
	{
		sprintf(version, "[RELEASE] v%d.%d %s %s",
			IStandard->base.pIF->pStaticParams->version_major,
			IStandard->base.pIF->pStaticParams->version_minor,
			IStandard->base.pIF->pStaticParams->pVersion_SubString ? IStandard->base.pIF->pStaticParams->pVersion_SubString : "",
			IStandard->base.pIF->pStaticParams->pVersion_Name ? IStandard->base.pIF->pStaticParams->pVersion_Name : "(Unknown)");
	}
	else
	{
		sprintf(version, "No version info");
	}
	sprintf(pBuf, "-----------------------------------------\r\nABORTING build %s: %s", version, lpszBuf);
	CrashLog_GetString(szBuffer);
	StrCat(pBuf, "\n");
	StrCat(pBuf, szBuffer);
	ShellUserMessage(pBuf);
	ActivateApp(false);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->ignoreAborts)
	{
		TTrivialMemoryPool::PopMemoryPool();
		exit(0);
	}
	if (!TExceptionHandler::IsDebuggerPresent())
		ReportCallStack();
	switch (MessageBoxA(GetActiveWindow(), pBuf, "ABORT", MB_ABORTRETRYIGNORE | MB_ICONHAND | MB_DEFBUTTON3))
	{
	case IDABORT:
		TTrivialMemoryPool::PopMemoryPool();
		exit(0);
		break;
	case IDRETRY:
		__debugbreak();
		bReturn = false;
		bAborting = false;
		break;
	case IDIGNORE:
		bReturn = true;
		bAborting = false;
		break;
	}
	TTrivialMemoryPool::PopMemoryPool();
	return bReturn;
}
// Activates the game window again and shows it after the resolution has changed.
void TShellImplementation::ChangedResolution() // FUNCTION: SHH 0x1118cf30
{
	ActivateApp(true);
	gShell->RestoreFocus();
	ShowWindow(hwndApp, SW_SHOWNORMAL);
}
// Window procedure: tracks the focus, closes the window and pauses the game while a menu is open.
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) // FUNCTION: SHH 0x1118d0c0
{
	switch (message)
	{
	case WM_SIZE:
		if (wParam == SIZE_MINIMIZED)
			ActivateApp(false);
		else
			ActivateApp(true);
		break;
	case WM_GETMINMAXINFO:
		{
			LPMINMAXINFO lpMinMaxInfo = reinterpret_cast<LPMINMAXINFO>(lParam);
			lpMinMaxInfo->ptMinTrackSize.x = 100;
			lpMinMaxInfo->ptMinTrackSize.y = 100;
		}
		break;
	case WM_SETCURSOR:
		switch (shellMode)
		{
		case SHELLMODE_NORMAL:
			if (bActive && !bShowMouseCursor)
			{
				SetCursor(NULL);
				return TRUE;
			}
			break;
		case SHELLMODE_MENUEDIT:
			SetCursor(LoadCursorA(NULL, IDC_ARROW));
			break;
		}
		break;
	case WM_CLOSE:
		DestroyWindow(hwndApp);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	case WM_ACTIVATE:
	case WM_ACTIVATEAPP:
	case WM_NCACTIVATE:
		if (LOWORD(wParam) == 0)
			ActivateApp(false);
		break;
	case WM_SETFOCUS:
		ActivateApp(true);
		break;
	case WM_KILLFOCUS:
		ActivateApp(false);
		break;
	case WM_SYSCOMMAND:
		if (wParam == SC_KEYMENU)
			return 0;
		break;
	case WM_ENTERMENULOOP:
		TGameManager::Pause(true);
		break;
	case WM_EXITMENULOOP:
		TGameManager::Pause(false);
		break;
	}
	return DefWindowProcA(hWnd, message, wParam, lParam);
}
























































// Creates the engine and the game window, loads the game and runs it until the player quits. Returns 0 after a
// normal run and -1 if the game could not be loaded.
int ExecuteGame(bool showTitleScreen, HINSTANCE hInst) // FUNCTION: SHH 0x1118dbd0
{
	s_parameterList.Set(__argc, __argv);
	StdSystemMemTracker::Enable(true);
	IStandard->base.pIF = new TEInterface;
	IStandard->base.pIF->pShellInterface = gShell;
	TGameManager::Init(s_parameterList.nParam, const_cast<const char**>(s_parameterList.dParam));
	strcpy(IStandard->base.pIF->szCrashReportXMLFile, "SlayerCrashReport.xml");
	if (!IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{
		TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler();
		UINT oldMode = SetErrorMode(SEM_NOGPFAULTERRORBOX);
		SetErrorMode(oldMode | SEM_NOGPFAULTERRORBOX);
	}
	if (!showTitleScreen)
	{	ASSERT(hwndApp);
	}
	else
	{
		windowWidth = IStandard->base.pIF->pDynamicParams->ScreenResWidth;
		windowHeight = IStandard->base.pIF->pDynamicParams->ScreenResHeight;
		if (IStandard->base.pIF->pStaticParams->relaunch)
		{
			windowWidth = IStandard->base.pIF->pStaticParams->reloadVidResWidth;
			windowHeight = IStandard->base.pIF->pStaticParams->reloadVidResHeight;
		}
		DWORD style = WS_OVERLAPPEDWINDOW;
		RECT rect;
		if (IStandard->base.pIF->pDynamicParams->FullScreen)
		{
			style = WS_POPUP;
			rect.left = 0;
			rect.top = 0;
			rect.right = windowWidth;
			rect.bottom = windowHeight;
			AdjustWindowRect(&rect, style, FALSE);
		}
		else
		{
			rect = ComputeInitialRect(windowWidth, windowHeight);
		}
		hwndApp = CreateWindowExA(0, "Silent Hill: Homecoming", "Silent Hill: Homecoming", style,
			rect.left, rect.top, rect.right, rect.bottom, NULL, NULL, hInst, NULL);
		ShowWindow(hwndApp, SW_SHOWNORMAL);
		UpdateWindow(hwndApp);
		RECT winRect;
		GetWindowRect(hwndApp, &winRect);
		SetCursorPos((int)((winRect.left + winRect.right) / 2), (int)((winRect.top + winRect.bottom) / 2));
		SetCursor(NULL);
	}
	if (TGameManager::Load(showTitleScreen, true))
	{
		bool bQuit = MessageLoop();
		TGameManager::Unload(true);
		TGameManager::Destroy();
		if (gShell)
		{
			delete gShell;
			gShell = NULL;
		}
		Mem_ForceMemoryCleanup(bQuit);
		Log(TErrorString(TString("=== Map closed ===\n\n\n\n")));
		if (bQuit)
			DestroyWindow(hwndApp);
		return 0;
	}
	if (gShell)
	{
		delete gShell;
		gShell = NULL;
	}
	DestroyWindow(hwndApp);
	return -1;
}
// Shows the collected warnings by category, in message boxes and in the log, and then forgets them.
void TShellImplementation::DisplayQueuedWarnings() // FUNCTION: SHH 0x1118e050
{
	int totalWarnings = 0;
	TString message;
	TString categoryTitle; // Unused in retail; constructed and destroyed around the warning loop.
	for (int i = 0; i < WARNING_Count; i++)
	{
		if (g_dPanic[i].Length())
		{
			totalWarnings += g_dPanic[i].Length();
			message.Append(TString("%s: %d\n", WARNING_CATEGORY_NAMES[i], g_dPanic[i].Length()));
		}
	}
	if (!totalWarnings)
		return;
	if (!message.IsEmpty())
	{
		TString summary("You had warnings in the following categories...\n");
		summary.Append(message);
		DisplayWarningMessage(summary.GetBufPtr(), "Warnings");
	}
	bool bPrintedHeader = false;
	for (int i = 0; i < WARNING_Count; i++)
	{
		int count = g_dPanic[i].Length();
		if (count)
		{
			if (!bPrintedHeader)
				ShellUserMessage("*******************************************");
			bPrintedHeader = true;
			message.Set("*** You had %d %s warnings ***", count, WARNING_CATEGORY_NAMES[i]);
			ShellUserMessage(message.GetBufPtr());
			message.Append("\n");
			for (int j = 0; j < count; j++)
			{
				TString line("   %s\n", g_dPanic[i].At(j).GetBufPtr());
				if (j < 55)
					message.Append(line);
				else
				{
					if (j == 55)
						message.Append(TString("   <%d more>", count - 55));
				}
			}
			if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->warnCategories[i])
				DisplayWarningMessage(message.GetBufPtr(), TString("%s Warnings", WARNING_CATEGORY_NAMES[i]).GetBufPtr());
		}
	}
	if (bPrintedHeader)
		ShellUserMessage("*******************************************");
	for (int i = 0; i < WARNING_Count; i++)
		g_dPanic[i].Clear();
}

// Same as DisplayQueuedWarnings(), but warnings that come later are no longer collected.
void ShellDisplayQueuedWarnings() // FUNCTION: SHH 0x1118e5d0
{
	bQueueWarnings = false;
	int totalWarnings = 0;
	TString message;
	TString categoryTitle; // Unused in retail; constructed and destroyed around the warning loop.
	for (int i = 0; i < WARNING_Count; i++)
	{
		if (g_dPanic[i].Length())
		{
			totalWarnings += g_dPanic[i].Length();
			message.Append(TString("%s: %d\n", WARNING_CATEGORY_NAMES[i], g_dPanic[i].Length()));
		}
	}
	if (!totalWarnings)
		return;
	if (!message.IsEmpty())
	{
		TString summary("You had warnings in the following categories...\n");
		summary.Append(message);
		DisplayWarningMessage(summary.GetBufPtr(), "Warnings");
	}
	bool bPrintedHeader = false;
	for (int i = 0; i < WARNING_Count; i++)
	{
		int count = g_dPanic[i].Length();
		if (count)
		{
			if (!bPrintedHeader)
				ShellUserMessage("*******************************************");
			bPrintedHeader = true;
			message.Set("*** You had %d %s warnings ***", count, WARNING_CATEGORY_NAMES[i]);
			ShellUserMessage(message.GetBufPtr());
			message.Append("\n");
			for (int j = 0; j < count; j++)
			{
				TString line("   %s\n", g_dPanic[i].At(j).GetBufPtr());
				if (j < 55)
					message.Append(line);
				else
				{
					if (j == 55)
						message.Append(TString("   <%d more>", count - 55));
				}
			}
			if (IStandard->base.pIF->pStaticParams->warnCategories[i])
				DisplayWarningMessage(message.GetBufPtr(), TString("%s Warnings", WARNING_CATEGORY_NAMES[i]).GetBufPtr());
		}
	}
	if (bPrintedHeader)
		ShellUserMessage("*******************************************");
	for (int i = 0; i < WARNING_Count; i++)
		g_dPanic[i].Clear();
}

int g_ReloadVidRes = 0;
int g_ReloadVidResH = 0;
int g_ReloadRefresh = 0;
int g_ReloadLowQualityRendering = 0;
