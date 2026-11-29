#ifndef STDGLOBALPROFILE_H
#define STDGLOBALPROFILE_H

struct TDebugProfile
{
	virtual void Enable(const char* pName) = 0;
	virtual void Disable(const char* pName) = 0;
	virtual void Case(const char* pName, int x) = 0;
	virtual void Begin(const char* pName) = 0;
	virtual void End(const char* pName, int abortCount) = 0;
	virtual void Summary(const char* pName) = 0;
	virtual void Close() = 0;

	static TDebugProfile* Init();
	static TDebugProfile* Get();
};

#endif
