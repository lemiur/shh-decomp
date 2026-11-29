#ifndef STDFILEPC_H
#define STDFILEPC_H

#include "../../Standard/StdFile.h"

struct SystemTimestamp
{
	short Year;
	short Month;
	short DayOfWeek;
	short Day;
	short Hour;
	short Minute;
	short Second;
	short Milliseconds;
};

struct FileData
{
	unsigned int attrib;
	SystemTimestamp create;
	SystemTimestamp access;
	SystemTimestamp write;
	unsigned int size;
	char name[256];
};

bool IsDirtyDiscError(int error);
void DiskEjected();

namespace StdOSFile
{
	char* GetHostRoot();
	void ConvertPathSeparators(const char* pRoot, char* pConverted, unsigned int rootLen);
	void GetCurrentWorkingDirectory(char* pBuffer, int buffSize);
	int GetFileLength(void* fp);
	int GetFileLength(const char* pName);
	bool Exists(const char* pName, bool bHdd);
	bool IsEOF(void* fileHandle);
	int ReadFileIntoBuffer(const char* pName, void* pData, int size);
	void* Open(EStdFileAccess AccessMode, const char* pName, bool bHdd);
	void Close(void* fileHandle);
	bool Lock(void* fileHandle);
	bool Unlock(void* fileHandle);
	int Seek(void* fileHandle, EStdFileSeekMode SeekMode, int offset);
	int Tell(void* fileHandle, unsigned int& Pos);
	int ReadSync(void* fileHandle, unsigned int numBytes, void* pBuffer);
	int WriteSync(void* fileHandle, unsigned int numBytes, void* pBuffer);
	unsigned int TimeAndDate(const TStdFileHandle* fileHandle);
	unsigned int TimeAndDate(const char* pFilename);
	__int64 TimeAndDate(const char* pFilename, FileData* pFileData);
	bool GetReadOnly(const char* pFilename);
	bool SetReadOnly(const char* pFilename, bool bReadOnly);
	bool Rename(const char* pFilename, const char* pNewName);
	bool Copy(const char* pFilename, const char* pCopyName, bool bOverwrite);
	bool Delete(const char* pFilename);
	int FindFirst(const char* pszFilename, _finddata64i32_t* pFindData);
	int FindNext(int nHandle, _finddata64i32_t* pFindData);
	int FindClose(int nHandle);
}

#endif
