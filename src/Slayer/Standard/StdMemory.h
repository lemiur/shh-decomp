// StdMemory.h -- the heap's categories and level-heap queries (StdMemory.cpp).
#ifndef STDMEMORY_H
#define STDMEMORY_H

enum TMemoryGroup {
	MEMORYGROUP_ENVIRONMENT_ART = 0,
	MEMORYGROUP_CHARACTER_ART = 1,
	MEMORYGROUP_SCRIPT_ANIMATION = 2,
	MEMORYGROUP_LEVEL_DESIGN = 3,
	MEMORYGROUP_CINEMATIC = 4,
	MEMORYGROUP_FX_UI = 5,
	MEMORYGROUP_AUDIO = 6,
	MEMORYGROUP_PROGRAMMING = 7,
	MEMORYGROUP_RENDERER_SYSTEM = 8,
	MEMORYGROUP_FIXED_OVERHEAD = 9,
	MEMORYGROUP_UNCATEGORIZED = 10,
	MEMORYGROUP_MAX = 11,
}; // sizeof 0x4

bool Mem_IsInLevelHeap(); // stdmemory.cpp:453
void Mem_PushCategory(const char* pBuffer, TMemoryGroup group); // stdmemory.cpp:613
void Mem_PopCategory(const char* pBuffer); // stdmemory.cpp:668

#endif
