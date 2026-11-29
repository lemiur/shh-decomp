#ifndef STDMEMORYPC_H
#define STDMEMORYPC_H

struct TStdOSMemory
{
	enum HeapFeatures
	{
		LowFragmentationHeap = 2
	};

	static bool SetHeapFeatures(unsigned int iFeature, bool bEnable);
	static bool IsBadReadPtr(void* pData, unsigned char* nCount);
};

#endif
