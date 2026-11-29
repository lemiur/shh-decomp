#ifndef STDRPE_H
#define STDRPE_H

#include "StdDynArray.h"
#include "StdFileName.h"

struct TString;
struct TArchive;

struct TResourcePack
{
	struct TIndexHeader
	{
		unsigned int version;
		unsigned int entryCount;
		unsigned char pad[24];
	};

	struct TIndexEntry
	{
		char name[32];
		unsigned int fileOffset;
		unsigned int length;
		unsigned int timeAndDate;
	};

	typedef void* HND_RPE;
	typedef void* (*TLoadCallback)(TArchive&, int, const TFileName&, void*);
	typedef void (*TUnloadCallback)(void*);

	static bool Create(const TString& outputFile, TArray<TString>& dInputFile);
	static bool ReadIndex(const TString& file, TArray<TIndexEntry>& dRes);
	static bool ReadEntry(const TString& file, const TIndexEntry& entry, void** pOutput, unsigned int& outputSize);
	static void RPE_SetSerializeCallback(TLoadCallback load, TUnloadCallback unload);
	static bool RPE_Exists(const TFileName& name);
	static HND_RPE RPE_Mount(const TFileName& name, HND_RPE chainAfter);
	static void RPE_UnMount(HND_RPE handle);
	static void* RPE_Lock(HND_RPE handle, const TFileName& name);
	static void RPE_Unlock(void* pData);
	static bool RPE_GetFileInfo(HND_RPE, const TFileName&, TFileName&, int&, int&);

	struct TRPEGroup
	{
		struct TRPEGroupEntry
		{
			char name[8];
			unsigned int fileOffset;
			unsigned int length;
			unsigned int timeAndDate;
			int lockCount;
			void* pLockData;
		};

		TFileName m_fileName;
		bool m_inPackMode;
		TArray<TRPEGroupEntry> m_dEntry;
		int m_uniqueId;

		int IdxOf(const char* pName);
		void* Lock(const char* pName);
		bool Unlock(void* pData);
	};

	static int s_nRPEGroupId;
	static TArray<TRPEGroup*> s_dRPEGroup;
	static TLoadCallback s_loadCallback;
	static TUnloadCallback s_unloadCallback;
};

#endif
