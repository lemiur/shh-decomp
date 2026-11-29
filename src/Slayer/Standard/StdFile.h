#ifndef STDFILE_H
#define STDFILE_H

#include "StdArchive.h"
#include "StdDynArray.h"
#include "StdString.h"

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

namespace StdFile
{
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


struct TConstraintTime;
struct TConstraintBuffer;

struct TEIFFChunkHeader
{
	char achId[5];
	unsigned char pad; // Reserved byte in the EIFF chunk header.
	unsigned char uiPlatform;
	unsigned char uiFlags;
	unsigned int engineVersionNumber;
	unsigned int sizeOfData;
};

struct TArchiveWriteFile : public TArchive
{
	TArchiveWriteFile(const TStdFileHandle* const& fileHandle, bool bReset);

	virtual ~TArchiveWriteFile();
	virtual bool IsReading();
	virtual void SetRequiresEndianSwap(bool requiresSwap);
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
	virtual void MarkSkip(bool __formal);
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

struct TArchiveReadFile : public TArchive
{
	TArchiveReadFile(const TStdFileHandle* const& fileHandle, bool bReset);

	virtual ~TArchiveReadFile();
	virtual bool IsReading();
	virtual void SetRequiresEndianSwap(bool requiresSwap);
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
	virtual void MarkPushLocation();
	virtual void MarkPopLocation();
	virtual void MarkSkip(bool ignore);
	unsigned int GetCurrentChunkSize();
	void SetFakeSize(int size, int pos);
	void SetFakeName(const TString& name);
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

namespace StdFile
{
	bool Exists(const char* pFilename, bool bAllowDirectory);
}

#endif
