#ifndef STDCRCPATHLIST_H
#define STDCRCPATHLIST_H

#include "StdContainerManager.h"

struct TCrc32 : public TStdContainerManaged /* +0x0 */ {
private:
	unsigned int* crcTable; /* +0x008 */
	unsigned int* crcTable_Persistent; /* +0x00C */
public:
	TCrc32(); // stdcrcpathlist.h:38
	virtual ~TCrc32(); // override, stdcrcpathlist.h:39
	unsigned int generateCrcForString(char* string, unsigned int crcAccum); // stdcrcpathlist.h:42
	virtual void OnHeapSwitch(); // override, stdcrcpathlist.h:57
	virtual void OnHeapReset(); // override, stdcrcpathlist.h:62
protected:
	void InitTable(); // stdcrcpathlist.h:75
	void DeinitTable(); // stdcrcpathlist.h:98
}; // sizeof 0x10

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
	TCrcPathList(); // stdcrcpathlist.h:148
	void Constructor(); // stdcrcpathlist.h:150
	virtual ~TCrcPathList(); // override, stdcrcpathlist.h:161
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
