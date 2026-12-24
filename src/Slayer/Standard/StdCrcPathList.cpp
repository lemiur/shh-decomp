// flags: /O2 /Ob2

#include "StdCrcPathList.h"
#include "StdMem_Helper.h"
#include "StdMem_Track.h"
#include "StdMemory.h"
#include <exception>
// The names of these constants are not recorded; they are invented.
#define PATHLIST_INITIAL_SIZE 1280
#define PATHLIST_EXPAND_SIZE 256
#define PATHLIST_NOT_FOUND 0x80000000 // ScanList's "not found" flag; the low bits hold the insertion point


















// Remembers the current tables as the ones to return to, then goes on with a copy of them in the level heap.
// Paths added from now on last only until the next heap reset.
void TCrcPathList::OnHeapSwitch() // FUNCTION: SHH 0x100a7f60
{
	TCrc32::OnHeapSwitch();

	numElements_Persistent = numElements;
	tableSize_Persistent = tableSize;
	pathList_Persistent = pathList;
	sortTable_Persistent = sortTable;
	pathMemUsed_Persistent = pathMemUsed;
	pathMemSaved_Persistent = pathMemSaved;

	ExpandTable(0);





}

// Frees the paths and tables that were made for the level, and goes back to those from before it.
void TCrcPathList::OnHeapReset() // FUNCTION: SHH 0x100a7fa0
{
	TCrc32::OnHeapReset();



	if (sortTable != sortTable_Persistent && !Mem_DataIsInGlobalHeap(sortTable))
	{
		CleanUp();

		numElements = numElements_Persistent;
		tableSize = tableSize_Persistent;
		pathList = pathList_Persistent;
		sortTable = sortTable_Persistent;
		pathMemUsed = pathMemUsed_Persistent;
		pathMemSaved = pathMemSaved_Persistent;
	}
}
// Copies the tables to the level heap again, now that it has been reset.
void TCrcPathList::OnHeapResetComplete() // FUNCTION: SHH 0x100a8000
{
	ExpandTable(0);

}

// Registers for heap callbacks and allocates empty tables for 1280 paths. Always returns true.
bool TCrcPathList::Init() // FUNCTION: SHH 0x100a7950
{
	Managed_Register();
	tableSize = PATHLIST_INITIAL_SIZE;
	pathList = new tableElement[tableSize];
	sortTable = new short[tableSize];


	pathMemUsed = tableSize * (sizeof(tableElement) + sizeof(short));







	pathList[0].sum = 0; sortTable[0] = 0;


	return true;
}
// Empties the list. Frees the paths and tables, except those in the global heap.
void TCrcPathList::CleanUp() // FUNCTION: SHH 0x100a79f0
{
	if (pathList)
	{
		for (int i = 0; i < numElements; i++)
		{
			if (!Mem_DataIsInGlobalHeap(pathList[i].string))
				Mem_Free(pathList[i].string);
		}

		if (!Mem_DataIsInGlobalHeap(pathList))
			Mem_Free(pathList);
		if (!Mem_DataIsInGlobalHeap(sortTable))
			Mem_Free(sortTable);

		if (sortTable == sortTable_Persistent)
		{

			pathList_Persistent = 0; sortTable_Persistent = 0;
		}


		pathList = 0; sortTable = 0;
	}
















	DeinitTable();


	numElements = 0; tableSize = 0; pathMemUsed = 0;

}
// Moves the tables to new memory with room for addSize more paths. Without tables it only calls Init().
void TCrcPathList::ExpandTable(int addSize) // FUNCTION: SHH 0x100a7af0
{

	if (!pathList)
	{
		Init();
		return;
	}

	int newSize = tableSize + addSize;
	tableElement* newPathList = new tableElement[newSize];
	short* newSortTable = new short[newSize];


	MemCpy(newPathList, pathList, tableSize * sizeof(tableElement));


	MemCpy(newSortTable, sortTable, tableSize * sizeof(short));


	if (!Mem_DataIsInGlobalHeap(pathList))
		Mem_Free(pathList);
	if (!Mem_DataIsInGlobalHeap(sortTable))
		Mem_Free(sortTable);







	tableSize = newSize; pathList = newPathList; sortTable = newSortTable; pathMemUsed += addSize * (sizeof(tableElement) + sizeof(short));






}






// Returns the index of a path, after adding a copy of it when it is not in the list yet.
short TCrcPathList::AddString(char* string) // FUNCTION: SHH 0x100a8010
{
	unsigned int sum = generateCrcForString(string, CRC32_POLYNOMIAL);

	return InsertList(sum, string);
}

// Finds a path's index. If it is not listed, returns where to insert it, or one less, with the top bit set.
int TCrcPathList::ScanList(unsigned int sum, char* path) // FUNCTION: SHH 0x100a7c00
{
	int low, mid, high;

	if (numElements == 0)
		return PATHLIST_NOT_FOUND;
	low = 0;
	high = numElements - 1;

	do
	{
		mid = (low + high) >> 1;

		if (sum == pathList[sortTable[mid]].sum)
		{

			if (StrCmp(path, pathList[sortTable[mid]].string) == 0)
				return sortTable[mid];
			int i = mid - 1;

			while (pathList[sortTable[i]].sum == sum && i--)
			{
				if (StrCmp(path, pathList[sortTable[i]].string) == 0) return sortTable[i];
			}

			i = mid + 1;

			while (pathList[sortTable[i]].sum == sum && i++ < numElements)
			{
				if (StrCmp(path, pathList[sortTable[i]].string) == 0) return sortTable[i];
			}

			break;
		}

		if (sum < pathList[sortTable[mid]].sum)
		{
			high = mid - 1;
		}
		else
		{
			low = mid + 1;
		}

	} while (low <= high);

	return mid | PATHLIST_NOT_FOUND;
}
// Returns the index of the path with this checksum. A new path is copied and sorted in by its checksum.
short TCrcPathList::InsertList(unsigned int sum, char* path) // FUNCTION: SHH 0x100a7d80
{
	Managed_Register();
	int index = ScanList(sum, path);

	if (index >= 0)
		return index;




	index &= ~PATHLIST_NOT_FOUND;






	if (numElements + 1 >= tableSize)
		ExpandTable(PATHLIST_EXPAND_SIZE);

	if (numElements)
	{

		if (pathList[sortTable[index]].sum < sum)
			index++;

		for (int i = numElements; i > index; i--)
		{

			sortTable[i] = sortTable[i - 1];
		}
	}




	int len = StrLen(path) + 1; int element = numElements++; pathMemUsed += len; pathList[element].sum = sum;
	Mem_PushCategory("TFileName", MEMORYGROUP_PROGRAMMING); pathList[element].string = new char[len]; Mem_PopCategory("TFileName");
	StrCpy(pathList[element].string, path);


	sortTable[index] = element;


	return element;
























}




// Returns the path with this index, or an empty string when the index is out of range. The check lets an index
// equal to the number of paths through.
char* TCrcPathList::GetString(short index) // FUNCTION: SHH 0x100a7ea0
{

	if (index > numElements || index < 0) return nullString;

	return pathList[index].string;
}
// Returns the checksum of the path with this index, or 0 if it is negative or above the number of paths.
unsigned int TCrcPathList::GetCrc32(short index) // FUNCTION: SHH 0x100a7ed0
{

	if (index > numElements || index < 0) return 0;

	return pathList[index].sum;
}
