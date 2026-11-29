#ifndef STDFILEDISCACCESS_H
#define STDFILEDISCACCESS_H

#include "StdFileRequest.h"
#include "StdFileReadBuffer.h"

struct TFileState;
struct TSynchronizationEvent;

struct TDiscAccessThread
{
	TDiscAccessThread();
	static unsigned long AsyncDiscAccessThread(void* pData);
	static void Shutdown();

private:
	TSynchronizationEvent* m_events[2];
	static bool m_shutdownThread;
};

struct TFileDiscAccess
{
	TFileDiscAccess();
	~TFileDiscAccess();
	void InsertRequest(TFileRequest& newEntry);
	void RemoveRequest();
	bool HaveQueuedRequest(int requestId);
	void ParseRequestTable();
	bool HaveRegisteredProcess();
	void UpdateCurrentProcess();
	void RegisterNextOp();
	void UpdateLifetimes();
	void OnMapUnload();
	unsigned long (*GetThreadProc())(void*);
	void* GetThreadClass();
	inline const bool& IsResetting() const { return m_bResetting; }
private:
	TFileState& GetCurrentRequestFileState();
	int LoadBlock();
	void SeekStart(unsigned int offset);
	void SeekCur(int offset);
	void SeekEnd(unsigned int offset);
	void ForwardBlocks(TFileState& fileState);
	void RewindBlocks(TFileState& fileState);
	int Serialize(unsigned int numBytes, unsigned char* pBuffer);
	int SerializeRead(TFileState& fileState, unsigned int bytesToRead, unsigned char* pBuffer);
	int SerializeCompressedRead(TFileState& fileState, unsigned int bytesToRead, unsigned char* pBuffer);
	int SerializeWrite(TFileState& fileState, unsigned int bytesToWrite, unsigned char* pBuffer);
	int OpenMemFile(unsigned int openMode, unsigned char* pMemoryFile, unsigned int size, void* fileHandle);
	int CloseMemFile(void* fileHandle);
	int ReadMemFile(void* fileHandle, unsigned int offset, unsigned int numBytes, void* pBuffer);
	int WriteMemFile(void* fileHandle, unsigned int numBytes, void* pBuffer);
	int SetMemFilePointer(void* fileHandle, int numBytes);
	void SyncMemWriteFile(void* fileHandle, unsigned char* pMemoryFile);
	int Open(EStdFileAccess AccessMode, const char* pFilename, unsigned int& size, unsigned int& lastWriteTime, int& attributes, TAsyncFileData* pFileData);
	int Close(TAsyncFileData* pFileData);
	int ReadAsync(TAsyncFileData* pFileData, unsigned int offset, unsigned int numBytes, void* pBuffer);
	int WriteAsync(TAsyncFileData* pFileData, unsigned int numBytes, void* pBuffer);
	unsigned int ConvertToStdFileAttributes(unsigned int systemAttr);
	unsigned int ConvertFromStdFileAttributes(unsigned int stdFileAttr);
	int SetAttributes(const char* pFilename, unsigned int attrToSet, TAsyncFileData* pFileData);
	int Rename(const char* pFilename, const char* pNewName, TAsyncFileData* pFileData);
	int Copy(const char* pFromFile, const char* pToFile, bool overwrite, TAsyncFileData* pFileData);
	int Delete(const char* pFilename, TAsyncFileData* pFileData);
	int SetFilePointerSync(TAsyncFileData* pFileData, int numBytes);
	TFileRequestTable m_sortedRequestTable;
	TDiscAccessThread* m_pThread;
	TDiscAccessBufferPool m_bufferPool;
	bool m_bResetting; // Name inferred from the PC map-unload path.

};

extern bool gEventSleepFlags[2];
void FileSystemDiscAccessInit();
void FileSystemDiscAccessShutdown();
TFileDiscAccess& FileSystemDiscAccess();

#endif
