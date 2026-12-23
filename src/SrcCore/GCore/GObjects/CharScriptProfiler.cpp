#include "CharScriptProfiler.h"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "StdAssert.h"

enum { INVALID_HASHID = -1 };













// Starts without any profilers; each one is created when its name is first used.
TCharScriptProfiler::TCharScriptProfiler() : m_entryIDHash(101) // FUNCTION: SHH 0x10593040
{
}


// Deletes the profilers that were created for the names.
TCharScriptProfiler::~TCharScriptProfiler() // FUNCTION: SHH 0x105930a0
{
	ClearAndDelete(m_profilers);
}

// Starts timing under a name and returns the index for EndProfiler. The first use of a name creates its
// profiler.
int TCharScriptProfiler::BeginProfiler(const char* name) // FUNCTION: SHH 0x10593130
{



	int id = Find(name, true);
	ASSERT(id != INVALID_HASHID);
	m_profilers[id]->Begin();

	return id;
}


// Stops timing under a name; does nothing when no profiler exists for it. It needs a look-up, so the version
// with an index is cheaper.
void TCharScriptProfiler::EndProfiler(const char* name) // FUNCTION: SHH 0x105931a0
{



	int id = Find(name, false);
	if (id != INVALID_HASHID)
		m_profilers[id]->End(true);
}



// Stops timing for the index that BeginProfiler returned.
void TCharScriptProfiler::EndProfiler(int idx) // FUNCTION: SHH 0x105931f0
{



	m_profilers[idx]->End(true);
}


// Returns the index of the profiler for a name, or -1 if there is none and none may be created. Compares the
// pointer and not the text, so every call must use the same string constant.
int TCharScriptProfiler::Find(const char* key, bool insertIfNotFound) // FUNCTION: SHH 0x10593220
{
	int id = INVALID_HASHID;
	if (!m_entryIDHash.Find(id, reinterpret_cast<unsigned int>(key)) && insertIfNotFound)
	{
		TProfiler* pProfiler = new TProfiler(key, false);
		id = m_profilers.Add(pProfiler);
		m_entryIDHash.Insert(reinterpret_cast<unsigned int>(key), id);
	}
	return id;
}


// FUNCTION: SHH 0x105933c0 ??0?$THash@H@@QAE@I@Z
// FUNCTION: SHH 0x10593490 ?Insert@?$THash@H@@QAE_NIH@Z
// FUNCTION: SHH 0x10593520 ?Find@?$THash@H@@QAE_NAAHI@Z
// FUNCTION: SHH 0x10593680 ??Eiterator@?$THash@H@@QAE?AU01@H@Z
// FUNCTION: SHH 0x105937c0 ?SetDivisor@?$THash@H@@QAEXI@Z
// FUNCTION: SHH 0x105939a0 ?FindItem@?$THash@H@@QBE?AUiterator@1@I@Z
// FUNCTION: SHH 0x10593a60 ?AllocNode@?$THash@H@@IAEPAUTHashNode@1@XZ








// FUNCTION: SHH 0x10593440 ??1?$THash@H@@QAE@XZ
// FUNCTION: SHH 0x105935b0 ??0?$TArray@PAUTProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x10593630 ??0iterator@?$THash@H@@QAE@PBU1@@Z
// FUNCTION: SHH 0x105936f0 ??Eiterator@?$THash@H@@QAEAAU01@XZ
// FUNCTION: SHH 0x10593ae0 ?Clear@?$THash@H@@QAEXXZ
// FUNCTION: SHH 0x10593b80 ?FreeNode@?$THash@H@@IAEXPAUTHashNode@1@@Z







