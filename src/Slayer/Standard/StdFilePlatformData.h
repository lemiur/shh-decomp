#ifndef STDFILEPLATFORMDATA_H
#define STDFILEPLATFORMDATA_H

#include "stdhash.h"

enum PlatformDataType
{
	PLATFORM_FILE,
	PLATFORM_MEMORY_FILE
};

struct TAsyncFileData
{
	unsigned char m_overlap[40];
	void* m_fileHandle;
	int m_fileSize;
	volatile void* m_pBuffer; // hardware: volatile qualification recorded in the PDB
	volatile int m_numBytes; // hardware: volatile qualification recorded in the PDB
	int m_Result;
	volatile bool m_isBusy; // hardware: volatile qualification recorded in the PDB
	bool m_isAborted;
	bool m_initialized;
	float m_TimeSpent;
};

struct TMemFileData
{
	unsigned char* m_pMemoryFile;
	unsigned char* m_pBuffer;
	unsigned int m_pos;
	unsigned int m_fileSize;
	bool m_isBusy;
	bool m_initialized;
};

struct TDestroyEntry
{
	void* m_pData;
	PlatformDataType m_type;
};

enum { MAX_DESTROY_COUNT = 12 };

struct TPlatformDataFactory
{
	TPlatformDataFactory();
	void* Create(PlatformDataType type);
	void RegisterForDestroy(void* pData, PlatformDataType type);
	void Clean();
	void Initialize();
	void OnMapUnload();

private:
	struct TDataEntry
	{
		void* m_pData;
		PlatformDataType m_type;
		TDataEntry() : m_pData(0), m_type(PLATFORM_FILE) {} TDataEntry(void* pData, PlatformDataType type) : m_pData(pData), m_type(type) {}
	};

	TDestroyEntry m_destroyList[MAX_DESTROY_COUNT];
	THash<TDataEntry> m_data;
};

#endif
