// flags: /O2 /Ob2
// include: c:\slayer\pc\slayer\engine\eshellos\windows
#include <WinMain.h>
#include <float.h>
#include <direct.h>
#include <string.h>
#include "../../../StdGlobal/StdGlobalResource.h"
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

// GLOBAL: SHH 0x11df3d64
TShellInterface* TShellInterface::s_Interface;

// The Windows shell's file statics. The map does not name them, so their names are invented.
static HWND hwndApp;
static HINSTANCE hInstance;
static bool bActive;
static bool bAborting;
static bool bLostContext;
static bool bLogDisabled;
static ShellModeType shellMode;
static char szLogName[MAX_PATH];
static bool bShowMouseCursor = true;
static bool bQueueWarnings = true;
static int windowWidth = 1280;
static int windowHeight = 720;
static TParameterList launchParameters;
static TArray<TString> queuedWarnings[WARNING_Count];

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void ShellUserWarning(TWarningCategory category, const char* lpszBuf);
bool ShellAbort(const char* lpszBuf);
void ErrorToUser(TErrorToUser errorCode, bool checkStandardFileCodes, const TString& userMessage);

// GLOBAL: SHH 0x11eb1b28
TShellImplementation* gShell;

enum TGameManagerFlags
{
	GAME_INACTIVE = 0x02,
	GAME_PAUSED = 0x04
};

// FUNCTION: SHH 0x1118bf50 ??_GTEInterface@@UAEPAXI@Z

bool TShellInterface::DoesPlatformReboot() // FUNCTION: SHH 0x1118bc10
{
	return true;
}

int TShellInterface::QueryBaseMemory() // FUNCTION: SHH 0x1118bc20
{
	return 0;
}

bool TShellInterface::PasteToClipboard(const TString& text) // FUNCTION: SHH 0x1118bc30
{
	return true;
}

void TShellInterface::DisplayQueuedWarnings() // FUNCTION: SHH 0x1118bc40
{
}

void TShellInterface::SetFloatingPointState() // FUNCTION: SHH 0x1118bc50
{
}

bool TShellInterface::GetMemory(int& allocated, int& available) // FUNCTION: SHH 0x1118bc60
{
	return true;
}

void TShellInterface::SetTitle(const TString& title) // FUNCTION: SHH 0x1118bc70
{
}

void TShellInterface::Relaunch(const TString& parameters) // FUNCTION: SHH 0x1118bc80
{
}

void TShellInterface::SetLogName(const TString& name, bool clear, bool disable) // FUNCTION: SHH 0x1118bc90
{
}

void* TShellInterface::GetWindowHandle() // FUNCTION: SHH 0x1118bca0
{
	return 0;
}

void TShellInterface::GetWindowRectangle(TRectangle& rectangle) // FUNCTION: SHH 0x1118bcb0
{
}

void* TShellInterface::GetInstanceHandle() // FUNCTION: SHH 0x1118bcc0
{
	return 0;
}

void TShellInterface::GetDirectory(char* pDst, unsigned int pDirType) // FUNCTION: SHH 0x1118bcd0
{
}

TRectangle TShellInterface::GetWindowPlacement() // FUNCTION: SHH 0x1118bce0
{
	return TRectangle(0.0f, 0.0f, 0.0f, 0.0f);
}

void TShellInterface::Message(const TString& name) // FUNCTION: SHH 0x1118bd10
{
}

void TShellInterface::SetWindowSize(int width, int height) // FUNCTION: SHH 0x1118bd20
{
}

void TShellInterface::ChangedResolution() // FUNCTION: SHH 0x1118bd30
{
}

void TShellInterface::RestoreFocus() // FUNCTION: SHH 0x1118bd40
{
}

void TShellInterface::Quit() // FUNCTION: SHH 0x1118bd50
{
}

const char* TShellInterface::GetAttractModeMoviePath() // FUNCTION: SHH 0x1118bd60
{
	return 0;
}

void TShellInterface::SetLaunchParameterList(const TString& params) // FUNCTION: SHH 0x1118bd70
{
}

void TShellInterface::AddPanicCondition(const TString& string) // FUNCTION: SHH 0x1118bd80
{
}

void TShellInterface::LostContext() // FUNCTION: SHH 0x1118bd90
{
}

bool TGameManager::Activate(bool active) // FUNCTION: SHH 0x1118bf80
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

bool TGameManager::Pause(bool pause) // FUNCTION: SHH 0x1118bfa0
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

bool TGameManager::ReportBug(const char* description) // FUNCTION: SHH 0x1118bfc0
{
	return true;
}

void ShellUserMessageDone() // FUNCTION: SHH 0x1118caa0
{
	ShellUserMessage("Shutting down\n");
}

void ShellNetLog(const char* category, const char* log) // FUNCTION: SHH 0x1118cab0
{
}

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

HINSTANCE& startup::win::HInstance(Data& data) // FUNCTION: SHH 0x1118c370
{
	return reinterpret_cast<TStartupData&>(data).hInstance;
}

HWND& startup::win::HWndApp(Data& data) // FUNCTION: SHH 0x1118c380
{
	return reinterpret_cast<TStartupData&>(data).hWndApp;
}

void*& startup::win::ScriptCreateFunc(Data& data) // FUNCTION: SHH 0x1118c390
{
	return reinterpret_cast<TStartupData&>(data).scriptCreateFunc;
}

extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID) // FUNCTION: SHH 0x1118c3a0
{
	return TRUE;
}

bool TShellImplementation::DoesPlatformReboot() // FUNCTION: SHH 0x1118c670
{
	return false;
}

void TShellImplementation::SetFloatingPointState() // FUNCTION: SHH 0x1118c680
{
	_control87(_RC_DOWN, _MCW_RC);
	_control87(0, 0);
}

int TShellImplementation::QueryBaseMemory() // FUNCTION: SHH 0x1118c6b0
{
	return 0;
}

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

bool TShellImplementation::GetMemory(int& allocated, int& available) // FUNCTION: SHH 0x1118c7c0
{
	return false;
}

void TShellImplementation::SetTitle(const TString& title) // FUNCTION: SHH 0x1118c7d0
{
	Log(TString("Game is set to '%s'", title.GetBufPtr()));
	TString windowTitle("%s - %s", "Silent Hill: Homecoming", title.GetBufPtr());
	SetWindowTextA(hwndApp, windowTitle.GetBufPtr());
}

void TShellImplementation::Relaunch(const TString& parameters) // FUNCTION: SHH 0x1118c8e0
{
}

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

void TShellImplementation::GetWindowRectangle(TRectangle& rectangle) // FUNCTION: SHH 0x1118c980
{
	RECT rect;
	GetClientRect(hwndApp, &rect);
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	rectangle.Set((float)origin.x, (float)origin.y, (float)rect.right, (float)rect.bottom);
}

void* TShellImplementation::GetWindowHandle() // FUNCTION: SHH 0x1118ca00
{
	return hwndApp;
}

void* TShellImplementation::GetInstanceHandle() // FUNCTION: SHH 0x1118ca10
{
	return hInstance;
}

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

int g_RelaunchGame; // GLOBAL: SHH 0x11eb1b2c

void ShellRelaunch(const TString& parameters) // FUNCTION: SHH 0x1118ce80
{
	g_RelaunchGame = 1;
}

TRectangle TShellImplementation::GetWindowPlacement() // FUNCTION: SHH 0x1118ce90
{
	RECT rect;
	GetClientRect(hwndApp, &rect);
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	return TRectangle((float)origin.x, (float)origin.y, (float)rect.right, (float)rect.bottom);
}

void TShellImplementation::SetWindowSize(int width, int height) // FUNCTION: SHH 0x1118cf60
{
	windowWidth = width;
	windowHeight = height;
}

void TShellImplementation::RestoreFocus() // FUNCTION: SHH 0x1118cf80
{
	SetFocus(hwndApp);
	SetForegroundWindow(hwndApp);
}

void TShellImplementation::LostContext() // FUNCTION: SHH 0x1118cfa0
{
	bLostContext = true;
}

void TShellImplementation::Quit() // FUNCTION: SHH 0x1118cfb0
{
	PostMessageA(hwndApp, WM_CLOSE, 0, 0);
}

void TShellImplementation::GetEngineWindowHandle(void* pwnd) // FUNCTION: SHH 0x1118cfd0
{
	*static_cast<HWND*>(pwnd) = hwndApp;
}

void TShellImplementation::SetMode(ShellModeType mode) // FUNCTION: SHH 0x1118cff0
{
	shellMode = mode;
}

void TShellImplementation::GetEngineWindowPos(long& X, long& Y) // FUNCTION: SHH 0x1118d000
{
	POINT origin = { 0, 0 };
	ClientToScreen(hwndApp, &origin);
	X = origin.x;
	Y = origin.y;
}

void TShellImplementation::GetEngineWindowRect(long& X, long& Y, long& width, long& height) // FUNCTION: SHH 0x1118d050
{
	RECT rect = { 0, 0, 0, 0 };
	GetClientRect(hwndApp, &rect);
	X = rect.left;
	Y = rect.top;
	width = rect.right - rect.left;
	height = rect.bottom - rect.top;
}

void ShellGetDirectory(char* lpszDir, unsigned int ulDirType) // FUNCTION: SHH 0x1118d400
{
	// Directory selectors inferred from the two PC paths.
	enum
	{
		SHELL_DIR_CURRENT = 1,
		SHELL_DIR_MODULE = 2
	};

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

void ShellAddPanicCondition(const TString& string) // FUNCTION: SHH 0x1118d4b0
{
}

// The style of the game's window when it does not run full screen.
#define WINDOWED_STYLE (WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX)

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

void ShellSetLaunchParameterList(const TString& params) // FUNCTION: SHH 0x1118db70
{
	launchParameters.Set(params.GetBufPtr());
}

void TShellImplementation::Message(const TString& name) // FUNCTION: SHH 0x1118cf10
{
	MessageBoxA(0, name.GetBufPtr(), "Message", MB_OK);
}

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

void ShellUserWarning(TWarningCategory category, const char* lpszBuf) // FUNCTION: SHH 0x1118eb40
{
	TString message("<WARNING: %s> %s", WARNING_CATEGORY_NAMES[category], lpszBuf);
	ShellUserMessage(message.GetBufPtr());
	if (bQueueWarnings)
		queuedWarnings[category].Add(TString(lpszBuf));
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

void TShellImplementation::ChangedResolution() // FUNCTION: SHH 0x1118cf30
{
	ActivateApp(true);
	gShell->RestoreFocus();
	ShowWindow(hwndApp, SW_SHOWNORMAL);
}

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


























































int ExecuteGame(bool showTitleScreen, HINSTANCE hInst) // STUB: SHH 0x1118dbd0 // Retail allocates 0 to ebp and showTitleScreen/bQuit to ebx instead of 0 to ebx.
{
	launchParameters.Set(__argc, __argv);
	StdSystemMemTracker::Enable(true);
	IStandard->base.pIF = new TEInterface;
	IStandard->base.pIF->pShellInterface = gShell;
	TGameManager::Init(launchParameters.nParam, const_cast<const char**>(launchParameters.dParam));
	strcpy(IStandard->base.pIF->szCrashReportXMLFile, "SlayerCrashReport.xml");
	if (!IStandard->base.pIF->pStaticParams->createPakMode.IsEmpty())
	{
		TSlayerDefaultExceptionHandler::DeinitDefaultExceptionHandler();
		SetErrorMode(SetErrorMode(SEM_NOGPFAULTERRORBOX) | SEM_NOGPFAULTERRORBOX);
	}
	if (!showTitleScreen)
	{
		ASSERT(hwndApp);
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
		SetCursorPos((winRect.left + winRect.right) / 2, (winRect.top + winRect.bottom) / 2);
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

void TShellImplementation::DisplayQueuedWarnings() // STUB: SHH 0x1118e050 // 1122/1122 (99.5%); unused TString slot at [esp+0x2c] vs retail [esp+0x24]. // /O2 slot order: no local name, declaration order (swapped, one declarator list, inside the loop scope), reference-bound temporary or named temporaries for the two TString arguments moves the unused TString below the two temporaries (permuter, 320 states)
{
	int totalWarnings = 0;
	TString message;
	TString categoryTitle; // Unused in retail; constructed and destroyed around the warning loop.
	for (int i = 0; i < WARNING_Count; i++)
	{
		if (queuedWarnings[i].Length())
		{
			totalWarnings += queuedWarnings[i].Length();
			message.Append(TString("%s: %d\n", WARNING_CATEGORY_NAMES[i], queuedWarnings[i].Length()));
		}
	}
	if (totalWarnings)
	{
		if (!message.IsEmpty())
		{
			TString summary("You had warnings in the following categories...\n");
			summary.Append(message);
			DisplayWarningMessage(summary.GetBufPtr(), "Warnings");
		}
		bool bPrintedHeader = false;
		for (int i = 0; i < WARNING_Count; i++)
		{
			int count = queuedWarnings[i].Length();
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
					TString line("   %s\n", queuedWarnings[i].At(j).GetBufPtr());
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
			queuedWarnings[i].Clear();
	}
}

void ShellDisplayQueuedWarnings() // STUB: SHH 0x1118e5d0 // 1111/1111 (99.5%); unused TString slot at [esp+0x2c] vs retail [esp+0x24]. // /O2 slot order: no local name, declaration order (swapped, one declarator list, inside the loop scope), reference-bound temporary or named temporaries for the two TString arguments moves the unused TString below the two temporaries (permuter, 320 states)
{
	bQueueWarnings = false;
	int totalWarnings = 0;
	TString message;
	TString categoryTitle; // Unused in retail; constructed and destroyed around the warning loop.
	for (int i = 0; i < WARNING_Count; i++)
	{
		if (queuedWarnings[i].Length())
		{
			totalWarnings += queuedWarnings[i].Length();
			message.Append(TString("%s: %d\n", WARNING_CATEGORY_NAMES[i], queuedWarnings[i].Length()));
		}
	}
	if (totalWarnings)
	{
		if (!message.IsEmpty())
		{
			TString summary("You had warnings in the following categories...\n");
			summary.Append(message);
			DisplayWarningMessage(summary.GetBufPtr(), "Warnings");
		}
		bool bPrintedHeader = false;
		for (int i = 0; i < WARNING_Count; i++)
		{
			int count = queuedWarnings[i].Length();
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
					TString line("   %s\n", queuedWarnings[i].At(j).GetBufPtr());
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
			queuedWarnings[i].Clear();
	}
}
