#include "StdFilePlatformData.h"
#include "StdCriticalSection.h"
#include "StdSimple.h"



































TPlatformDataFactory::TPlatformDataFactory() // FUNCTION: SHH 0x10c9dc30
{
	for (int i = 0; i < MAX_DESTROY_COUNT; ++i)
	{
		m_destroyList[i].m_pData = 0;
	}
	Initialize();
}





void* TPlatformDataFactory::Create(PlatformDataType type) // STUB: SHH 0x10c9dcf0 // The two allocation branches place their data-entry temporaries in different slots.
{
	switch (type)
	{
	case PLATFORM_FILE:
	{
		TAsyncFileData* pFileData = new TAsyncFileData;
		pFileData->m_initialized = false;
		TDataEntry entry = {pFileData, type};
		m_data.Insert(reinterpret_cast<unsigned int>(pFileData), entry);
		return pFileData;
	}
	case PLATFORM_MEMORY_FILE:
	{
		TMemFileData* pFileData = new TMemFileData;
		pFileData->m_initialized = false;
		TDataEntry entry = {pFileData, type};
		m_data.Insert(reinterpret_cast<unsigned int>(pFileData), entry);
		return pFileData;
	}
	}
	return 0;









}
void TPlatformDataFactory::RegisterForDestroy(void* pData, PlatformDataType type) // FUNCTION: SHH 0x10c9ddb0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	TDestroyEntry* pCurrEntry = m_destroyList;
	for (int i = 0; i < MAX_DESTROY_COUNT; ++i, ++pCurrEntry)
	{
		if (!pCurrEntry->m_pData)
		{
			pCurrEntry->m_pData = pData;
			pCurrEntry->m_type = type;
			break;
		}
	}
	ASSERTMSG(pCurrEntry-m_destroyList<MAX_DESTROY_COUNT, "No free entries in destroy list, increase MAX_DESTROY_COUNT!");
}





void TPlatformDataFactory::Clean() // FUNCTION: SHH 0x10c9dec0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL));
	TDestroyEntry* pCurrEntry = m_destroyList;
	for (int i = 0; i < MAX_DESTROY_COUNT; ++i, ++pCurrEntry)
	{
		if (pCurrEntry->m_pData)
		{
			if (pCurrEntry->m_type == PLATFORM_FILE)
			{
				TAsyncFileData* pData = static_cast<TAsyncFileData*>(pCurrEntry->m_pData);
				m_data.Remove(reinterpret_cast<unsigned int>(pData));
				delete pData;
			}
			else
			{
				TMemFileData* pData = static_cast<TMemFileData*>(pCurrEntry->m_pData);
				m_data.Remove(reinterpret_cast<unsigned int>(pData));
				delete pData;
			}
			pCurrEntry->m_pData = 0;
		}
	}














}

void TPlatformDataFactory::Initialize() // FUNCTION: SHH 0x10c9dfc0
{
	if (m_data.GetDivisor() == 0)
		m_data.SetDivisor(101);
}

void TPlatformDataFactory::OnMapUnload() // STUB: SHH 0x10c9dff0 // Iterator comparison and deletion temporaries still produce a different stack frame.
{
	Clean();
	THash<TDataEntry>::iterator it(&m_data);
	while (it != m_data.end())
	{
		TDataEntry& entry = it.second();
		if (!entry.m_pData)
			continue; // RULE-EXCEPTION: R36, retail rechecks this iterator without advancing.
		if (IStandard->base.pLog)
			IStandard->base.pLog("Async I/O: Dangling platform file data found! Forcefully deleting.");
		switch (entry.m_type)
		{
		case PLATFORM_FILE:
		{
			TAsyncFileData* pData = static_cast<TAsyncFileData*>(entry.m_pData);
			entry.m_pData = 0;
			delete pData;
			break;
		}
		case PLATFORM_MEMORY_FILE:
		{
			TMemFileData* pData = static_cast<TMemFileData*>(entry.m_pData);
			entry.m_pData = 0;
			delete pData;
			break;
		}
		}
		it++;
	}
	m_data.Clear();
}

// FUNCTION: SHH 0x10c9e2a0 ??Eiterator@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAE?AU01@H@Z

// FUNCTION: SHH 0x10c9e310 ??0iterator@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAE@PBU1@@Z

// FUNCTION: SHH 0x10c9e360 ??Eiterator@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAEAAU01@XZ

// FUNCTION: SHH 0x10c9e430 ??1?$THash@UTDataEntry@TPlatformDataFactory@@@@QAE@XZ

// FUNCTION: SHH 0x10c9e480 ?SetDivisor@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAEXI@Z

// FUNCTION: SHH 0x10c9e660 ?Insert@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAE_NIUTDataEntry@TPlatformDataFactory@@@Z

// FUNCTION: SHH 0x10c9e6f0 ?Remove@?$THash@UTDataEntry@TPlatformDataFactory@@@@QAE_NI@Z

// STUB: SHH 0x10c9e7b0 ?AllocNode@?$THash@UTDataEntry@TPlatformDataFactory@@@@IAEPAUTHashNode@1@XZ // Node value initialization still differs in how it constructs the stored entry.

