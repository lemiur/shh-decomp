#ifndef STDGLOBALSHELL_H
#define STDGLOBALSHELL_H

struct TString;
struct TRectangle;

enum ShellModeType
{
	SHELLMODE_NORMAL,
	SHELLMODE_MENUEDIT
};

struct TShellInterface
{
	private:
		static TShellInterface* s_Interface;

	public:
	inline TShellInterface();
	inline ~TShellInterface();
	static TShellInterface* GetInterface() { return s_Interface; }

	virtual void GetEngineWindowHandle(void*) = 0;
	virtual void SetMode(ShellModeType) = 0;
	virtual void GetEngineWindowPos(long&, long&) = 0;
	virtual void GetEngineWindowRect(long&, long&, long&, long&) = 0;
	virtual bool DoesPlatformReboot();
	virtual int QueryBaseMemory();
	virtual bool PasteToClipboard(const TString& text);
	virtual void DisplayQueuedWarnings();
	virtual void SetFloatingPointState();
	virtual bool GetMemory(int& allocated, int& available);
	virtual void SetTitle(const TString& title);
	virtual void Relaunch(const TString& parameters);
	virtual void SetLogName(const TString& name, bool clear, bool disable);
	virtual void* GetWindowHandle();
	virtual void GetWindowRectangle(TRectangle& rectangle);
	virtual void* GetInstanceHandle();
	virtual void GetDirectory(char* pDst, unsigned int pDirType);
	virtual TRectangle GetWindowPlacement();
	virtual void Message(const TString& name);
	virtual void SetWindowSize(int width, int height);
	virtual void ChangedResolution();
	virtual void RestoreFocus();
	virtual void Quit();
	virtual const char* GetAttractModeMoviePath();
	virtual void SetLaunchParameterList(const TString& params);
	virtual void AddPanicCondition(const TString& string);
	virtual void LostContext();
};

inline TShellInterface::TShellInterface() // STUB: SHH 0x1118bbd0 // The shell implementation startup caller that emits this inline constructor remains open.
{
	s_Interface = this;
}

inline TShellInterface::~TShellInterface() // STUB: SHH 0x1118bbf0 // The shell implementation cleanup caller that emits this inline destructor remains open.
{
	s_Interface = 0;
}

#endif
