#ifndef CONSOLEBASE_H
#define CONSOLEBASE_H

#include "../../../StdGlobal/EGlobalConsoleInterface.h"
#include "StdDynArray.hpp"
#include "StdHashString.h"

#include <windows.h>

struct _iobuf;
// The console without windows or output: commands, variables and config files. TConsole adds the rest.
struct TConsoleBase : public TConsoleInterface
{
	static const unsigned int THashSize = 37;
	typedef THashString<cvar *,37> TVariable;
	typedef THashNode<cvar *> TVariableNode;
	typedef THashString<TConsoleCommand *,37> TCommand;
	typedef THashNode<TConsoleCommand *> TCommandNode;
	typedef THashString<TString,37> TUnprocessedString;
	struct VariableFinalImpl : public TConsoleInterface::TVariableContainer
	{
		VariableFinalImpl();
		virtual ~VariableFinalImpl();
		virtual unsigned int Count() const;
		virtual const cvar* const Get(const char* const name) const;
		virtual bool GetValue(const TString& name, TString* outValue) const;
		virtual void SetDelayed(const char* const name, const char* const value, const bool addToUnprocessed);
		virtual bool AddVariable(const char* const name, bool* varRef, const char* const description, void (*onchange)(void*), const bool pack);
		virtual bool AddVariable(const char* const name, TString* varRef, const char* const description, void (*onchange)(void*), const bool pack);
		virtual bool AddVariable(const char* const name, float* varRef, const char* const description, void (*onchange)(void*), const bool pack, const float low, const float high);
		virtual bool AddVariable(const char* const name, int* varRef, const char* const description, void (*onchange)(void*), const bool pack, const int low, const int high);
		virtual bool AddVariable(const char* const name, TColor* varRef, const char* const description, void (*onchange)(void*), const bool pack);

















































		// Does nothing, like the two functions below; the console with a window implements them.
		virtual void GetList(TArray<TString>& outList) const {} // FUNCTION: SHH 0x10f58810
		virtual void GetByPattern(const char* const pattern, TArray<TString>& outList) {} // FUNCTION: SHH 0x10f58820
		virtual bool SetOrPrint(const char* const name, const char* const value) { return false; } // FUNCTION: SHH 0x10f58830
		virtual void GetSortedList(TArray<TString>* lpdVariables) const;
		void Insert(const char* const name, cvar* value);
		bool Exists(const char* const name) const;
		void LateUpdate(const char* const name, cvar* variable);
		void ReportUnprocessed();
		void Initialize();
	protected:
		void InitCvar(cvar* variable, const char* const name, const char* const description, void (*onchange)(void*), const bool pack);
		THashString<cvar *,37> m_Variables;
		THashString<TString,37> m_Unprocessed;
	};
	struct CommandFinalImpl : public TConsoleInterface::TCommandContainer
	{
		CommandFinalImpl();
		virtual ~CommandFinalImpl();
		virtual unsigned int Count() const;
		virtual TConsoleCommand* Get(const char* const lpszName);
		virtual void AddCommand(const char* const lpszName, TConsoleCommand* lpCommand);
		virtual void AddCommand(const char* const lpszName, TConsoleCommand* lpCommand, const bool Overwrite, const bool DeleteOld);
		void CreateCommands();











		// Leaves the list empty; the console with a window lists its commands with their usage here.
		virtual void GetCommandStrings(TArray<TString>& outStrings) const {} // FUNCTION: SHH 0x10f58740
	protected:
		THashString<TConsoleCommand *,37> m_Commands;
	};
	TConsoleBase();
	virtual ~TConsoleBase();
	virtual void Shutdown();
	virtual void ExecLine(const char* lpszLine, bool fEcho);
	virtual bool ExecFile(const char* lpszFile, const bool dvdErrorTest);

















	// Ignores the keyboard; only the console with a window has a command line to type into.
	virtual void ProcessInput() {} // FUNCTION: SHH 0x10f59580
	// Must not be called: without a window there is nothing to draw.
	virtual void Render() { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59590
	virtual void RenderWindows() { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59650
	// Does nothing; there is no window layout to restore.
	virtual void ScriptStartup() {} // FUNCTION: SHH 0x10f59710
	virtual void ScriptShutdown();
	virtual void ReportUnprocessed();

	// Must not be called: the base console has no debug windows.
	virtual TConsoleWindow* GetDebugWindow(const char*) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f59720
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char* pWindowName) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f597e0
	// Must not be called, like the window functions below: the base console has no debug windows.
	virtual void* AddDebugDisplay(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt) { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f598a0
	virtual void RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay* lpDisplay) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59960
	virtual bool VisibleDebugDisplay(void*) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59a20
	virtual void ShowDebugDisplay(void*, bool) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59ae0
	virtual void SizeDebugDisplay(void*, int, int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59ba0
	virtual void MoveDebugDisplay(void*, int, int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59c60
	virtual void DockDebugDisplay(void*, unsigned int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59d20
	virtual void DrawDebugString(void*, const char*, const TVector2&, const TColor&, DBGALIGN) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f59de0
	virtual bool DrawRectangle(const TRectangle* pRect, bool fill, TColor& color, bool alphaBlend, float depth, bool ignoreDepthRead) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59ea0
	virtual bool DrawRectangles(TRectangle* pRects, TColor* rgColors, int nRects) { ASSERTMSG(FALSE, "Don't want this to hit!"); return false; } // FUNCTION: SHH 0x10f59f60
	virtual void SetStyle(void*, unsigned int) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a020
	// Discards the text, because there is no window to show it in.
	virtual void printf(const char*) {} // FUNCTION: SHH 0x10f5a0e0
	virtual void printf(const TString& str) {} // FUNCTION: SHH 0x10f5a0f0
	// Always returns false; a console without a window is never open.
	virtual bool GetActive() { return false; } // FUNCTION: SHH 0x10f5a100
	virtual bool GetMini() { return false; } // FUNCTION: SHH 0x10f5a110
	virtual TVector2 GetTextExtents() const { return TVector2(0.0f, 0.0f); } // FUNCTION: SHH 0x10f5a120
	virtual void SetActive(bool, bool bMini) {} // FUNCTION: SHH 0x10f5a160
	virtual void SavePreferences();
	virtual void SaveVariables();
	virtual void LoadVariables();
	virtual void ReloadVariables();

	// Does nothing; there is no command line.
	virtual void SetCommandLine(const char* commandLine) {} // FUNCTION: SHH 0x10f5a170
	virtual void ParseCommandLine(const TArray<TString>& dArg);
	virtual void OnVariableChange(cvar* lpcv);

	// Must not be called, like the three functions below: there are no windows to move or size.
	virtual TConsoleWindow* GetMovingWindow() const { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f5a180
	virtual void SetMovingWindow(TConsoleWindow* lpControl) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a240
	virtual TConsoleWindow* GetSizingWindow() const { ASSERTMSG(FALSE, "Don't want this to hit!"); return 0; } // FUNCTION: SHH 0x10f5a300
	virtual void SetSizingWindow(TConsoleWindow* lpControl) { ASSERTMSG(FALSE, "Don't want this to hit!"); } // FUNCTION: SHH 0x10f5a3c0
	// Returns null, because there is no window.
	virtual TConsoleWindow* GetConsoleWindow() { return 0; } // FUNCTION: SHH 0x10f5a480
	void Initialize();
protected:




	// Writes nothing; there is no window whose settings could be saved.
	virtual void SaveWindowSettings(_iobuf*, TConsoleWindow*) {} // FUNCTION: SHH 0x10f5a490
	int m_iStepping;
	bool m_fInFile;
	TString m_relativeVarsPath;
};

#endif
