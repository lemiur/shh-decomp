#ifndef CONSOLE_H
#define CONSOLE_H

#include "consolebase.h"
#include "consolewindows.h"

#ifdef GetCommandLine
#undef GetCommandLine
#endif

struct TConsole : public TConsoleWindow, public TConsoleBase
{
	struct TTextWrap
	{
		struct TWrapInfo
		{
			int m_iStart;
			int m_iLength;
		};
		int m_iWidth;
		float m_rScale;
		TString m_strText;
		TArray<TConsole::TTextWrap::TWrapInfo> m_dInfo;
		TTextWrap(int iWidth = 0, float rScale = 1.0f) : m_iWidth(iWidth), m_rScale(rScale) {}
		virtual ~TTextWrap() {} // FUNCTION: SHH 0x10f5a9a0
		void SetWidth(int iWidth) // FUNCTION: SHH 0x10f5a920
		{
			m_iWidth = iWidth;
			if (!m_strText.IsEmpty())
			{
				m_dInfo.Clear();
				WrapText();
			}
		}
		void SetScale(float rScale) { m_rScale = rScale; }
		TTextWrap& operator=(const TTextWrap& other)
		{
			// R36: The original in-place erasure copies the wrap and its buffer pointers.
			MemCpy(this, &other, sizeof(TTextWrap));
			return *this;
		}
		void SetText(char* lpszBuf);
		void WrapText();
	};
	struct TDebugString
	{
		TVector2 vOffset;
		char string[128];
		TColor color;
		DBGALIGN dbga;
	};
	TConsole();
	virtual ~TConsole();
	virtual void Shutdown();
	virtual void ProcessInput();
	virtual void Render();
	virtual void RenderWindows();
	virtual void ScriptStartup();
	virtual void OnMapUnload();
	virtual TConsoleWindow* GetDebugWindow(const char* lpszName);
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char* pWindowName);
	virtual void* AddDebugDisplay(char* lpszName, TConsoleDebugDisplay* lpDisplay, unsigned int ulFlags, unsigned int ulKey1, bool fCtrl, bool fAlt);
	virtual void RemoveDebugDisplayAndFreeMemoryAndFreeMemory(TConsoleDebugDisplay* lpDisplay);
	virtual bool VisibleDebugDisplay(void* wnd);
	virtual void ShowDebugDisplay(void* hDbgWnd, bool fShow);
	virtual void SizeDebugDisplay(void* hDbgWnd, int lSizeX, int lSizeY);
	virtual void MoveDebugDisplay(void* hDbgWnd, int lPosX, int lPosY);
	virtual void DockDebugDisplay(void* hDbgWnd, unsigned int ulDocking);
	virtual void DrawDebugString(void* hDbgWnd, const char* lpszBuf, const TVector2& vOffset, const TColor& color, DBGALIGN dbga);
	virtual void SetStyle(void* hDbgWnd, unsigned int style);
	virtual void printf(const char* buffer);
	virtual void printf(const TString& str);
	virtual bool GetActive();
	virtual bool GetMini();
	virtual void SetActive(bool fActive, bool bMini);
	virtual TVector2 GetTextExtents() const { return m_vTextExtent; } // FUNCTION: SHH 0x10f5a720
	virtual void SetCommandLine(const char* commandLine);
	virtual TConsoleWindow* GetMovingWindow() const { return m_lpMoving; } // FUNCTION: SHH 0x10f5a760
	virtual void SetMovingWindow(TConsoleWindow* lpControl);
	virtual TConsoleWindow* GetSizingWindow() const { return m_lpSizing; } // FUNCTION: SHH 0x10f5a780
	virtual void SetSizingWindow(TConsoleWindow* lpControl) { m_lpSizing = lpControl; } // FUNCTION: SHH 0x10f5a7a0
	virtual TConsoleWindow* GetConsoleWindow() { return this; } // FUNCTION: SHH 0x10f5a7c0
	const char* GetCommandLine();
	virtual void SetExtent(int w, int h);
	const TArray<TString>& GetHistory();
	int GetCommandLength();
	TArray<TConsoleWindow *> m_dWindows;
private:
	char m_szPrompt[10];
	int m_iPromptLen;
	char m_szCmd[1024];
	char* m_lpszDraw;
	char* m_lpszBuf;
	int m_iBufLen;
	int m_iCurMatch;
	char* m_lpszStart;
	int m_iHiStart;
	int m_iHiEnd;
	int m_iTotalLines;
	int m_iLinesPerPage;
	char* m_lpszPos;
	bool m_fOverwrite;
	bool m_fCompleting;
	int m_iHistOffset;
	TVector2 m_vScale;
	TVector2 m_vTextExtent;
	TConsoleWindow* m_lpMoving;
	unsigned __int64 m_movingWindowTimer;
	bool m_fDrawCursor;
	unsigned __int64 m_ulLastBlinkTime;
	TConsoleWindow* m_lpSizing;
	int m_iCmdIndex;
	TString m_strClipboard;
	TArray<TString> m_dHistory;
	TArray<TString> m_dMatches;
	TArray<TConsole::TTextWrap> m_dWraps;
	char* m_lpszPrintBuf;
	int m_iPrintBufLen;
	TVector2 m_vDbgWinExtent;
	TArray<TConsole::TDebugString> m_dDebugStrings;
	bool m_fMini;
	unsigned __int64 m_printfTimer;
	int m_printfCount;
	void GetMeasures();
	void RenderSeparator(TRectangle);
	void RenderPrompt(TRectangle);
	void RenderCursor(TRectangle);
	void RenderCommand(TRectangle);
	void RenderHistory(TRectangle);
	void DoCopy();
	void DoPaste();
	void SetPreferences(const TArray<TString>& dPrefs);
	virtual void SaveWindowSettings(_iobuf* fp, TConsoleWindow* lpCanvas);
	void LoadPreferences();
	void BestFitWindow(TConsoleWindow* lpWindow, const TVector2& vCanvasOffset, const TVector2& vCanvasExtent);
	void BestFitWindows();
	void PositionString(TConsole::TDebugString* lpdbs, TConsoleWindow* lpWindow);
	void SetRelativeVarsPath(const TString& relative);
	static bool Vars_Verify();
	static void Vars_Sign();
	struct VariableImpl : public TConsoleBase::VariableFinalImpl
	{
		virtual void GetList(TArray<TString>& outList) const;
		virtual void GetByPattern(const char* const pattern, TArray<TString>& outList);
		virtual bool SetOrPrint(const char* const name, const char* const value);
		virtual void GetSortedList(TArray<TString>* lpdVariables) const;
	};
	struct CommandImpl : public TConsoleBase::CommandFinalImpl
	{
		virtual void GetCommandStrings(TArray<TString>& outStrings) const;
		void GetCompletions(TArray<TString>& outArray) const;
	};
	TConsole::VariableImpl m_Variables;
	TConsole::CommandImpl m_Commands;
public:
	virtual TConsoleInterface::TVariableContainer& Variables() { return m_Variables; } // FUNCTION: SHH 0x10f5a7e0
	virtual TConsoleInterface::TCommandContainer& Commands() { return m_Commands; } // FUNCTION: SHH 0x10f5a800
};

#endif
