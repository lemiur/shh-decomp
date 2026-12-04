#ifndef CHARSCRIPTPROFILER_H
#define CHARSCRIPTPROFILER_H

#include "StdHash.h"
#include "StdDynArray.h"

struct TProfiler;

struct TCharScriptProfiler
{
	TCharScriptProfiler();
	~TCharScriptProfiler();

	int BeginProfiler(const char* name);
	void EndProfiler(const char* name);
	void EndProfiler(int idx);
	TArray<TProfiler*>& GetProfilers() { return m_profilers; }

private:
	int Find(const char* key, bool insertIfNotFound);
	const char* FindKey(const char* key);

	typedef THash<int> TEntryIDHash;
	TEntryIDHash m_entryIDHash;
	TArray<TProfiler*> m_profilers;
};

#endif
