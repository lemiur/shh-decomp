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



















// Called by Windows when an asynchronous read or write completes. Stores the error code, unless the request was
// aborted, and frees the file for its next request.
static void CALLBACK FileCallback(DWORD dwErrorCode, DWORD dwNumberOfBytesTransfered, OVERLAPPED* lpOverlapped) // FUNCTION: SHH 0x10cbdb60 static FileCallback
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
// Converts Windows file attributes to the engine's own flags; attributes without a match are dropped.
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




// Converts the engine's file attribute flags back to Windows attributes, for use when setting them on a file.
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


// Opens a file for asynchronous access and returns its size, attributes and write time; the size is 0 unless
// the file is opened for reading. Returns 0 on success or an error code. lastWriteTime only holds the high half
// of the Windows file time. Append access is not supported.
int TFileDiscAccess::Open(EStdFileAccess AccessMode, const char* pFilename, unsigned int& size, unsigned int& lastWriteTime, int& attributes, TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbd380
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




























// Closes the file's handle. Returns 0 on success and -1 on failure, and stores the same value in the file data.
int TFileDiscAccess::Close(TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbd670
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








// Starts reading from the given offset and returns at once; m_isBusy is cleared when the read completes.
// numBytes must be a multiple of 2048. Returns 0 if the read was started, otherwise -1.
int TFileDiscAccess::ReadAsync(TAsyncFileData* pFileData, unsigned int offset, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x10cbd7b0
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


















// Starts writing at the current offset, advances the offset and returns at once. m_isBusy is cleared when the
// write completes. Returns 0 if the write was started, otherwise -1.
int TFileDiscAccess::WriteAsync(TAsyncFileData* pFileData, unsigned int numBytes, void* pBuffer) // FUNCTION: SHH 0x10cbdd10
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











// Sets a file's attributes from the engine's flags. Always returns 0; a failure (-1) is only stored in the file
// data's result.
int TFileDiscAccess::SetAttributes(const char* pFilename, unsigned int attrToSet, TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbdfe0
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










// Renames or moves a file, replacing any file that already has the new name. Returns 0 on success; a failure
// asserts and returns -1.
int TFileDiscAccess::Rename(const char* pFilename, const char* pNewName, TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbe0d0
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






// Copies a file; a failure asserts and returns -1. The overwrite flag acts in reverse: it is passed as the
// Windows "fail if the target exists" argument.
int TFileDiscAccess::Copy(const char* pFromFile, const char* pToFile, bool overwrite, TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbe220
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







// Deletes a file. Returns 0 on success and -1 on failure, for example when the file does not exist.
int TFileDiscAccess::Delete(const char* pFilename, TAsyncFileData* pFileData) // FUNCTION: SHH 0x10cbe370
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









// Moves the file position by numBytes relative to where it is now. The return value is unreliable: landing on
// position 0 gives -1, and a failed seek gives 0.
int TFileDiscAccess::SetFilePointerSync(TAsyncFileData* pFileData, int numBytes) // FUNCTION: SHH 0x10cbe450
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








// Returns the default root folder for game files, which is empty on PC.
char* StdOSFile::GetHostRoot() // FUNCTION: SHH 0x10cbe5a0
{
	return "";
}
// Copies the root path and makes sure that it ends with a backslash; the rest is left unchanged.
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





// Copies the process's current working directory into the buffer, which holds buffSize characters.
void StdOSFile::GetCurrentWorkingDirectory(char* pBuffer, int buffSize) // FUNCTION: SHH 0x10cbe610
{
	_getcwd(pBuffer, buffSize);




}





// Returns the size in bytes of an open file, or -1 on failure. Sizes above 2 GB do not fit.
int StdOSFile::GetFileLength(void* fp) // FUNCTION: SHH 0x10cbe630
{
	int size = GetFileSize(fp, 0);
	return size;










}





// Returns the size in bytes of the named file, or -1 if it cannot be opened.
int StdOSFile::GetFileLength(const char* pName) // FUNCTION: SHH 0x10cbe650
{
	HANDLE fileHandle = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (!fileHandle || fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD error = GetLastError();
		if (IsDirtyDiscError(error)) {}
		return -1;
	}

	int size = GetFileSize(fileHandle, 0);
	CloseHandle(fileHandle);
	return size;





}





// Returns true if a file or folder with this name exists. bHdd is not used on PC.
bool StdOSFile::Exists(const char* pName, bool bHdd) // FUNCTION: SHH 0x10cbe6c0
{
	return _access(pName, 0) != -1;











}





// Returns true once the read position has reached the end of the file.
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




// Opens the file, reads up to size bytes into pData and closes it again. Returns 0 on success,
// ERROR_FILE_NOT_FOUND if it cannot be opened and -1 if the read fails. A file shorter than size still counts
// as a success.
int StdOSFile::ReadFileIntoBuffer(const char* pName, void* pData, int size) // FUNCTION: SHH 0x10cbe720
{
	int result = 0;
	HANDLE fileHandle = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (fileHandle == INVALID_HANDLE_VALUE)
	{
		DWORD dwError = GetLastError();
		result = ERROR_FILE_NOT_FOUND;
	}
	else
	{
		DWORD nRead;
		BOOL didRead = ReadFile(fileHandle, pData, size, &nRead, 0);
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




// Opens a file for synchronous access and returns its handle, or 0 on failure. Write and append need an
// existing file, create replaces an old one, and append starts at the end. bHdd is not used on PC.
void* StdOSFile::Open(EStdFileAccess AccessMode, const char* pName, bool bHdd) // FUNCTION: SHH 0x10cbe7b0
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
		if (IsDirtyDiscError(error)) {}
	}
	if (AccessMode == AppendAccess)
		Seek(fileHandle, SeekPosEnd, 0);
	return fileHandle;
































}








// Closes a handle returned by Open().
void StdOSFile::Close(void* fileHandle) // FUNCTION: SHH 0x10cbe8b0
{
	CloseHandle(fileHandle);



}





// Locks the file, up to its first 4 GB, so that no other process can access it. Returns false if the lock is
// refused.
bool StdOSFile::Lock(void* fileHandle) // FUNCTION: SHH 0x10cbe8c0
{
	if (!LockFile(fileHandle, 0, 0, MAXDWORD, 0))
	{
		DWORD error = GetLastError();
		return false;
	}
	return true;




}




// Releases the lock taken by Lock(). Returns false if the file was not locked.
bool StdOSFile::Unlock(void* fileHandle) // FUNCTION: SHH 0x10cbe8f0
{
	if (!UnlockFile(fileHandle, 0, 0, MAXDWORD, 0))
	{
		DWORD error = GetLastError();
		return false;
	}
	return true;




}




// Moves the file position relative to the start, the current position or the end. Returns the new position from
// the start of the file, or -1 on failure.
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






// Stores the current file position in Pos. Returns 0 on success or the Windows error code.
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




// Reads up to numBytes and waits for the result. Returns 0 on success or the Windows error code. A read that
// stops early at the end of the file is not reported.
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




// Writes numBytes and waits until they are written. Returns 0 on success or the Windows error code.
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
// Returns when the open file was last written, in seconds since 1970, or 0 if it is not found.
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
// Returns when the named file was last written, in seconds since 1970, or 0 if it is not found.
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
// Returns the last write time as a 64-bit file time: local if pFileData is given, else UTC; 0 if not found.
__int64 StdOSFile::TimeAndDate(const char* pFilename, FileData* pFileData) // FUNCTION: SHH 0x10cbeb00
{
	__int64 fileTime;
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
	fileTime = (static_cast<__int64>(findData.ftLastWriteTime.dwHighDateTime) << 32) + findData.ftLastWriteTime.dwLowDateTime;
	return fileTime;








}
// Returns true if the file is read-only; false also when the file does not exist.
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
// Renames or moves a file, replacing any file that already has the new name. Returns true on success.
bool StdOSFile::Rename(const char* pFilename, const char* pNewName) // FUNCTION: SHH 0x10cbed40
{
	return MoveFileExA(pFilename, pNewName, MOVEFILE_REPLACE_EXISTING) != FALSE;
}
// Copies a file. Returns false on failure, including when the copy exists and bOverwrite is false.
bool StdOSFile::Copy(const char* pFilename, const char* pCopyName, bool bOverwrite) // FUNCTION: SHH 0x10cbed60
{
	return CopyFileA(pFilename, pCopyName, !bOverwrite) != FALSE;

}
// Deletes a file. Returns true on success.
bool StdOSFile::Delete(const char* pFilename) // FUNCTION: SHH 0x10cbed90
{
	return DeleteFileA(pFilename) != FALSE;
}

// Starts a file search with the engine's exception handling switched off. Returns -1 if nothing matches.
int StdOSFile::FindFirst(const char* pszFilename, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x10cbedb0
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int handle = _findfirst64i32(pszFilename, pFindData);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return handle;
}
// Gets the next match of a file search, with exception handling switched off. Returns 0 if there is one.
int StdOSFile::FindNext(int nHandle, _finddata64i32_t* pFindData) // FUNCTION: SHH 0x10cbedf0
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int result = _findnext64i32(nHandle, pFindData);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return result;
}


// Ends a file search and frees its handle, with the engine's exception handling switched off during the call.
// Returns 0 on success.
int StdOSFile::FindClose(int nHandle) // FUNCTION: SHH 0x10cbee30
{
	bool enabled = TExceptionHandlerBase::IsExceptionHandlingEnabled();
	TExceptionHandlerBase::EnableExceptionHandling(false);
	int result = _findclose(nHandle);
	TExceptionHandlerBase::EnableExceptionHandling(enabled);
	return result;
}
