#include "CharScriptProfiler.h"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "StdAssert.h"

enum { INVALID_HASHID = -1 };














TCharScriptProfiler::TCharScriptProfiler() : m_entryIDHash(101) // FUNCTION: SHH 0x10593040
{
}



TCharScriptProfiler::~TCharScriptProfiler() // FUNCTION: SHH 0x105930a0
{
	ClearAndDelete(m_profilers);
}



int TCharScriptProfiler::BeginProfiler(const char* name) // FUNCTION: SHH 0x10593130
{



	int id = Find(name, true);
	ASSERT(id != INVALID_HASHID);
	m_profilers[id]->Begin();

	return id;
}




void TCharScriptProfiler::EndProfiler(const char* name) // FUNCTION: SHH 0x105931a0
{



	int id = Find(name, false);
	if (id != INVALID_HASHID)
		m_profilers[id]->End(true);
}




void TCharScriptProfiler::EndProfiler(int idx) // FUNCTION: SHH 0x105931f0
{



	m_profilers[idx]->End(true);
}




int TCharScriptProfiler::Find(const char* key, bool insertIfNotFound) // STUB: SHH 0x10593220 // The allocation and hash calls agree. The inline temporaries still enlarge the frame.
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
// STUB: SHH 0x10593490 ?Insert@?$THash@H@@QAE_NIH@Z // Compare the shared hash insertion locals.
// STUB: SHH 0x10593520 ?Find@?$THash@H@@QAE_NAAHI@Z // Recover the shared hash lookup control flow.
// FUNCTION: SHH 0x10593680 ??Eiterator@?$THash@H@@QAE?AU01@H@Z
// FUNCTION: SHH 0x105937c0 ?SetDivisor@?$THash@H@@QAEXI@Z
// STUB: SHH 0x105939a0 ?FindItem@?$THash@H@@QBE?AUiterator@1@I@Z // Compare the shared hash lookup stack slots.
// STUB: SHH 0x10593a60 ?AllocNode@?$THash@H@@IAEPAUTHashNode@1@XZ // Resolve the PC node allocator implementation.
template THash<int>::THash(unsigned int);
template bool THash<int>::Insert(unsigned int, int);
template bool THash<int>::Find(int&, unsigned int);
template THash<int>::iterator THash<int>::iterator::operator++(int);
template void THash<int>::SetDivisor(unsigned int);
template THash<int>::iterator THash<int>::FindItem(unsigned int) const;
template THash<int>::THashNode* THash<int>::AllocNode();

// FUNCTION: SHH 0x10593440 ??1?$THash@H@@QAE@XZ
// FUNCTION: SHH 0x105935b0 ??0?$TArray@PAUTProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x10593630 ??0iterator@?$THash@H@@QAE@PBU1@@Z
// FUNCTION: SHH 0x105936f0 ??Eiterator@?$THash@H@@QAEAAU01@XZ
// FUNCTION: SHH 0x10593ae0 ?Clear@?$THash@H@@QAEXXZ
// FUNCTION: SHH 0x10593b80 ?FreeNode@?$THash@H@@IAEXPAUTHashNode@1@@Z

template THash<int>::~THash();
template TArray<TProfiler*>::TArray();
template THash<int>::iterator::iterator(THash<int> const*);
template THash<int>::iterator& THash<int>::iterator::operator++();
template void THash<int>::Clear();
template void THash<int>::FreeNode(THash<int>::THashNode*);
