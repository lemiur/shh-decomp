// StdFileMemory.cpp -- memory-backed file operations.
#include "StdFileDiscAccess.h"
#include "StdAssert.h"
#include "StdMem_Helper.h"

struct TMemFileData
{
	unsigned char* m_pMemoryFile;
	unsigned char* m_pBuffer;
	unsigned int m_pos;
	unsigned int m_fileSize;
	bool m_isBusy;
	bool m_initialized;
};




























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







int TFileDiscAccess::CloseMemFile(void* fileHandle) // FUNCTION: SHH 0x100b6280
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");

	pFileData->m_pos = 0;

	return 0;
}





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










void TFileDiscAccess::SyncMemWriteFile(void* fileHandle, unsigned char* pMemoryFile) // FUNCTION: SHH 0x100b6730
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid memory file data ptr!");
	ASSERTMSG(pMemoryFile, "Invalid source buffer!");

	pFileData->m_pMemoryFile = pMemoryFile;
}





int TFileDiscAccess::SetMemFilePointer(void* fileHandle, int numBytes) // FUNCTION: SHH 0x100b6850
{
	TMemFileData* pFileData = static_cast<TMemFileData*>(fileHandle);
	ASSERTMSG(pFileData, "Invalid file data ptr!");

	pFileData->m_pos += numBytes;

	return 0;
}
