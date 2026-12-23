#ifndef STDMEM_CALLSTACKHELPER_H
#define STDMEM_CALLSTACKHELPER_H
#include <exception>
struct TStdMem_MapFileInterface
{
	struct TStackEntry
{
		char m_functionName[64];
		unsigned int m_functionAddress;
		unsigned int m_addressOffset;
		char m_moduleName[64];
		TStdMem_MapFileInterface::TStackEntry* m_pNext;
		TStackEntry()
		{
			m_functionName[0] = '\0';
			m_moduleName[0] = '\0';
			m_functionAddress = 0;
			m_addressOffset = 0;
			m_pNext = 0;
		}
	};
	static void ProcessMapFile(const char* szMapFile, unsigned int* pForAddresses, unsigned int nNumAddress, TStdMem_MapFileInterface::TStackEntry* pDestEntries);
	static void GetCallstackInfoForAddresses(const char* szMapFile, unsigned int* pAddresses, unsigned int nNumAddresses, TStdMem_MapFileInterface::TStackEntry* pDestEntries);
protected:
	static bool ProcessLine(const char* szLine, unsigned int nLineLen, TStdMem_MapFileInterface::TStackEntry& entry);
	static TStdMem_MapFileInterface::TStackEntry* m_pEntryHead;
	static TStdMem_MapFileInterface::TStackEntry* m_pEntryTail;
	static bool m_bMapFileRead;
	static unsigned int m_nNumEntries;
	static unsigned int m_preferredLoadAddress;
};

bool IsHex(char c);

struct TCallstackData
{
	void* callstackAddresses[15];
};

struct TMemCategoryNode
{
	unsigned int size;
	TMemCategoryNode* pNext;
	TMemCategoryNode* pPrev;
	unsigned short misaligned;
	unsigned short padding;
	short refinementCategory;
	unsigned char memoryCategory;
	unsigned char bIsFromLevelHeap;
	// The call stack writer reads the optional trace directly after the allocation header.
	TCallstackData& GetCallstackData() { return *reinterpret_cast<TCallstackData*>(this + 1); }
};

struct TStdMem_CallstackHelper
{
	static TStdMem_CallstackHelper& Get() { return s_instance; }

	TStdMem_CallstackHelper();
	~TStdMem_CallstackHelper();
	void GetCurrentCallstackAsString(char* szBuffer, unsigned int nMaxLen, unsigned int nSkip);
	void GetCallstackAsString(void** pAddresses, unsigned int nCallstackLevels, char* szBuffer, unsigned int nMaxLen);
	void GetCurrentCallstackAddresses(unsigned int* pAddresses, unsigned int nCallstackLevels, unsigned int nSkip);
	void SaveStackTrace(void** pAddresses, unsigned int nCallstackLevels, unsigned int nSkip);
	void WriteNodeStackTrace(void* hFile, TMemCategoryNode* pNode);
	void LogLoadedModules();
private: static TStdMem_CallstackHelper s_instance;
};

char* BuildSymbolPath();
void WriteAddressData(void*, int, int, int, void**);

#endif
