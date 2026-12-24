// flags: /O2 /Ob2

#include <exception>
#include "StdRPE.h"
#include "StdFile.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdString.h"
#include "StdAssert.h"
#include <string.h>
int TResourcePack::s_nRPEGroupId = 1;
TArray<TResourcePack::TRPEGroup*> TResourcePack::s_dRPEGroup;
TResourcePack::TLoadCallback TResourcePack::s_loadCallback;
#include "StdSeparator.h"
#include <stdio.h>
TResourcePack::TUnloadCallback TResourcePack::s_unloadCallback = 0;







// Compares two strings for sorting. Upper and lower case differ.
static int L_CompareString(const TString* p1, const TString* p2) // FUNCTION: SHH 0x10c9ef90 static L_CompareString
{
	return StrCmp(**p1, **p2);
}

// Packs the input files into one file: a header, an index in path order, and the contents, each padded to a
// multiple of 2048 bytes. Changes the input paths to lower case. Returns false if the output cannot be created.
bool TResourcePack::Create(const TString& outputFile, TArray<TString>& dInputFile) // FUNCTION: SHH 0x10c9f690
{
	TIndexHeader header;
	const int BOUNDARY_ALIGNMENT = 2048;
	unsigned char* pBuffer = new unsigned char[BOUNDARY_ALIGNMENT];
	MemSet(pBuffer, 0, BOUNDARY_ALIGNMENT);
	MemSet(&header, 0, sizeof(header));
	header.version = 1;

	FILE* pFile = fopen(*outputFile, "wb");
	if (!pFile)
		return false;

	for (int i = 0; i < dInputFile.Length(); ++i)
		dInputFile[i].ToLower();
	dInputFile.Sort(L_CompareString);

	header.entryCount = dInputFile.Length();
	fwrite(&header, sizeof(header), 1, pFile);

	int indexEnd = dInputFile.Length() * sizeof(TIndexEntry) + ftell(pFile);
	int dataStart = (indexEnd + BOUNDARY_ALIGNMENT - 1) & ~(BOUNDARY_ALIGNMENT - 1);
	int fileOffset = dataStart;
	for (int i = 0; i < dInputFile.Length(); ++i)
	{
		TString str(dInputFile[i]);
		str.Path_GetName();
		str.ToLower();

		TIndexEntry entry;



		ASSERTMSG(str.Length() < sizeof(entry.name), TString("Name '%s' too long for RPE file!", *str));
		StrCpy(entry.name, *str);
		entry.fileOffset = fileOffset;
		entry.length = StdFile::Length(*dInputFile[i]);
		entry.timeAndDate = StdFile::TimeAndDate(*dInputFile[i]);
		fileOffset += (entry.length + BOUNDARY_ALIGNMENT - 1) & ~(BOUNDARY_ALIGNMENT - 1);
		ftell(pFile);
		fwrite(&entry, sizeof(entry), 1, pFile);
	}

	fwrite(&pBuffer, dataStart - indexEnd, 1, pFile); // R36: The original writes padding from the address of the pointer.
	ftell(pFile);
	unsigned char padBuffer[BOUNDARY_ALIGNMENT];
	MemSet(padBuffer, 0, sizeof(padBuffer));
	for (int i = 0; i < dInputFile.Length(); ++i)
	{
		int size;
		void* pData;
		if (!StdFile::ReadAll(*dInputFile[i], pData, size, 0))
			Abort(TErrorString("Unable to open file '%s'", *dInputFile[i])); // R36: Retail continues here if Abort returns.
		int debugPos = ftell(pFile);
		ASSERT((debugPos & (BOUNDARY_ALIGNMENT - 1)) == 0);
		fwrite(pData, size, 1, pFile);

		fwrite(padBuffer, ((size + BOUNDARY_ALIGNMENT - 1) & ~(BOUNDARY_ALIGNMENT - 1)) - size, 1, pFile);
		::operator delete(pData);



	}



	fclose(pFile);
	// R36: Retail does not release pBuffer.
	return true;
}

// Reads the index of a resource pack, with the name, position, size and date of each file, into dRes. Returns
// false if the pack cannot be opened.
bool TResourcePack::ReadIndex(const TString& file, TArray<TResourcePack::TIndexEntry>& dRes) // FUNCTION: SHH 0x10ca0fe0
{
	const TStdFileHandle* pFile = StdFile::Open(ReadAccess, *file, false);
	if (StdFile::GetError(pFile))
		return false;

	TIndexHeader header;
	StdFile::Serialize(pFile, sizeof(header), &header);

	TIndexEntry entry;
	memset(&entry, 0, sizeof(entry));
	dRes.SetLength(header.entryCount, entry);

	StdFile::Serialize(pFile, dRes.Length() * sizeof(TIndexEntry), dRes.Data());
	StdFile::Close(pFile);

	return true;
}

// Does nothing and returns true. No data is read and the outputs are not set.
bool TResourcePack::ReadEntry(const TString& file, const TResourcePack::TIndexEntry& entry, void** pOutput, unsigned int& outputSize) // FUNCTION: SHH 0x10c9efb0
{
	return true;
}











// Sets the functions that build a resource from a pack file and that free it again.
void TResourcePack::RPE_SetSerializeCallback(void*(*load)(TArchive&, int, const TFileName&, void*), void (*unload)(void*)) // FUNCTION: SHH 0x10c9efc0
{
	s_loadCallback = load;
	s_unloadCallback = unload;
}

// Returns true if there is a resource pack (.RPE) with this name.
bool TResourcePack::RPE_Exists(const TFileName& name) // FUNCTION: SHH 0x10c9efe0
{
	TFileName packName(name, LOWERCASE);
	packName.SetExt(".RPE");
	return StdFile::Exists(packName.GetFilePath(KEEP_EXT), false);
}

// Registers a resource pack and returns its handle. Does not open the file; chainAfter is ignored.
void* TResourcePack::RPE_Mount(const TFileName& name, void* chainAfter) // FUNCTION: SHH 0x10ca0ce0
{
	TFileName packName(name, LOWERCASE);
	packName.SetExt(".RPE");

	TRPEGroup* pGroup = new TRPEGroup;
	pGroup->m_uniqueId = s_nRPEGroupId++;
	pGroup->m_fileName = packName;
	s_dRPEGroup.Add(pGroup);
	return pGroup;
}

// Removes a mounted resource pack. Ignores null and aborts on an unknown handle.
void TResourcePack::RPE_UnMount(void* handle) // FUNCTION: SHH 0x10ca0e00
{
	if (handle)
	{
		TRPEGroup* pGroup = static_cast<TRPEGroup*>(handle);
		if (!s_dRPEGroup.Contains(pGroup))
		{
			Abort(TErrorString("Invalid RPE handle 0x%08X", handle));
			return;
		}

		s_dRPEGroup.RemoveItem(pGroup);
		delete pGroup;
		s_dRPEGroup.SetAllocLength(s_dRPEGroup.Length());

	}

}

// Returns a resource from any mounted pack, not only from the one in handle, or null if none has it.
void* TResourcePack::RPE_Lock(void* handle, const TFileName& name) // FUNCTION: SHH 0x10ca0a10
{
	if (!handle)
		return 0;
	ASSERTMSG(s_dRPEGroup.Contains((TRPEGroup *)handle), TString("Invalid RPE handle!"));


	for (int i = 0; i < s_dRPEGroup.Length(); ++i)
	{
		void* pData = s_dRPEGroup[i]->Lock(name.GetFile(REMOVE_EXT));
		if (pData)
			return pData;
	}

	return 0;
}

// Gives back a resource from RPE_Lock(). Logs a warning if no mounted pack knows it.
void TResourcePack::RPE_Unlock(void* pData) // FUNCTION: SHH 0x10ca02d0
{
	for (int i = 0; i < s_dRPEGroup.Length(); ++i)
		if (s_dRPEGroup[i]->Unlock(pData))
			return;

	Warning(WARNING_Programming, TString("RPE unlocking resource address 0x%08X, which is not found in the unlock list!", pData));


}



// Loads a resource of this pack, or returns the one already loaded, from the file <pack>\<name>.RPE. Returns
// null for an unknown name, and because nothing fills the list of entries, every name is unknown. The first
// lock is not counted, so a resource would be loaded again by each lock.
void* TResourcePack::TRPEGroup::Lock(const char* pName) // FUNCTION: SHH 0x10ca03f0
{
	int i = IdxOf(pName);
	if (i == -1)
		return 0;

	TRPEGroupEntry& entry = m_dEntry[i];
	if (entry.lockCount)
	{
		++entry.lockCount;
		return entry.pLockData;
	}

	TString fullName("%s%c%s.RPE", m_fileName.GetFilePath(REMOVE_EXT), GetSeparator(), pName);
	TFileName fileName(fullName, LOWERCASE);
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, fileName.GetFilePath(KEEP_EXT), false);


	enum { STDFILE_SUCCESS = 0 };
	ASSERTMSG(StdFile::GetError(fileHandle)==STDFILE_SUCCESS, "File open error");
	TArchiveReadFile archive(fileHandle, false);


	ASSERTMSG(s_loadCallback, TString("There is no RPE load callback process defined!"));
	void* pData = s_loadCallback(archive, StdFile::Length(fileHandle), fileName, 0);
	entry.pLockData = pData;
	StdFile::Close(fileHandle);
	ASSERTMSG(pData, TString("Serialize of file in RPE mode failed!"));
	return pData;
}
// Drops a lock of a resource; false if not found. Never frees it, as Lock() does not count the first lock.
bool TResourcePack::TRPEGroup::Unlock(void* pData) // FUNCTION: SHH 0x10c9fb70
{

	for (int i = 0; i < m_dEntry.Length(); ++i)
	{
		if (m_dEntry[i].pLockData == pData)
		{
			if (--m_dEntry[i].lockCount == 0)
			{
				ASSERTMSG(s_unloadCallback, TString("There is no RPE unload callback process defined!"));
				s_unloadCallback(m_dEntry[i].pLockData);
				m_dEntry[i].pLockData = 0;
			}
			return true;
		}
	}
	return false;
}

// Returns the index of the entry with this name, or -1. The search needs the entries to be sorted by name;
// upper and lower case differ.
int TResourcePack::TRPEGroup::IdxOf(const char* pName) // FUNCTION: SHH 0x10c9fd00
{
	if (m_dEntry.Length() == 0)
		return -1;

	int cmp = StrCmp(pName, m_dEntry[0].name);
	if (cmp < 0)
		return -1;
	if (cmp == 0)
		return 0;

	cmp = StrCmp(pName, m_dEntry[m_dEntry.Length() - 1].name);
	if (cmp > 0)
		return -1;
	if (cmp == 0)
		return m_dEntry.Length() - 1;

	int low = 0;
	int high = m_dEntry.Length() - 1;
	while (low < high - 1)
	{
		int mid = (low + high) >> 1;
		cmp = StrCmp(pName, m_dEntry[mid].name);
		if (cmp == 0)
			return mid;
		if (cmp > 0)
			low = mid;
		else
			high = mid;
	}
	return -1;




}




// Compiler-generated in this object:
// FUNCTION: SHH 0x10c9ffe0 ??_E?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ca0010 ??_G?$TArray@PAUTRPEGroup@TResourcePack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ca0260 ??0TRPEGroup@TResourcePack@@QAE@XZ
// FUNCTION: SHH 0x10ca02c0 ??1TRPEGroup@TResourcePack@@QAE@XZ
// FUNCTION: SHH 0x10ca09e0 ??_GTRPEGroup@TResourcePack@@QAEPAXI@Z


typedef TResourcePack::TRPEGroup::TRPEGroupEntry TRPEGroupEntry;
typedef TResourcePack::TIndexEntry TIndexEntry;
















// FUNCTION: SHH 0x10c9f030 ??0?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QAE@XZ
// FUNCTION: SHH 0x10c9f060 ?OnHeapSwitch@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@UAEXXZ
// FUNCTION: SHH 0x10c9f080 ?Length@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QBEHXZ
// FUNCTION: SHH 0x10c9f090 ??0?$TArray@PAUTRPEGroup@TResourcePack@@@@QAE@XZ
// FUNCTION: SHH 0x10c9f0c0 ?OnHeapSwitch@?$TArray@PAUTRPEGroup@TResourcePack@@@@UAEXXZ
// FUNCTION: SHH 0x10c9f0e0 ?Length@?$TArray@PAUTRPEGroup@TResourcePack@@@@QBEHXZ
// FUNCTION: SHH 0x10c9f0f0 ?Contains@?$TArray@PAUTRPEGroup@TResourcePack@@@@QBE_NABQAUTRPEGroup@TResourcePack@@@Z
// FUNCTION: SHH 0x10c9f130 ?Length@?$TArray@UTIndexEntry@TResourcePack@@@@QBEHXZ
// FUNCTION: SHH 0x10c9f140 ?Data@?$TArray@UTIndexEntry@TResourcePack@@@@QAEPAUTIndexEntry@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f150 ?IsPtrType@?$type_utils@PAUTRPEGroup@TResourcePack@@@@SA_NXZ
// FUNCTION: SHH 0x10c9f160 ?IsInGlobalHeap@?$type_utils@PAUTRPEGroup@TResourcePack@@@@SA_NPBUTRPEGroup@TResourcePack@@@Z
// FUNCTION: SHH 0x10c9f170 ?Begin@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QAEPAUTRPEGroupEntry@TRPEGroup@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f180 ?End@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QAEPAUTRPEGroupEntry@TRPEGroup@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f1a0 ?At@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QAEAAUTRPEGroupEntry@TRPEGroup@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f270 ?Begin@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEPAPAUTRPEGroup@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f280 ?End@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEPAPAUTRPEGroup@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f290 ?At@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEAAPAUTRPEGroup@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f350 ?Idx@?$TArray@PAUTRPEGroup@TResourcePack@@@@QBEHABQAUTRPEGroup@TResourcePack@@@Z
// FUNCTION: SHH 0x10c9f390 ?Allocate@?$TArray@PAUTRPEGroup@TResourcePack@@@@CAPAPAUTRPEGroup@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f3c0 ?Begin@?$TArray@UTIndexEntry@TResourcePack@@@@QAEPAUTIndexEntry@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f3d0 ?End@?$TArray@UTIndexEntry@TResourcePack@@@@QAEPAUTIndexEntry@TResourcePack@@XZ
// FUNCTION: SHH 0x10c9f3e0 ??$DestroyOpt@PAUTRPEGroupEntry@TRPEGroup@TResourcePack@@@detail@opt@@YAXPAUTRPEGroupEntry@TRPEGroup@TResourcePack@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10c9f3f0 ??$DestroyOpt@PAPAUTRPEGroup@TResourcePack@@@detail@opt@@YAXPAPAUTRPEGroup@TResourcePack@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x10c9f400 ??$UninitializedCopyOpt@PAPAUTRPEGroup@TResourcePack@@PAPAU12@@detail@opt@@YAXPAPAUTRPEGroup@TResourcePack@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x10c9f430 ??$MoveOpt@PAUTRPEGroup@TResourcePack@@@detail@opt@@YAXPAPAUTRPEGroup@TResourcePack@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x10c9f460 ??$DestroyOpt@PAUTIndexEntry@TResourcePack@@@detail@opt@@YAXPAUTIndexEntry@TResourcePack@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10c9f470 ?Allocate@?$TArray@UTIndexEntry@TResourcePack@@@@CAPAUTIndexEntry@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f4a0 ??$placement_new@UTIndexEntry@TResourcePack@@U12@@@YAPAUTIndexEntry@TResourcePack@@PAXABU01@@Z
// FUNCTION: SHH 0x10c9f500 ??A?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@QAEAAUTRPEGroupEntry@TRPEGroup@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f510 ??A?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEAAPAUTRPEGroup@TResourcePack@@H@Z
// FUNCTION: SHH 0x10c9f520 ??$Destroy@PAUTRPEGroupEntry@TRPEGroup@TResourcePack@@@opt@@YAXPAUTRPEGroupEntry@TRPEGroup@TResourcePack@@0@Z
// FUNCTION: SHH 0x10c9f530 ??$Destroy@PAPAUTRPEGroup@TResourcePack@@@opt@@YAXPAPAUTRPEGroup@TResourcePack@@0@Z
// FUNCTION: SHH 0x10c9f540 ??$UninitializedCopy@PAPAUTRPEGroup@TResourcePack@@PAPAU12@@opt@@YAXPAPAUTRPEGroup@TResourcePack@@00@Z
// FUNCTION: SHH 0x10c9f570 ??$Move@PAPAUTRPEGroup@TResourcePack@@PAPAU12@@opt@@YAXPAPAUTRPEGroup@TResourcePack@@00@Z
// FUNCTION: SHH 0x10c9f5a0 ??$Destroy@PAUTIndexEntry@TResourcePack@@@opt@@YAXPAUTIndexEntry@TResourcePack@@0@Z
// FUNCTION: SHH 0x10c9f5b0 ??$UninitializedCopyOpt@PAUTIndexEntry@TResourcePack@@PAU12@@detail@opt@@YAXPAUTIndexEntry@TResourcePack@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10c9f620 ??$MoveOpt@PAUTIndexEntry@TResourcePack@@PAU12@@detail@opt@@YAXPAUTIndexEntry@TResourcePack@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10c9fe00 ??1?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@UAE@XZ
// FUNCTION: SHH 0x10c9fea0 ?OnHeapReset@?$TArray@UTRPEGroupEntry@TRPEGroup@TResourcePack@@@@UAEXXZ
// FUNCTION: SHH 0x10c9fef0 ??1?$TArray@PAUTRPEGroup@TResourcePack@@@@UAE@XZ
// FUNCTION: SHH 0x10c9ff90 ?OnHeapReset@?$TArray@PAUTRPEGroup@TResourcePack@@@@UAEXXZ
// FUNCTION: SHH 0x10ca0040 ?Erase@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEXPAPAUTRPEGroup@TResourcePack@@0@Z
// FUNCTION: SHH 0x10ca00b0 ?Remove@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAE_NH@Z
// FUNCTION: SHH 0x10ca00e0 ?MoveToNewBuffer@?$TArray@PAUTRPEGroup@TResourcePack@@@@AAEXXZ
// FUNCTION: SHH 0x10ca0140 ?Erase@?$TArray@UTIndexEntry@TResourcePack@@@@QAEXPAUTIndexEntry@TResourcePack@@0@Z
// FUNCTION: SHH 0x10ca0200 ??$UninitializedCopy@PAUTIndexEntry@TResourcePack@@PAU12@@opt@@YAXPAUTIndexEntry@TResourcePack@@00@Z
// FUNCTION: SHH 0x10ca0230 ??$Move@PAUTIndexEntry@TResourcePack@@PAU12@@opt@@YAXPAUTIndexEntry@TResourcePack@@00@Z
// FUNCTION: SHH 0x10ca0730 ?RemoveItem@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAE_NABQAUTRPEGroup@TResourcePack@@@Z
// FUNCTION: SHH 0x10ca0790 ?SetAllocLength@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEXH@Z
// FUNCTION: SHH 0x10ca0880 ?Expand@?$TArray@PAUTRPEGroup@TResourcePack@@@@AAEXH@Z
// FUNCTION: SHH 0x10ca08f0 ?SetAllocLength@?$TArray@UTIndexEntry@TResourcePack@@@@QAEXH@Z
// FUNCTION: SHH 0x10ca0b80 ?Add@?$TArray@PAUTRPEGroup@TResourcePack@@@@QAEHABQAUTRPEGroup@TResourcePack@@@Z
// FUNCTION: SHH 0x10ca0c70 ?Expand@?$TArray@UTIndexEntry@TResourcePack@@@@AAEXH@Z
// FUNCTION: SHH 0x10ca0f10 ?SetLength@?$TArray@UTIndexEntry@TResourcePack@@@@QAEXHABUTIndexEntry@TResourcePack@@@Z
