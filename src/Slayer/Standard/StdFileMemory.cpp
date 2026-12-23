// StdFileMemory.cpp -- memory-backed file operations.
#include "StdFileDiscAccess.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"

#include "StdFilePlatformData.h"


































// Sets up a file on the caller's memory block, with the position at the start. The open mode is ignored. Always
// returns 0.
int TFileDiscAccess::OpenMemFile(unsigned int openMode, unsigned char* pMemoryFile, unsigned int size, void* fileHandle) // FUNCTION: SHH 0x100b61a0
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");

	pFileData->m_pBuffer = 0;
	pFileData->m_pos = 0;
	pFileData->m_pMemoryFile = pMemoryFile;
	pFileData->m_fileSize = size;
	pFileData->m_initialized = true;
	pFileData->m_isBusy = false;
	return 0;
}






// Sets the position back to the start; the memory still belongs to the caller. Always returns 0.
int TFileDiscAccess::CloseMemFile(void* fileHandle) // FUNCTION: SHH 0x100b6280
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");

	pFileData->m_pos = 0;

	return 0;
}



// Copies numBytes from the given offset to pBuffer and moves the position behind them. Neither value is checked
// against the size of the file. Always returns 0.
int TFileDiscAccess::ReadMemFile(void* fileHandle, unsigned int offset, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x100b6330
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");
	pFileData->m_isBusy = true;

	ASSERTMSG(pFileData->m_fileSize, "Invalid memory file size!");
	ASSERTMSG(pBuffer, "Invalid destination buffer!");
	ASSERTMSG(numBytes, "Invalid bytes to read!");

	pFileData->m_pos = offset;
	if (numBytes == 0)
	{
		return 0;
	}

	pFileData->m_pBuffer = static_cast<unsigned char*>(pBuffer);
	MemCpy(pBuffer, pFileData->m_pMemoryFile + pFileData->m_pos, numBytes);
	pFileData->m_pos += numBytes;
	pFileData->m_isBusy = false;
	return 0;
}







// Copies numBytes from pBuffer to the current position and moves the position behind them, without checking
// that they fit. Always returns 0.
int TFileDiscAccess::WriteMemFile(void* fileHandle, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x100b6570
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");
	pFileData->m_isBusy = true;

	ASSERTMSG(pBuffer, "Invalid source buffer!");
	ASSERTMSG(numBytes, "Invalid bytes to write!");
	pFileData->m_pBuffer = static_cast<unsigned char*>(pBuffer);
	MemCpy(pFileData->m_pMemoryFile + pFileData->m_pos, pFileData->m_pBuffer, numBytes);
	pFileData->m_pos += numBytes;
	pFileData->m_isBusy = false;
	return 0;
}









// Makes the file use another memory block; its size and position stay the same.
void TFileDiscAccess::SyncMemWriteFile(void* fileHandle, unsigned char* pMemoryFile) // FUNCTION: SHH 0x100b6730
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");
	ASSERTMSG(pMemoryFile, "Invalid source buffer!");

	pFileData->m_pMemoryFile = pMemoryFile;
}



// Moves the position forward by numBytes, or backward when negative, without checking that it stays inside the
// file. Always returns 0.
int TFileDiscAccess::SetMemFilePointer(void* fileHandle, int numBytes) // FUNCTION: SHH 0x100b6850
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid file data ptr!");

	pFileData->m_pos += numBytes;

	return 0;
}
