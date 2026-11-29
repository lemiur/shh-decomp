#ifndef STDFILEREQUEST_H
#define STDFILEREQUEST_H

#include "StdFile.h"

struct StdFileCallbackResults
{
	int ErrorCode;
	float TimeSpent;
};
struct StdFileAsyncCallbackResults
{
	volatile int ErrorCode; // volatile: X360 PDB asynchronous result member.
	volatile float TimeSpent; // volatile: X360 PDB asynchronous result member.
	volatile bool bOperationComplete; // volatile: X360 PDB asynchronous result member.
}; // sizeof 0xC
struct TAsyncFileData;
struct TMutex;

enum EAsyncFileOperation
{
	AsyncFileOperationUnknown = 0,
	AsyncFileOpen = 1,
	AsyncFileSeek = 2,
	AsyncFileRead = 3,
	AsyncFileWrite = 4,
	AsyncFileClose = 5,
	AsyncFileSetAttributes = 6,
	AsyncFileRename = 7,
	AsyncFileCopy = 8,
	AsyncFileDelete = 9
};

struct TFileRequest
{
	TFileRequest();
	void Initialize(unsigned char priority, int requestId, int referenceId, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	TFileRequest& operator=(const TFileRequest& src);
	TFileRequest* m_pNext;
	TFileRequest* m_pPrev;
	EAsyncFileOperation m_opAction;
	int m_opVariable1;
	int m_opVariable2;
	void* m_opBuffer;
	void (*m_callback)(StdFileCallbackResults&, void*);
	void* m_pCallbackData;
	bool m_bRetainFileState;
	bool m_bPollResult;
	bool m_occupied;
	TAsyncFileData* m_pAsyncFileData;
	int m_id;
	char m_filename[256];
	EStdFileAccess m_AccessMode;
	bool m_bDoubleBufferReads;
	bool m_bIsCompressed;
	unsigned char m_priority;
	unsigned int m_referenceId;
	float m_lifespan;
};

struct TFileRequestTable
{
	TFileRequestTable();
	~TFileRequestTable();
	TFileRequest& operator[](unsigned int idx);
	TFileRequest* FindFreeEntry();
	void Insert(TFileRequest* pNewRequest, bool insertSorted);
	int InsertOpen(const char* pFilename, EStdFileAccess AccessMode, unsigned char priority, int& referenceId, TAsyncFileData* pFileData, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	int InsertClose(int referenceId, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	int InsertSeek(int referenceId, EStdFileSeekMode SeekMode, int offset, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	int InsertRead(int referenceId, unsigned int buffSize, void* pBuff, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	int InsertWrite(int referenceId, unsigned int buffSize, void* pBuff, unsigned char priority, void (*callback)(StdFileCallbackResults&, void*), void* pCallbackData);
	void Remove(int requestId);
	bool EntryExists(int requestId);
	bool HaveEntries();
	void Init();
	void OnMapUnload();
	void Destroy();
private:
	TMutex* m_pMutex;
	unsigned int m_referenceIdxCounter;
	unsigned int m_requestIdxCounter;
	TFileRequest m_entryPool[16];
	TFileRequest* m_pEntries;
	TFileRequest* m_pLastEntry;

};

#endif
