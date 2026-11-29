#include "StdFilePC.h"
#include "../../Standard/StdFileDiscAccess.h"
#include "../../Standard/StdFileHandle.h"
#include "../../Standard/StdFilePlatformData.h"
#include "../../Standard/StdString.h"
#include "../TExceptionHandlerBase.h"
#include <windows.h>
#include <direct.h>
#include <io.h>
#include "../../Standard/StdAssert.h"
enum
{
	StdFileArchive = 1,
	StdFileDirectory = 2,
	StdFileHidden = 4,
	StdFileNormal = 8,
	StdFileReadOnly = 16,
	StdFileSystem = 32
};
#include "../../Standard/StdMem_Helper.h"
bool IsDirtyDiscError(int error) // FUNCTION: SHH 0x10cbd230
{
	if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND || error == ERROR_ACCESS_DENIED)
		return false;
	return true;
}
// path: Slayer\StdOS\Pc\StdFilePC.cpp
void DiskEjected() // FUNCTION: SHH 0x10cbd250
{
}





















static void CALLBACK FileCallback(DWORD dwErrorCode, DWORD dwNumberOfBytesTransfered, OVERLAPPED* lpOverlapped) // STUB: SHH 0x10cbdb60 static FileCallback // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	TAsyncFileData* pFileData = reinterpret_cast<TAsyncFileData*>(lpOverlapped);




















	ASSERTMSG(pFileData!=NULL, "Invalid file data ptr!");
	ASSERTMSG(pFileData->m_fileHandle, "Invalid file handle!");
	ASSERTMSG(pFileData->m_pBuffer, "Invalid destination buffer!");

	if (!pFileData->m_isAborted)
		pFileData->m_Result = dwErrorCode;
	pFileData->m_pBuffer = 0;
	pFileData->m_numBytes = 0;
	pFileData->m_isBusy = false;
}

unsigned int TFileDiscAccess::ConvertToStdFileAttributes(unsigned int systemAttr) // FUNCTION: SHH 0x10cbd260
{
	unsigned int stdFileAttr = 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_ARCHIVE) ? StdFileArchive : 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_DIRECTORY) ? StdFileDirectory : 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_HIDDEN) ? StdFileHidden : 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_NORMAL) ? StdFileNormal : 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_READONLY) ? StdFileReadOnly : 0;
	stdFileAttr |= (systemAttr & FILE_ATTRIBUTE_SYSTEM) ? StdFileSystem : 0;
	return stdFileAttr;

}





unsigned int TFileDiscAccess::ConvertFromStdFileAttributes(unsigned int stdFileAttr) // FUNCTION: SHH 0x10cbd2f0
{
	unsigned int systemAttr = 0;
	systemAttr |= (stdFileAttr & StdFileArchive) ? FILE_ATTRIBUTE_ARCHIVE : 0;
	systemAttr |= (stdFileAttr & StdFileDirectory) ? FILE_ATTRIBUTE_DIRECTORY : 0;
	systemAttr |= (stdFileAttr & StdFileHidden) ? FILE_ATTRIBUTE_HIDDEN : 0;
	systemAttr |= (stdFileAttr & StdFileNormal) ? FILE_ATTRIBUTE_NORMAL : 0;
	systemAttr |= (stdFileAttr & StdFileReadOnly) ? FILE_ATTRIBUTE_READONLY : 0;
	systemAttr |= (stdFileAttr & StdFileSystem) ? FILE_ATTRIBUTE_SYSTEM : 0;
	return systemAttr;

}





int TFileDiscAccess::Open(EStdFileAccess AccessMode, const char* pFilename, unsigned int& size, unsigned int& lastWriteTime, int& attributes, TAsyncFileData* pFileData) // STUB: SHH 0x10cbd380 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{



















	ASSERTMSG(pFileData, "Invalid file data ptr!");

	if (!pFilename || !*pFilename || StrLen(pFilename) >= 256)
	{
		pFileData->m_Result = ERROR_INVALID_NAME;
		pFileData->m_isBusy = false;
		return ERROR_INVALID_NAME;
	}

	DWORD attr = GetFileAttributesA(pFilename);
	OVERLAPPED* pOverlapped = reinterpret_cast<OVERLAPPED*>(pFileData->m_overlap);
	pOverlapped->Internal = 0;
	pOverlapped->InternalHigh = 0;
	pOverlapped->Offset = 0;
	pOverlapped->OffsetHigh = 0;
	pOverlapped->hEvent = 0;
	pFileData->m_pBuffer = 0;
	pFileData->m_numBytes = 0;

	switch (AccessMode)
	{
	case ReadAccess:
		pFileData->m_fileHandle = CreateFileA(pFilename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
			FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING | FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL, 0);
		break;
	case WriteAccess:


















		ASSERTMSG(!(attr&FILE_ATTRIBUTE_READONLY), "Attempting to write to a read-only file!");
		pFileData->m_fileHandle = CreateFileA(pFilename, GENERIC_WRITE, FILE_SHARE_WRITE, 0, OPEN_EXISTING,
			FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL, 0);
		break;
	case CreateAccess:
		pFileData->m_fileHandle = CreateFileA(pFilename, GENERIC_WRITE, FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
			FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL, 0);
		attr = FILE_ATTRIBUTE_NORMAL;
		break;
	}

	if (pFileData->m_fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD error = GetLastError();
		pFileData->m_Result = error;
		pFileData->m_isBusy = false;
		return ERROR_FILE_NOT_FOUND;
	}

	if (AccessMode == ReadAccess)
	{
		pFileData->m_fileSize = GetFileSize(pFileData->m_fileHandle, 0);
		size = pFileData->m_fileSize;
	}
	else
	{
		pFileData->m_fileSize = 0;
		size = pFileData->m_fileSize;
	}

	attributes = ConvertToStdFileAttributes(attr);
	FILETIME writeTime;
	GetFileTime(pFileData->m_fileHandle, 0, 0, &writeTime);
	lastWriteTime = writeTime.dwHighDateTime;
	pFileData->m_Result = 0;
	pFileData->m_isBusy = false;
	pFileData->m_initialized = true;
	return 0;
}





























int TFileDiscAccess::Close(TAsyncFileData* pFileData) // STUB: SHH 0x10cbd670 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{

	int result;
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	ASSERTMSG(pFileData->m_fileHandle, "Invalid file handle!");

	if (CloseHandle(pFileData->m_fileHandle))
		result = 0;
	else
		result = -1;
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	return result;
}










int TFileDiscAccess::ReadAsync(TAsyncFileData* pFileData, unsigned int offset, unsigned int numBytes, void* pBuffer) // STUB: SHH 0x10cbd7b0 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	ASSERTMSG(pFileData->m_fileHandle, "Invalid file handle!");
	ASSERTMSG(pFileData->m_fileSize, "Invalid file size!");
	ASSERTMSG(!pFileData->m_pBuffer, "Invalid file data buffer!");
	ASSERTMSG(pBuffer, "Invalid destination buffer!");
	ASSERTMSG(numBytes, "Invalid bytes to read!");
	ASSERTMSG(!(numBytes & (2048-1)), "Async Read size must be a multiple of 2048 bytes!");

	OVERLAPPED* pOverlapped = reinterpret_cast<OVERLAPPED*>(pFileData->m_overlap);
	pOverlapped->Offset = offset;
	pFileData->m_isBusy = true;
	pFileData->m_pBuffer = pBuffer;
	pFileData->m_numBytes = numBytes;
	pFileData->m_isAborted = false;

	if (!ReadFileEx(pFileData->m_fileHandle, pBuffer, numBytes, reinterpret_cast<OVERLAPPED*>(pFileData->m_overlap), FileCallback))
	{
		DWORD error = GetLastError();
		pFileData->m_Result = error;
		pFileData->m_isBusy = false;
		pFileData->m_isAborted = true;
		return -1;
	}
	return 0;
}




















int TFileDiscAccess::WriteAsync(TAsyncFileData* pFileData, unsigned int numBytes, void* pBuffer) // STUB: SHH 0x10cbdd10 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	pFileData->m_isBusy = true;


	ASSERTMSG(pFileData->m_fileHandle, "Invalid file handle!");
	ASSERTMSG(!pFileData->m_pBuffer, "Invalid file data buffer!");
	ASSERTMSG(pBuffer, "Invalid source buffer!");
	ASSERTMSG(numBytes, "Invalid bytes to write!");

	OVERLAPPED* pOverlapped = reinterpret_cast<OVERLAPPED*>(pFileData->m_overlap);
	pFileData->m_pBuffer = pBuffer;
	pFileData->m_numBytes = numBytes;
	pFileData->m_isAborted = false;

	if (!WriteFileEx(pFileData->m_fileHandle, pBuffer, numBytes, reinterpret_cast<OVERLAPPED*>(pFileData->m_overlap), FileCallback))
	{
		pFileData->m_Result = GetLastError();
		pFileData->m_isBusy = false;
		pFileData->m_isAborted = true;
		return -1;
	}
	pOverlapped->Offset += numBytes;
	return 0;
}













int TFileDiscAccess::SetAttributes(const char* pFilename, unsigned int attrToSet, TAsyncFileData* pFileData) // STUB: SHH 0x10cbdfe0 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	DWORD attr = ConvertFromStdFileAttributes(attrToSet);
	int result;
	if (!SetFileAttributesA(pFilename, attr))
		result = -1;
	else
		result = 0;
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	pFileData->m_initialized = true;
	return 0;
}












int TFileDiscAccess::Rename(const char* pFilename, const char* pNewName, TAsyncFileData* pFileData) // STUB: SHH 0x10cbe0d0 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	int result;
	if (!MoveFileExA(pFilename, pNewName, MOVEFILE_REPLACE_EXISTING))
	{
		ASSERTMSG(FALSE, "File rename failed!");
		result = -1;
	}
	else
	{
		result = 0;
		pFileData->m_initialized = true;
	}
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	return result;
}








int TFileDiscAccess::Copy(const char* pFromFile, const char* pToFile, bool overwrite, TAsyncFileData* pFileData) // STUB: SHH 0x10cbe220 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	int result;
	if (!CopyFileA(pFromFile, pToFile, overwrite))
	{
		ASSERTMSG(FALSE, "File copy failed!");
		result = -1;
	}
	else
	{
		result = 0;
		pFileData->m_initialized = true;
	}
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	return result;
}








int TFileDiscAccess::Delete(const char* pFilename, TAsyncFileData* pFileData) // STUB: SHH 0x10cbe370 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	int result;
	if (!DeleteFileA(pFilename))
		result = -1;
	else
	{
		result = 0;
		pFileData->m_initialized = true;
	}
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	return result;
}











int TFileDiscAccess::SetFilePointerSync(TAsyncFileData* pFileData, int numBytes) // STUB: SHH 0x10cbe450 // The aggregate build emits StdOS\PC in __FILE__, while retail records StdOS\Pc.
{
	ASSERTMSG(pFileData, "Invalid file data ptr!");
	ASSERTMSG(pFileData->m_fileHandle, "Invalid file handle!");

	int result;
	if (SetFilePointer(pFileData->m_fileHandle, numBytes, 0, FILE_CURRENT))
		result = 0;
	else
		result = -1;
	pFileData->m_Result = result;
	pFileData->m_isBusy = false;
	return result;
}









char* StdOSFile::GetHostRoot() // FUNCTION: SHH 0x10cbe5a0
{
	return "";
}

void StdOSFile::ConvertPathSeparators(const char* pRoot, char* pConverted, unsigned int rootLen) // FUNCTION: SHH 0x10cbe5b0
{
	StrCpy(pConverted, pRoot);

	if (pRoot[rootLen - 1] == '/')
	{
		pConverted[rootLen - 1] = '\\';
	}
	else if (pRoot[rootLen - 1] != '\\')
	{
		pConverted[rootLen] = '\\';
		pConverted[rootLen + 1] = '\0';
	}


}






void StdOSFile::GetCurrentWorkingDirectory(char* pBuffer, int buffSize) // FUNCTION: SHH 0x10cbe610
{
	_getcwd(pBuffer, buffSize);




}






int StdOSFile::GetFileLength(void* fp) // FUNCTION: SHH 0x10cbe630
{
	int size = GetFileSize(fp, 0);
	return size;










}






int StdOSFile::GetFileLength(const char* pName) // STUB: SHH 0x10cbe650 // The GetFileSize and CloseHandle argument loads use different registers.
{
	HANDLE fileHandle = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (!fileHandle || fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD error = GetLastError();
		IsDirtyDiscError(error);
		return -1;
	}

	int size = GetFileSize(fileHandle, 0);
	CloseHandle(fileHandle);
	return size;





}






bool StdOSFile::Exists(const char* pName, bool bHdd) // FUNCTION: SHH 0x10cbe6c0
{
	return _access(pName, 0) != -1;











}






bool StdOSFile::IsEOF(void* fileHandle) // FUNCTION: SHH 0x10cbe6e0
{
	unsigned int nPosition;
	DWORD fileSize = GetFileSize(fileHandle, 0);
	Tell(fileHandle, nPosition);
	if (nPosition < fileSize)
		return false;
	else
		return true;






}







int StdOSFile::ReadFileIntoBuffer(const char* pName, void* pData, int size) // STUB: SHH 0x10cbe720 // The open-error and read-count locals occupy different stack slots.
{
	int result = 0;
	DWORD bytesRead;
	HANDLE fileHandle = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD dwError = GetLastError();
		result = ERROR_FILE_NOT_FOUND;
	}
	else
	{
		BOOL didRead = ReadFile(fileHandle, pData, size, &bytesRead, 0);
		if (didRead)
			result = 0;
		else
		{
			DWORD error = GetLastError();
			result = -1;
		}
		CloseHandle(fileHandle);
	}
	return result;





















}






void* StdOSFile::Open(EStdFileAccess AccessMode, const char* pName, bool bHdd) // STUB: SHH 0x10cbe7b0 // The append branch passes its handle to Seek through a different register.
{
	HANDLE fileHandle = 0;
	switch (AccessMode)
	{
	case ReadAccess:
		fileHandle = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		break;
	case WriteAccess:
		fileHandle = CreateFileA(pName, GENERIC_WRITE | FILE_READ_DATA, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		break;
	case AppendAccess:
		fileHandle = CreateFileA(pName, GENERIC_WRITE | FILE_WRITE_DATA, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		break;
	case CreateAccess:
		fileHandle = CreateFileA(pName, GENERIC_WRITE | FILE_READ_DATA, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		break;
	}

	if (fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD error = GetLastError();
		fileHandle = 0;
		IsDirtyDiscError(error);
	}
	if (AccessMode == AppendAccess)
		Seek(fileHandle, SeekPosEnd, 0);
	return fileHandle;
































}









void StdOSFile::Close(void* fileHandle) // FUNCTION: SHH 0x10cbe8b0
{
	CloseHandle(fileHandle);



}







bool StdOSFile::Lock(void* fileHandle) // FUNCTION: SHH 0x10cbe8c0
{
	if (!LockFile(fileHandle, 0, 0, MAXDWORD, 0))
	{
		DWORD error = GetLastError();
		return false;
	}
	return true;




}





bool StdOSFile::Unlock(void* fileHandle) // FUNCTION: SHH 0x10cbe8f0
{
	if (!UnlockFile(fileHandle, 0, 0, MAXDWORD, 0))
	{
		DWORD error = GetLastError();
		return false;
	}
	return true;




}






int StdOSFile::Seek(void* fileHandle, EStdFileSeekMode SeekMode, int offset) // FUNCTION: SHH 0x10cbe920
{
	int position = 0;
	switch (SeekMode)
	{
	case SeekPosStart:
		position = SetFilePointer(fileHandle, offset, 0, FILE_BEGIN);
		break;
	case SeekPosCurr:
		position = SetFilePointer(fileHandle, offset, 0, FILE_CURRENT);
		break;
	case SeekPosEnd:
		position = SetFilePointer(fileHandle, offset, 0, FILE_END);
		break;
	}
	return position;

















}







int StdOSFile::Tell(void* fileHandle, unsigned int& Pos) // FUNCTION: SHH 0x10cbe9a0
{
	int result = 0;
	Pos = SetFilePointer(fileHandle, 0, 0, FILE_CURRENT);
	if (Pos == INVALID_SET_FILE_POINTER)
	{
		Pos = INVALID_SET_FILE_POINTER;
		DWORD error = GetLastError();
		result = error;
	}
	return result;








}






int StdOSFile::ReadSync(void* fileHandle, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x10cbe9f0
{
	DWORD bytesRead;
	if (!ReadFile(fileHandle, pBuffer, numBytes, &bytesRead, 0))
	{
		DWORD error = GetLastError();
		return error;
	}
	return 0;








}





int StdOSFile::WriteSync(void* fileHandle, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x10cbea30
{
	DWORD bytesWritten;
	if (!WriteFile(fileHandle, pBuffer, numBytes, &bytesWritten, 0))
	{
		DWORD error = GetLastError();
		return error;
	}
	return 0;





}

unsigned int StdOSFile::TimeAndDate(const TStdFileHandle* fileHandle) // FUNCTION: SHH 0x10cbea70
{
	int nHandle;
	_finddata64i32_t findData;
	nHandle = StdFile::FindFirst(fileHandle->m_syncFullPath, &findData);
	if (nHandle == -1)
		return 0;
	StdFile::FindClose(nHandle);
	return static_cast<unsigned int>(findData.time_write);



}

unsigned int StdOSFile::TimeAndDate(const char* pFilename) // FUNCTION: SHH 0x10cbeac0
{
	int nHandle;
	_finddata64i32_t findData;
	nHandle = StdFile::FindFirst(pFilename, &findData);
	if (nHandle == -1)
		return 0;
	StdFile::FindClose(nHandle);
	return static_cast<unsigned int>(findData.time_write);



}

__int64 StdOSFile::TimeAndDate(const char* pFilename, FileData* pFileData) // STUB: SHH 0x10cbeb00 // The timestamp and search handle occupy different stack slots, and the assertion needs the retail path spelling.
{
	__int64 timestamp;
	HANDLE hFindFile;
	WIN32_FIND_DATAA findData;
	hFindFile = FindFirstFileA(pFilename, &findData);
	if (hFindFile == INVALID_HANDLE_VALUE)
		return 0;

	::FindClose(hFindFile);
	if (pFileData)
	{
		MemSet(pFileData, 0, sizeof(*pFileData));
		bool bGotTime = true;
		pFileData->attrib = findData.dwFileAttributes;

		FILETIME LocalFileTime;
		FileTimeToLocalFileTime(&findData.ftCreationTime, &LocalFileTime);
		if (!FileTimeToSystemTime(&LocalFileTime, reinterpret_cast<SYSTEMTIME*>(&pFileData->create)))
			bGotTime = false;

		FileTimeToLocalFileTime(&findData.ftLastAccessTime, &LocalFileTime);
		if (!FileTimeToSystemTime(&LocalFileTime, reinterpret_cast<SYSTEMTIME*>(&pFileData->access)))
			bGotTime = false;

		FileTimeToLocalFileTime(&findData.ftLastWriteTime, &LocalFileTime);
		if (!FileTimeToSystemTime(&LocalFileTime, reinterpret_cast<SYSTEMTIME*>(&pFileData->write)))
			bGotTime = false;




































































		ASSERT(bGotTime);
		pFileData->size = (static_cast<__int64>(findData.nFileSizeHigh) << 32) + findData.nFileSizeLow;
		StrNCpy(pFileData->name, findData.cFileName, sizeof(pFileData->name));
		findData.ftLastWriteTime = LocalFileTime;
	}
	timestamp = (static_cast<__int64>(findData.ftLastWriteTime.dwHighDateTime) << 32) + findData.ftLastWriteTime.dwLowDateTime;
	return timestamp;








}

bool StdOSFile::GetReadOnly(const char* pFilename) // FUNCTION: SHH 0x10cbecc0
{
	DWORD attr = GetFileAttributesA(pFilename);
	if (attr == INVALID_FILE_ATTRIBUTES)
		return false;
	return (attr & FILE_ATTRIBUTE_READONLY) != 0;

}
bool StdOSFile::SetReadOnly(const char* pFilename, bool bReadOnly) // FUNCTION: SHH 0x10cbecf0
{
	DWORD attr = GetFileAttributesA(pFilename);
	if (attr == INVALID_FILE_ATTRIBUTES)
		return false;
	if (bReadOnly)
		attr |= FILE_ATTRIBUTE_READONLY;
	else
		attr &= ~FILE_ATTRIBUTE_READONLY;
	return SetFileAttributesA(pFilename, attr) != FALSE;

}

bool StdOSFile::Rename(const char* pFilename, const char* pNewName) // FUNCTION: SHH 0x10cbed40
{
	return MoveFileExA(pFilename, pNewName, MOVEFILE_REPLACE_EXISTING) != FALSE;
}

bool StdOSFile::Copy(const char* pFilename, const char* pCopyName, bool bOverwrite) // FUNCTION: SHH 0x10cbed60
{
	return CopyFileA(pFilename, pCopyName, !bOverwrite) != FALSE;

}

bool StdOSFile::Delete(const char* pFilename) // FUNCTION: SHH 0x10cbed90
{
	return DeleteFileA(pFilename) != FALSE;
}


int StdOSFile::FindFirst(const char* pszFilename, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x10cbedb0
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int handle = _findfirst64i32(pszFilename, pFindData);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return handle;
}

int StdOSFile::FindNext(int nHandle, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x10cbedf0
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int result = _findnext64i32(nHandle, pFindData);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return result;
}




int StdOSFile::FindClose(int nHandle) // FUNCTION: SHH 0x10cbee30
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int result = _findclose(nHandle);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return result;
}
