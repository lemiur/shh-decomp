#ifndef STDFILE_H
#define STDFILE_H

#include "StdArchive.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "compression/Compression.h"

enum EStdFileAccess
{
	ReadAccess = 0,
	WriteAccess = 1,
	CreateAccess = 2,
	AppendAccess = 3
};

enum EStdFileSeekMode
{
	SeekPosStart = 0,
	SeekPosCurr = 1,
	SeekPosEnd = 2
};

struct TStdFileHandle;
struct _finddata64i32_t;
struct FileData;
struct StdFileCallbackResults;

namespace StdFile
{
	unsigned int Pos(const TStdFileHandle* fileHandle);
	bool Eof(const TStdFileHandle* fileHandle);
	int QueryBytesRead(const TStdFileHandle* fileHandle, bool reset);
	unsigned int TimeAndDate(const TStdFileHandle* fileHandle);
	unsigned int TimeAndDate(const char* pFilename);
	__int64 TimeAndDate(const char* pFilename, FileData* pFileData);
	unsigned int Length(const TStdFileHandle* fileHandle);
	int Length(const char* pFilename);
	bool GetReadOnly(const char* pFilename);
	bool SetReadOnly(const char* pFilename, bool setTrue);
	bool Rename(const char* curName, const char* newName);
	bool Copy(const char* curName, const char* newName, bool overwrite);
	bool Delete(const char* pFilename);
	bool ReadAll(const char* pFilename, void*& pData, int& size, int maxSize);
	const TStdFileHandle* AsyncOpen(EStdFileAccess AccessMode, const char* pRelativePath, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData);
	int AsyncSeek(const TStdFileHandle* fileHandle, EStdFileSeekMode SeekPos, int offset, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData);
	int SetFileCompressionType(const TStdFileHandle* fileHandle, ECompressionMethod Type);
	int AsyncRead(const TStdFileHandle* fileHandle, unsigned int buffSize, void* pBuff, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData);
	int AsyncWrite(const TStdFileHandle* fileHandle, int buffSize, void* pBuff, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData);
	int Seek(const TStdFileHandle* fileHandle, EStdFileSeekMode SeekPos, int offset);
	void Init(const char* pRoot);
	void ShutDown();
	int SetPackMode(const TStdFileHandle* fileHandle, bool bEnable); int SetStreamedMode(const TStdFileHandle* fileHandle, bool bEnable);
	void AsyncClose(const TStdFileHandle* fileHandle, void (*callback)(StdFileCallbackResults&, void*), unsigned int priority, void* pCallbackData);
	bool AsyncIsBusy(const TStdFileHandle* fileHandle);
	const char* GetFilePath(const TStdFileHandle* fileHandle);
	void SetRoot(const char* pRoot);
	void ShutdownAsyncDiscAccessThread();
	int FindFirst(const char* filespec, _finddata64i32_t* pInfo);
	int FindNext(int handle, _finddata64i32_t* pInfo);
	int FindClose(int handle);
	const TStdFileHandle* MemoryFileOpen(EStdFileAccess accessMode, const unsigned char* pMemoryFile, unsigned int size);
	int GetError(const TStdFileHandle* fileHandle);
	const TStdFileHandle* Open(EStdFileAccess FileAccess, const char* pRelativePath, bool bHdd);
	void Close(const TStdFileHandle* fileHandle);
	int Serialize(const TStdFileHandle* fileHandle, int size, void* data);
	void MemoryFileGetData(const TStdFileHandle* fileHandle, unsigned char*& pData, unsigned int& size);
	const unsigned char* MemoryFileQueryData(const TStdFileHandle* fileHandle);
	void MemoryFileClose(const TStdFileHandle* fileHandle);
}


struct TConstraintTime
{
	float duration;
	unsigned __int64 startMark;
};

struct TConstraintBuffer
{
	void* pBuffer;
	unsigned int fileSize;
	unsigned int bufferSize;
	unsigned int pos;
	unsigned int offset;
	unsigned int bytesRead;
	unsigned int numSerializeOps;
};

struct TEIFFFileDependency
{
	int resourceType;
	char name[64];
};

struct TEIFFChunkHeader
{
	char achId[5];
	unsigned char pad; // Reserved byte in the EIFF chunk header.
	unsigned char uiPlatform;
	unsigned char uiFlags;
	unsigned int engineVersionNumber;
	unsigned int sizeOfData;
};

namespace StdFile
{
	bool Exists(const char* pFilename, bool bAllowDirectory);
}

struct TArchiveMark
{
	TArchiveMark();
	TArchiveMark(unsigned int offset);

	unsigned int m_mark;
	unsigned int m_offset;
};



























struct TArchiveReadFile : public TArchive
{
	TArchiveReadFile(const TStdFileHandle* const& fileHandle, bool bReset);
	virtual ~TArchiveReadFile();
	virtual bool IsReading();
	virtual void SetRequiresEndianSwap(bool requiresSwap) { m_requiresEndianSwap = requiresSwap; } // FUNCTION: SHH 0x100aafb0
	virtual bool GetRequiresEndianSwap() const;
	virtual TArchive& operator<<(bool& v);
	virtual TArchive& operator<<(int& v);
	virtual TArchive& operator<<(unsigned int& v);
	virtual TArchive& operator<<(char& v);
	virtual TArchive& operator<<(unsigned char& v);
	virtual TArchive& operator<<(short& v);
	virtual TArchive& operator<<(unsigned short& v);
	virtual TArchive& operator<<(float& v);
	virtual TArchive& operator<<(double& v);
	virtual TArchive& operator<<(unsigned __int64& v);
	virtual TArchive& operator<<(char*& v);
	virtual void Serialize(void* pBuffer, int len);
	virtual bool Tag(const char* value);
	virtual void LabelBegin(const char* value);
	virtual void LabelEnd();
	virtual void Flush();
	virtual unsigned int Pos();
	virtual unsigned int Length();
	virtual bool Eof();
	virtual bool SeekPosition(int offset);
	virtual const char* GetName();
	virtual int SizePush();
	virtual int SizePop();
	virtual bool IsFileEIFF();
	virtual void BeginEIFFMode();
	virtual void EndEIFFMode();
	virtual void ChunkBegin(const char* pachId, unsigned int engineVersion, unsigned char uiPlatform, bool bWillContainChunks);
	virtual void ChunkEnd(const char* pachId);
	virtual void FileDependencies(int& nFileDependency, TEIFFFileDependency*& dFileDependency);
	virtual void MarkPushLocation() { ASSERT(FALSE); } // FUNCTION: SHH 0x100aafd0
	virtual void MarkPopLocation() { ASSERT(FALSE); } // FUNCTION: SHH 0x100ab000
	virtual void MarkSkip(bool ignore);
	unsigned int GetCurrentChunkSize();
	void SetFakeSize(int size, int pos);
	void SetFakeName(const TString& name) { m_fakeName = name; }
	void SetSerializeTimeConstraint(float Duration, TConstraintTime* pConstraintTime);
	void SetSerializeBufferConstraint(void* pBuffer, unsigned int FileSize, unsigned int BufferSize, TConstraintBuffer* pConstraintFixedBuffer);
	void ConstrainSerializeToBuffer(void* pOutputBuffer, int bytesToRead, TConstraintBuffer& Stream);
	void ConstrainSerializeToTime(TConstraintTime& Time);
	const TStdFileHandle* GetFileHandle();
protected:
	const TStdFileHandle* m_fileHandle;
	TArray<unsigned int> aPosList;
	TArray<TEIFFChunkHeader> m_ChunkHeadersStack;
	TArray<unsigned __int64> m_ChunkHeadersPositionStack;
	bool m_iffMode;
	bool m_requiresEndianSwap;
	int m_fakeSize;
	int m_fakeOffset;
	TString m_fakeName;
	TConstraintBuffer* m_pConstraintBuffer;
	TConstraintTime* m_pConstraintTime;

};

struct TArchiveGetSize : public TArchive
{
	TArchiveGetSize();
	virtual ~TArchiveGetSize();
	virtual bool IsReading();
	virtual TArchive& operator<<(bool&);
	virtual TArchive& operator<<(int&);
	virtual TArchive& operator<<(unsigned int&);
	virtual TArchive& operator<<(char&);
	virtual TArchive& operator<<(unsigned char&);
	virtual TArchive& operator<<(short&);
	virtual TArchive& operator<<(unsigned short&);
	virtual TArchive& operator<<(float&);
	virtual TArchive& operator<<(double&);
	virtual TArchive& operator<<(unsigned __int64&);
	virtual TArchive& operator<<(char*&);
	virtual void Serialize(void*, int);
	virtual bool Tag(const char*);
	virtual void LabelBegin(const char*);
	virtual void LabelEnd();
	virtual void Flush();
	virtual unsigned int Pos();
	virtual unsigned int Length();
	virtual bool SeekPosition(int offset);
	virtual const char* GetName();
	virtual int SizePush();
	virtual int SizePop();
	virtual void MarkPushLocation();
	virtual void MarkPopLocation();
	virtual void MarkSkip(bool);
	virtual bool IsFileEIFF();
	virtual void BeginEIFFMode();
	virtual void ChunkBegin(const char*, unsigned int, unsigned char, bool);
	virtual void ChunkEnd(const char*);
	virtual void EndEIFFMode();
	virtual void FileDependencies(int&, TEIFFFileDependency*&);

	int size;
};








struct TArchiveWriteFile : public TArchive
{
	TArchiveWriteFile(const TStdFileHandle* const& fileHandle, bool bReset);

	virtual ~TArchiveWriteFile();
	virtual bool IsReading();
	virtual void SetRequiresEndianSwap(bool requiresSwap) { m_requiresEndianSwap = requiresSwap; } // FUNCTION: SHH 0x100ab160
	virtual bool GetRequiresEndianSwap() const;
	virtual TArchive& operator<<(bool& v);
	virtual TArchive& operator<<(int& v);
	virtual TArchive& operator<<(unsigned int& v);
	virtual TArchive& operator<<(char& v);
	virtual TArchive& operator<<(unsigned char& v);
	virtual TArchive& operator<<(short& v);
	virtual TArchive& operator<<(unsigned short& v);
	virtual TArchive& operator<<(float& v);
	virtual TArchive& operator<<(double& v);
	virtual TArchive& operator<<(unsigned __int64& v);
	virtual TArchive& operator<<(char*& v);
	virtual TArchive& operator<<(const char* v);
	virtual void Serialize(void* pBuffer, int len);
	virtual bool Tag(const char* value);
	virtual void LabelBegin(const char* value);
	virtual void LabelEnd();
	virtual void Flush();
	virtual unsigned int Pos();
	virtual unsigned int Length();
	virtual bool SeekPosition(int offset);
	virtual const char* GetName();
	virtual int SizePush();
	virtual int SizePop();
	virtual bool IsFileEIFF();
	virtual void BeginEIFFMode();
	virtual void BeginEIFFMode(unsigned int engineVersion);
	virtual void EndEIFFMode();
	virtual void ChunkBegin(const char* pachId, unsigned int engineVersion, unsigned char uiPlatform, bool bWillContainChunks);
	virtual void ChunkEnd(const char* padhId);
	virtual void FileDependencies(int& nFileDependency, TEIFFFileDependency*& dFileDependency);
	virtual void MarkPushLocation();
	virtual void MarkPopLocation();
	virtual void MarkSkip(bool) { ASSERT(FALSE); } // FUNCTION: SHH 0x100ab1a0
protected:
	const TStdFileHandle* m_fileHandle;
	bool m_requiresEndianSwap;
	struct TChunkStackEntry
{
		char buffer[8];
		int position;
	};
	TArray<unsigned int> aPosList;
	TArray<unsigned int> m_markStack;
	TArray<TArchiveWriteFile::TChunkStackEntry> m_ChunkHeadersPositionStack;
	bool m_iffMode;

};



#endif
