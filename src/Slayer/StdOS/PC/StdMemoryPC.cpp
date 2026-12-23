#include "StdMemoryPC.h"
#include <windows.h>












// Switches on a feature of the process heap, such as the low-fragmentation heap. Returns true if this failed.
// With bEnable false it does nothing: a feature cannot be switched off again.
bool TStdOSMemory::SetHeapFeatures(unsigned int iFeature, bool bEnable) // FUNCTION: SHH 0x10c166d0
{
	bool bFailed = false;
	if (bEnable)
	{
		ULONG heapInformation = iFeature;
		if (!HeapSetInformation(GetProcessHeap(), HeapCompatibilityInformation, &heapInformation, sizeof(heapInformation)))
			bFailed = true;
	}

	return bFailed;










}
// Returns true if the program cannot read all of the nCount bytes at pData; nCount is a number, not a pointer.
bool TStdOSMemory::IsBadReadPtr(void* pData, unsigned char* nCount) // FUNCTION: SHH 0x10c16710
{
	return ::IsBadReadPtr(pData, reinterpret_cast<UINT_PTR>(nCount));





}
