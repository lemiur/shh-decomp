#ifndef EGLOBALCONSOLEINTERFACE_H
#define EGLOBALCONSOLEINTERFACE_H
#include "../Standard/StdMathVector.h"
#include "StdRtti.h"

#include "../Standard/StdString.h"

enum DBGALIGN
{
	DBGALIGN_LEFT = 0,
	DBGALIGN_CENTER = 1,
	DBGALIGN_RIGHT = 2
};

struct TConsoleWindow;
struct TConsoleDebugDisplay;
struct TVector2;
struct TColor;
struct TRectangle;
struct TString;
template <class T> struct TArray;
struct cvar;
struct TConsoleCommand;
struct TConsoleInterface {
	virtual void Shutdown() = 0; // vtbl slot 0
	virtual void ExecLine(const char*, bool) = 0; // vtbl slot 1
	virtual bool ExecFile(const char*, const bool) = 0; // vtbl slot 2
	virtual void ProcessInput() = 0; // vtbl slot 3
	virtual void Render() = 0; // vtbl slot 4
	virtual void RenderWindows() = 0; // vtbl slot 5
	virtual void ScriptStartup() = 0; // vtbl slot 6
	virtual void ScriptShutdown() = 0; // vtbl slot 7
	virtual void OnMapUnload(); // vtbl slot 8, eglobalconsoleinterface.h:250
	virtual void ReportUnprocessed() = 0; // vtbl slot 9
	virtual TConsoleWindow* GetDebugWindow(const char*) = 0; // vtbl slot 10
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char*) = 0; // vtbl slot 11
	virtual void* AddDebugDisplay(char*, TConsoleDebugDisplay*, unsigned int, unsigned int, bool, bool) = 0; // vtbl slot 12
	virtual void RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay*) = 0; // vtbl slot 13
	virtual bool VisibleDebugDisplay(void*) = 0; // vtbl slot 14
	virtual void ShowDebugDisplay(void*, bool) = 0; // vtbl slot 15
	virtual void SizeDebugDisplay(void*, int, int) = 0; // vtbl slot 16
	virtual void MoveDebugDisplay(void*, int, int) = 0; // vtbl slot 17
	virtual void DockDebugDisplay(void*, unsigned int) = 0; // vtbl slot 18
	virtual void DrawDebugString(void*, const char*, const TVector2&, const TColor&, DBGALIGN) = 0; // vtbl slot 19
	virtual void SetStyle(void*, unsigned int) = 0; // vtbl slot 20
	virtual bool DrawRectangles(TRectangle*, TColor*, int) = 0; // vtbl slot 21
	virtual void printf(const char*) = 0; // vtbl slot 23
	virtual void printf(const TString&) = 0; // vtbl slot 22
	virtual bool GetActive() = 0; // vtbl slot 24
	virtual bool GetMini() = 0; // vtbl slot 25
	virtual TVector2 GetTextExtents() const = 0; // vtbl slot 26
	virtual void SetActive(bool, bool) = 0; // vtbl slot 27
	virtual void SavePreferences() = 0; // vtbl slot 28
	virtual void SetCommandLine(const char*) = 0; // vtbl slot 29
	virtual void ParseCommandLine(const TArray<TString>&) = 0; // vtbl slot 30
	virtual void OnVariableChange(cvar*) = 0; // vtbl slot 31
	virtual TConsoleWindow* GetMovingWindow() const = 0; // vtbl slot 32
	virtual void SetMovingWindow(TConsoleWindow*) = 0; // vtbl slot 33
	virtual TConsoleWindow* GetSizingWindow() const = 0; // vtbl slot 34
	virtual void SetSizingWindow(TConsoleWindow*) = 0; // vtbl slot 35
	virtual void SaveVariables() = 0; // vtbl slot 36
	virtual void LoadVariables() = 0; // vtbl slot 37
	virtual void ReloadVariables() = 0; // vtbl slot 38
	struct TVariableContainer {
		virtual unsigned int Count() const = 0; // vtbl slot 0
		virtual const cvar* const Get(const char* const) const = 0; // vtbl slot 1
		virtual bool SetOrPrint(const char* const, const char* const) = 0; // vtbl slot 2
		virtual void GetList(TArray<TString>&) const = 0; // vtbl slot 3
		virtual void GetByPattern(const char* const, TArray<TString>&) = 0; // vtbl slot 4
		virtual void GetSortedList(TArray<TString>*) const = 0; // vtbl slot 5
		virtual bool GetValue(const TString&, TString*) const = 0; // vtbl slot 6
		virtual void SetDelayed(const char* const, const char* const, const bool) = 0; // vtbl slot 7
		virtual bool AddVariable(const char* const, bool*, const char* const, void (*)(void*), const bool) = 0; // vtbl slot 12
		virtual bool AddVariable(const char* const, TString*, const char* const, void (*)(void*), const bool) = 0; // vtbl slot 11
		virtual bool AddVariable(const char* const, float*, const char* const, void (*)(void*), const bool, const float, const float) = 0; // vtbl slot 10
		virtual bool AddVariable(const char* const, int*, const char* const, void (*)(void*), const bool, const int, const int) = 0; // vtbl slot 9
		virtual bool AddVariable(const char* const, TColor*, const char* const, void (*)(void*), const bool) = 0; // vtbl slot 8
	}; // sizeof 0x4
	virtual TConsoleInterface::TVariableContainer& Variables() = 0; // vtbl slot 39
	struct TCommandContainer {
		virtual TConsoleCommand* Get(const char* const) = 0; // vtbl slot 0
		virtual void AddCommand(const char* const, TConsoleCommand*, const bool, const bool) = 0; // vtbl slot 2
		virtual void AddCommand(const char* const, TConsoleCommand*) = 0; // vtbl slot 1
		virtual unsigned int Count() const = 0; // vtbl slot 3
		virtual void GetCommandStrings(TArray<TString>&) const = 0; // vtbl slot 4
	}; // sizeof 0x4
	virtual TConsoleInterface::TCommandContainer& Commands() = 0; // vtbl slot 40
}; // sizeof 0x4

enum DBGWFLAG
{
	DBGWFLAG_SIZE_INTERACTIVE = 0x001,
	DBGWFLAG_SIZE_WILLPROVIDE = 0x002,
	DBGWFLAG_SIZE_FITCONTENT_MORE_X = 0x004,
	DBGWFLAG_SIZE_FITCONTENT_MORE_Y = 0x008,
	DBGWFLAG_SIZE_FITCONTENT_MORE = 0x00c,
	DBGWFLAG_SIZE_FITCONTENT_LESS_X = 0x010,
	DBGWFLAG_SIZE_FITCONTENT_LESS_Y = 0x020,
	DBGWFLAG_SIZE_FITCONTENT_LESS = 0x030,
	DBGWFLAG_SIZE_FITCONTENT = 0x03c,
	DBGWFLAG_DOCK_TOP = 0x040,
	DBGWFLAG_DOCK_LEFT = 0x080,
	DBGWFLAG_DOCK_RIGHT = 0x100,
	DBGWFLAG_DOCK_BOTTOM = 0x200
};

extern TConsoleInterface* g_lpConsole;
TConsoleInterface* CreateConsole();
void DestroyConsole(TConsoleInterface* console);
// A command that can be run from the console, with its usage text and description.
struct TConsoleCommand
{
protected:
	TString m_strUsage;

public:
	virtual bool Execute(const TArray<TString>& dArgs) = 0;
	virtual const TString& GetUsage() const { return m_strUsage; }
	virtual const char* GetDescription() const = 0;
	virtual void GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) {}
};
// Base class of the debug readouts that are shown in their own window of the console.
struct TConsoleDebugDisplay : public TRTTI
{
	typedef TRTTI Parent;

	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	virtual bool IsTypeOf(TTypeInfoPrim type) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();

	void* m_hDbgWnd;
	TVector2 m_vLastExtent;

	TConsoleDebugDisplay() : m_hDbgWnd(0), m_vLastExtent(0.0f, 0.0f) {}
	virtual ~TConsoleDebugDisplay();
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x1011bba0
	virtual void Show();
	virtual void Hide();
	virtual bool CanDisplay();
	virtual void GetExtent(TVector2* extent, const TVector2& currentExtent) {} // FUNCTION: SHH 0x1011bbb0
	virtual void DrawDebugInfo(const TRectangle& rc, const TVector2& origin);
	virtual void PostRender() {} // FUNCTION: SHH 0x1011bbc0
};
// Returns the type information of this class, for checked casts at run time.
inline TTypeInfoPrim TConsoleDebugDisplay::GetRTTI()
{
	return TTypeInfoPrim("TConsoleDebugDisplay", sizeof("TConsoleDebugDisplay"), 0);
}
// Returns the type information of the object's actual class.
inline TTypeInfoPrim TConsoleDebugDisplay::GetTypeInfo() const // FUNCTION: SHH 0x10197330
{
	return GetRTTI();
}
// Returns true if the object is of the given type or is derived from it.
inline bool TConsoleDebugDisplay::IsTypeOf(TTypeInfoPrim aTypeInfo) const
{
	return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo);
}
// Returns the type information of the base class, TRTTI.
inline TTypeInfoPrim TConsoleDebugDisplay::GetParentTypeInfo() const // FUNCTION: SHH 0x10197360
{
	return Parent::GetRTTI();
}
// Returns the name of this class.
inline const char* TConsoleDebugDisplay::GetRTTIName()
{
	return "TConsoleDebugDisplay";
}
// Returns the name of the object's actual class.
inline const char* TConsoleDebugDisplay::GetTypeName() // FUNCTION: SHH 0x10197390
{
	return GetRTTIName();
}
// Nothing to release beyond the members.
inline TConsoleDebugDisplay::~TConsoleDebugDisplay() // FUNCTION: SHH 0x10197e10
{
}
// Called when the readout's window is shown; does nothing unless a subclass overrides it.
inline void TConsoleDebugDisplay::Show() // FUNCTION: SHH 0x101973b0
{
}
// Called when the readout's window is hidden; does nothing unless a subclass overrides it.
inline void TConsoleDebugDisplay::Hide() // FUNCTION: SHH 0x101973c0
{
}
// Returns whether the visible window may be drawn right now; always true unless overridden.
inline bool TConsoleDebugDisplay::CanDisplay() // FUNCTION: SHH 0x101973d0
{
	return true;
}
// Draws nothing; each readout overrides it to draw its text and graphics into the given rectangle.
inline void TConsoleDebugDisplay::DrawDebugInfo(const TRectangle&, const TVector2&) // FUNCTION: SHH 0x101973e0
{
}

#endif
