// flags: /O2 /Ob2
#include "WinMain.h"
#include "../ShellInclude.h"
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

enum TGameManagerFlags
{
	GAME_INACTIVE = 0x02,
	GAME_PAUSED = 0x04
};

// STUB: SHH 0x1118bf50 ??_GTEInterface@@UAEPAXI@Z // The reconstructed Windows startup path does not emit the TEInterface vtable or its deleting destructor.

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

void TShellImplementation::Relaunch(const TString& parameters) // FUNCTION: SHH 0x1118c8e0
{
}

int g_RelaunchGame; // GLOBAL: SHH 0x11eb1b2c

void ShellRelaunch(const TString& parameters) // FUNCTION: SHH 0x1118ce80
{
	g_RelaunchGame = 1;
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

void TShellImplementation::Message(const TString& name) // FUNCTION: SHH 0x1118cf10
{
	MessageBoxA(0, name.GetBufPtr(), "Message", MB_OK);
}

void CrashLog_GetString(char* pBuffer) // STUB: SHH 0x1118c600 // The recovered body still needs a completed retail byte comparison.
{
	if (!IStandard->base.pIF->context.m_pCrashData)
		StrCpy(pBuffer, "[no game crash info]\n");
	else
	{
		const TEInterface* pInterface = IStandard->base.pIF;
		sprintf(pBuffer, "[%d, %s, 0x%08X]\r\n", pInterface->context.m_crashArea, pInterface->context.m_pCrashData, pInterface->context.m_crashId);
	}
}
