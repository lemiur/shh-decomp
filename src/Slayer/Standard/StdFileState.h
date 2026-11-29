#ifndef STDFILESTATE_H
#define STDFILESTATE_H

#include "StdFileRequest.h"
#include "compression/Compression.h"

enum ESeekDirection
{
	SeekDirectionNone = 0,
	SeekDirectionForward = 1,
	SeekDirectionBackward = 2,
};

struct TFileState
{
	TFileState();
	void Reset();
	void Initialize(unsigned int referenceId, const char* pFilename, TAsyncFileData* pAsyncFileData);
	void SetReadParams(unsigned int buffSize, unsigned char* pBuff1, unsigned char* pBuff2);
	unsigned int VirtualOffset();
	unsigned char*& FrontSerializeBuffer();
	unsigned char*& BackSerializeBuffer();
	void SwapBuffers();
	int& FrontSerializeBufferId();
	int& BackSerializeBufferId();
	void (*m_callback)(StdFileCallbackResults&, void*);
	void* m_pCallbackData;
	char m_filename[256];
	EAsyncFileOperation m_AsyncOp;
	int m_lastError;
	EStdFileAccess m_Access;
	bool m_bRetainState;
	bool m_bPollResult;
	unsigned int m_lastWriteTime;
	int m_fileAttributes;
	bool m_dirty;
	volatile bool m_ready; // hardware: volatile qualification recorded in the PDB
	volatile bool m_isDangling; // hardware: volatile qualification recorded in the PDB
	TAsyncFileData* m_pAsyncFileData;
	unsigned int m_referenceId;
	unsigned int m_fileSize;
	unsigned int m_fileOffset;
	unsigned int m_packSize;
	unsigned int m_packOffset;
	bool m_bResetForCompressedFile;
	unsigned int m_ucFileSize;
	unsigned int m_ucFilePosStart;
	unsigned int m_ucFilePosEnd;
	unsigned int m_ucBlockOffset;
	unsigned int m_ucBufferOffset;
	ECompressionMethod m_CompressionType;
	unsigned int m_backBufferIdx;
	unsigned char* m_pBuffers[2];
	int m_bufferId[2];
	unsigned char* m_pCurrBuffer;
	bool m_bPreloadStarted;
	bool m_bDoubleBufferReads;
	ESeekDirection m_SeekDirection;
	unsigned int m_nextBlockFileOffset;
	unsigned int m_blockSize;
	unsigned int m_availableNext;
	unsigned int m_currBlockStart;
	unsigned int m_currBlockOffset;
	unsigned int m_currBlockAvailBytes;
	bool m_dataPreloaded;
};

struct TFileStateTable
{
	TFileStateTable();
	TFileState& operator[](unsigned int idx);
	void Insert(unsigned int referenceId, const char* pFilename, TAsyncFileData* pAsyncFileData);
	void Remove(unsigned int referenceId);
	int FindEntry(unsigned int referenceId);
	bool IsBusy(unsigned int referenceId);
	void CleanDanglingStates();
private:
	int FindNextFreeSlot();
	TFileState m_entries[32];
};

#endif
