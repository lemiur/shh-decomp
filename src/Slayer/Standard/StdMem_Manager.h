#ifndef STDMEM_MANAGER_H
#define STDMEM_MANAGER_H

enum EStdMemState
{
	StdMemState_Uninitialized,
	StdMemState_Running,
	StdMemState_Finished
};

extern EStdMemState gStdMemState;

namespace StdMem
{
	bool MemSystemInit(unsigned int systemSize, bool autoExpand, unsigned int miniAlign);
	void* MemSwitchFromPersistentToDynamicHeap(unsigned int* outActualDynamicHeapSize, unsigned int* outWastedPersistentHeap);
}

#endif
