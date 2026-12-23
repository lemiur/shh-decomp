#include "StdFileSystem.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "../StdOS/StdThreading.h"
#include "../StdOS/PC/StdThreading_PCXbox.h"
#include <stdio.h>

enum { MAX_REQUESTS = 16, MIN_PRIORITY = 1, MAX_PRIORITY = 255 };





























// Starts as an unused entry with no operation and the id -1.
TFileRequest::TFileRequest() // FUNCTION: SHH 0x100b9710
{
	m_id = -1;
	m_filename[0] = 0;
	m_opAction = AsyncFileOperationUnknown;
	m_bRetainFileState = false;
	m_bPollResult = false;
	m_priority = MAX_PRIORITY;
	m_referenceId = 0;
	m_lifespan = 0.0f;
	m_callback = 0;
	m_pNext = 0;
	m_pPrev = 0;
	m_opVariable1 = 0;
	m_opBuffer = 0;
	m_pAsyncFileData = 0;
	m_bDoubleBufferReads = false;
}





// Prepares an unused entry for a new request and marks it as occupied. A priority of 0 is raised to 1.
void TFileRequest::Initialize(unsigned char priority, int requestId, int referenceId, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100b97c0
{
	priority = priority < MIN_PRIORITY ? MIN_PRIORITY : priority;
	priority = priority > MAX_PRIORITY ? MAX_PRIORITY : priority;

	m_priority = priority;
	m_id = requestId;
	m_referenceId = referenceId;
	m_callback = callback;
	m_pCallbackData = pCallbackData;
	m_pNext = 0;
	m_pPrev = 0;
	m_lifespan = 0.0f;
	m_occupied = true;
	m_bRetainFileState = false;
	m_bPollResult = false;
	m_bDoubleBufferReads = false;
}




// Copies everything about the request except its place in a queue.
TFileRequest& TFileRequest::operator=(const TFileRequest& src) // FUNCTION: SHH 0x100b9890
{



	ASSERTMSG(StrLen(src.m_filename)<MAX_FILENAME_LENGTH, "Filename to TFileRequest::operator=() is too long!");

	m_pNext = 0;
	m_pPrev = 0;
	m_opAction = src.m_opAction;
	m_opVariable1 = src.m_opVariable1;
	m_opVariable2 = src.m_opVariable2;
	m_opBuffer = src.m_opBuffer;
	m_callback = src.m_callback;
	m_pCallbackData = src.m_pCallbackData;
	m_bRetainFileState = src.m_bRetainFileState;
	m_bPollResult = src.m_bPollResult;
	m_occupied = src.m_occupied;
	m_pAsyncFileData = src.m_pAsyncFileData;
	m_id = src.m_id;
	StrCpy(m_filename, src.m_filename);
	m_AccessMode = src.m_AccessMode;
	m_bDoubleBufferReads = src.m_bDoubleBufferReads;
	m_bIsCompressed = src.m_bIsCompressed;
	m_priority = src.m_priority;
	m_referenceId = src.m_referenceId;
	m_lifespan = src.m_lifespan;
	return *this;
}





// Starts with all 16 entries free and an empty queue. The mutex is created later, by Init().
TFileRequestTable::TFileRequestTable() // FUNCTION: SHH 0x100b9a60
{

	for (int i = 0; i < MAX_REQUESTS; i++)
		m_entryPool[i].m_occupied = false;

	m_pEntries = 0;
	m_pLastEntry = 0;
	m_referenceIdxCounter = 1;
	m_requestIdxCounter = 1;
	m_pMutex = 0;





}

// Creates the mutex that protects the queue; nothing else may be called before this.
void TFileRequestTable::Init() // FUNCTION: SHH 0x100b9b10
{
	m_pMutex = Threading_CreateMutex();
}



// Drops requests whose callback data is in the level heap, and registers that data to be deleted. Starts at the
// front of the queue and stops at the first request that is not of this kind.
void TFileRequestTable::OnMapUnload() // FUNCTION: SHH 0x100b9b30
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = m_pEntries;
	while (pEntry)
	{
		if (pEntry->m_pCallbackData && !Mem_DataIsInGlobalHeap(pEntry->m_pCallbackData))
		{
			printf("WARNING: Dangling async I/O request. Killing manually. Action=%d, File=%s\n", pEntry->m_opAction, pEntry->m_filename);
			SlayerFileSystem().m_platformDataFactory.RegisterForDestroy(pEntry->m_pCallbackData, PLATFORM_FILE);
			Remove(pEntry->m_id);
			pEntry = m_pEntries;
		}
		else
			pEntry = pEntry->m_pNext;
	}







	m_pMutex->Unlock(__FILE__, __LINE__);
}

// Destroys the mutex; the table cannot be used again until Init() is called.
void TFileRequestTable::Destroy() // FUNCTION: SHH 0x100b9c00
{
	if (m_pMutex)
	{
		Threading_KillMutex(m_pMutex);
		m_pMutex = 0;
	}
}




// Destroys the mutex if that has not been done yet.
TFileRequestTable::~TFileRequestTable() // FUNCTION: SHH 0x100b9c30
{
	Destroy();
}



// Returns the request at the front of the queue for index 0. Other indexes do not work, because the front
// request has no next one.
TFileRequest& TFileRequestTable::operator[](unsigned int idx) // FUNCTION: SHH 0x100b9c50
{
	ASSERTMSG(idx<MAX_REQUESTS, "Invalid index passed to TFileRequestTable::operator[]!");


	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = m_pEntries;
	for (unsigned int i = 0; i < idx; i++)
		pEntry = pEntry->m_pNext;




	m_pMutex->Unlock(__FILE__, __LINE__);
	return *pEntry;
}




// Returns an unused entry. When all 16 are occupied, it waits until one becomes free and lets go of the mutex
// meanwhile.
TFileRequest* TFileRequestTable::FindFreeEntry() // FUNCTION: SHH 0x100b9d50
{
	while (true)
	{
		TFileRequest* pEntry = m_entryPool;
		for (int i = 0; i < MAX_REQUESTS; i++, pEntry++)
		{
			if (!pEntry->m_occupied)
				return pEntry;
		}







		m_pMutex->Unlock(__FILE__, __LINE__);
		Threading_Sleep(5.0f, false);
		m_pMutex->Lock(__FILE__, __LINE__);
	}
	return 0;
}






// Adds a request to the queue and wakes the file thread. Unsorted, it goes to the end. Sorted, it becomes the
// new front if its priority number is at least that of the front request, and otherwise goes directly behind
// the front request.
void TFileRequestTable::Insert(TFileRequest* pNewRequest, bool insertSorted) // FUNCTION: SHH 0x100b9df0
{
	if (insertSorted)
	{
		if (!m_pEntries)
		{
			m_pEntries = pNewRequest;
			m_pEntries->m_pPrev = 0;
			m_pEntries->m_pNext = 0;
			m_pLastEntry = m_pEntries;
		}
		else
		{
			for (TFileRequest* pEntry = m_pEntries; pEntry; pEntry = pEntry->m_pNext)
			{
				if (pEntry->m_priority > pNewRequest->m_priority)
				{
					if (pEntry == m_pLastEntry)
					{
						m_pLastEntry->m_pPrev = pNewRequest;
						pNewRequest->m_pPrev = 0;
						pNewRequest->m_pNext = m_pLastEntry;
						m_pLastEntry = pNewRequest;
					}
					else
					{
						TFileRequest* pPrev = pEntry->m_pPrev;
						pNewRequest->m_pPrev = pPrev;
						pPrev->m_pNext = pNewRequest;
						pEntry->m_pPrev = pNewRequest;
						pNewRequest->m_pNext = pEntry;
					}

				}
				else if (!pEntry->m_pNext)
				{
					pEntry->m_pNext = pNewRequest;
					pNewRequest->m_pPrev = pEntry;
					pNewRequest->m_pNext = 0;
					m_pEntries = pNewRequest;
					break;
				}
			}
		}
	}
	else
	{
		if (!m_pEntries)
		{
			m_pEntries = pNewRequest;
			m_pEntries->m_pPrev = 0;
			m_pEntries->m_pNext = 0;
			m_pLastEntry = m_pEntries;
		}
		else
		{
			m_pLastEntry->m_pPrev = pNewRequest;
			pNewRequest->m_pPrev = 0;
			pNewRequest->m_pNext = m_pLastEntry;
			m_pLastEntry = pNewRequest;
		}
	}
	SlayerFileSystem().m_pWorkEvent->Set();
}














// Copies a file name and changes it to lower case. A null pointer gives an empty name.
static void SetFileName(const char* pReadChar, char* pWriteChar) // FUNCTION: SHH 0x100ba0b0 static SetFileName
{
	*pWriteChar = 0;
	if (pReadChar)
	{
		ASSERTMSG(StrLen(pReadChar)<MAX_FILENAME_LENGTH, "Filename to TFileRequest::Initialize() is too long!");





		for (int i = 0; *pReadChar; i++, pReadChar++, pWriteChar++)
		{
			if (*pReadChar >= 'A' && *pReadChar <= 'Z')
				*pWriteChar = *pReadChar + ('a' - 'A');
			else
				*pWriteChar = *pReadChar;
		}
		*pWriteChar = 0;
	}
}





// Queues the opening of a file and returns the id of the request. referenceId receives the number that later
// requests use to name this file.
int TFileRequestTable::InsertOpen(const char* pFilename, EStdFileAccess AccessMode, unsigned char priority, int& referenceId, TAsyncFileData* pFileData, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100b9fd0
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = FindFreeEntry();
	pEntry->Initialize(priority, m_requestIdxCounter, m_referenceIdxCounter, callback, pCallbackData);
	SetFileName(pFilename, pEntry->m_filename);
	pEntry->m_opAction = AsyncFileOpen;
	pEntry->m_pAsyncFileData = pFileData;
	pEntry->m_opVariable1 = AccessMode;
	pEntry->m_bRetainFileState = true;
	referenceId = m_referenceIdxCounter++;
	Insert(pEntry, false);









	m_pMutex->Unlock(__FILE__, __LINE__);
	return m_requestIdxCounter++;
}








// Queues the closing of a file and returns the id of the request. The state of the file is dropped once it is
// closed.
int TFileRequestTable::InsertClose(int referenceId, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100ba1d0
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = FindFreeEntry();
	pEntry->Initialize(priority, m_requestIdxCounter, referenceId, callback, pCallbackData);
	pEntry->m_opAction = AsyncFileClose;
	Insert(pEntry, false);







	m_pMutex->Unlock(__FILE__, __LINE__);
	return m_requestIdxCounter++;
}









// Queues a move of the file position and returns the id of the request.
int TFileRequestTable::InsertSeek(int referenceId, EStdFileSeekMode SeekMode, int offset, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100ba270
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = FindFreeEntry();
	pEntry->Initialize(priority, m_requestIdxCounter, referenceId, callback, pCallbackData);
	pEntry->m_opAction = AsyncFileSeek;
	pEntry->m_opVariable1 = SeekMode;
	pEntry->m_opVariable2 = offset;
	pEntry->m_bRetainFileState = true;
	Insert(pEntry, false);







	m_pMutex->Unlock(__FILE__, __LINE__);
	return m_requestIdxCounter++;
}








// Queues a read of buffSize bytes and returns the id of the request. pBuff must stay valid until the read is
// done.
int TFileRequestTable::InsertRead(int referenceId, unsigned int buffSize, void* pBuff, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100ba320
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = FindFreeEntry();
	pEntry->Initialize(priority, m_requestIdxCounter, referenceId, callback, pCallbackData);
	pEntry->m_opAction = AsyncFileRead;
	pEntry->m_opVariable1 = buffSize;
	pEntry->m_opBuffer = pBuff;
	pEntry->m_bRetainFileState = true;
	pEntry->m_bPollResult = true;
	Insert(pEntry, false);








	m_pMutex->Unlock(__FILE__, __LINE__);
	return m_requestIdxCounter++;
}








// Queues a write of buffSize bytes and returns the id of the request. pBuff must stay valid until the write is
// done.
int TFileRequestTable::InsertWrite(int referenceId, unsigned int buffSize, void* pBuff, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData) // FUNCTION: SHH 0x100ba3e0
{

	m_pMutex->Lock(__FILE__, __LINE__);
	TFileRequest* pEntry = FindFreeEntry();
	pEntry->Initialize(priority, m_requestIdxCounter, referenceId, callback, pCallbackData);
	pEntry->m_opAction = AsyncFileWrite;
	pEntry->m_opVariable1 = buffSize;
	pEntry->m_opBuffer = pBuff;
	pEntry->m_bRetainFileState = true;
	pEntry->m_bPollResult = true;
	Insert(pEntry, false);







	m_pMutex->Unlock(__FILE__, __LINE__);
	return m_requestIdxCounter++;
}


















































































































































// Removes the request at the front of the queue if it has this id, and frees its entry. A request further back
// is not found and stays in the queue.
void TFileRequestTable::Remove(int requestId) // FUNCTION: SHH 0x100ba4a0
{

	m_pMutex->Lock(__FILE__, __LINE__);
	if (!m_pEntries)
	{

		m_pMutex->Unlock(__FILE__, __LINE__);
		return;
	}

	TFileRequest* pEntry;
	for (pEntry = m_pEntries; pEntry; pEntry = pEntry->m_pNext)
	{
		if (pEntry->m_id == requestId)
			break;
	}

	if (!pEntry)
	{



		m_pMutex->Unlock(__FILE__, __LINE__);
		return;
	}

	if (pEntry == m_pEntries)
	{
		TFileRequest* pBefore = pEntry->m_pPrev;
		if (!pBefore)
			m_pEntries = 0;
		else
		{
			pBefore->m_pNext = 0;
			m_pEntries = pBefore;
		}
	}
	else if (pEntry == m_pLastEntry)
	{
		TFileRequest* pNext = pEntry->m_pNext;
		if (pNext)
		{
			pNext->m_pPrev = 0;
			m_pLastEntry = pNext;
		}
	}
	else
	{
		TFileRequest* previous = pEntry->m_pPrev;
		TFileRequest* next = pEntry->m_pNext;
		previous->m_pNext = next;
		next->m_pPrev = previous;
	}







	m_pMutex->Unlock(__FILE__, __LINE__);
	pEntry->m_occupied = false;
}




// Returns true when the request at the front of the queue has this id. Requests that wait behind it are not
// found.
bool TFileRequestTable::EntryExists(int requestId) // FUNCTION: SHH 0x100ba5f0
{
	m_pMutex->Lock(__FILE__, __LINE__);
	bool found = false;
	if (m_pEntries)
	{
		for (TFileRequest* pEntry = m_pEntries; pEntry; pEntry = pEntry->m_pNext)
		{
			if (pEntry->m_id == requestId)
				found = true;
		}
	}





	m_pMutex->Unlock(__FILE__, __LINE__);
	return found;
}




// Returns true when at least one request is in the queue.
bool TFileRequestTable::HaveEntries() // FUNCTION: SHH 0x100ba670
{
	m_pMutex->Lock(__FILE__, __LINE__);
	bool haveEntries = m_pEntries != 0;
	m_pMutex->Unlock(__FILE__, __LINE__);
	return haveEntries;
}
