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

// The heap's counters (StdMemory.cpp); TIF_BaseGlobal publishes their addresses.
extern int g_memAllocForTimers;
extern int g_memFreeForTimers;
extern int g_memBytesLoaded;
extern int g_memAtomsLoaded;
extern int g_memBytesLoaded_2;
extern int g_memAtomsLoaded_2;
extern int g_memAllocs;
extern int g_memFrees;
extern float g_timeDiskSerialize;

void Mem_Cat_SetStrings(bool bStrings);
void Mem_Cat_SetIdStrings(bool bStrings);
bool Mem_IsInLevelHeap(); // stdmemory.cpp:453
void Mem_PushCategory(const char* pBuffer, TMemoryGroup group); // stdmemory.cpp:613
void Mem_PopCategory(const char* pBuffer); // stdmemory.cpp:668

struct TMemoryCategory;
TMemoryCategory* Mem_GetCurrentCategory();

namespace memory
{
struct TScopeMemTracker
{
	TScopeMemTracker(const char* cat, TMemoryGroup group) : m_cat(cat), m_group(group)
	{
		Mem_PushCategory(cat, group);
	}
	~TScopeMemTracker()
	{
		Mem_PopCategory(m_cat);
	}

	const char* m_cat;
	TMemoryGroup m_group;
};
}
short Mem_GetCurrentRefinementCategory();

#endif
