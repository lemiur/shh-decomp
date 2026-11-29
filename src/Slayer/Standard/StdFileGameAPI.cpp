// StdFileGameAPI.cpp -- game-facing file operations.
#include "StdFile.h"
#include "StdFileDiscAccess.h"
#include "StdFileSystem.h"
#include "../StdOS/PC/StdFilePC.h"
#include "StdDynArray.hpp"
#include "StdMalloc.h"
#include "../StdOS/StdThreading.h"

namespace StdFile
{
	struct StdFileAsyncCallbackResults
	{
		volatile int ErrorCode; // volatile: X360 PDB records the asynchronous completion fields as volatile.
		volatile float TimeSpent; // volatile: X360 PDB
		volatile bool bOperationComplete; // volatile: X360 PDB
	};

	void AsyncCallback(StdFileCallbackResults& Result, void* pReturnData);
	bool IsACompressedFile(TStdFileHandle* pWorkHandle);
}
#include "../StdOS/PC/StdThreading_PCXbox.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include <stdio.h>
#include <winerror.h>
// GLOBAL: SHH 0x11a4dd3b
static bool g_fileSystemInitialized;
// GLOBAL: SHH 0x11a4dd3c
static TThread* g_pDiscManagementThread;

namespace StdFile
{
	static bool InitCompressedFile(TStdFileHandle*, unsigned char*, int, int, ECompressionMethod);
	static bool OpenForRead(TStdFileHandle*, EStdFileAccess, bool);
	bool OpenCompressed(TStdFileHandle* pFileHandle);
	void CloseCompressed(TStdFileHandle* pFileHandle);
	void SerializeCompressed(TStdFileHandle* pWorkHandle, int buffSize, void* pBuff);
}
enum { COMPRESSION_BLOCK_SIZE = 65536, MAX_COMPRESSED_WRITE_SIZE = 16 * 1024 * 1024 };
// Initial callback result while the request is queued.
enum { ASYNC_FILE_RESULT_PENDING = 10106 };

// GLOBAL: SHH 0x11a3ccf8
static unsigned char g_CompressedBlock[COMPRESSION_BLOCK_SIZE + COMPRESSION_BLOCK_SIZE / 16 + 64 + 3];
void StdFile::AsyncCallback(StdFileCallbackResults& Result, void* pReturnData) // FUNCTION: SHH 0x100af7e0
{




	StdFileAsyncCallbackResults* pResult = static_cast<StdFileAsyncCallbackResults*>(pReturnData);
	pResult->ErrorCode = Result.ErrorCode;
	pResult->TimeSpent = Result.TimeSpent;
	pResult->bOperationComplete = true;
}

void StdFile::Init(const char* pRoot) // FUNCTION: SHH 0x100af810
{
	if (!g_fileSystemInitialized)
	{
		g_fileSystemInitialized = true;

		SlayerFileSystem().Init();

		SetRoot(pRoot);

		FileSystemDiscAccessInit();



		if (!g_pDiscManagementThread)
		{






			g_pDiscManagementThread = new TThread(FileSystemDiscAccess().GetThreadProc(), FileSystemDiscAccess().GetThreadClass(), "AsyncDiscAccessThread", TThread::PRIORITY_NORMAL, TThread::CREATE_THREAD_SUSPENDED, 16 * 1024, 0);
			g_pDiscManagementThread->AssignThreadToCPU(CPU_Main);
			g_pDiscManagementThread->ChangePriority(TThread::PRIORITY_HIGH);
			g_pDiscManagementThread->Resume();
		}

	}

	SetRoot(pRoot);
}

void StdFile::ShutdownAsyncDiscAccessThread() // FUNCTION: SHH 0x100af920
{
	TDiscAccessThread::Shutdown();
}

void StdFile::ShutDown() // FUNCTION: SHH 0x100af930
{
	ASSERTMSG(g_fileSystemInitialized, "Attempting to shut down before initializing!");
	if (g_pDiscManagementThread)
	{
		delete g_pDiscManagementThread;
		g_pDiscManagementThread = 0;
	}
	g_fileSystemInitialized = false;
	FileSystemDiscAccessShutdown();
	SlayerFileSystem().Destroy();
}









void StdFile::SetRoot(const char* pRoot) // FUNCTION: SHH 0x100afa40
{

	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	unsigned int len = StrLen(pRoot);
	if (!len)
	{
		SlayerFileSystem().SetRoot(StdOSFile::GetHostRoot());
		return;
	}
	char correctRoot[MAX_ROOT_LENGTH];
	StdOSFile::ConvertPathSeparators(pRoot, correctRoot, len);
	char* pRootChar = correctRoot;
	for (int i = 0; *pRootChar; ++i, ++pRootChar)
	{
		if (*pRootChar >= 'A' && *pRootChar <= 'Z')
			*pRootChar += 'a' - 'A';
	}
	SlayerFileSystem().SetRoot(correctRoot);
}
















int StdFile::SetPackMode(const TStdFileHandle* fileHandle, bool bEnable) // FUNCTION: SHH 0x100afba0
{
	if (!fileHandle)
	{

		ASSERTMSG(fileHandle != NULL, "Can not set a file to pack mode until you have successfully opened the file.");
		return -1;
	}
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	pWorkHandle->m_bIsPakFile = bEnable;
	return 0;
}







int StdFile::SetFileCompressionType(const TStdFileHandle* fileHandle, ECompressionMethod Type) // FUNCTION: SHH 0x100afd20
{
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		if (pWorkHandle->m_pSyncHandle)
		{
			if (Type == COMP_NONE)
			{
				if (pWorkHandle->m_uncompressedBlock)
				{
					SlayerFileSystem().m_fileHandleMgr.FreeUncompressedBlock(pWorkHandle->m_uncompressedBlock);
					pWorkHandle->m_uncompressedBlock = 0;
				}
				TStdFileHandle* pHandle = const_cast<TStdFileHandle*>(fileHandle);
				pHandle->unk153 = false;
				pHandle->m_CompressionType = COMP_NONE;
				return 0;
			}
			else if (pWorkHandle->m_CompressionType != Type)
			{
				OpenCompressed(pWorkHandle);
				return 0;
			}
		}
		else
		{



















			ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Length()!");
			int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
			if (stateIdx == -1)
				return -1;
			TFileState& state = SlayerFileSystem().m_stateTable[stateIdx];
			pWorkHandle->m_CompressionType = Type;
			if (Type == COMP_NONE)
			{
				pWorkHandle->unk153 = false;
				if (pWorkHandle->m_bIsPakFile)
				{
					state.m_bResetForCompressedFile = false;
					state.m_CompressionType = COMP_NONE;
				}
			}
			else
			{
				pWorkHandle->unk153 = true;
				if (pWorkHandle->m_bIsPakFile)
					state.m_bResetForCompressedFile = true;
			}
			return 0;
		}
	}
	return -1;
}

bool StdFile::IsACompressedFile(TStdFileHandle* pWorkHandle) // FUNCTION: SHH 0x100aff10
{
	char header[4];
	StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, sizeof(header), header);
	StdOSFile::Seek(pWorkHandle->m_pSyncHandle, SeekPosCurr, -static_cast<int>(sizeof(header)));

	return IsCompressedFile(header);
}

bool StdFile::InitCompressedFile(TStdFileHandle* pFileHandle, unsigned char* pData, int Size, int NumBlocks, ECompressionMethod CompressionType) // FUNCTION: SHH 0x100b0010 static StdFile::InitCompressedFile
{
	if (!pData)
	{

















		ASSERTMSG(CompressionType != COMP_NONE, "Switching from compressed file to non-compressed file is not currently supported.");
		if (!pData)
			pData = new unsigned char[MAX_COMPRESSED_WRITE_SIZE];
		if (!pData)
			return false;
	}
	pFileHandle->unk153 = true;
	pFileHandle->m_pCompressedData = pData;
	pFileHandle->m_memoryFileReadLength = Size;
	pFileHandle->m_memoryFileReadPos = 0;
	pFileHandle->m_uncompressedFileReadPos = 0;
	pFileHandle->m_numCompressedBlocks = NumBlocks;
	pFileHandle->m_compressedBlockNum = 0;
	pFileHandle->m_uncompressedBlockOffset = 0;
	pFileHandle->m_CompressionType = CompressionType;
	return true;
}

bool StdFile::OpenCompressed(TStdFileHandle* pFileHandle) // FUNCTION: SHH 0x100aff50
{
	if (pFileHandle->m_syncReadMode)
	{
		unsigned char Header[8];
		StdOSFile::ReadSync(pFileHandle->m_pSyncHandle, sizeof(Header), Header);

		int Size;
		ECompressionMethod CompressionType;
		ParseCompressionHeader(Header, Size, CompressionType);

		int NumBlocks = Size / COMPRESSION_BLOCK_SIZE;
		if (NumBlocks * static_cast<unsigned int>(COMPRESSION_BLOCK_SIZE) < static_cast<unsigned int>(Size))
			++NumBlocks;

		pFileHandle->m_uncompressedBlock = SlayerFileSystem().m_fileHandleMgr.AllocUncompressedBlock();
		return InitCompressedFile(pFileHandle, pFileHandle->m_uncompressedBlock, Size, NumBlocks, CompressionType);
	}
	return InitCompressedFile(pFileHandle, 0, MAX_COMPRESSED_WRITE_SIZE, 0, COMP_LZO);
}



void StdFile::SerializeCompressed(TStdFileHandle* pWorkHandle, int buffSize, void* pBuff) // STUB: SHH 0x100b0150 // The compressed-block loop and final write still have different branch and temporary layouts.
{
	if (pWorkHandle->m_pSyncHandle)
	{
		if (pWorkHandle->m_syncReadMode)
		{
			int filePos = pWorkHandle->m_memoryFileReadPos;
			int fileSize = pWorkHandle->m_memoryFileReadLength;
			if (filePos >= fileSize)
			{

















				ASSERT(0);
				return;
			}
			if (filePos + buffSize > fileSize)
				buffSize = fileSize - filePos;
			unsigned char* pFileBuffer = pWorkHandle->m_pCompressedData;
			int bytesWritten = 0;
			while (buffSize)
			{
				if (filePos < pWorkHandle->m_uncompressedFileReadPos)
				{
					int bytesToCopy;
					if (filePos + buffSize > pWorkHandle->m_uncompressedFileReadPos)
						bytesToCopy = pWorkHandle->m_uncompressedFileReadPos - filePos;
					else
						bytesToCopy = buffSize < COMPRESSION_BLOCK_SIZE ? buffSize : COMPRESSION_BLOCK_SIZE;
					if (pBuff)
					{
						unsigned char* pSrc = pFileBuffer + pWorkHandle->m_uncompressedBlockOffset;
						MemCpy(static_cast<unsigned char*>(pBuff) + bytesWritten, pSrc, bytesToCopy);
					}
					buffSize -= bytesToCopy;
					bytesWritten += bytesToCopy;
					pWorkHandle->m_memoryFileReadPos += bytesToCopy;
					filePos = pWorkHandle->m_memoryFileReadPos;
					pWorkHandle->m_uncompressedBlockOffset += bytesToCopy;
				}
				else
				{



















					ASSERTMSG(pWorkHandle->m_compressedBlockNum < pWorkHandle->m_numCompressedBlocks, "Reading past compressed data size!");
					int CurrentBlockSize = 0;
					unsigned char bs[4];
					StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, sizeof(bs), bs);
					for (int i = 0; i < sizeof(bs); ++i)
						CurrentBlockSize = (CurrentBlockSize << 8) + bs[i];






					ASSERTMSG(CurrentBlockSize <= sizeof(g_CompressedBlock), "Compressed file contains chunk that is bigger than the allocated buffer!");
					ASSERTMSG(CurrentBlockSize != 0, "Compressed file contains chunk of size 0! (You might be trying to read past the end of the file.)");
					StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, CurrentBlockSize, g_CompressedBlock);
					int procSize = 0;
					DecompressBlock(pWorkHandle->m_CompressionType, CurrentBlockSize, g_CompressedBlock, &procSize, pWorkHandle->m_pCompressedData);
					pWorkHandle->m_uncompressedFileReadPos += procSize;


					ASSERTMSG(procSize <= COMPRESSION_BLOCK_SIZE, "Compressed file contains chunk which decompresses to a size greater than the allocated buffer!");
					++pWorkHandle->m_compressedBlockNum;
					pWorkHandle->m_uncompressedBlockOffset = 0;
				}
			}
			return;
		}
		else if (pWorkHandle->m_syncWriteMode)
		{
			int filePos = pWorkHandle->m_memoryFileReadPos;
			int fileSize = pWorkHandle->m_memoryFileReadLength;
			unsigned char* pFileBuffer = pWorkHandle->m_pCompressedData;
			if (filePos + buffSize >= fileSize)
			{
				const int growSize = 1024 * 1024;
				int newSize = ((filePos + buffSize) / growSize + 1) * 1024 * 1024;
				pFileBuffer = static_cast<unsigned char*>(StdRealloc(pFileBuffer, newSize));
				pWorkHandle->m_memoryFileReadLength = newSize;
				pWorkHandle->m_pCompressedData = pFileBuffer;
			}
			unsigned char* pDst = pFileBuffer + filePos;
			MemCpy(pDst, pBuff, buffSize);
		}
		pWorkHandle->m_memoryFileReadPos += buffSize;
	}
	else
	{
		if (pWorkHandle->m_syncReadMode)
			AsyncRead(pWorkHandle, buffSize, pBuff, 0, 0, 0);
		else if (pWorkHandle->m_syncWriteMode)
		{
















			ASSERTMSG(0, "Unable to write compressed file asynchronously.");
		}
	}
}

void StdFile::CloseCompressed(TStdFileHandle* pFileHandle) // STUB: SHH 0x100b06d0 // The buffer pointer and compressed and uncompressed sizes occupy different stack slots.
{
	if (pFileHandle->m_syncWriteMode)
	{
		void* pOut;
		unsigned int UncompressedSize = pFileHandle->m_memoryFileReadPos;
		int CompressedSize;
		CompressData(pFileHandle->m_CompressionType, UncompressedSize, pFileHandle->m_pCompressedData, &CompressedSize, &pOut);

		float ratio = static_cast<float>(CompressedSize) / UncompressedSize;
		if (ratio > 0.9f)
		{
			printf("Compression ratio only %2d%%... saving uncompressed version.\n", static_cast<int>(1.0 - ratio * 100.0 + 0.5));
			StdOSFile::WriteSync(pFileHandle->m_pSyncHandle, UncompressedSize, pFileHandle->m_pCompressedData);
		}
		else
			StdOSFile::WriteSync(pFileHandle->m_pSyncHandle, CompressedSize, pOut);

		StdOSFile::Unlock(pFileHandle->m_pSyncHandle);
		StdOSFile::Close(pFileHandle->m_pSyncHandle);
		delete pOut;
	}

	if (pFileHandle->m_syncReadMode)
		StdOSFile::Close(pFileHandle->m_pSyncHandle);
	else
		delete pFileHandle->m_pCompressedData;

	pFileHandle->m_pCompressedData = 0;
	pFileHandle->m_pSyncHandle = 0;
}







bool StdFile::OpenForRead(TStdFileHandle* pWorkHandle, EStdFileAccess fileAccess, bool bHdd) // FUNCTION: SHH 0x100b09d0 static StdFile::OpenForRead
{
	pWorkHandle->m_pSyncHandle = StdOSFile::Open(fileAccess, pWorkHandle->m_syncFullPath, bHdd);
	if (pWorkHandle->m_pSyncHandle)
	{
		pWorkHandle->m_syncReadMode = true;
		// A failed compressed open leaves the raw file available.
		if (IsACompressedFile(pWorkHandle) && OpenCompressed(pWorkHandle))
			return true;
		return true;
	}
	return false;
}








const TStdFileHandle* StdFile::Open(EStdFileAccess FileAccess, const char* pRelativePath, bool bHdd) // FUNCTION: SHH 0x100b0830
{
	if (!g_fileSystemInitialized)
	{
		char buffer[MAX_FILENAME_LENGTH];
		StdOSFile::GetCurrentWorkingDirectory(buffer, sizeof(buffer));
		Init(buffer);
	}
	if (pRelativePath && *pRelativePath)
	{
		SlayerFileSystem().m_platformDataFactory.Clean();
		const TStdFileHandle* fileHandle = SlayerFileSystem().m_fileHandleMgr.RequestHandle();
		if (fileHandle)
		{
			TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
			bool bOpened = false;
			SlayerFileSystem().ConstructFullFilename(pWorkHandle->m_syncFullPath, pRelativePath, bHdd);
			if (FileAccess == ReadAccess)
				bOpened = OpenForRead(pWorkHandle, FileAccess, bHdd);
			else
			{
				pWorkHandle->m_pSyncHandle = StdOSFile::Open(FileAccess, pWorkHandle->m_syncFullPath, bHdd);
				if (pWorkHandle->m_pSyncHandle)
				{
					bOpened = true;
					pWorkHandle->m_syncWriteMode = true;
					if (!StdOSFile::Lock(pWorkHandle->m_pSyncHandle))
					{
						StdOSFile::Close(pWorkHandle->m_pSyncHandle);
						pWorkHandle->m_pSyncHandle = 0;
						bOpened = false;
						pWorkHandle->m_syncWriteMode = false;
					}
				}
			}
			if (!bOpened)
			{
				SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
				return 0;
			}
		}
		return fileHandle;
	}
	return 0;
}


















int StdFile::Seek(const TStdFileHandle* fileHandle, EStdFileSeekMode SeekPos, int offset) // STUB: SHH 0x100b0a40 // The memory-file bounds and synchronous and queued seek branches differ.
{















	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		if (pWorkHandle->unk153)
		{
			switch (SeekPos)
			{
			case SeekPosStart:
				if (offset > pWorkHandle->m_memoryFileReadPos)
					SerializeCompressed(pWorkHandle, offset - pWorkHandle->m_memoryFileReadPos, 0);
				break;
			case SeekPosCurr:
				if (offset > 0)
					SerializeCompressed(pWorkHandle, offset, 0);
				break;
			case SeekPosEnd:
				Abort("Can't rewind (Seek with SeekPosEnd) a compressed file.");
				break;
			default:
				Abort("Invalid seek mode.");
				break;
			}
		}
		else if (pWorkHandle->m_bIsMemoryFile)
		{
			switch (SeekPos)
			{
			case SeekPosStart:
				pWorkHandle->m_memoryFileReadPos = offset;
				break;
			case SeekPosCurr:
				pWorkHandle->m_memoryFileReadPos += offset;
				break;
			case SeekPosEnd:
				pWorkHandle->m_memoryFileReadPos = pWorkHandle->m_memoryFileReadLength + offset;
				break;
			default:
				Abort("Invalid seek mode.");
				break;
			}
			if (pWorkHandle->m_memoryFileReadPos < 0)
				pWorkHandle->m_memoryFileReadPos = 0;
			if (pWorkHandle->m_memoryFileReadPos > pWorkHandle->m_memoryFileReadLength)
				pWorkHandle->m_memoryFileReadPos = pWorkHandle->m_memoryFileReadLength;
		}
		else if (pWorkHandle->m_pSyncHandle)
		{
			return StdOSFile::Seek(pWorkHandle->m_pSyncHandle, SeekPos, offset);
		}
		else
		{






			ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Serialize()!");
			int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
			if (stateIdx == -1)
				return -1;
			TFileState& state = SlayerFileSystem().m_stateTable[stateIdx];



			ASSERTMSG(state.m_Access == ReadAccess, "Async seek when writing files is not yet implemented.");
			StdFileAsyncCallbackResults Result;
			Result.bOperationComplete = false;
			if (state.m_CompressionType == COMP_NONE)
				pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertSeek(pWorkHandle->m_fileReferenceId, SeekPos, offset, 0, AsyncCallback, &Result);
			else
			{







				ASSERTMSG(SeekPos == SeekPosCurr, "Seeking through a compressed file is only supported with SeekPosCurr mode");
				pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertRead(pWorkHandle->m_fileReferenceId, offset, 0, 0, AsyncCallback, &Result);
			}
			while (!Result.bOperationComplete)
				Threading_Sleep(0.03f, false);
		}
	}
	return 0;
}

int StdFile::Serialize(const TStdFileHandle* fileHandle, int buffSize, void* pBuff) // STUB: SHH 0x100b0f60 // Register allocation diverges at the synchronous read branch and through the file dispatch tail.
{















	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle && buffSize > 0)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		pWorkHandle->m_totalBytesSerialized += buffSize;
		if (pWorkHandle->unk153)
		{
			SerializeCompressed(pWorkHandle, buffSize, pBuff);
		}
		else if (pWorkHandle->m_bIsMemoryFile)
		{
			if (pWorkHandle->m_memoryFileReading)
			{
				int readSize = buffSize;
				if (readSize + pWorkHandle->m_memoryFileReadPos > pWorkHandle->m_memoryFileReadLength)
					readSize = pWorkHandle->m_memoryFileReadLength - pWorkHandle->m_memoryFileReadPos;
				MemCpy(pBuff, pWorkHandle->m_pMemoryFileReadSource + pWorkHandle->m_memoryFileReadPos, readSize);
				pWorkHandle->m_memoryFileReadPos += readSize;
			}
			else
			{
				int writeSize = buffSize;
				if (pWorkHandle->m_memoryFileReadPos + writeSize <= pWorkHandle->m_memoryFileReadLength)
				{
					MemCpy(&pWorkHandle->m_dMemoryFile[pWorkHandle->m_memoryFileReadPos], pBuff, writeSize);
					pWorkHandle->m_memoryFileReadPos += writeSize;
				}
				else
				{
					unsigned char* pSrc = static_cast<unsigned char*>(pBuff);
					for (int i = 0; i < writeSize; ++i)
					{
						if (pWorkHandle->m_memoryFileReadPos < pWorkHandle->m_memoryFileReadLength)
							pWorkHandle->m_dMemoryFile[pWorkHandle->m_memoryFileReadPos] = *pSrc;
						else
						{
							pWorkHandle->m_dMemoryFile.Add(*pSrc);
							++pWorkHandle->m_memoryFileReadLength;
						}
						++pSrc;
						++pWorkHandle->m_memoryFileReadPos;
					}
				}
			}
		}
		else
		{










			ASSERTMSG(pWorkHandle->m_syncReadMode || pWorkHandle->m_syncWriteMode, "Serializing file in unknown mode!");
			if (pWorkHandle->m_pSyncHandle)
			{
				if (pWorkHandle->m_syncReadMode)
					StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, buffSize, pBuff);
				else
					StdOSFile::WriteSync(pWorkHandle->m_pSyncHandle, buffSize, pBuff);
			}
			else
			{
				if (pWorkHandle->m_syncReadMode)
					AsyncRead(fileHandle, buffSize, pBuff, 0, 0, 0);
				else
					AsyncWrite(fileHandle, buffSize, pBuff, 0, 0, 0);
			}
		}
		return 0;
	}
	return -1;
}


void StdFile::Close(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b1300
{



















	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		if (pWorkHandle->unk153)
		{
			CloseCompressed(pWorkHandle);
			SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
		}
		else if (pWorkHandle->m_bIsMemoryFile)
		{
			Abort("Use MemoryFileClose() to close a MemoryFile");
		}
		else
		{
			if (pWorkHandle->m_syncWriteMode)
				StdOSFile::Unlock(pWorkHandle->m_pSyncHandle);
			StdOSFile::Close(pWorkHandle->m_pSyncHandle);
			SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
		}
	}
}









const TStdFileHandle* StdFile::AsyncOpen(EStdFileAccess AccessMode, const char* pRelativePath, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // FUNCTION: SHH 0x100b1480
{
	if (!g_fileSystemInitialized)
	{
		char buffer[MAX_FILENAME_LENGTH];
		StdOSFile::GetCurrentWorkingDirectory(buffer, sizeof(buffer));
		Init(buffer);
	}
	if (pRelativePath && *pRelativePath)
	{
		SlayerFileSystem().m_platformDataFactory.Clean();
		const TStdFileHandle* fileHandle = SlayerFileSystem().m_fileHandleMgr.RequestHandle();
		if (fileHandle)
		{
			TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
			switch (AccessMode)
			{
			case ReadAccess:
				pWorkHandle->m_syncReadMode = true;
				break;
			case WriteAccess:
			case CreateAccess:
				pWorkHandle->m_syncWriteMode = true;
				break;
			}
			pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertOpen(pRelativePath, AccessMode, static_cast<unsigned char>(priority), pWorkHandle->m_fileReferenceId, static_cast<TAsyncFileData*>(SlayerFileSystem().m_platformDataFactory.Create(PLATFORM_FILE)), callback, pCallbackData);
		}
		return fileHandle;
	}
	return 0;
}

















int StdFile::AsyncSeek(const TStdFileHandle* fileHandle, EStdFileSeekMode SeekPos, int offset, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // FUNCTION: SHH 0x100b15b0
{
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);

		ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Seek()!");
		pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertSeek(pWorkHandle->m_fileReferenceId, SeekPos, offset, static_cast<unsigned char>(priority), callback, pCallbackData);
	}
	return 0;
}









int StdFile::AsyncRead(const TStdFileHandle* fileHandle, unsigned int buffSize, void* pBuff, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // STUB: SHH 0x100b1700 // The invalid-reference path and callback-result lifetime produce different branches and exception cleanup.
{
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle && buffSize)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		pWorkHandle->m_totalBytesSerialized += buffSize;
		if (pWorkHandle->m_bIsMemoryFile)
		{
			Abort("Async reading of memory files not supported.");
		}
		else
		{
			if (fileHandle->m_fileReferenceId == -1)
			{
				Abort("Invalid file reference id passed to StdFile::Serialize!");
				return ERROR_READ_FAULT;
			}
			int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(pWorkHandle->m_fileReferenceId);
			if (stateIdx == -1)
				return -1;
			TFileState& state = SlayerFileSystem().m_stateTable[stateIdx];










			ASSERT(state.m_Access == ReadAccess);
			if (!callback)
			{
				StdFileAsyncCallbackResults results;
				results.bOperationComplete = false;
				results.ErrorCode = ASYNC_FILE_RESULT_PENDING;
				results.TimeSpent = 0.0f;
				pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertRead(pWorkHandle->m_fileReferenceId, buffSize, pBuff, static_cast<unsigned char>(priority), AsyncCallback, &results);
				while (!results.bOperationComplete)

					Threading_Sleep(0.03f, true);
			}
			else
			{
				pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertRead(pWorkHandle->m_fileReferenceId, buffSize, pBuff, static_cast<unsigned char>(priority), callback, pCallbackData);
			}
		}
		return 0;
	}
	return -1;
}

































int StdFile::AsyncWrite(const TStdFileHandle* fileHandle, int buffSize, void* pBuff, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // FUNCTION: SHH 0x100b19b0
{
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle && buffSize > 0)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		pWorkHandle->m_totalBytesSerialized += buffSize;
		if (pWorkHandle->unk153)
			Abort("Async writing of compressed files not yet supported.");
		else if (pWorkHandle->m_bIsMemoryFile)
			Abort("Async writing of memory files not yet supported.");
		else
		{







			ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Serialize()!");
			int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(pWorkHandle->m_fileReferenceId);
			if (stateIdx == -1)
				return -1;
			TFileState& state = SlayerFileSystem().m_stateTable[stateIdx];



			ASSERT(state.m_Access == WriteAccess || state.m_Access == CreateAccess);
			pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertWrite(pWorkHandle->m_fileReferenceId, buffSize, pBuff, static_cast<unsigned char>(priority), callback, pCallbackData);
		}
		return 0;
	}
	return -1;
}
















void StdFile::AsyncClose(const TStdFileHandle* fileHandle, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // STUB: SHH 0x100b1c70 // The invalid-reference branch and assert scope produce a different exception frame.
{
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);


		ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Close()!");
		int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(pWorkHandle->m_fileReferenceId);
		if (stateIdx != -1)
			SlayerFileSystem().m_requestTable.InsertClose(pWorkHandle->m_fileReferenceId, static_cast<unsigned char>(priority), callback, pCallbackData);
		SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
		SlayerFileSystem().m_platformDataFactory.Clean();
	}
}











bool StdFile::AsyncIsBusy(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b1e00
{
	if (!fileHandle)
		return false;
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->m_pSyncHandle || fileHandle->m_bIsMemoryFile)
		return false;


	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::IsBusy()!");
	if (GetError(fileHandle))
		return false;
	bool c = SlayerFileSystem().m_requestTable.EntryExists(fileHandle->m_requestId);
	bool b = FileSystemDiscAccess().HaveQueuedRequest(fileHandle->m_requestId);
	bool a = SlayerFileSystem().m_stateTable.IsBusy(fileHandle->m_fileReferenceId);
	return c || b || a;
}














const TStdFileHandle* StdFile::MemoryFileOpen(EStdFileAccess AccessMode, const unsigned char* pReadModeBuffer, unsigned int nReadLength) // FUNCTION: SHH 0x100b1fc0
{
	SlayerFileSystem().m_platformDataFactory.Clean();
	const TStdFileHandle* fileHandle = SlayerFileSystem().m_fileHandleMgr.RequestHandle();
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
		pWorkHandle->m_bIsMemoryFile = true;
		if (AccessMode == ReadAccess)
		{

			ASSERTMSG(pReadModeBuffer && nReadLength, TString(static_cast<const char*>("Read mode for memory images must provide a read buffer with a > 0 length")));
			pWorkHandle->m_memoryFileReading = true;
			pWorkHandle->m_pMemoryFileReadSource = pReadModeBuffer;
			pWorkHandle->m_memoryFileReadLength = nReadLength;
		}
		else if (AccessMode == WriteAccess)
		{
			pWorkHandle->m_memoryFileReadLength = nReadLength;
			pWorkHandle->m_dMemoryFile.SetLength(nReadLength, 0);
		}
		return pWorkHandle;
	}
	return 0;
}



void StdFile::MemoryFileGetData(const TStdFileHandle* fileHandle, unsigned char*& pDst, unsigned int& size) // FUNCTION: SHH 0x100b2140
{
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	ASSERTMSG(pWorkHandle->m_bIsMemoryFile, TString(static_cast<const char*>("This isn't a memory file!")));
	ASSERTMSG(!pWorkHandle->m_memoryFileReading, TString(static_cast<const char*>("You can only get memory for a writeable memory file")));
	pDst = new unsigned char[pWorkHandle->m_dMemoryFile.Length()];
	MemCpy(pDst, pWorkHandle->m_dMemoryFile.Begin(), pWorkHandle->m_dMemoryFile.Length());
	size = pWorkHandle->m_dMemoryFile.Length();
}

const unsigned char* StdFile::MemoryFileQueryData(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2340
{
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	ASSERTMSG(pWorkHandle->m_bIsMemoryFile, TString(static_cast<const char*>("This isn't a memory file!")));
	ASSERTMSG(!pWorkHandle->m_memoryFileReading, TString(static_cast<const char*>("You can only get memory for a writeable memory file")));
	return pWorkHandle->m_dMemoryFile.Begin();
}

void StdFile::MemoryFileClose(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b24e0
{
	if (fileHandle)
		SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
}











int StdFile::GetError(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2500
{
	if (!fileHandle)
		return -1;

	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->m_pSyncHandle || fileHandle->m_bIsMemoryFile || (fileHandle->m_syncReadMode && fileHandle->unk153))
		return 0;




	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::GetError()!");
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
	if (stateIdx == -1)
		return 0;
	return SlayerFileSystem().m_stateTable[stateIdx].m_lastError;
}









int StdFile::QueryBytesRead(const TStdFileHandle* fileHandle, bool reset) // FUNCTION: SHH 0x100b2690
{
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	if (!pWorkHandle)
		return 0;
	int bytesRead = pWorkHandle->m_totalBytesSerialized;
	if (reset)
		pWorkHandle->m_totalBytesSerialized = 0;
	return bytesRead;
}










const char* StdFile::GetFilePath(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b26d0
{
	if (!fileHandle)
		return 0;
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->m_bIsMemoryFile)
		return "<memory file>";
	if (fileHandle->m_pSyncHandle || fileHandle->unk153)
		return fileHandle->m_syncFullPath;



	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::GetName()!");
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);

	ASSERTMSG(stateIdx!=-1, "Invalid file reference id!");
	if (stateIdx == -1)
		return 0;
	return SlayerFileSystem().m_stateTable[stateIdx].m_filename;
}










unsigned int StdFile::Length(const TStdFileHandle* fileHandle) // STUB: SHH 0x100b28d0 // The compressed length and file-state branches differ, including the array-length temporary.
{
	if (!fileHandle)
		return 0;
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->unk153)
	{
		if (fileHandle->m_syncReadMode)
			return fileHandle->m_memoryFileReadLength;
		else
			return fileHandle->m_memoryFileReadPos;
	}
	else if (fileHandle->m_bIsMemoryFile)
	{
		if (fileHandle->m_memoryFileReading)
			return fileHandle->m_memoryFileReadLength;
		else
			return fileHandle->m_dMemoryFile.Length();
	}
	else if (fileHandle->m_pSyncHandle)
	{
		unsigned int r;
		if (fileHandle->m_syncWriteMode)
		{
			StdOSFile::Tell(fileHandle->m_pSyncHandle, r);
			return r;
		}
		else
		{
			r = StdOSFile::GetFileLength(fileHandle->m_pSyncHandle);
			return r;
		}
	}
	else
	{


		ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Length()!");
		int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
		if (stateIdx == -1)
			return 0;
		if (SlayerFileSystem().m_stateTable[stateIdx].m_Access == WriteAccess)
			return SlayerFileSystem().m_stateTable[stateIdx].m_fileOffset;
		else
			return SlayerFileSystem().m_stateTable[stateIdx].m_fileSize;
	}
}













unsigned int StdFile::Pos(const TStdFileHandle* fileHandle) // STUB: SHH 0x100b2b30 // The compressed and queued file positions use different return branches and locals.
{
	if (!fileHandle)
		return 0;

	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->unk153)
		return fileHandle->m_memoryFileReadPos;
	if (fileHandle->m_bIsMemoryFile)
	{
		if (fileHandle->m_memoryFileReading)
			return fileHandle->m_memoryFileReadPos;
		return fileHandle->m_dMemoryFile.Length();
	}
	if (fileHandle->m_pSyncHandle)
	{
		unsigned int CurrentPosition;
		StdOSFile::Tell(fileHandle->m_pSyncHandle, CurrentPosition);
		return CurrentPosition;
	}





	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Length()!");
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
	if (stateIdx == -1)
		return 0;
	return SlayerFileSystem().m_stateTable[stateIdx].VirtualOffset();
}












bool StdFile::Eof(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2d10
{
	if (!fileHandle)
		return true;
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->unk153)
	{
		if (fileHandle->m_syncReadMode)
			return fileHandle->m_memoryFileReadPos == fileHandle->m_memoryFileReadLength;
		else
			return false;
	}
	if (fileHandle->m_bIsMemoryFile)
	{
		if (fileHandle->m_memoryFileReading)
			return fileHandle->m_memoryFileReadPos == fileHandle->m_memoryFileReadLength;
		return false;
	}
	if (fileHandle->m_pSyncHandle)
		return StdOSFile::IsEOF(fileHandle->m_pSyncHandle);








	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Length()!");
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
	if (stateIdx == -1)
		return true;
	return SlayerFileSystem().m_stateTable[stateIdx].VirtualOffset() == SlayerFileSystem().m_stateTable[stateIdx].m_fileSize;
}












unsigned int StdFile::TimeAndDate(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2f30
{
	if (!fileHandle)
		return 0;
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle->m_bIsMemoryFile)
		return 0;
	if (fileHandle->m_pSyncHandle)
		return StdOSFile::TimeAndDate(fileHandle);





	ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::TimeAndDate()!");
	int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(fileHandle->m_fileReferenceId);
	if (stateIdx == -1)
		return 0;
	return SlayerFileSystem().m_stateTable[stateIdx].m_lastWriteTime;
}










bool StdFile::Exists(const char* _pFilename, bool bHdd) // FUNCTION: SHH 0x100b30c0
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, bHdd);
	return StdOSFile::Exists(pFilename, bHdd);
}

unsigned int StdFile::TimeAndDate(const char* _pFilename) // FUNCTION: SHH 0x100b3100
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::TimeAndDate(pFilename);
}

__int64 StdFile::TimeAndDate(const char* _pFilename, FileData* pFileData) // FUNCTION: SHH 0x100b3140
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::TimeAndDate(pFilename, pFileData);
}

int StdFile::Length(const char* _pFilename) // FUNCTION: SHH 0x100b3180
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::GetFileLength(pFilename);
}

bool StdFile::GetReadOnly(const char* _pFilename) // FUNCTION: SHH 0x100b31c0
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::GetReadOnly(pFilename);
}

bool StdFile::SetReadOnly(const char* _pFilename, bool setTrue) // FUNCTION: SHH 0x100b3200
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);

	return StdOSFile::SetReadOnly(pFilename, setTrue);
}






bool StdFile::Rename(const char* curName, const char* newName) // FUNCTION: SHH 0x100b3240
{
	char pCurName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pCurName, curName, false);

	char pNewName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pNewName, newName, false);

	return StdOSFile::Rename(pCurName, pNewName);
}






bool StdFile::Copy(const char* curName, const char* newName, bool overwrite) // FUNCTION: SHH 0x100b32a0
{
	char pCurName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pCurName, curName, false);

	char pNewName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pNewName, newName, false);

	return StdOSFile::Copy(pCurName, pNewName, overwrite);
}






bool StdFile::Delete(const char* _pFilename) // FUNCTION: SHH 0x100b3300
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);

	return StdOSFile::Delete(pFilename);
}

bool StdFile::ReadAll(const char* _pFilename, void*& pData, int& size, int maxSize) // FUNCTION: SHH 0x100b3340
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);

	if (!Exists(pFilename, false))
		return false;
	size = Length(pFilename);
	if (size == -1)
		return false;

	if (maxSize && size > maxSize)
		return false;
	pData = new unsigned char[size];

	if (!StdOSFile::ReadFileIntoBuffer(pFilename, pData, size))
		return true;


	return false;
}


int StdFile::FindFirst(const char* pszFilename, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x100b3420
{
	return StdOSFile::FindFirst(pszFilename, pFindData);
}

int StdFile::FindNext(int nHandle, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x100b3440
{
	return StdOSFile::FindNext(nHandle, pFindData);
}




















































































































































// STUB: SHH 0x100afc60 ?SetStreamedMode@StdFile@@YAHPBUTStdFileHandle@@_N@Z // Retail writes the streamed-mode byte at +0x152, named m_bIsCompressed in the shared handle.

int StdFile::FindClose(int nHandle) // FUNCTION: SHH 0x100b3460
{
	return StdOSFile::FindClose(nHandle);
}

// FUNCTION: SHH 0x100b43a0 ?SetLength@?$TArray@E@@QAEXHABE@Z

// FUNCTION: SHH 0x100b45c0 ?At@?$TArray@E@@QAEAAEH@Z

// FUNCTION: SHH 0x100b46b0 ?Erase@?$TArray@E@@QAEXPAE0@Z

// FUNCTION: SHH 0x100b4780 ?Expand@?$TArray@E@@AAEXH@Z

// STUB: SHH 0x100b48d0 ?SetAllocLength@?$TArray@E@@QAEXH@Z // The shared SetAllocLength has a different resize and element lifetime sequence.

// STUB: SHH 0x100b4a70 ?Allocate@?$TArray@E@@CAPAEH@Z // The shared Allocate generates different size and allocator argument code.


// STUB: SHH 0x100b4490 ?Add@?$TArray@E@@QAEHABE@Z // The shared Add has a different growth branch and insertion sequence.

// FUNCTION: SHH 0x100b4820 ?MoveToNewBuffer@?$TArray@E@@AAEXXZ
