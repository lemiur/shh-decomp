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
// Starts the file system and its background thread if they are not running yet, and sets the root folder.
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
// Asks the background file thread to end; does not wait until it has ended.
void StdFile::ShutdownAsyncDiscAccessThread() // FUNCTION: SHH 0x100af920
{
	TDiscAccessThread::Shutdown();
}
// Shuts the file system down. A file thread that is still running is ended by force.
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







// Sets the folder that relative paths start from, in lower case and with a backslash at the end. An empty path
// means the default root, which is empty on PC.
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














// Marks a file as a pack file, which holds many resources, or removes the mark. Each resource in a pack file
// can be compressed or not, see SetFileCompressionType(). Returns -1 for a null handle.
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

// Marks a file as streamed or removes the mark; nothing reads it. Returns -1 for a null handle.
int StdFile::SetStreamedMode(const TStdFileHandle* fileHandle, bool bEnable) // FUNCTION: SHH 0x100afc60
{
	if (!fileHandle)
	{

		ASSERTMSG(fileHandle != NULL, "Can not set a file to streamed mode until you have successfully opened the file.");
		return -1;
	}
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	pWorkHandle->m_bIsCompressed = bEnable; // PC stores streamed mode at +0x152 (X360 m_bIsCompressed).
	return 0;
}



// Says whether the data from the current position on is compressed. When a synchronous file changes to a
// compressed type, this also reads the compression header there. Returns 0 on success; -1 for a null handle, an
// unknown asynchronous file, or a synchronous file that has this compressed type already.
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
// Returns true if a compression header comes next. The position stays the same if at least 4 bytes are left.
bool StdFile::IsACompressedFile(TStdFileHandle* pWorkHandle) // FUNCTION: SHH 0x100aff10
{
	char header[4];
	StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, sizeof(header), header);
	StdOSFile::Seek(pWorkHandle->m_pSyncHandle, SeekPosCurr, -static_cast<int>(sizeof(header)));

	return IsCompressedFile(header);
}
// Puts a file into compressed mode at position 0. Without a buffer it allocates 16 MB to collect written data.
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
// Prepares a file for compressed data: reads the header of a file being read, or makes a buffer for writing.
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

// Reads and unpacks data, or only skips it when pBuff is null. When writing, collects the data in memory until
// CloseCompressed() packs it. A read past the end is cut short.
void StdFile::SerializeCompressed(TStdFileHandle* pWorkHandle, int buffSize, void* pBuff) // FUNCTION: SHH 0x100b0150
{
	if (pWorkHandle->m_pSyncHandle)
	{
		if (pWorkHandle->m_syncReadMode)
		{
			int currPos = pWorkHandle->m_memoryFileReadPos;
			int fileSize = pWorkHandle->m_memoryFileReadLength;
			if (currPos >= fileSize)
			{

















				ASSERT(0);
				return;
			}
			if (currPos + buffSize > fileSize)
				buffSize = fileSize - currPos;
			unsigned char* pFileBuffer = pWorkHandle->m_pCompressedData;
			int Offset = 0;
			while (buffSize)
			{
				if (currPos < pWorkHandle->m_uncompressedFileReadPos)
				{
					unsigned int BytesToRead;
					if (currPos + buffSize > pWorkHandle->m_uncompressedFileReadPos)
						BytesToRead = pWorkHandle->m_uncompressedFileReadPos - currPos;
					else
						BytesToRead = buffSize <= COMPRESSION_BLOCK_SIZE ? buffSize : COMPRESSION_BLOCK_SIZE;
					if (pBuff)
					{
						unsigned char* pData = pFileBuffer + pWorkHandle->m_uncompressedBlockOffset;
						MemCpy(static_cast<unsigned char*>(pBuff) + Offset, pData, BytesToRead);
					}
					buffSize -= BytesToRead;
					Offset += BytesToRead;
					pWorkHandle->m_memoryFileReadPos += BytesToRead;
					currPos = pWorkHandle->m_memoryFileReadPos;
					pWorkHandle->m_uncompressedBlockOffset += BytesToRead;
				}
				else
				{



















					ASSERTMSG(pWorkHandle->m_compressedBlockNum < pWorkHandle->m_numCompressedBlocks, "Reading past compressed data size!");
					int CurrentBlockSize = 0;
					unsigned char bs[4];
					StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, sizeof(bs), bs);
					for (int i = 0; i < 4; ++i)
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
			int currPos = pWorkHandle->m_memoryFileReadPos;
			int fileSize = pWorkHandle->m_memoryFileReadLength;
			unsigned char* pFileBuffer = pWorkHandle->m_pCompressedData;
			if (currPos + buffSize >= fileSize)
			{
				int newFileSize = ((currPos + buffSize) / (1024 * 1024) + 1) * 1024 * 1024;
				pFileBuffer = static_cast<unsigned char*>(StdRealloc(pFileBuffer, newFileSize));
				pWorkHandle->m_memoryFileReadLength = newFileSize;
				pWorkHandle->m_pCompressedData = pFileBuffer;

			}
			unsigned char* pData = pFileBuffer + currPos;
			MemCpy(pData, pBuff, buffSize);
		}
		pWorkHandle->m_memoryFileReadPos += buffSize;
	}
	else
	{
		if (pWorkHandle->m_syncReadMode)
			AsyncRead(pWorkHandle, buffSize, pBuff, 0, 0, 0);
		else
		{
















			ASSERTMSG(0, "Unable to write compressed file asynchronously.");
		}
	}
}
// Closes a compressed file. Written data is packed first, or stored as it is if packing saves less than 10%.
void StdFile::CloseCompressed(TStdFileHandle* pFileHandle) // FUNCTION: SHH 0x100b06d0
{
	if (pFileHandle->m_syncWriteMode)
	{
		void* pOut;
		unsigned int uncompressedSize = pFileHandle->m_memoryFileReadPos;
		int compressedSize;
		CompressData(pFileHandle->m_CompressionType, uncompressedSize, pFileHandle->m_pCompressedData, &compressedSize, &pOut);

		float ratio = static_cast<float>(compressedSize) / uncompressedSize;
		if (ratio > 0.9f)
		{
			printf("Compression ratio only %2d%%... saving uncompressed version.\n", static_cast<int>(1.0 - ratio * 100.0 + 0.5));
			StdOSFile::WriteSync(pFileHandle->m_pSyncHandle, uncompressedSize, pFileHandle->m_pCompressedData);
		}
		else
			StdOSFile::WriteSync(pFileHandle->m_pSyncHandle, compressedSize, pOut);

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





// Opens a file for synchronous reading, and prepares it for unpacking when it begins with a compression header.
// Returns false when the file cannot be opened.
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





// Opens a file for synchronous access and returns its handle, or null on failure. The path is relative to the
// root folder unless it contains a drive letter. A file opened for writing is locked. Starts the file system
// first if necessary, with the working directory as the root.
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















// Moves the position in a file; for an asynchronous file it waits until that is done. A compressed file can
// only go forward, by reading and dropping data: a request to go back is ignored, and a seek from the end calls
// Abort(). Returns -1 only when the state of an asynchronous file is gone.
int StdFile::Seek(const TStdFileHandle* fileHandle, EStdFileSeekMode SeekPos, int offset) // FUNCTION: SHH 0x100b0a40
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
			StdOSFile::Seek(pWorkHandle->m_pSyncHandle, SeekPos, offset);
		}
		else
		{






			ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Serialize()!");
			int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(pWorkHandle->m_fileReferenceId);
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
// Reads or writes data, depending on how the file was opened. Returns 0 even if the disk operation fails.
int StdFile::Serialize(const TStdFileHandle* fileHandle, int buffSize, void* pBuff) // FUNCTION: SHH 0x100b0f60 // MATCH-PENDING: R17, one code-free check before ReadSync at X360 _d gap 756. The m_bIsPakFile condition is unconfirmed.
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
				int nBytes = buffSize;
				if (nBytes + pWorkHandle->m_memoryFileReadPos > pWorkHandle->m_memoryFileReadLength)
					nBytes = pWorkHandle->m_memoryFileReadLength - pWorkHandle->m_memoryFileReadPos;
				MemCpy(pBuff, pWorkHandle->m_pMemoryFileReadSource + pWorkHandle->m_memoryFileReadPos, nBytes);
				pWorkHandle->m_memoryFileReadPos += nBytes;
			}
			else
			{
				int nBytes = buffSize;
				if (pWorkHandle->m_memoryFileReadPos + nBytes <= pWorkHandle->m_memoryFileReadLength)
				{
					MemCpy(&pWorkHandle->m_dMemoryFile[pWorkHandle->m_memoryFileReadPos], pBuff, nBytes);
					pWorkHandle->m_memoryFileReadPos += nBytes;
				}
				else
				{
					unsigned char* pSource = static_cast<unsigned char*>(pBuff);
					for (int i = 0; i < nBytes; ++i)
					{
						if (pWorkHandle->m_memoryFileReadPos < pWorkHandle->m_memoryFileReadLength)
							pWorkHandle->m_dMemoryFile[pWorkHandle->m_memoryFileReadPos] = *pSource;
						else
						{
							pWorkHandle->m_dMemoryFile.Add(*pSource);
							++pWorkHandle->m_memoryFileReadLength;
						}
						++pSource;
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
				{
					if (pWorkHandle->m_bIsPakFile) {}
					StdOSFile::ReadSync(pWorkHandle->m_pSyncHandle, buffSize, pBuff);
				}
				else
					StdOSFile::WriteSync(pWorkHandle->m_pSyncHandle, buffSize, pBuff);
			} else {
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
// Closes a file from Open() and frees its handle. A memory file needs MemoryFileClose() instead.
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







// Queues the opening of a file and returns its handle at once; the callback runs when the file is open or has
// failed to open. Returns null for an empty path or when all handles are in use.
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















// Queues a move of the file position; the callback runs when it is done. The offset must not be negative.
// Always returns 0.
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






// Queues a read from an asynchronous file. With a callback it returns at once; without one it waits until the
// data is there. Returns 0 when the read was queued, otherwise an error code. An error of the read itself is
// not returned here; the callback and GetError() report it.
int StdFile::AsyncRead(const TStdFileHandle* fileHandle, unsigned int buffSize, void* pBuff, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // FUNCTION: SHH 0x100b1700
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
				Log("Invalid file reference id passed to StdFile::Serialize!");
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































// Queues a write to an asynchronous file and returns at once, so the buffer must stay valid until the write is
// done. Returns -1 for a null handle, a size of 0 or less, or a file that is not known.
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















// Queues the closing of an asynchronous file. The handle is released at once and must not be used again.
void StdFile::AsyncClose(const TStdFileHandle* fileHandle, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData) // FUNCTION: SHH 0x100b1c70
{
	ASSERTMSG(g_fileSystemInitialized, "File system not initialized!");
	if (fileHandle)
	{
		TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);


		ASSERTMSG(fileHandle->m_fileReferenceId!=-1, "Invalid file reference id passed to StdFile::Close()!");
		int stateIdx = SlayerFileSystem().m_stateTable.FindEntry(pWorkHandle->m_fileReferenceId);
		if (stateIdx != -1)
			pWorkHandle->m_requestId = SlayerFileSystem().m_requestTable.InsertClose(pWorkHandle->m_fileReferenceId, static_cast<unsigned char>(priority), callback, pCallbackData);
		SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
		SlayerFileSystem().m_platformDataFactory.Clean();
	}
}









// Returns true while a request of this asynchronous file is being carried out; one that still waits behind
// other requests may be missed. Always false for synchronous files, memory files and files with an error.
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











// Makes a block of memory usable as a file. For reading, the caller's buffer is used directly and must stay
// valid. For writing, the file has its own memory: nReadLength zero bytes at first, growing as needed. Returns
// null when no handle is free.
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


// Returns a copy of everything written to a memory file. The caller must free it with delete[].
void StdFile::MemoryFileGetData(const TStdFileHandle* fileHandle, unsigned char*& pDst, unsigned int& size) // FUNCTION: SHH 0x100b2140
{
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	ASSERTMSG(pWorkHandle->m_bIsMemoryFile, TString(static_cast<const char*>("This isn't a memory file!")));
	ASSERTMSG(!pWorkHandle->m_memoryFileReading, TString(static_cast<const char*>("You can only get memory for a writeable memory file")));
	pDst = new unsigned char[pWorkHandle->m_dMemoryFile.Length()];
	MemCpy(pDst, pWorkHandle->m_dMemoryFile.Begin(), pWorkHandle->m_dMemoryFile.Length());
	size = pWorkHandle->m_dMemoryFile.Length();
}
// Returns the data written to a memory file, without a copy; it is gone after the file is closed.
const unsigned char* StdFile::MemoryFileQueryData(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2340
{
	TStdFileHandle* pWorkHandle = const_cast<TStdFileHandle*>(fileHandle);
	ASSERTMSG(pWorkHandle->m_bIsMemoryFile, TString(static_cast<const char*>("This isn't a memory file!")));
	ASSERTMSG(!pWorkHandle->m_memoryFileReading, TString(static_cast<const char*>("You can only get memory for a writeable memory file")));
	return pWorkHandle->m_dMemoryFile.Begin();
}
// Closes a file from MemoryFileOpen(); data that was written to it is freed.
void StdFile::MemoryFileClose(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b24e0
{
	if (fileHandle)
		SlayerFileSystem().m_fileHandleMgr.ReleaseHandle(fileHandle);
}









// Returns the last error of an asynchronous file, or 0 when there was none or the file could not be opened.
// Always 0 for synchronous, compressed and memory files, even after a failure; -1 for a null handle.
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







// Returns how many bytes were requested through this handle, read and written together, and can reset the
// count. Serialize() on an asynchronous file is counted twice.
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








// Returns the path of a file, or "<memory file>" for a memory file. For an asynchronous file this is the path
// given to AsyncOpen(), in lower case and without the root folder.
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







// Returns the size of a file in bytes; for a compressed synchronous file, its unpacked size. For a file being
// written it is usually the number of bytes written so far, but always 0 when the file is asynchronous. Returns
// 0 for a null handle.
unsigned int StdFile::Length(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b28d0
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

		r = StdOSFile::GetFileLength(fileHandle->m_pSyncHandle);
		return r;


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










// Returns the current position in a file; for a compressed synchronous file, the position in the unpacked data.
// For a memory file being written it is the length, whatever the real position is; for an asynchronous file
// being written it is always 0.
unsigned int StdFile::Pos(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x100b2b30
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
	TFileState& state = SlayerFileSystem().m_stateTable[stateIdx];
	return state.VirtualOffset();
}









// Returns true when the end of a file has been reached, and also for a null handle. Always false for a
// compressed or memory file that is being written.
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









// Returns when a file was last written, in seconds since 1970. For an asynchronous file the value is not in
// seconds, but the upper half of the 64-bit Windows file time. Returns 0 for a null handle, a memory file or an
// asynchronous file that is not known.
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








// Returns true when a file or folder with this name exists. A relative path starts at the root folder; bHdd
// makes no difference on PC.
bool StdFile::Exists(const char* _pFilename, bool bHdd) // FUNCTION: SHH 0x100b30c0
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, bHdd);
	return StdOSFile::Exists(pFilename, bHdd);
}
// Returns when a file was last written, in seconds since 1970, or 0 when it does not exist.
unsigned int StdFile::TimeAndDate(const char* _pFilename) // FUNCTION: SHH 0x100b3100
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::TimeAndDate(pFilename);
}
// Returns the last write time as a file time, or 0. With pFileData, fills in its details and uses local time.
__int64 StdFile::TimeAndDate(const char* _pFilename, FileData* pFileData) // FUNCTION: SHH 0x100b3140
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::TimeAndDate(pFilename, pFileData);
}
// Returns the size of a file in bytes, or -1 when it cannot be opened.
int StdFile::Length(const char* _pFilename) // FUNCTION: SHH 0x100b3180
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::GetFileLength(pFilename);
}
// Returns true when a file is write-protected; false also when it does not exist.
bool StdFile::GetReadOnly(const char* _pFilename) // FUNCTION: SHH 0x100b31c0
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);
	return StdOSFile::GetReadOnly(pFilename);
}
// Turns the write protection of a file on or off. Returns false on failure.
bool StdFile::SetReadOnly(const char* _pFilename, bool setTrue) // FUNCTION: SHH 0x100b3200
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);

	return StdOSFile::SetReadOnly(pFilename, setTrue);
}




// Renames or moves a file and replaces a file that already has the new name. Returns true on success. Both
// paths can be relative to the root folder.
bool StdFile::Rename(const char* curName, const char* newName) // FUNCTION: SHH 0x100b3240
{
	char pCurName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pCurName, curName, false);

	char pNewName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pNewName, newName, false);

	return StdOSFile::Rename(pCurName, pNewName);
}




// Copies a file. Returns false on failure, and also when the target exists and overwrite is false. Both paths
// can be relative to the root folder.
bool StdFile::Copy(const char* curName, const char* newName, bool overwrite) // FUNCTION: SHH 0x100b32a0
{
	char pCurName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pCurName, curName, false);

	char pNewName[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pNewName, newName, false);

	return StdOSFile::Copy(pCurName, pNewName, overwrite);
}





// Deletes a file and returns true on success. A relative path starts at the root folder.
bool StdFile::Delete(const char* _pFilename) // FUNCTION: SHH 0x100b3300
{
	char pFilename[MAX_FILENAME_LENGTH];
	SlayerFileSystem().ConstructFullFilename(pFilename, _pFilename, false);

	return StdOSFile::Delete(pFilename);
}
// Reads a whole file into a new buffer for the caller. Fails above maxSize bytes, where 0 means no limit.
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

// Starts a file search; returns its handle, or -1 without a match. The root folder is not added to the path.
int StdFile::FindFirst(const char* pszFilename, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x100b3420
{
	return StdOSFile::FindFirst(pszFilename, pFindData);
}
// Gets the next match of a file search. Returns 0 when there is one, otherwise -1.
int StdFile::FindNext(int nHandle, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x100b3440
{
	return StdOSFile::FindNext(nHandle, pFindData);
}





















































































































































// Ends a file search and frees its handle. Returns 0 on success.
int StdFile::FindClose(int nHandle) // FUNCTION: SHH 0x100b3460
{
	return StdOSFile::FindClose(nHandle);
}

// FUNCTION: SHH 0x100b43a0 ?SetLength@?$TArray@E@@QAEXHABE@Z

// FUNCTION: SHH 0x100b45c0 ?At@?$TArray@E@@QAEAAEH@Z

// FUNCTION: SHH 0x100b46b0 ?Erase@?$TArray@E@@QAEXPAE0@Z

// FUNCTION: SHH 0x100b4780 ?Expand@?$TArray@E@@AAEXH@Z

// FUNCTION: SHH 0x100b48d0 ?SetAllocLength@?$TArray@E@@QAEXH@Z

// FUNCTION: SHH 0x100b4a70 ?Allocate@?$TArray@E@@CAPAEH@Z


// FUNCTION: SHH 0x100b4490 ?Add@?$TArray@E@@QAEHABE@Z

// FUNCTION: SHH 0x100b4820 ?MoveToNewBuffer@?$TArray@E@@AAEXXZ
