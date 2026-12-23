#include "StdStatistics.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"
#include "../StdOS/StdThreading.h"





























// GLOBAL: SHH 0x119f78a0
static unsigned long s_mainThreadID;

// GLOBAL: SHH 0x119f78a8
static TStatisticsManager s_instance[2];


// Returns 0 on the main thread and 1 on every other thread; the two have separate statistics.
inline unsigned int GetStatisticsIndex()
{
	return s_mainThreadID != Threading_GetCurrentThreadId();
}






// Starts without any statistics. The thread that creates this object counts as the main thread.
TStatisticsManager::TStatisticsManager() // FUNCTION: SHH 0x10099df0
{
	MemSet(m_dList, 0, sizeof(m_dList));
	m_nPool = 0;
	MemSet(m_dCategoryReset, 0, sizeof(m_dCategoryReset));
	MemSet(m_dCategoryName, 0, sizeof(m_dCategoryName));

	s_mainThreadID = Threading_GetCurrentThreadId();
}
TStatisticsManager::~TStatisticsManager() // FUNCTION: SHH 0x10099ea0
{
}
void TStatisticsManager::SetupCategory(EStatCategory category, const char* pDescription, bool resetManually) // FUNCTION: SHH 0x10099ed0
{
	ASSERT(StrLen(pDescription) < MAX_STAT_NAMELEN);


	for (int i = 0; i < 2; ++i)
	{
		for (int j = 0; j < ESTATCATEGORY_COUNT; ++j)
		{
			// RULE-EXCEPTION: R36, retail tests the name buffer's address before assigning the default.
			if (!s_instance[i].m_dCategoryName[j])
				StrCpy(s_instance[i].m_dCategoryName[j], "<Undefined>");
		}


		s_instance[i].m_dCategoryReset[category] = resetManually;
		StrCpy(s_instance[i].m_dCategoryName[category], pDescription);
	}

}
void TStatisticsManager::ResetStandard() // FUNCTION: SHH 0x10099fd0
{
	TStatisticsManager& statInstance = s_instance[GetStatisticsIndex()];

	for (int i = 0; i < ESTATCATEGORY_COUNT; ++i)
	{
		for (TStatisticsNode* pNode = statInstance.m_dList[i]; pNode; pNode = pNode->pNext)
		{
			if (!statInstance.m_dCategoryReset[i])
				pNode->value = 0;
		}
	}


}
void TStatisticsManager::ResetCategory(EStatCategory category) // FUNCTION: SHH 0x1009a050
{
	TStatisticsManager& statInstance = s_instance[GetStatisticsIndex()];

	for (TStatisticsNode* pNode = statInstance.m_dList[category]; pNode; pNode = pNode->pNext)

		pNode->value = 0;

}
TStatisticsManager::TStatisticsNode* TStatisticsManager::Increment(TStatisticsManager::TStatisticsNode* pStatNode, const TIDString& str, EStatCategory category, int addValue) // FUNCTION: SHH 0x1009a0b0
{

	if (pStatNode)
	{
		pStatNode->value += addValue;
		return pStatNode;
	}
	TStatisticsManager& statInstance = s_instance[GetStatisticsIndex()];
	TStatisticsNode* pPrev = 0;
	for (TStatisticsNode* pScan = statInstance.m_dList[category]; pScan; pScan = pScan->pNext)
	{
		if (pScan->name == str && category == pScan->category)
		{
			pScan->value += addValue;
			if (pPrev)
			{
				pPrev->pNext = pScan->pNext;
				pScan->pNext = statInstance.m_dList[category];
				statInstance.m_dList[category] = pScan;
			}
			return pScan;
		}
		pPrev = pScan;
	}
	ASSERT(statInstance.m_nPool < MAX_STAT_POOL_NODE);



	TStatisticsNode* pNode = &statInstance.m_dPool[statInstance.m_nPool++];

	pNode->pNext = statInstance.m_dList[category];


	statInstance.m_dList[category] = pNode;
	pNode->name = str;
	pNode->category = category;
	pNode->value = addValue;



	return pNode;
}
// Adds the main thread's values to the calling thread's. On the main thread itself it can loop forever.
void TStatisticsManager::MergeRenderThreadStatistics() // FUNCTION: SHH 0x1009a250
{

	for (int i = 0; i < ESTATCATEGORY_COUNT; ++i)
	{

		TStatisticsNode* pNode = s_instance[0].m_dList[i];

		while (pNode)
		{

			Increment(0, pNode->name, pNode->category, pNode->value);

			pNode = pNode->pNext;
		}
	}


}
// Returns the first statistic of a category for the calling thread, or null; pNext leads to the others.
const TStatisticsManager::TStatisticsNode* TStatisticsManager::Query(EStatCategory category) // FUNCTION: SHH 0x1009a2b0
{
	TStatisticsManager& statInstance = s_instance[GetStatisticsIndex()];

	return statInstance.m_dList[category];
}
TStatisticsManager* TStatisticsManager::Instance() // FUNCTION: SHH 0x1009a2f0
{
	TStatisticsManager& statInstance = s_instance[GetStatisticsIndex()];

	return &statInstance;
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1009a470 ??0TStatisticsNode@TStatisticsManager@@QAE@XZ
// FUNCTION: SHH 0x1009a490 ??1TStatisticsNode@TStatisticsManager@@QAE@XZ
