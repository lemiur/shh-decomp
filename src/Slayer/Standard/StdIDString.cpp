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































void* TIDStringsRegistry::_NodeAllocCallback(int size) // STUB: SHH 0x10c95460 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.
{
	ASSERT(0);
	return 0;
}


void TIDStringsRegistry::_NodeDeallocCallback(void* pData, int size) // STUB: SHH 0x10c954a0 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.
{
	THashNode* pNode = static_cast<THashNode*>(pData);
	unsigned int length = StrLen(pNode->object.value);
	StringsManager::Deallocate(pData, size + length + 1);
}








TIDStringsRegistry::THashNode* TIDStringsRegistry::CreateNode(const char* value, unsigned int nStringLength) // STUB: SHH 0x10c95b00 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.
{
	unsigned int size = sizeof(THashNode) + nStringLength + 1;
	void* pData = StringsManager::Allocate(size);
	if (!pData)
		return 0;
	THashNode* pNode = new (pData) THashNode;
	char* pString = reinterpret_cast<char*>(pNode + 1);

	MemCpy(pString, value, nStringLength + 1);
	pNode->object.value = pString;
	return pNode;
}











const char* TIDStringsRegistry::Insert(const char* value) // STUB: SHH 0x10c954f0 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body. The collision and string-allocation paths also need verification.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	ASSERT(value);

	unsigned __int64 crc = stricrc64(value);
	iterator i = FindItem(crc);
	if (i != iterator())
	{
		ASSERTMSG(!StrICmp( StripLeadingSpaces( i.second().value ), StripLeadingSpaces( value ) ),
			TErrorString("This is very bad. We have a TIDString collision between \"%s\" and \"%s\". The number of entries in the string table is %d. If you have the option to rename one of these values please do so. Otherwise contact a programmer.",
				value, i.second().value, Length()));
		++i.second().references;
		return i.second().value;
	}

	TTrivialMemoryPool::PushMemoryPool(0);
	Mem_Cat_SetIdStrings(true);
	unsigned __int64 index = crc % divisor;
	THashNode* pNode = CreateNode(value, StrLen(value));
	if (pNode)
	{
		pNode->object.references = 1;
		pNode->key = crc;
		pNode->pNext = ppNode[index];
		ppNode[index] = pNode;
		++nCount;
	}
	Mem_Cat_SetIdStrings(false);
	TTrivialMemoryPool::PopMemoryPool();

	iterator found = FindItem(crc);
	if (found == end())
	{
		ASSERTMSG(FALSE, TErrorString("This is bad. TIDString attempted to add \"%s\" to the string hash table and retrieved a different value back. Table length is %d. This error is ignorable but please contact a programmer.", value, Length()));
		return "";
	}
	return found.second().value;
}



































const char* TIDStringsRegistry::Remove(const char* value) // STUB: SHH 0x10c95c10 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body. Registry node lifetime also needs verification.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	if (!Mem_IsInLevelHeap())
		return "";
	if (!value)
		return "";

	unsigned __int64 crc = stricrc64(value);
	iterator i = FindItem(crc);
	if (i != end() && i.second().value == value && i.second().references > 0)
		--i.second().references;
	return "";
}













void TIDStringsRegistry::OnMapUnload() // STUB: SHH 0x10c95e90 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body. Map-unload cleanup scopes and diagnostics also need verification.
{
	for (unsigned __int64 i = 0; i < divisor; ++i)
	{
		THashNode** pLink = &ppNode[i];
		while (*pLink)
		{
			THashNode* pNode = *pLink;
			if (pNode->object.references == 0)
			{
				*pLink = pNode->pNext;
				FreeNode(pNode);
				--nCount;
			}
			else
				pLink = &pNode->pNext;
		}
	}
}



























namespace
{
TIDStringsRegistry& TheRegistry() // STUB: SHH 0x10c94b60 // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.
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


































TIDString::TIDString(const char* s) // STUB: SHH 0x10c94db0 // The registry lookup and constructor frame still differ from the PC build.
	: m_CRC_1(0), m_CRC_2(0), m_Str(TheRegistry().Insert(s))
{
	ASSERT(s);

	unsigned __int64 crc = stricrc64(s);
	m_CRC_1 = static_cast<unsigned int>(crc >> 32);
	m_CRC_2 = static_cast<unsigned int>(crc);
	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;



}























TIDString::TIDString(const TString& s) // STUB: SHH 0x10c94ea0 // The registry lookup and TString constructor frame still differ from the PC build.
	: m_CRC_1(0), m_CRC_2(0), m_Str(TheRegistry().Insert(s.GetBufPtr()))
{
	unsigned __int64 crc = stricrc64(s.GetBufPtr());
	m_CRC_1 = static_cast<unsigned int>(crc >> 32);
	m_CRC_2 = static_cast<unsigned int>(crc);
	if (m_CRC_2)
		m_CRC_2 |= REGISTRY_STRING;
}
TIDString::~TIDString() // STUB: SHH 0x10c94f70 // The destructor expands a different registry removal path.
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



void TIDString::OnMapUnload() // STUB: SHH 0x10c95070 // The registry lookup and call frame still differ.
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

TIDString& TIDString::operator=(const TIDString& otherString) // STUB: SHH 0x10c95100 // Copy assignment expands different registry release and insertion paths.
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








// STUB: SHH 0x10c96090 (no PDB evidence: ??0iterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE@PBU1@@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c960f0 (no PDB evidence: ??Eiterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE?AU01@H@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c96160 (no PDB evidence: ??Eiterator@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEAAU01@XZ) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c96280 (no PDB evidence: ??0?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAE@_K@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c96310 (no PDB evidence: ?FindItem@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QBE?AUiterator@1@_K@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c96420 (no PDB evidence: ?FreeNode@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@IAEXPAUTHashNode@1@@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c964b0 (no PDB evidence: ?SetDivisor@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEX_K@Z) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.

// STUB: SHH 0x10c966e0 (no PDB evidence: ?Clear@?$THashCustom@UTStr@?A0xc90f0fe3@@_K@@QAEXXZ) // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.


// Compiler-generated in this object:
// STUB: SHH 0x10c95e10 ??_GTIDStringsRegistry@?A0xc90f0fe3@@QAEPAXI@Z // VC8 emits a different anonymous-namespace symbol hash, so match cannot compare this body.
