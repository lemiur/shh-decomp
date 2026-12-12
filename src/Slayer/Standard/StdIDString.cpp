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






























void* TIDStringsRegistry::_NodeAllocCallback(int nSize) // FUNCTION: SHH 0x10c95460
{
	ASSERT(0);
	return 0;
}



void TIDStringsRegistry::_NodeDeallocCallback(void* p, int nSize) // FUNCTION: SHH 0x10c954a0
{
	THashNode* pDestroyNode = static_cast<THashNode*>(p);
	unsigned int nStringLen = StrLen(pDestroyNode->object.value);
	StringsManager::Deallocate(p, nSize + nStringLen + 1);
}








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
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	if (!Mem_IsInLevelHeap())
		return "";
	if (!value)
		return "";

	unsigned __int64 key = stricrc64(value);
	unsigned __int64 nIndex = key % divisor;
	iterator it = FindItem(key);
	if (it != end() && it.second().value == value && it.second().references > 0)
		--it.second().references;
	return "";
}












inline void TIDStringsRegistry::OnMapUnload() // FUNCTION: SHH 0x10c95e90
{
	static bool doIt = false;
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



void ShutdownIDStringsDebugTable() // FUNCTION: SHH 0x10c94c20
{
	pRegistry = 0;


}


TIDString TIDStringLiteral(const char* stringLiteral) // FUNCTION: SHH 0x10c94c30
{
	return TIDString(stringLiteral, TIDString::string_literal_initialization_helper());
}

TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral) // FUNCTION: SHH 0x10c94c70
{
	TIDString::case_sensitive_literal_helper helper; // The constructor takes the base helper by value.
	return TIDString(stringLiteral, helper);
}









unsigned __int64 TIDString::string_literal_initialization_helper::operator()(const char* str) // FUNCTION: SHH 0x10c94ca0
{
	return stricrc64(str);
}

unsigned __int64 TIDString::case_sensitive_literal_helper::operator()(const char* str) // FUNCTION: SHH 0x10c94cc0
{
	return strcrc64(str);
}






















TIDString::TIDString(const char* stringLiteral, string_literal_initialization_helper helper) // FUNCTION: SHH 0x10c94ce0
	: m_CRC_1(0), m_CRC_2(0), m_Str(stringLiteral)
{

	ASSERT(stringLiteral);
	unsigned __int64 crc = helper(stringLiteral);
	m_CRC_1 = static_cast<unsigned int>(crc >> 32);
	m_CRC_2 = static_cast<unsigned int>(crc);
	m_CRC_2 &= ~REGISTRY_STRING;
}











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

TIDString::TIDString(const char* s) // FUNCTION: SHH 0x10c94db0
	: m_CRC_1(0), m_CRC_2(0), m_Str(TheRegistry().Insert(s))
{
	ASSERT(s);

	SplitIDStringCRC(stricrc64(s), m_CRC_1, m_CRC_2);


	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;



}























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




TString TIDString::ToString() const // FUNCTION: SHH 0x10c94fc0
{
	return TString(m_Str);
}


const char* TIDString::ToCharPtr() const // FUNCTION: SHH 0x10c95000
{
	return m_Str;
}



void TIDString::FreeStringRegistry() // FUNCTION: SHH 0x10c95020
{
	if (pRegistry)
	{
		delete pRegistry;
		pRegistry = 0;
	}
}



void TIDString::OnMapUnload() // FUNCTION: SHH 0x10c95070
{

	TheRegistry().OnMapUnload();

}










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

TIDString& TIDString::operator=(const TIDString& otherString) // STUB: SHH 0x10c95100 // The registry calls agree, but their inline frame reservations differ. // /Ob1 probe: frame 0x180 vs retail 0x164; no single budget step gives it (first-site charge 1-64: 180,180,180,154,154,128,7c; caller IL 1-64: 180,180,180,180,180,180,180; extra later site: 154,154,154,154,154,154,154)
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
