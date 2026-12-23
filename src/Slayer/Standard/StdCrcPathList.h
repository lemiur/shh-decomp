#ifndef STDCRCPATHLIST_H
#define STDCRCPATHLIST_H

#include "StdContainerManager.h"
#include "StdMem_Track.h"
#include "StdMemory.h"

// The CRC-32 generator polynomial. The macro's name is not recorded; CRC32_POLYNOMIAL is invented.
#define CRC32_POLYNOMIAL 0x04c11db7


















// Computes CRC-32 checksums of strings with a lookup table, and keeps that table valid when the level heap is
// reset.
struct TCrc32 : public TStdContainerManaged /* +0x0 */ {
private:
	unsigned int* crcTable; /* +0x008 */
	unsigned int* crcTable_Persistent; /* +0x00C */
public:


	// Starts without a lookup table; the first checksum creates it.
	TCrc32() { crcTable = 0; crcTable_Persistent = 0; } // FUNCTION: SHH 0x10097d40
	virtual ~TCrc32() { DeinitTable(); } // FUNCTION: SHH 0x10099a90
	// Returns the CRC-32 of a string, continued from crcAccum; creates the lookup table if needed.
	unsigned int generateCrcForString(char* string, unsigned int crcAccum) // FUNCTION: SHH 0x100a7f00
	{
		register unsigned int i;

		if (!crcTable)
			InitTable();
		while (*string)
		{
			i = ((crcAccum >> 24) ^ *string++) & 0xff;
			crcAccum = (crcAccum << 8) ^ crcTable[i];
		}

		return crcAccum;
	}
	// Remembers the current lookup table as the one to return to after a heap reset.
	virtual void OnHeapSwitch() // FUNCTION: SHH 0x10097d60
	{
		crcTable_Persistent = crcTable;
	}
	// Frees a lookup table made in the level heap and goes back to the remembered one.
	virtual void OnHeapReset() // FUNCTION: SHH 0x10097d70
	{
		if (Mem_IsInLevelHeap() && !Mem_DataIsInGlobalHeap(crcTable))
		{
			Mem_Free(crcTable);
			if (crcTable == crcTable_Persistent)
				crcTable_Persistent = 0;
		}

		crcTable = crcTable_Persistent;
	}
// InitTable() fills the lookup table for the 256 byte values, unless it already exists.
protected:
	void InitTable() // FUNCTION: SHH 0x100a7860
	{
		register int i, j;
		register unsigned int crcAccum;


		if (crcTable) return;

		crcTable = new unsigned int[256];

		for (i = 0; i < 256; i++)
		{
			crcAccum = ((unsigned int)i << 24);
			for (j = 0; j < 8; j++)
			{
				if (crcAccum & 0x80000000) crcAccum = (crcAccum << 1) ^ CRC32_POLYNOMIAL; else crcAccum = (crcAccum << 1);
			}


			crcTable[i] = crcAccum;
		}
	}
	// Lets go of the lookup table; its memory is freed only when it is not in the global heap.
	void DeinitTable() // FUNCTION: SHH 0x10097de0
	{
		if (crcTable)
		{
			if (!Mem_DataIsInGlobalHeap(crcTable))
				Mem_Free(crcTable);

			crcTable = 0;
			// crcTable is already null here, so this only ever "clears" a null persistent pointer.
			if (crcTable == crcTable_Persistent)
				crcTable_Persistent = 0;
		}
	}
}; // sizeof 0x10







// Stores each different path once and gives it a short index. A file name keeps only that index for its folder.
// A table sorted by checksum finds the index of a path quickly.
struct TCrcPathList : public TCrc32 /* +0x0 */ {
	struct _searchListStruct {
		unsigned int sum; /* +0x000 */
		char* string; /* +0x004 */
	}; // sizeof 0x8
	typedef TCrcPathList::_searchListStruct tableElement;
	typedef TCrcPathList::_searchListStruct* LPtableElement;
private:
	int numElements; /* +0x010 */
	int tableSize; /* +0x014 */
	TCrcPathList::_searchListStruct* pathList; /* +0x018 */
	short* sortTable; /* +0x01C */
	int pathMemUsed; /* +0x020 */
	int pathMemSaved; /* +0x024 */
	char nullString[1]; /* +0x028 */
	int numElements_Persistent; /* +0x02C */
	int tableSize_Persistent; /* +0x030 */
	TCrcPathList::_searchListStruct* pathList_Persistent; /* +0x034 */
	short* sortTable_Persistent; /* +0x038 */
	int pathMemUsed_Persistent; /* +0x03C */
	int pathMemSaved_Persistent; /* +0x040 */
public:





	// Starts empty; the first path that is added allocates the tables.
	TCrcPathList() { Constructor(); } // FUNCTION: SHH 0x10099b60
	void Constructor() // FUNCTION: SHH 0x10097e30
	{
		numElements = 0;
		pathList = 0;
		sortTable = 0;
		tableSize = 0;
		nullString[0] = 0;
		pathMemSaved = 0;
		sortTable_Persistent = 0;
	}
	// Ends the heap callbacks and frees the paths and tables that are not in the global heap.
	virtual ~TCrcPathList() // FUNCTION: SHH 0x10099ba0
	{
		Managed_UnRegister();
		CleanUp();
	}

	bool Init(); // stdcrcpathlist.cpp:79
	void CleanUp(); // stdcrcpathlist.cpp:101
	void ExpandTable(int addSize); // stdcrcpathlist.cpp:148
	short AddString(char* string); // stdcrcpathlist.cpp:194
	int ScanList(unsigned int sum, char* path); // stdcrcpathlist.cpp:202
	short InsertList(unsigned int sum, char* path); // stdcrcpathlist.cpp:251
	char* GetString(short index); // stdcrcpathlist.cpp:328
	unsigned int GetCrc32(short index); // stdcrcpathlist.cpp:336
	virtual void OnHeapSwitch(); // override, stdcrcpathlist.cpp:33
	virtual void OnHeapReset(); // override, stdcrcpathlist.cpp:53
	virtual void OnHeapResetComplete(); // override, stdcrcpathlist.cpp:72
}; // sizeof 0x44

#endif
