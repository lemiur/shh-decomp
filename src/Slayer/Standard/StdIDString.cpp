#include "StdIDString.hpp"
#include "StdAssert.h"
#include "StdArchive.h"
#include "StdCriticalSection.h"
#include "StdHash.h"
#include "StdMemory.h"
#include "StdStringManage.h"
#include "StdTrivialMemoryPool.h"
#include "crc32.h"
#include <new>
#include "StdSimple.h"
namespace
{
	enum { REGISTRY_STRING = 0x80000000 };

	struct TStr
	{
		char* value;
		int references;

		TStr() : value(0), references(0) {}
	};

	struct TIDStringsRegistry : public THashCustom<TStr, unsigned __int64>
	{
		TIDStringsRegistry() : THashCustom<TStr, unsigned __int64>(2003)
		{
			m_bPoolPersistentNodes = false;
			SetMemoryCallbacks(_NodeAllocCallback, _NodeDeallocCallback);
		}
		static void* _NodeAllocCallback(int size);
		static void _NodeDeallocCallback(void* pData, int size);
		THashNode* CreateNode(const char* value, unsigned int nStringLength);
		const char* Insert(const char* value);
		const char* Remove(const char* value);
		void OnMapUnload();
	};

	TIDStringsRegistry* pRegistry;
}





























// Must never be called, because CreateNode() makes all nodes; asserts and returns null.
inline void* TIDStringsRegistry::_NodeAllocCallback(int nSize) // FUNCTION: SHH 0x10c95460
{
	ASSERT(0);
	return 0;
}


// Frees a node together with its text, which is stored in the same block.
inline void TIDStringsRegistry::_NodeDeallocCallback(void* p, int nSize) // FUNCTION: SHH 0x10c954a0
{
	THashNode* pDestroyNode = static_cast<THashNode*>(p);
	unsigned int nStringLen = StrLen(pDestroyNode->object.value);
	StringsManager::Deallocate(p, nSize + nStringLen + 1);
}






// Creates a table entry with a copy of the text in the same block of memory. Returns null when there is no
// memory.
inline TIDStringsRegistry::THashNode* TIDStringsRegistry::CreateNode(const char* value, unsigned int nStringLen) // FUNCTION: SHH 0x10c95b00
{
	typedef THashNode TStrHashNode;

	unsigned int nAllocSize = sizeof(TStrHashNode) + nStringLen + 1;
	void* pMem = StringsManager::Allocate(nAllocSize);
	if (!pMem)
		return 0;

	THashNode* pNewNode = new (pMem) THashNode;

	ASSERT(sizeof(TStrHashNode) + nStringLen + 1 <= nAllocSize);

	char* pStringLoc = reinterpret_cast<char*>(pNewNode + 1);
	MemCpy(pStringLoc, value, nStringLen + 1);


	pNewNode->object.value = pStringLoc;
	return pNewNode;
}

// Returns the table's own copy of a text, added now if it is new, and counts one more user. The copy may differ
// in upper and lower case. Asserts when two different texts have the same checksum.
inline const char* TIDStringsRegistry::Insert(const char* value) // FUNCTION: SHH 0x10c954f0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	ASSERT(value);


	unsigned __int64 key = stricrc64(value);




	{
		iterator i = FindItem(key);
		if (i != end())
		{








			unsigned __int64 key1 = stricrc64(StripLeadingSpaces(i.second().value));
			unsigned __int64 key2 = stricrc64(StripLeadingSpaces(value));





			ASSERTMSG(!StrICmp( StripLeadingSpaces( i.second().value ), StripLeadingSpaces( value ) ), TErrorString("This is very bad. We have a TIDString collision between \"%s\" and \"%s\". The number of entries in the string table is %d. If you have the option to rename one of these values please do so. Otherwise contact a programmer.", value, i.second().value, Length()));
			++i.second().references;
			return i.second().value;
		}
	}

	TTrivialMemoryPool::PushMemoryPool(0);
	Mem_Cat_SetIdStrings(true);





	{
		unsigned __int64 pos = key % divisor;




		THashNode* pNew = CreateNode(value, StrLen(value));
		if (pNew)
		{
			pNew->object.references = 1;
			pNew->key = key;
			pNew->pNext = ppNode[pos];
			ppNode[pos] = pNew;
			++nCount;
		}
	}

	Mem_Cat_SetIdStrings(false);
	TTrivialMemoryPool::PopMemoryPool();

	{
		iterator i = FindItem(key);
		if (i == end())
		{
			ASSERTMSG(FALSE, TErrorString("This is bad. TIDString attempted to add \"%s\" to the string hash table and retrieved a different value back. Table length is %d. This error is ignorable but please contact a programmer.", value, Length()));
			return "";
		}
		return i.pNode->object.value;
	}


}
inline const char* TIDStringsRegistry::Remove(const char* value) // FUNCTION: SHH 0x10c95c10
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));

	if (!Mem_IsInLevelHeap())
		return "";

	if (!value)
		return "";


	unsigned __int64 key = stricrc64(value);
	unsigned __int64 pos = key % divisor; // R36: The registry computes the bucket even though FindItem repeats the lookup.





	iterator i = FindItem(key);
	if (i != end() && i.pNode->object.value == value)
	{
		if (i.second().references > 0)
			--i.second().references;
	}

	return "";
}
inline void TIDStringsRegistry::OnMapUnload() // FUNCTION: SHH 0x10c95e90
{
	static bool doIt = true;
	if (!doIt)
		return;
	int nDeleted = 0;
	int nRemaining = 0;
	for (unsigned int i = 0; i < GetDivisor(); ++i)
	{
		THashNode* pNode = ppNode[i];
		THashNode* pPrev = 0;
		while (pNode)
		{
			THashNode* pNext = pNode->pNext;
			if (pNode->object.references == 0)
			{
				if (pPrev == 0)
					ppNode[i] = pNode->pNext;
				else
					pPrev->pNext = pNode->pNext;
				FreeNode(pNode);
				++nDeleted;
			}
			else
			{
				++nRemaining;
				pPrev = pNode;
			}
			pNode = pNext;
		}
	}
	Log(TErrorString("TIDString::OnMapUnload(): %d deleted, %d remaining", nDeleted, nRemaining).GetBuffer());
}












// TheRegistry() returns the table with the texts of all ID strings, and creates it the first time.
namespace
{
TIDStringsRegistry& TheRegistry() // FUNCTION: SHH 0x10c94b60
{
	if (!pRegistry)
	{
		Mem_Cat_SetIdStrings(true);
		pRegistry = new TIDStringsRegistry;
		Mem_Cat_SetIdStrings(false);
	}
	return *pRegistry;
}
}


// Forgets the table of texts without freeing it; the next ID string starts a new one.
void ShutdownIDStringsDebugTable() // FUNCTION: SHH 0x10c94c20
{
	pRegistry = 0;


}

// Creates an ID from a string literal. The text is not copied, so it must stay valid.
TIDString TIDStringLiteral(const char* stringLiteral) // FUNCTION: SHH 0x10c94c30
{
	return TIDString(stringLiteral, TIDString::string_literal_initialization_helper());
}
// Creates an ID from a string literal. Despite the name, upper and lower case still count as the same.
TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral) // FUNCTION: SHH 0x10c94c70
{
	TIDString::case_sensitive_literal_helper helper; // The constructor takes the base helper by value.
	return TIDString(stringLiteral, helper);
}








// Returns the checksum of a text; upper and lower case give the same result.
unsigned __int64 TIDString::string_literal_initialization_helper::operator()(const char* str) // FUNCTION: SHH 0x10c94ca0
{
	return stricrc64(str);
}
// Returns the checksum of a text with upper and lower case kept apart. TIDString never uses it.
unsigned __int64 TIDString::case_sensitive_literal_helper::operator()(const char* str) // FUNCTION: SHH 0x10c94cc0
{
	return strcrc64(str);
}




















// Creates an ID that points directly at a string literal. The text is not copied to the table, and a cleared
// top bit in the checksum marks it as such.
TIDString::TIDString(const char* stringLiteral, string_literal_initialization_helper helper) // FUNCTION: SHH 0x10c94ce0
	: m_CRC_1(0), m_CRC_2(0), m_Str(stringLiteral)
{

	ASSERT(stringLiteral);
	unsigned __int64 crc = helper(stringLiteral);
	m_CRC_1 = static_cast<unsigned int>(crc >> 32);
	m_CRC_2 = static_cast<unsigned int>(crc);
	m_CRC_2 &= ~REGISTRY_STRING;
}










// Creates the empty ID, with a checksum of 0 and an empty text.
TIDString::TIDString() // FUNCTION: SHH 0x10c94d80
	: m_CRC_1(0), m_CRC_2(0), m_Str("")
{
}



























// The helper name is inferred from the CRC split in both constructors.
static inline void SplitIDStringCRC(unsigned __int64 crc, unsigned int& high, unsigned int& low)
{
	high = static_cast<unsigned int>(crc >> 32);
	low = static_cast<unsigned int>(crc);
}
// Creates an ID from any text; the table of texts keeps a copy of it.
TIDString::TIDString(const char* s) // FUNCTION: SHH 0x10c94db0
	: m_CRC_1(0), m_CRC_2(0), m_Str(TheRegistry().Insert(s))
{
	ASSERT(s);

	SplitIDStringCRC(stricrc64(s), m_CRC_1, m_CRC_2);


	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;



}






















// Creates an ID from the text of a string; the table of texts keeps a copy of it.
TIDString::TIDString(const TString& s) // FUNCTION: SHH 0x10c94ea0
	: m_CRC_1(0), m_CRC_2(0), m_Str(TheRegistry().Insert(s.GetBufPtr()))
{
	SplitIDStringCRC(stricrc64(s.GetBufPtr()), m_CRC_1, m_CRC_2);


	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;
}
TIDString::~TIDString() // FUNCTION: SHH 0x10c94f70
{
	if (m_CRC_2 & REGISTRY_STRING)
		m_Str = TheRegistry().Remove(m_Str);

}



// Returns the text of the ID as a string.
TString TIDString::ToString() const // FUNCTION: SHH 0x10c94fc0
{
	return TString(m_Str);
}

// Returns the text of the ID, which must not be changed or freed.
const char* TIDString::ToCharPtr() const // FUNCTION: SHH 0x10c95000
{
	return m_Str;
}


// Deletes the table with the texts of all ID strings. IDs that still exist point at freed text afterwards.
void TIDString::FreeStringRegistry() // FUNCTION: SHH 0x10c95020
{
	if (pRegistry)
	{
		delete pRegistry;
		pRegistry = 0;
	}
}


// Deletes the texts that no ID uses any more, before the next level is loaded.
void TIDString::OnMapUnload() // FUNCTION: SHH 0x10c95070
{

	TheRegistry().OnMapUnload();

}








// Reads or writes only the checksum. The text is not stored, and after reading it does not fit the checksum any
// more; operator<< stores the text instead.
TArchive& TIDString::Serialize(TArchive& a) // FUNCTION: SHH 0x10c95090
{
	if (a.IsReading())
	{
		a << m_CRC_1;
		a << m_CRC_2;
	}



















	else
	{
		a << m_CRC_1;
		a << m_CRC_2;
	}










	return a;
}
// Becomes the same ID as the other; its text is added to the table even if it came from a literal.
TIDString& TIDString::operator=(const TIDString& otherString) // FUNCTION: SHH 0x10c95100
{


	if (m_Str && (m_CRC_2 & REGISTRY_STRING))
		m_Str = TheRegistry().Remove(m_Str);
	if (otherString.m_Str)
		m_Str = TheRegistry().Insert(otherString.m_Str);
	m_CRC_1 = otherString.m_CRC_1;
	m_CRC_2 = otherString.m_CRC_2;
	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;










	return *this;
}
// Reads or writes the ID as its text; the checksum is computed again after reading.
TArchive& operator<<(TArchive& a, TIDString& id) // FUNCTION: SHH 0x10c951c0
{
	if (a.IsReading())
	{
		TString s;
		a << s;
		id = TIDString(s);
	}
	else
	{
		TString s = id.ToString();
		a << s;
	}











	return a;
}








// FUNCTION: SHH 0x10c96090 (no PDB evidence: ??0iterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE@PBU1@@Z)

// FUNCTION: SHH 0x10c960f0 (no PDB evidence: ??Eiterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE?AU01@H@Z)

// FUNCTION: SHH 0x10c96160 (no PDB evidence: ??Eiterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEAAU01@XZ)

// FUNCTION: SHH 0x10c96280 (no PDB evidence: ??0?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE@_K@Z)

// FUNCTION: SHH 0x10c96310 (no PDB evidence: ?FindItem@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QBE?AUiterator@1@_K@Z)

// FUNCTION: SHH 0x10c96420 (no PDB evidence: ?FreeNode@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@IAEXPAUTHashNode@1@@Z)

// FUNCTION: SHH 0x10c964b0 (no PDB evidence: ?SetDivisor@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEX_K@Z)

// FUNCTION: SHH 0x10c966e0 (no PDB evidence: ?Clear@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEXXZ)


// Compiler-generated in this object:
// FUNCTION: SHH 0x10c95e10 ??_GTIDStringsRegistry@?A0xc90f0fe3@@QAEPAXI@Z
