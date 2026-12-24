#include "StdFileDiscAccess.h"
#include "StdFileSystem.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdSimple.h"
#include "StdTimer.h"
#include "../StdOS/StdThreading.h"
#include <stdio.h>
#include <string.h>

namespace
{
	enum { FILE_END_OF_DATA = 2, FILE_COMPRESSED_EOF = 30, FILE_BLOCK_EOF = 38 };
	enum { COMPRESSION_BLOCK_SIZE = 65536, MagicNumberCompressedBlockSize = 69699 };
	enum { DISC_SECTOR_SIZE = 2048, COMPRESSION_HEADER_SIZE = 8 };
}
static unsigned char g_UncompressedBlock[MagicNumberCompressedBlockSize];
static unsigned char g_CompressedBlock[MagicNumberCompressedBlockSize];


bool gEventSleepFlags[2]; // GLOBAL: SHH 0x11a35fec

bool TDiscAccessThread::m_shutdownThread = false; // GLOBAL: SHH 0x11a35fee

static TFileDiscAccess* sg_pDFA = 0;






































// Creates the object that carries out all file requests. Must be called once, before FileSystemDiscAccess() is
// used.
void FileSystemDiscAccessInit() // FUNCTION: SHH 0x100ace30
{
	ASSERTMSG(sg_pDFA == NULL, "FileSystemDiscAccessInit called multiple times!");
	sg_pDFA = new TFileDiscAccess;
}
void FileSystemDiscAccessShutdown() // FUNCTION: SHH 0x100acf20
{
	delete sg_pDFA;
}
TFileDiscAccess& FileSystemDiscAccess() // FUNCTION: SHH 0x100acf70
{


	ASSERTMSG(sg_pDFA != NULL, "Forgot to call FileSystemDiscAccessInit!");
	return *sg_pDFA;
}
TDiscAccessThread::TDiscAccessThread() // FUNCTION: SHH 0x100ad010
{
	m_events[0] = SlayerFileSystem().m_pWorkEvent;
	m_events[1] = SlayerFileSystem().m_pTerminateEvent;
	gEventSleepFlags[0] = true;
	gEventSleepFlags[1] = true;
	m_shutdownThread = false;
}
void TFileSystem::DoAsyncWork() // FUNCTION: SHH 0x100ad060
{
	do
	{
		SlayerFileSystem().SetDoingAsyncWork(true);
		FileSystemDiscAccess().ParseRequestTable();
		if (!FileSystemDiscAccess().HaveRegisteredProcess())
			FileSystemDiscAccess().RegisterNextOp();
		FileSystemDiscAccess().UpdateCurrentProcess();
		FileSystemDiscAccess().UpdateLifetimes();
		SlayerFileSystem().m_stateTable.CleanDanglingStates();
		SlayerFileSystem().SetDoingAsyncWork(false);
		if (FileSystemDiscAccess().IsResetting())
			break;
		SlayerFileSystem().m_pDiscAccessThreadResumeWork->WaitDone();
		Threading_Sleep(0.03f, true);
	} while (!gEventSleepFlags[0] || !gEventSleepFlags[1]);











}

// Asks the file thread to end and wakes it up; does not wait until it has ended.
void TDiscAccessThread::Shutdown() // FUNCTION: SHH 0x100ad140
{
	m_shutdownThread = true;
	SlayerFileSystem().m_pWorkEvent->Set();
}



// Entry point of the file thread: sleeps until a request arrives, then works until no new one waits and at
// least one has been finished since the last arrival. A request that is still in progress then can stay
// unfinished until the next one arrives. Ends once Shutdown() has been called.
unsigned long TDiscAccessThread::AsyncDiscAccessThread(void* pData) // FUNCTION: SHH 0x100ad160
{















	TDiscAccessThread* pThread = static_cast<TDiscAccessThread*>(pData);
	while (true)
	{
		SlayerFileSystem().m_pWorkEvent->WaitDone();
		SlayerFileSystem().m_pWorkEvent->Reset();
		if (m_shutdownThread)
			break;

		TSynchronizationEvent* pEvent = pThread->m_events[0];
		if (pEvent == SlayerFileSystem().m_pWorkEvent)
			SlayerFileSystem().DoAsyncWork();
		else
			break;
	}
	return 0;




}




// Creates the argument for the file thread and an empty request queue. The thread itself is started by
// StdFile::Init().
TFileDiscAccess::TFileDiscAccess() // FUNCTION: SHH 0x100ad1e0
{

	m_pThread = new TDiscAccessThread;
	m_sortedRequestTable.Init();
	m_bResetting = false;
}

// Frees the thread's argument and the request queue. The thread must have ended before this, because it is not
// stopped here.
TFileDiscAccess::~TFileDiscAccess() // FUNCTION: SHH 0x100ad290
{
	if (m_pThread)
	{
		delete m_pThread;
		m_pThread = 0;
	}
	m_sortedRequestTable.Destroy();
}

// Empties the list of waiting file requests during a map change, after the old level's objects are gone and
// before its memory is released: waits until the file thread pauses, then starts the remaining requests on the
// calling thread. Requests that are still in progress are not waited for. The caller must set
// m_pDiscAccessThreadResumeWork afterwards to let the file thread go on.
void TFileDiscAccess::OnMapUnload() // FUNCTION: SHH 0x100ad310
{
	SlayerFileSystem().m_pDiscAccessThreadResumeWork->Reset();
	while (SlayerFileSystem().IsDoingAsyncWork())
	{
		printf("Waiting to reset async file system...\n");
		Threading_Sleep(0.03f, false);
	}
	m_bResetting = true;
	while (SlayerFileSystem().m_requestTable.HaveEntries())
	{
		IStandard->base.pLog("Async disc I/O requests remain. Forcing completion.");
		SlayerFileSystem().DoAsyncWork();
	}
	SlayerFileSystem().m_platformDataFactory.Clean();
	m_bResetting = false;
}
// Returns the entry point for the thread that does the file work in the background.
unsigned long (*TFileDiscAccess::GetThreadProc())(void*) // FUNCTION: SHH 0x100ad3d0
{
	return TDiscAccessThread::AsyncDiscAccessThread;
}




// Returns the argument that the thread's entry point expects.
void* TFileDiscAccess::GetThreadClass() // FUNCTION: SHH 0x100ad3e0
{
	return m_pThread;
}



// Copies a request into the queue of the file thread and turns its file name into a full path. The request goes
// to the front, unless the one there has a higher priority. If the file has no state entry yet, one is added.
void TFileDiscAccess::InsertRequest(TFileRequest& newEntry) // FUNCTION: SHH 0x100ad400
{
	int fileStateIdx;
	TFileRequest* pNewRequest = m_sortedRequestTable.FindFreeEntry();
	*pNewRequest = newEntry;
	if (pNewRequest->m_filename)
	{
		char buff[MAX_FILENAME_LENGTH];
		SlayerFileSystem().ConstructFullFilename(buff, pNewRequest->m_filename, false);
		StrCpy(pNewRequest->m_filename, buff);
	}
	m_sortedRequestTable.Insert(pNewRequest, true);
	fileStateIdx = SlayerFileSystem().m_stateTable.FindEntry(newEntry.m_referenceId);
	if (fileStateIdx == -1)
		SlayerFileSystem().m_stateTable.Insert(newEntry.m_referenceId, newEntry.m_filename, newEntry.m_pAsyncFileData);









}




// Removes the request with id 0. Request ids start at 1, so nothing is ever removed.
void TFileDiscAccess::RemoveRequest() // FUNCTION: SHH 0x100ad4d0
{

	m_sortedRequestTable.Remove(0);
}



// Returns true when the request that is being worked on, at the front of the queue, has this id. Requests that
// wait behind it are not found.
bool TFileDiscAccess::HaveQueuedRequest(int requestId) // FUNCTION: SHH 0x100ad4f0
{
	return m_sortedRequestTable.EntryExists(requestId);
}



// Takes one new request, if there is any, over from the list that the rest of the game fills. The two sleep
// flags tell the worker loop whether it can stop.
void TFileDiscAccess::ParseRequestTable() // FUNCTION: SHH 0x100ad510
{
	if (!SlayerFileSystem().m_requestTable.HaveEntries())
	{
		gEventSleepFlags[1] = true;
	}
	else
	{
		InsertRequest(SlayerFileSystem().m_requestTable[0]);
		SlayerFileSystem().m_requestTable.Remove(SlayerFileSystem().m_requestTable[0].m_id);

		gEventSleepFlags[1] = false;
		gEventSleepFlags[0] = false;
	}
}



// Returns the state (position, buffers, last error) of the file that the request at the front of the queue is
// about. Asserts when the file has none.
TFileState& TFileDiscAccess::GetCurrentRequestFileState() // FUNCTION: SHH 0x100ad590
{

	TFileRequest& request = m_sortedRequestTable[0];
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(request.m_referenceId);



























	ASSERTMSG(stateIdx!=-1, "Invalid file reference id!");

	return SlayerFileSystem().m_stateTable[stateIdx];
}




// Returns true while the request at the front of the queue has been started but is not finished yet.
bool TFileDiscAccess::HaveRegisteredProcess() // FUNCTION: SHH 0x100ad670
{
	if (!m_sortedRequestTable.HaveEntries())
		return false;

	bool bFileDataInitialized;
	TFileState& currState = GetCurrentRequestFileState();
	if (!currState.m_pAsyncFileData)
		return false;

	bFileDataInitialized = currState.m_pAsyncFileData->m_initialized;
	if (!bFileDataInitialized || currState.m_ready)
		return false;

	return true;








}



// Finishes the request at the front of the queue once its work is done: removes it, forgets the file's state
// unless it is still needed, and calls the request's callback with the error code and the time spent. A request
// that drops the state, such as a close, must not have a callback, because the results are gone by then.
void TFileDiscAccess::UpdateCurrentProcess() // FUNCTION: SHH 0x100ad6e0
{
	if (!m_sortedRequestTable.HaveEntries())
		return;

	TFileState& fileState = GetCurrentRequestFileState();
	bool ready = fileState.m_ready;
	if (fileState.m_bPollResult && !fileState.m_pAsyncFileData->m_isBusy)
		ready = true;
	if (ready)
	{
		if (!fileState.m_bRetainState)
			SlayerFileSystem().m_stateTable.Remove(m_sortedRequestTable[0].m_referenceId);
		m_sortedRequestTable.Remove(m_sortedRequestTable[0].m_id);
		gEventSleepFlags[0] = true;
		fileState.m_ready = true;
		if (fileState.m_callback)
		{
			TAsyncFileData* pFileData = fileState.m_pAsyncFileData;
			StdFileCallbackResults AsyncResult;
			AsyncResult.ErrorCode = pFileData->m_Result;
			AsyncResult.TimeSpent = pFileData->m_TimeSpent;
			fileState.m_callback(AsyncResult, fileState.m_pCallbackData);
		}
	}





















}


// Starts the request at the front of the queue. Most operations are complete when this returns; a write goes on
// in the background and UpdateCurrentProcess() finishes it. A relative seek with a negative offset ends up at
// the end of the file, because the offset is treated as unsigned.
void TFileDiscAccess::RegisterNextOp() // FUNCTION: SHH 0x100ad7e0
{
	if (!m_sortedRequestTable.HaveEntries())
		return;

	TFileRequest& request = m_sortedRequestTable[0];
	TFileState& currState = GetCurrentRequestFileState();
	EAsyncFileOperation operation = request.m_opAction;
	currState.m_ready = false;
	currState.m_AsyncOp = operation;
	currState.m_bRetainState = request.m_bRetainFileState;
	currState.m_bPollResult = request.m_bPollResult;
	currState.m_callback = request.m_callback;
	currState.m_pCallbackData = request.m_pCallbackData;

	switch (operation)
	{
	case AsyncFileOpen:
		{
			EStdFileAccess access = static_cast<EStdFileAccess>(request.m_opVariable1);
			currState.m_Access = access;
			if (access == ReadAccess)
			{
				currState.m_lastError = Open(ReadAccess, request.m_filename, currState.m_fileSize,
					currState.m_lastWriteTime, currState.m_fileAttributes, currState.m_pAsyncFileData);
				if (currState.m_lastError)
					currState.m_isDangling = true;
				else
				{
					unsigned char* pPreloadBuffer;
					unsigned char* pReadBuffer;
					pReadBuffer = m_bufferPool.RequestBlock(currState.FrontSerializeBufferId());
					pPreloadBuffer = currState.m_bDoubleBufferReads ? m_bufferPool.RequestBlock(currState.BackSerializeBufferId()) : 0;
					currState.SetReadParams(BUFFER_BLOCK_SIZE, pReadBuffer, pPreloadBuffer);
					LoadBlock();
					if (IsCompressedFile(reinterpret_cast<char*>(currState.FrontSerializeBuffer() + currState.m_currBlockOffset)))
					{
						int OrigSize;
						ECompressionMethod CompType;
						ParseCompressionHeader(currState.FrontSerializeBuffer() + currState.m_currBlockOffset, OrigSize, CompType);
						currState.m_CompressionType = CompType;
						currState.m_currBlockOffset += COMPRESSION_HEADER_SIZE;
						currState.m_currBlockAvailBytes -= COMPRESSION_HEADER_SIZE;
						currState.m_ucFileSize = OrigSize;
						currState.m_ucFilePosStart = 0;
						currState.m_ucFilePosEnd = 0;
						currState.m_ucBlockOffset = 0;
					}
				}
			}
			else
			{
				currState.m_lastError = Open(static_cast<EStdFileAccess>(WriteAccess + (access == CreateAccess)), request.m_filename,
					currState.m_fileSize, currState.m_lastWriteTime, currState.m_fileAttributes, currState.m_pAsyncFileData);
				currState.SetReadParams(0, 0, 0);
				if (currState.m_lastError)
					currState.m_isDangling = true;
				currState.FrontSerializeBufferId() = -1;
				currState.BackSerializeBufferId() = -1;
			}
			currState.m_ready = true;
			break;
		}
	case AsyncFileSeek:
		{
			EStdFileSeekMode mode = static_cast<EStdFileSeekMode>(request.m_opVariable1);
			unsigned int seekOffset = request.m_opVariable2;
			seekOffset = seekOffset >= 0 ? seekOffset : 0;
			seekOffset = seekOffset > currState.m_fileSize ? currState.m_fileSize : seekOffset;
			switch (mode)
			{
			case SeekPosStart:
				SeekStart(seekOffset);
				break;
			case SeekPosCurr:
				SeekCur(seekOffset);
				break;
			case SeekPosEnd:
				SeekEnd(seekOffset);
				break;
			}
			break;
		}
	case AsyncFileRead:
	case AsyncFileWrite:
		{
			unsigned char* pBuffer = static_cast<unsigned char*>(request.m_opBuffer);
			unsigned int NumBytes = request.m_opVariable1;
			if (operation == AsyncFileWrite)
			{






































				ASSERTMSG(NumBytes>=0, "Invalid number of bytes to write!");
				currState.m_lastError = SerializeWrite(currState, NumBytes, pBuffer);
			}
			else
			{
				ASSERTMSG(NumBytes>=0, "Invalid number of bytes to read!");
				if (currState.m_bResetForCompressedFile)
				{
					currState.m_bResetForCompressedFile = false;
					if (IsCompressedFile(reinterpret_cast<char*>(currState.FrontSerializeBuffer() + currState.m_currBlockOffset)))
					{
						int OrigSize;
						ECompressionMethod CompType;
						ParseCompressionHeader(currState.FrontSerializeBuffer() + currState.m_currBlockOffset, OrigSize, CompType);
						currState.m_CompressionType = CompType;
						currState.m_currBlockOffset += COMPRESSION_HEADER_SIZE;
						currState.m_ucFileSize = OrigSize;
						currState.m_ucFilePosStart = 0;
						currState.m_ucFilePosEnd = 0;
						currState.m_ucBlockOffset = 0;
						currState.m_ucBufferOffset = 0;
					}
				}

				if (currState.m_CompressionType == COMP_NONE)
					currState.m_lastError = SerializeRead(currState, NumBytes, pBuffer);
				else
				{
					currState.m_ucBufferOffset = 0;
					currState.m_lastError = SerializeCompressedRead(currState, NumBytes, pBuffer);
				}
			}
			break;
		}
	case AsyncFileClose:
		currState.m_lastError = Close(currState.m_pAsyncFileData);
		SlayerFileSystem().m_platformDataFactory.RegisterForDestroy(currState.m_pAsyncFileData, PLATFORM_FILE);
		m_bufferPool.ReleaseBlock(currState.FrontSerializeBufferId());
		m_bufferPool.ReleaseBlock(currState.BackSerializeBufferId());
		currState.m_ready = true;
		break;
	case AsyncFileSetAttributes:
		{
			unsigned int AttributeFlags = request.m_opVariable1;



















			ASSERTMSG(AttributeFlags > 0, "Invalid file attributes!");
			SetAttributes(request.m_filename, AttributeFlags, currState.m_pAsyncFileData);
			currState.m_ready = true;
			break;
		}
	case AsyncFileRename:
		{
			const char* pNewName = static_cast<const char*>(request.m_opBuffer);
			Rename(request.m_filename, pNewName, currState.m_pAsyncFileData);
			currState.m_ready = true;
			break;
		}
	case AsyncFileCopy:
		{
			const char* pNewName = static_cast<const char*>(request.m_opBuffer);
			bool overwrite = request.m_opVariable1 != 0;
			Copy(request.m_filename, pNewName, overwrite, currState.m_pAsyncFileData);
			currState.m_ready = true;
			break;
		}
	case AsyncFileDelete:
		Delete(request.m_filename, currState.m_pAsyncFileData);
		currState.m_ready = true;
		break;
	}

























































}




// Adds time to the age of the request at the front of the queue. Nothing reads that age, and it grows too fast,
// because the time of the last call is never stored.
void TFileDiscAccess::UpdateLifetimes() // FUNCTION: SHH 0x100adf90
{



	static float LastTimeStamp;
	TFileRequest* pRequest;
	float fCurrentTime = TTimerManager::GetTimeStampInSec();
	float timeElapsed = fCurrentTime - LastTimeStamp;

	pRequest = &m_sortedRequestTable[0];
	for (; pRequest; pRequest = pRequest->m_pNext)
		pRequest->m_lifespan += timeElapsed;


}




// Moves the current file to a position counted from its start, but not beyond its end. A file opened for
// writing is not moved, because its size and position count as 0.
void TFileDiscAccess::SeekStart(unsigned int offset) // FUNCTION: SHH 0x100ae010
{
	TFileState& fileState = GetCurrentRequestFileState();
	unsigned int newOffset;
	if (offset > fileState.m_fileSize)
		newOffset = fileState.m_fileSize;
	else
		newOffset = offset;
	SeekCur(newOffset - fileState.VirtualOffset());








}
void TFileDiscAccess::SeekCur(int offset) // FUNCTION: SHH 0x100ae070
{
	TFileState& fileState = GetCurrentRequestFileState();
	if (!offset)
	{
		fileState.m_ready = true;
		return;
	}
	if (fileState.m_Access == ReadAccess)
	{
		if (offset > 0)
		{
			fileState.m_currBlockOffset += offset;
			if (fileState.m_currBlockOffset + fileState.m_currBlockStart > fileState.m_fileSize)
				fileState.m_currBlockOffset = fileState.m_fileSize - fileState.m_currBlockStart;
			if (fileState.m_currBlockOffset >= fileState.m_blockSize)
				fileState.m_currBlockAvailBytes = 0;
			else if (fileState.m_dataPreloaded)
				fileState.m_currBlockAvailBytes -= offset;
			fileState.m_SeekDirection = SeekDirectionForward;
		}
		else
		{
			int pos = fileState.VirtualOffset() + offset;
			if (pos < 0)
				pos = 0;
			fileState.m_currBlockOffset = pos;
			fileState.m_SeekDirection = SeekDirectionBackward;
			fileState.m_currBlockAvailBytes = 0;
			fileState.m_bPreloadStarted = false;
			fileState.m_dataPreloaded = false;
		}
		LoadBlock();
	}
	else
		SetFilePointerSync(fileState.m_pAsyncFileData, offset);
	fileState.m_ready = true;
}
void TFileDiscAccess::SeekEnd(unsigned int offset) // FUNCTION: SHH 0x100ae1e0
{
	TFileState& fileState = GetCurrentRequestFileState();
	unsigned int newOffset;
	if (offset > fileState.m_fileSize)
		newOffset = 0;
	else
		newOffset = fileState.m_fileSize - offset;
	SeekCur(newOffset - fileState.VirtualOffset());
}
void TFileDiscAccess::ForwardBlocks(TFileState& fileState) // FUNCTION: SHH 0x100ae240
{
	int blocksToForward = 0;
	if (fileState.m_dataPreloaded)
	{
		while (fileState.m_currBlockOffset - fileState.m_blockSize >= fileState.m_blockSize)
		{
			++blocksToForward;
			fileState.m_currBlockOffset -= fileState.m_blockSize;
			fileState.m_currBlockStart += fileState.m_blockSize;
		}
	}
	else
	{
		blocksToForward = fileState.m_currBlockOffset / fileState.m_blockSize;
		fileState.m_currBlockOffset -= blocksToForward * fileState.m_blockSize;
		fileState.m_currBlockStart += blocksToForward * fileState.m_blockSize;
	}
	if (blocksToForward)
		fileState.m_fileOffset += blocksToForward * fileState.m_blockSize;
}
void TFileDiscAccess::RewindBlocks(TFileState& fileState) // FUNCTION: SHH 0x100ae340
{
	if (fileState.m_currBlockStart > fileState.m_currBlockOffset)
	{
		int blocksToRewind = 0;
		while (fileState.m_currBlockStart > fileState.m_currBlockOffset)
		{
			++blocksToRewind;
			fileState.m_currBlockStart -= fileState.m_blockSize;
		}
		if (blocksToRewind)
		{
			int currBlock = fileState.m_fileOffset / fileState.m_blockSize;
			ASSERTMSG(currBlock>=blocksToRewind, "Invalid number of blocks to rewind!");
			fileState.m_fileOffset = (currBlock - blocksToRewind) * fileState.m_blockSize;
		}
	}
	else
	{
		fileState.m_fileOffset = fileState.m_currBlockStart;
	}
	fileState.m_currBlockOffset -= fileState.m_currBlockStart;



}

// Loads the block with the current read position into the front buffer and waits until it is there. Returns 0,
// FILE_BLOCK_EOF at the end of the file, or a read error. It can also read the next block ahead, but the flag
// for that, m_bDoubleBufferReads, is never set.
int TFileDiscAccess::LoadBlock() // FUNCTION: SHH 0x100ae4a0
{
	TFileState& currState = GetCurrentRequestFileState();
	if (currState.VirtualOffset() == currState.m_fileSize)
		return FILE_BLOCK_EOF;

	if (currState.m_SeekDirection != SeekDirectionNone)
	{
		if (currState.m_SeekDirection == SeekDirectionForward)
		{
			if (currState.m_currBlockOffset < currState.m_blockSize)
				return 0;
			else
				ForwardBlocks(currState);
		}
		else if (currState.m_SeekDirection == SeekDirectionBackward)
			RewindBlocks(currState);
		else
		{













			ASSERTMSG(0, "Invalid seek direction!");
		}

		currState.m_SeekDirection = SeekDirectionNone;
	}

	if (currState.m_dataPreloaded)
	{
		currState.m_currBlockOffset -= currState.m_blockSize;
		ASSERTMSG(currState.m_currBlockOffset>=0, "Invalid block offset!");
		currState.m_currBlockStart += currState.m_blockSize;
	}

	unsigned int readBytes = currState.m_blockSize;
	if (currState.m_currBlockStart + readBytes > currState.m_fileSize)
		readBytes = currState.m_fileSize - currState.m_currBlockStart;

	bool needSyncRead = true;
	if (currState.m_bPreloadStarted)
	{
		while (currState.m_pAsyncFileData->m_isBusy)
			Threading_Sleep(0.03f, true);
		currState.m_bPreloadStarted = false;
		if (currState.m_fileOffset == currState.m_nextBlockFileOffset && currState.m_availableNext >= readBytes)
		{
			currState.SwapBuffers();
			currState.m_fileOffset += currState.m_availableNext;
			needSyncRead = false;
		}
	}

	int error;
	if (needSyncRead)
	{
		int numBytesToReadAsync = readBytes + DISC_SECTOR_SIZE - 1;
		numBytesToReadAsync &= ~(DISC_SECTOR_SIZE - 1);
		error = ReadAsync(currState.m_pAsyncFileData, currState.m_fileOffset, numBytesToReadAsync, currState.FrontSerializeBuffer());
		if (error)
			return error;

		TAsyncFileData* pFileData = currState.m_pAsyncFileData;
		while (pFileData->m_pBuffer)
			Threading_Sleep(0.03f, true);
		currState.m_fileOffset += readBytes;
	}

	currState.m_bPreloadStarted = false;
	if (currState.m_bDoubleBufferReads)
	{
		currState.m_availableNext = currState.m_blockSize;
		if (currState.m_fileOffset + currState.m_availableNext > currState.m_fileSize)
			currState.m_availableNext = currState.m_fileSize - currState.m_fileOffset;
		if (currState.m_availableNext > 0)
		{
			int BytesToReadAsync = currState.m_availableNext + DISC_SECTOR_SIZE - 1;
			BytesToReadAsync &= ~(DISC_SECTOR_SIZE - 1);
			error = ReadAsync(currState.m_pAsyncFileData, currState.m_fileOffset, BytesToReadAsync, currState.BackSerializeBuffer());
			if (error)
				return error;
			currState.m_nextBlockFileOffset = currState.m_fileOffset;
			currState.m_bPreloadStarted = true;
		}
	}

	currState.m_currBlockAvailBytes = readBytes - currState.m_currBlockOffset;
	currState.m_dataPreloaded = true;
	return 0;















































}



// Reads or writes at the current position of the current file, depending on how it was opened; compressed files
// are unpacked. Returns 0 or an error code.
int TFileDiscAccess::Serialize(unsigned int numBytes, unsigned char* pBuffer) // FUNCTION: SHH 0x100ae900
{
	TFileState& fileState = GetCurrentRequestFileState();
	if (!pBuffer)
	{
		if (numBytes == 0)
			return 0;



		ASSERTMSG(pBuffer!=NULL, "Invalid destination buffer in TFileDiscAccess::Serialize()");
	}

	if (fileState.m_Access == ReadAccess)
	{
		if (fileState.m_CompressionType == 0)
			return SerializeRead(fileState, numBytes, pBuffer);
		else
			return SerializeCompressedRead(fileState, numBytes, pBuffer);
	}
	else
		return SerializeWrite(fileState, numBytes, pBuffer);









}


// Copies the next bytes of a file to pBuffer and loads further blocks as needed. Returns 0 or an error code. A
// read that ends exactly at the end of the file can return FILE_BLOCK_EOF although all bytes were copied; a
// read past the end can copy stale bytes and still return 0.
int TFileDiscAccess::SerializeRead(TFileState& fileState, unsigned int bytesToRead, unsigned char* pBuffer) // FUNCTION: SHH 0x100aea20
{
	if (bytesToRead <= fileState.m_currBlockAvailBytes)
	{
		memcpy(pBuffer, fileState.FrontSerializeBuffer() + fileState.m_currBlockOffset, bytesToRead);
		fileState.m_currBlockOffset += bytesToRead;
		fileState.m_currBlockAvailBytes -= bytesToRead;
		return 0;
	}

	int error;
	if (fileState.m_currBlockOffset >= fileState.m_blockSize)
	{
		error = LoadBlock();
		if (error)
			return error;
	}
	if (!fileState.m_dataPreloaded)
	{
		error = LoadBlock();
		if (error)
			return error;
	}

	unsigned char* pWrite = pBuffer;
	unsigned int bytes = bytesToRead;
	if (bytes > fileState.m_fileSize)
		bytes = fileState.m_fileSize;

	unsigned int nWrites = 0; // The original tracks the number of copied blocks.
	while (bytes)
	{
		if (fileState.VirtualOffset() == fileState.m_fileSize)
			return FILE_END_OF_DATA;

		unsigned int readBytes = bytes;
		if (fileState.m_currBlockOffset + bytes > fileState.m_blockSize)
			readBytes = fileState.m_blockSize - fileState.m_currBlockOffset;

		memcpy(pWrite, fileState.FrontSerializeBuffer() + fileState.m_currBlockOffset, readBytes);
		fileState.m_currBlockAvailBytes -= readBytes;
		bytes -= readBytes;
		pWrite += readBytes;
		fileState.m_currBlockOffset += readBytes;
		++nWrites;

		if (fileState.m_currBlockOffset == fileState.m_blockSize)
		{
			error = LoadBlock();
			if (error)
				return error;
		}
	}



























	return 0;
}







// Reads from a compressed file and unpacks it block by block; without a pBuffer the bytes are only skipped. The
// unpacked block is kept in one buffer that all files share. Returns 0, or FILE_COMPRESSED_EOF at the end.
int TFileDiscAccess::SerializeCompressedRead(TFileState& fileState, unsigned int bytesToRead, unsigned char* pBuffer) // FUNCTION: SHH 0x100aec10
{
	ASSERTMSG(bytesToRead <= fileState.m_ucFileSize, "Tried to read past the end of the file!");
	while (bytesToRead)
	{
		if (fileState.m_ucFilePosStart < fileState.m_ucFilePosEnd)
		{
			unsigned int copySize;
			if (fileState.m_ucFilePosStart + bytesToRead <= fileState.m_ucFilePosEnd)
				copySize = bytesToRead <= COMPRESSION_BLOCK_SIZE ? bytesToRead : COMPRESSION_BLOCK_SIZE;
			else
				copySize = fileState.m_ucFilePosEnd - fileState.m_ucFilePosStart;

			if (pBuffer)
				memcpy(pBuffer + fileState.m_ucBufferOffset, g_UncompressedBlock + fileState.m_ucBlockOffset, copySize);
			bytesToRead -= copySize;
			fileState.m_ucBufferOffset += copySize;
			fileState.m_ucBlockOffset += copySize;
			fileState.m_ucFilePosStart += copySize;
		}
		else
		{



















			ASSERTMSG(fileState.m_ucFilePosStart != fileState.m_ucFileSize, "Trying to read past end of file!");
			if (fileState.m_ucFilePosStart == fileState.m_ucFileSize)
				return FILE_COMPRESSED_EOF;

			unsigned char BlockHeader[4];
			SerializeRead(fileState, sizeof(BlockHeader), BlockHeader);
			int CompressedBlockSize = GetCompressedBlockSize(BlockHeader);




			ASSERT(CompressedBlockSize <= MagicNumberCompressedBlockSize);
			ASSERT(CompressedBlockSize > 0);

			SerializeRead(fileState, CompressedBlockSize, g_CompressedBlock);
			int UncompressedBlockSize;
			DecompressBlock(fileState.m_CompressionType, CompressedBlockSize, g_CompressedBlock, &UncompressedBlockSize, g_UncompressedBlock);


			ASSERT(UncompressedBlockSize <= COMPRESSION_BLOCK_SIZE);

			fileState.m_ucFilePosEnd += UncompressedBlockSize;
			fileState.m_ucBlockOffset = 0;
		}
	}
	return 0;


























}



// Starts writing to the current file in the background and returns at once, so pBuffer must stay valid until
// the write is done. Uses the file of the current request and ignores the fileState argument.
int TFileDiscAccess::SerializeWrite(TFileState& fileState, unsigned int bytesToWrite, unsigned char* pBuffer) // FUNCTION: SHH 0x100aef50
{
	TFileState& currentFileState = GetCurrentRequestFileState();
	return WriteAsync(currentFileState.m_pAsyncFileData, bytesToWrite, pBuffer);

}
