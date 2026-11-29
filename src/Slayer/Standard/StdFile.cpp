// flags: /O2 /Ob2
#include "StdFile.h"
#include "StdDynArray.hpp"
#include "StdAssert.h"
#include "StdTimer.h"
#include "StdTrivialMemoryPool.h"
#include "../StdOS/StdThreading.h"
#include <string.h>

namespace
{
	const unsigned int BOOL_BYTE_VERSION = 0x000b0008; // Name inferred from the one-byte bool format.
	const unsigned int MARK = 0xbeef;
}
void SwapEndian2(void* pData) // FUNCTION: SHH 0x100a80c0
{
	unsigned char* data = static_cast<unsigned char*>(pData);
	unsigned char first = data[0];
	data[0] = data[1];
	data[1] = first;
}

void SwapEndian4(void* pData) // FUNCTION: SHH 0x100a80e0
{
	unsigned char* data = static_cast<unsigned char*>(pData);
	unsigned char first = data[0];
	data[0] = data[3];
	data[3] = first;
	unsigned char second = data[1];
	data[1] = data[2];
	data[2] = second;
}



void SwapEndian(void* pAddress, int nByte) // FUNCTION: SHH 0x100a8170
{
	ASSERT(nByte > 1 && ((nByte & 1) == 0));

	unsigned char* pFirst = static_cast<unsigned char*>(pAddress);
	unsigned char* pLast = pFirst + nByte - 1;
	do
	{
		unsigned char tmp = *pFirst;
		*pFirst++ = *pLast;
		*pLast-- = tmp;
	} while (pFirst < pLast);
}





TArchiveReadFile::TArchiveReadFile(const TStdFileHandle* const& fileHandle, bool bReset) // FUNCTION: SHH 0x100aae50
{
	m_fileHandle = fileHandle;

	if (bReset)
	{
		StdFile::Seek(m_fileHandle, SeekPosStart, 0);
	}

	m_iffMode = false;
	m_requiresEndianSwap = false;
	m_fakeSize = StdFile::Length(m_fileHandle);
	m_fakeOffset = 0;
	m_pConstraintBuffer = 0;
	m_pConstraintTime = 0;
}















TArchiveReadFile::~TArchiveReadFile() // FUNCTION: SHH 0x100ac290
{
	if (aPosList.Length())
		SizePop();
}








const char* TArchiveReadFile::GetName() // FUNCTION: SHH 0x100a81e0
{
	if (m_fakeName.IsEmpty())
		return StdFile::GetFilePath(m_fileHandle);
	return *m_fakeName;
}

bool TArchiveReadFile::IsReading() // FUNCTION: SHH 0x100a8220
{
	return true;
}
TArchive& TArchiveReadFile::operator<<(bool& v) // FUNCTION: SHH 0x100a8230
{
	if (version >= BOOL_BYTE_VERSION && version != static_cast<unsigned int>(-1))
	{
		Serialize(&v, sizeof(v));
	}
	else
	{
		unsigned int data;
		Serialize(&data, sizeof(data));
		v = data != 0;
	}

	return *this;
}
TArchive& TArchiveReadFile::operator<<(int& v) // FUNCTION: SHH 0x100a82a0
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian4(&v);
	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned int& v) // FUNCTION: SHH 0x100a82f0
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian4(&v);
	return *this;
}
TArchive& TArchiveReadFile::operator<<(char& v) // FUNCTION: SHH 0x100a8340
{
	Serialize(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned char& v) // FUNCTION: SHH 0x100a8360
{
	Serialize(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(short& v) // FUNCTION: SHH 0x100a8380
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian2(&v);
	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned short& v) // FUNCTION: SHH 0x100a83c0
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian2(&v);
	return *this;
}
TArchive& TArchiveReadFile::operator<<(float& v) // FUNCTION: SHH 0x100a8400
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian4(&v);
	return *this;
}
TArchive& TArchiveReadFile::operator<<(double& v) // FUNCTION: SHH 0x100a8450
{
	Serialize(&v, sizeof(v));

	if (m_requiresEndianSwap)
		SwapEndian(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned __int64& v) // FUNCTION: SHH 0x100a84a0
{
	Serialize(&v, sizeof(v));

	return *this;
}

TArchive& TArchiveReadFile::operator<<(char*& v) // FUNCTION: SHH 0x100a84c0
{
	Serialize(v, StrLen(v));

	return *this;
}


void TArchiveReadFile::SetSerializeTimeConstraint(float Duration, TConstraintTime* pConstraintTime) // FUNCTION: SHH 0x100a8500
{
	m_pConstraintTime = pConstraintTime;

	m_pConstraintTime->duration = Duration;
	m_pConstraintTime->startMark = TTimerManager::GetClocks();
}



void TArchiveReadFile::SetSerializeBufferConstraint(void* pBuffer, unsigned int FileSize, unsigned int BufferSize, TConstraintBuffer* pConstraintFixedBuffer) // FUNCTION: SHH 0x100a8540
{
	m_pConstraintBuffer = pConstraintFixedBuffer;
	m_pConstraintBuffer->pBuffer = pBuffer;
	m_pConstraintBuffer->fileSize = FileSize;
	m_pConstraintBuffer->bufferSize = BufferSize;
	m_pConstraintBuffer->pos = BufferSize;
	m_pConstraintBuffer->offset = 0;
	m_pConstraintBuffer->bytesRead = 0;
	m_pConstraintBuffer->numSerializeOps = 0;
}


void TArchiveReadFile::ConstrainSerializeToBuffer(void* pOutputBuffer, int bytesToRead, TConstraintBuffer& Stream) // STUB: SHH 0x100a9c70 // The optimized refill and copy select different registers and branches at the buffer limits.
{
	if (bytesToRead <= 0)
		return;

	ASSERTMSG(Stream.pBuffer != NULL, "Trying to constrain serialize to buffer without initializing constraint!");
	++Stream.numSerializeOps;
	char* out = static_cast<char*>(pOutputBuffer);
	char* buffer = static_cast<char*>(Stream.pBuffer);
	if (Stream.pos + bytesToRead <= Stream.bufferSize)
	{
		memcpy(out, buffer + Stream.pos, bytesToRead);
		Stream.pos += bytesToRead;
		return;
	}

	int outputPos = 0;
	do
	{
		if (m_pConstraintTime)
			ConstrainSerializeToTime(*m_pConstraintTime);

		int available = Stream.bufferSize - Stream.pos;
		if (available > 0)
		{
			memcpy(out + outputPos, static_cast<char*>(Stream.pBuffer) + Stream.pos, available);
			Stream.pos += available;
			bytesToRead -= available;
			outputPos += available;
		}

		unsigned int refill = Stream.fileSize - Stream.bytesRead;
		if (refill > Stream.bufferSize)
			refill = Stream.bufferSize;
		StdFile::Serialize(m_fileHandle, refill, Stream.pBuffer);
		Stream.offset = Stream.bytesRead;
		Stream.bytesRead += refill;
		Stream.pos = 0;

		unsigned int count = bytesToRead;
		if (count > Stream.bufferSize)
			count = Stream.bufferSize;
		memcpy(out + outputPos, Stream.pBuffer, count);
		Stream.pos += count;
		bytesToRead -= count;
		outputPos += count;
	} while (Stream.pos + bytesToRead >= Stream.bufferSize);
}















void TArchiveReadFile::ConstrainSerializeToTime(TConstraintTime& Time) // FUNCTION: SHH 0x100a85b0
{
	const float elapsed = TTimerManager::GetClocksDeltaAndConvertMs(Time.startMark) / 1000.0;
	if (elapsed > Time.duration)
	{
		Threading_Sleep(1.0f, false);
		Time.startMark = TTimerManager::GetClocks();
	}
}




void TArchiveReadFile::Serialize(void* pBuffer, int len) // FUNCTION: SHH 0x100a9eb0
{
	if (m_pConstraintBuffer)
	{
		ConstrainSerializeToBuffer(pBuffer, len, *m_pConstraintBuffer);
	}
	else
	{
		if (m_pConstraintTime)
			ConstrainSerializeToTime(*m_pConstraintTime);

		StdFile::Serialize(m_fileHandle, len, pBuffer);
	}
}









































































bool TArchiveReadFile::Tag(const char* value) // STUB: SHH 0x100a8610 // The legacy string branch and early exits still produce a different exception frame.
{
	unsigned int previous = Pos();
	if (Eof())
		return false;

	if (version != static_cast<unsigned int>(-1) && version > 0x0002004a)
	{
		int length = StrLen(value);
		if (length > 128)
			length = 128;
		char szTag[128];
		Serialize(szTag, length);
		if (StrNCmp(value, szTag, length) == 0)
			return true;
		SeekPosition(previous);
		return false;
	}

	TString str;
	*this << str;
	if (StrCmp(value, *str) == 0)
		return true;


















	ASSERTMSG(0, TErrorString("File formats that jump around and seek on the disk are no longer supported (version # = 0x%08X)!  Please update file '%s' with the latest build tools", version, GetName()));
	return false;
}




void TArchiveReadFile::LabelBegin(const char* value) // FUNCTION: SHH 0x100a87e0
{
}
void TArchiveReadFile::LabelEnd() // FUNCTION: SHH 0x100a87f0
{
}
void TArchiveReadFile::Flush() // FUNCTION: SHH 0x100a8800
{
}
unsigned int TArchiveReadFile::Pos() // FUNCTION: SHH 0x100a8810
{
	if (m_pConstraintBuffer)
		return m_pConstraintBuffer->pos + m_pConstraintBuffer->offset;

	return StdFile::Pos(m_fileHandle) - m_fakeOffset;
}





unsigned int TArchiveReadFile::Length() // FUNCTION: SHH 0x100a8850
{
	return m_fakeSize != -1 ? m_fakeSize : StdFile::Length(m_fileHandle);
}

bool TArchiveReadFile::Eof() // FUNCTION: SHH 0x100a8870
{
	if (m_pConstraintBuffer)
		return Pos() >= Length();

	return StdFile::Eof(m_fileHandle);
}






bool TArchiveReadFile::SeekPosition(int offset) // STUB: SHH 0x100a88c0 // The constrained seek loop and unsigned range checks still compile to different control flow.
{
	if (m_pConstraintBuffer)
	{


		ASSERTMSG(offset >= 0, TErrorString("Negative Seek within constraint buffer not currently implemented."));
		ASSERTMSG(offset <= m_pConstraintBuffer->fileSize, TErrorString("Trying to seek past end of file."));
		while (offset < static_cast<int>(m_pConstraintBuffer->offset) ||
		       static_cast<unsigned int>(offset) >= m_pConstraintBuffer->offset + m_pConstraintBuffer->bufferSize)
		{
			unsigned int remaining = offset - m_pConstraintBuffer->bytesRead;
			int skip = 0;
			while (remaining >= m_pConstraintBuffer->bufferSize)
			{
				m_pConstraintBuffer->offset += m_pConstraintBuffer->bufferSize;
				skip += m_pConstraintBuffer->bufferSize;
				remaining -= m_pConstraintBuffer->bufferSize;
				m_pConstraintBuffer->bytesRead += m_pConstraintBuffer->bufferSize;
			}
			if (skip > 0)
				StdFile::Seek(m_fileHandle, SeekPosCurr, skip + m_fakeOffset);

			m_pConstraintBuffer->offset = m_pConstraintBuffer->bytesRead;
			unsigned int count;
			if (m_pConstraintBuffer->fileSize > m_pConstraintBuffer->bytesRead + m_pConstraintBuffer->bufferSize)
			{
				count = m_pConstraintBuffer->bufferSize;
				m_pConstraintBuffer->bytesRead += count;
			}
			else
			{
				count = m_pConstraintBuffer->fileSize - m_pConstraintBuffer->bytesRead;
				m_pConstraintBuffer->bytesRead = m_pConstraintBuffer->fileSize;
			}
			StdFile::Serialize(m_fileHandle, count, m_pConstraintBuffer->pBuffer);
		}
		m_pConstraintBuffer->pos = offset - m_pConstraintBuffer->offset;
	}
	else
	{
		StdFile::Seek(m_fileHandle, SeekPosStart, offset + m_fakeOffset);
	}
	return true;
}




































int TArchiveReadFile::SizePush() // FUNCTION: SHH 0x100ac340
{
	unsigned int pos = Pos();
	unsigned int nSize = 0;
	*this << nSize;
	aPosList.Add(pos + nSize);
	return pos + nSize;
}



int TArchiveReadFile::SizePop() // FUNCTION: SHH 0x100ab6e0
{
	ASSERTMSG(aPosList.Length(), TErrorString("Write archive pop does not have a push."));
	int index = aPosList.Length() - 1;
	unsigned int pos = Pos();
	unsigned int target = aPosList.At(index);
	if (pos != target)
		SeekPosition(target);
	aPosList.Remove(index);
	return pos - target;
}







void TArchiveReadFile::FileDependencies(int& nFileDependency, TEIFFFileDependency*& dFileDependency) // FUNCTION: SHH 0x100a9f10
{
	ASSERTMSG(m_ChunkHeadersPositionStack.Length() == 1, TErrorString("Dependencies should be written as a top-level chunk within the file!"));
	ChunkBegin("DPND", -1, 0xff, false);
	*this << nFileDependency;

	dFileDependency = new TEIFFFileDependency[nFileDependency];
	Serialize(dFileDependency, nFileDependency * sizeof(TEIFFFileDependency));
	if (m_requiresEndianSwap)
	{
		for (int i = 0; i < nFileDependency; ++i)
			SwapEndian4(&dFileDependency[i].resourceType);
	}
	ChunkEnd("DPND");
}

bool TArchiveReadFile::IsFileEIFF() // FUNCTION: SHH 0x100a8b50
{
	bool isEIFF = m_iffMode;

	if (!isEIFF && Pos() == 0)
	{
		char achId[8];
		Serialize(achId, 4);
		achId[4] = 0;
		if (StrICmp(achId, "EIFF") == 0)
			isEIFF = true;
		SeekPosition(0);
	}

	return isEIFF;
}









void TArchiveReadFile::BeginEIFFMode() // FUNCTION: SHH 0x100a8bc0
{

	ASSERTMSG(!m_iffMode, TString("This file %s is already IFF...", GetName()));

	m_iffMode = true;
	ChunkBegin("EIFF", 0, 0xff, false);
}


void TArchiveReadFile::EndEIFFMode() // FUNCTION: SHH 0x100a8ce0
{
	ChunkEnd("EIFF");
}
void TArchiveReadFile::ChunkBegin(const char* pachId, unsigned int engineVersion, unsigned char uiPlatform, bool bWillContainChunks) // STUB: SHH 0x100ac820 // Chunk-header validation still differs in assertion expressions and temporary lifetimes.
{
	ASSERTMSG(m_iffMode, TString("Er, don't call ChunkBegin until you've classified as an IFF file! (%s)", GetName()));

	TEIFFChunkHeader chunkHeader;
	Serialize(&chunkHeader, sizeof(chunkHeader));
	if (m_requiresEndianSwap)
	{
		SwapEndian4(&chunkHeader.engineVersionNumber);
		SwapEndian4(&chunkHeader.sizeOfData);
	}
	chunkHeader.achId[4] = 0;





	ASSERTMSG(!StrICmp(pachId, chunkHeader.achId), TString("While reading file \"%s\": Expecting chunk with id = \"%s\", but found the following string instead: \"%s\"", GetName(), pachId, chunkHeader.achId));
	ASSERTMSG(chunkHeader.engineVersionNumber >= engineVersion, TString("File %s has version 0x%08X, which is older than minimum version 0x%08X", GetName(), chunkHeader.engineVersionNumber, engineVersion));
	ASSERTMSG(chunkHeader.engineVersionNumber <= Version_GetTech(), TString("File %s has version 0x%08X, which is newer than the application version 0x%08X.  Please upgrade your _bin if possible.", GetName(), chunkHeader.engineVersionNumber, Version_GetTech()));

	TTrivialMemoryPool::PushMemoryPool(0);
	m_ChunkHeadersStack.Add(chunkHeader);
	m_ChunkHeadersPositionStack.Add(Pos());
	version = chunkHeader.engineVersionNumber;
	TTrivialMemoryPool::PopMemoryPool();
}







void TArchiveReadFile::ChunkEnd(const char* pachId) // FUNCTION: SHH 0x100ab810
{
	ASSERTMSG(m_iffMode, TString("Er, this isn't an IFF file (%s)", GetName()));
	ASSERTMSG(!StrICmp(pachId, m_ChunkHeadersStack[m_ChunkHeadersStack.Length() - 1].achId), TString("Push/pop chunk mismatch in file %s (%s != %s)", GetName(), pachId, m_ChunkHeadersStack[m_ChunkHeadersStack.Length() - 1].achId));

	int uiCurrentPos = Pos();
	int uiShouldBePos = m_ChunkHeadersStack[m_ChunkHeadersStack.Length() - 1].sizeOfData + static_cast<unsigned int>(m_ChunkHeadersPositionStack[m_ChunkHeadersPositionStack.Length() - 1]);
	ASSERTMSG(uiCurrentPos <= uiShouldBePos, TString("File %s, chunk %s seems to have overrun block!", GetName(), pachId));
	if (uiCurrentPos != uiShouldBePos)
		SeekPosition(uiShouldBePos);

	m_ChunkHeadersStack.Remove(m_ChunkHeadersStack.Length() - 1);
	m_ChunkHeadersPositionStack.Remove(m_ChunkHeadersPositionStack.Length() - 1);
}




unsigned int TArchiveReadFile::GetCurrentChunkSize() // FUNCTION: SHH 0x100aa740
{
	ASSERTMSG(m_ChunkHeadersStack.Length(), TErrorString("There is no current chunk."));
	return m_ChunkHeadersStack.At(m_ChunkHeadersStack.Length() - 1).sizeOfData;
}


void TArchiveReadFile::SetFakeSize(int size, int pos) // FUNCTION: SHH 0x100a8cf0
{
	m_fakeSize = size;
	m_fakeOffset = Pos() - pos;
}


TArchiveWriteFile::TArchiveWriteFile(const TStdFileHandle* const& fileHandle, bool bReset) // FUNCTION: SHH 0x100ab030
{
	m_fileHandle = fileHandle;
	m_iffMode = false;
	m_requiresEndianSwap = false;

	if (bReset)
	{
		StdFile::Seek(m_fileHandle, SeekPosStart, 0);
	}
}

TArchiveWriteFile::~TArchiveWriteFile() // FUNCTION: SHH 0x100ac3a0
{
	if (aPosList.Length())
		SizePop();
}


const char* TArchiveWriteFile::GetName() // FUNCTION: SHH 0x100a8d20
{
	return StdFile::GetFilePath(m_fileHandle);
}

bool TArchiveWriteFile::IsReading() // FUNCTION: SHH 0x100a8d30
{
	return false;
}
TArchive& TArchiveWriteFile::operator<<(bool& v) // FUNCTION: SHH 0x100a8d40
{
	if (version >= BOOL_BYTE_VERSION && version != static_cast<unsigned int>(-1))
	{
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	}
	else
	{
		unsigned int data = v;
		StdFile::Serialize(m_fileHandle, sizeof(data), &data);
	}
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(int& v) // FUNCTION: SHH 0x100a8db0
{
	if (m_requiresEndianSwap)
	{
		int swapped = v;
		SwapEndian4(&swapped);
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(unsigned int& v) // FUNCTION: SHH 0x100a8e30
{
	if (m_requiresEndianSwap)
	{
		unsigned int swapped = v;
		SwapEndian4(&swapped);
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(char& v) // FUNCTION: SHH 0x100a8eb0
{
	StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(unsigned char& v) // FUNCTION: SHH 0x100a8ee0
{
	StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(short& v) // FUNCTION: SHH 0x100a8f10
{
	if (m_requiresEndianSwap)
	{
		short swapped = v;
		SwapEndian2(&swapped);
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(unsigned short& v) // FUNCTION: SHH 0x100a8f80
{
	if (m_requiresEndianSwap)
	{
		unsigned short swapped = v;
		SwapEndian2(&swapped);
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(float& v) // FUNCTION: SHH 0x100a8ff0
{
	if (m_requiresEndianSwap)
	{
		float swapped = v;
		SwapEndian4(&swapped);
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(double& v) // FUNCTION: SHH 0x100a9080
{
	if (m_requiresEndianSwap)
	{
		double swapped = v;
		SwapEndian(&swapped, sizeof(swapped));
		StdFile::Serialize(m_fileHandle, sizeof(swapped), &swapped);
	}
	else
		StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}

TArchive& TArchiveWriteFile::operator<<(unsigned __int64& v) // FUNCTION: SHH 0x100a9110
{
	StdFile::Serialize(m_fileHandle, sizeof(v), &v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(char*& v) // FUNCTION: SHH 0x100a9140
{
	StdFile::Serialize(m_fileHandle, StrLen(v), v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(const char* v) // FUNCTION: SHH 0x100a9170
{
	StdFile::Serialize(m_fileHandle, StrLen(v), const_cast<char*>(v));
	return *this;
}

void TArchiveWriteFile::Serialize(void* pBuffer, int len) // FUNCTION: SHH 0x100a91a0
{
	StdFile::Serialize(m_fileHandle, len, pBuffer);
}
bool TArchiveWriteFile::Tag(const char* value) // FUNCTION: SHH 0x100a91c0
{
	if (version != static_cast<unsigned int>(-1) && version > 0x0002004a)
	{
		int length = StrLen(value);
		if (length > 128)
			length = 128;
		StdFile::Serialize(m_fileHandle, length, const_cast<char*>(value));
	}
	else
	{
		TString tag(value);
		*this << tag;
	}
	return true;
}




void TArchiveWriteFile::LabelBegin(const char* value) // FUNCTION: SHH 0x100a92a0
{
}
void TArchiveWriteFile::LabelEnd() // FUNCTION: SHH 0x100a92b0
{
}
void TArchiveWriteFile::Flush() // FUNCTION: SHH 0x100a92c0
{
}
unsigned int TArchiveWriteFile::Pos() // FUNCTION: SHH 0x100a92d0
{
	return StdFile::Pos(m_fileHandle);
}
unsigned int TArchiveWriteFile::Length() // FUNCTION: SHH 0x100a92e0
{
	return StdFile::Length(m_fileHandle);
}
bool TArchiveWriteFile::SeekPosition(int offset) // FUNCTION: SHH 0x100a92f0
{
	StdFile::Seek(m_fileHandle, SeekPosStart, offset);
	return true;
}
int TArchiveWriteFile::SizePush() // FUNCTION: SHH 0x100ac440
{
	int pos = Pos();
	aPosList.Push(pos);
	unsigned int nTemp = 0;
	*this << nTemp;
	return pos;
}





int TArchiveWriteFile::SizePop() // FUNCTION: SHH 0x100abba0
{
	ASSERTMSG(aPosList.Length(), TString("Read archive pop does not have a push."));
	int index = aPosList.Length() - 1;
	unsigned int pos = Pos();
	unsigned int target = aPosList.At(index);
	StdFile::Seek(m_fileHandle, SeekPosStart, target);
	unsigned int size = pos - target;
	*this << size;
	StdFile::Seek(m_fileHandle, SeekPosStart, pos);
	aPosList.Remove(index);
	return pos - target - sizeof(size);
}







void TArchiveWriteFile::FileDependencies(int& nFileDependency, TEIFFFileDependency*& dFileDependency) // FUNCTION: SHH 0x100aa0c0
{
	ASSERTMSG(m_ChunkHeadersPositionStack.Length() == 1, TString("Dependencies should be written as a top-level chunk within the file!"));
	ChunkBegin("DPND", -1, 0xff, false);
	*this << nFileDependency;

	if (m_requiresEndianSwap)
	{
		TEIFFFileDependency* copy = new TEIFFFileDependency[nFileDependency];
		memcpy(copy, dFileDependency, nFileDependency * sizeof(TEIFFFileDependency));
		for (int i = 0; i < nFileDependency; ++i)
			SwapEndian4(&copy[i].resourceType);
		Serialize(copy, nFileDependency * sizeof(TEIFFFileDependency));
		delete[] copy;
	}
	else
	{
		Serialize(dFileDependency, nFileDependency * sizeof(TEIFFFileDependency));
	}
	ChunkEnd("DPND");
}


bool TArchiveWriteFile::IsFileEIFF() // FUNCTION: SHH 0x100a9310
{
	return m_iffMode;
}
void TArchiveWriteFile::BeginEIFFMode(unsigned int engineVersion) // FUNCTION: SHH 0x100a9320
{
	ASSERTMSG(Pos() == 0, TString("You should call BeginEIFF mode before you write ANY data to the file (%s)", GetName()));
	ASSERTMSG(!m_iffMode, TString("Already an IFF file!"));
	m_iffMode = true;
	ChunkBegin("EIFF", engineVersion, 0xff, true);
}
void TArchiveWriteFile::EndEIFFMode() // FUNCTION: SHH 0x100aa2f0
{
	ASSERTMSG(m_iffMode, TString("This isn't an IFF file! (%s)", GetName()));
	ASSERTMSG(m_ChunkHeadersPositionStack.Length() <= 1, TString("IFF mode error.  You are closing the file, but we haven't closed off all the chunks! (%s)", GetName()));
	if (m_ChunkHeadersPositionStack.Length() == 1)
		ChunkEnd("EIFF");
	m_iffMode = false;
}



void TArchiveWriteFile::ChunkBegin(const char* pachId, unsigned int engineVersion, unsigned char uiPlatform, bool bWillContainChunks) // FUNCTION: SHH 0x100accd0
{
	if (engineVersion == static_cast<unsigned int>(-1))
		engineVersion = Version_GetTech();

	version = engineVersion;

	TEIFFChunkHeader chunkHeader;
	chunkHeader.achId[0] = pachId[0];
	chunkHeader.achId[1] = pachId[1];
	chunkHeader.achId[2] = pachId[2];
	chunkHeader.achId[3] = pachId[3];
	chunkHeader.achId[4] = 0;
	chunkHeader.pad = 0;
	chunkHeader.engineVersionNumber = engineVersion;
	chunkHeader.uiPlatform = uiPlatform;
	chunkHeader.uiFlags = bWillContainChunks == true;
	chunkHeader.sizeOfData = 0;

	if (m_requiresEndianSwap)
	{
		TEIFFChunkHeader chunkHeaderCopy = chunkHeader;
		SwapEndian4(&chunkHeaderCopy.engineVersionNumber);
		SwapEndian4(&chunkHeaderCopy.sizeOfData);
		Serialize(&chunkHeaderCopy, sizeof(chunkHeaderCopy));
	}
	else
	{
		Serialize(&chunkHeader, sizeof(chunkHeader));
	}

	TChunkStackEntry entry;
	entry.position = Pos();
	StrNCpy(entry.buffer, pachId, 4);
	entry.buffer[4] = 0;
	m_ChunkHeadersPositionStack.Add(entry);
}




void TArchiveWriteFile::ChunkEnd(const char* padhId) // STUB: SHH 0x100abd30 // Chunk-length backpatching and stack removal still differ in local allocation and call order.
{
	unsigned int pos = Pos();
	char compareBuffer[8];
	StrNCpy(compareBuffer, padhId, 4);
	compareBuffer[4] = 0;

	ASSERTMSG(m_ChunkHeadersPositionStack.Length(), TString("You are calling chunk end without having called chunk begin!  Error."));
	int index = m_ChunkHeadersPositionStack.Length() - 1;
	ASSERTMSG(!StrNICmp(compareBuffer, m_ChunkHeadersPositionStack[m_ChunkHeadersPositionStack.Length() - 1].buffer, 4), TString("Invalid chunk push/pop match.  Pushed '%s', but are popping '%s'", m_ChunkHeadersPositionStack[index].buffer, compareBuffer));

	int size = pos - m_ChunkHeadersPositionStack[index].position;
	StdFile::Seek(m_fileHandle, SeekPosStart, m_ChunkHeadersPositionStack[index].position - sizeof(size));
	if (m_requiresEndianSwap)
	{
		int sizeCopy = size;
		SwapEndian4(&sizeCopy);
		Serialize(&sizeCopy, sizeof(sizeCopy));
	}
	else
	{
		Serialize(&size, sizeof(size));
	}
	StdFile::Seek(m_fileHandle, SeekPosStart, pos);
	m_ChunkHeadersPositionStack.Pop();
}









TArchiveMark::TArchiveMark() : m_mark(MARK), m_offset(0) // FUNCTION: SHH 0x100a9510
{
}

TArchiveMark::TArchiveMark(unsigned int offset) : m_mark(MARK), m_offset(offset) // FUNCTION: SHH 0x100a9530
{
}


void TArchiveReadFile::MarkSkip(bool ignore) // FUNCTION: SHH 0x100a9550
{
	ASSERT(IsReading( ));
	TArchiveMark mark;
	StdFile::Serialize(m_fileHandle, sizeof(mark), &mark);
	ASSERT(mark.m_mark == MARK);
	if (!ignore)
		StdFile::Seek(m_fileHandle, SeekPosStart, mark.m_offset + m_fakeOffset);
}



void TArchiveWriteFile::MarkPushLocation() // FUNCTION: SHH 0x100ac490
{
	unsigned int currentFilePos = Pos();
	TArchiveMark mark;
	StdFile::Serialize(m_fileHandle, sizeof(mark), &mark);
	m_markStack.Add(currentFilePos);
}

void TArchiveWriteFile::MarkPopLocation() // FUNCTION: SHH 0x100ac030
{
	ASSERT(m_markStack.Length( ) > 0);
	unsigned int stackedFilePos = m_markStack.Pop();
	unsigned int currentFilePos = StdFile::Pos(m_fileHandle);
	ASSERT(currentFilePos >= stackedFilePos - sizeof( TArchiveMark ));
	TArchiveMark mark(currentFilePos);
	StdFile::Seek(m_fileHandle, SeekPosStart, stackedFilePos);
	StdFile::Serialize(m_fileHandle, sizeof(mark), &mark);
	StdFile::Seek(m_fileHandle, SeekPosStart, currentFilePos);
}



bool TArchiveGetSize::SeekPosition(int offset) // FUNCTION: SHH 0x100a9630
{
	return false;
}


TArchive::TArchive() // FUNCTION: SHH 0x100a8040
{
	version = -1;
	m_bArchiveDefaults = false;
	minRequiredVersion = 0;
	errorMessage = 0;
}

TArchive::~TArchive() // FUNCTION: SHH 0x100a8070
{
}


bool TArchive::GetRequiresEndianSwap() const // FUNCTION: SHH 0x100a8080
{
	return false;
}

void SwapEndian(unsigned int& data) // FUNCTION: SHH 0x100a8110
{
	SwapEndian4(&data);
}

void SwapEndian(int& data) // FUNCTION: SHH 0x100a8140
{
	SwapEndian4(&data);
}

void TArchiveReadFile::SetRequiresEndianSwap(bool requiresSwap) // FUNCTION: SHH 0x100aafb0
{
	m_requiresEndianSwap = requiresSwap;
}

bool TArchiveReadFile::GetRequiresEndianSwap() const // FUNCTION: SHH 0x100aafc0
{
	return m_requiresEndianSwap;
}

void TArchiveReadFile::MarkPushLocation() // STUB: SHH 0x100aafd0 // The assert embeds lowercase StdFile.h at line 182.
{
	ASSERT(FALSE);
}

void TArchiveReadFile::MarkPopLocation() // STUB: SHH 0x100ab000 // The assert embeds lowercase StdFile.h at line 183.
{
	ASSERT(FALSE);
}

void TArchiveWriteFile::SetRequiresEndianSwap(bool requiresSwap) // FUNCTION: SHH 0x100ab160
{
	m_requiresEndianSwap = requiresSwap;
}

bool TArchiveWriteFile::GetRequiresEndianSwap() const // FUNCTION: SHH 0x100ab170
{
	return m_requiresEndianSwap;
}

void TArchiveWriteFile::BeginEIFFMode() // FUNCTION: SHH 0x100ab180
{
	BeginEIFFMode(Version_GetTech());
}

void TArchiveWriteFile::MarkSkip(bool __formal) // STUB: SHH 0x100ab1a0 // The assert embeds lowercase StdFile.h at line 295.
{
	ASSERT(FALSE);
}

// FUNCTION: SHH 0x100a8090 ??_ETArchive@@UAEPAXI@Z
// FUNCTION: SHH 0x100a9640 ?Length@?$TArray@I@@QBEHXZ
// FUNCTION: SHH 0x100a9650 ??0?$TArray@UTEIFFChunkHeader@@@@QAE@XZ
// FUNCTION: SHH 0x100a9680 ?OnHeapSwitch@?$TArray@UTEIFFChunkHeader@@@@UAEXXZ
// FUNCTION: SHH 0x100a96a0 ?Length@?$TArray@UTEIFFChunkHeader@@@@QBEHXZ
// FUNCTION: SHH 0x100a96b0 ??0?$TArray@_K@@QAE@XZ
// FUNCTION: SHH 0x100a96e0 ?OnHeapSwitch@?$TArray@_K@@UAEXXZ
// FUNCTION: SHH 0x100a9700 ?Length@?$TArray@_K@@QBEHXZ
// FUNCTION: SHH 0x100a9710 ??0?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAE@XZ
// FUNCTION: SHH 0x100a9740 ?OnHeapSwitch@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@UAEXXZ
// FUNCTION: SHH 0x100a9760 ?Length@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QBEHXZ
// FUNCTION: SHH 0x100a9770 ?IsPtrType@?$type_utils@I@@SA_NXZ
// FUNCTION: SHH 0x100a9780 ?IsInGlobalHeap@?$type_utils@I@@SA_NABI@Z
// FUNCTION: SHH 0x100a9790 ?IsPtrType@?$type_utils@UTEIFFChunkHeader@@@@SA_NXZ
// FUNCTION: SHH 0x100a97a0 ?IsInGlobalHeap@?$type_utils@UTEIFFChunkHeader@@@@SA_NABUTEIFFChunkHeader@@@Z
// FUNCTION: SHH 0x100a97b0 ?IsPtrType@?$type_utils@_K@@SA_NXZ
// FUNCTION: SHH 0x100a97c0 ?IsInGlobalHeap@?$type_utils@_K@@SA_NAB_K@Z
// FUNCTION: SHH 0x100a97d0 ?IsPtrType@?$type_utils@UTChunkStackEntry@TArchiveWriteFile@@@@SA_NXZ
// FUNCTION: SHH 0x100a97e0 ?IsInGlobalHeap@?$type_utils@UTChunkStackEntry@TArchiveWriteFile@@@@SA_NABUTChunkStackEntry@TArchiveWriteFile@@@Z
// FUNCTION: SHH 0x100a97f0 ?Begin@?$TArray@I@@QAEPAIXZ
// FUNCTION: SHH 0x100a9800 ?End@?$TArray@I@@QAEPAIXZ
// FUNCTION: SHH 0x100a9810 ?Begin@?$TArray@UTEIFFChunkHeader@@@@QAEPAUTEIFFChunkHeader@@XZ
// FUNCTION: SHH 0x100a9820 ?End@?$TArray@UTEIFFChunkHeader@@@@QAEPAUTEIFFChunkHeader@@XZ
// FUNCTION: SHH 0x100a9830 ?At@?$TArray@UTEIFFChunkHeader@@@@QAEAAUTEIFFChunkHeader@@H@Z
// FUNCTION: SHH 0x100a98f0 ?Begin@?$TArray@_K@@QAEPA_KXZ
// FUNCTION: SHH 0x100a9900 ?End@?$TArray@_K@@QAEPA_KXZ
// FUNCTION: SHH 0x100a9910 ?At@?$TArray@_K@@QAEAA_KH@Z
// FUNCTION: SHH 0x100a99d0 ?Begin@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEPAUTChunkStackEntry@TArchiveWriteFile@@XZ
// FUNCTION: SHH 0x100a99e0 ?End@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEPAUTChunkStackEntry@TArchiveWriteFile@@XZ
// FUNCTION: SHH 0x100a99f0 ?At@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEAAUTChunkStackEntry@TArchiveWriteFile@@H@Z
// FUNCTION: SHH 0x100a9ac0 ??$DestroyOpt@PAI@detail@opt@@YAXPAI0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100a9ad0 ?Allocate@?$TArray@UTEIFFChunkHeader@@@@CAPAUTEIFFChunkHeader@@H@Z
// FUNCTION: SHH 0x100a9b00 ??$DestroyOpt@PAUTEIFFChunkHeader@@@detail@opt@@YAXPAUTEIFFChunkHeader@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100a9b10 ?Allocate@?$TArray@_K@@CAPA_KH@Z
// FUNCTION: SHH 0x100a9b40 ??$DestroyOpt@PA_K@detail@opt@@YAXPA_K0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100a9b50 ?Allocate@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@CAPAUTChunkStackEntry@TArchiveWriteFile@@H@Z
// FUNCTION: SHH 0x100a9b80 ??$DestroyOpt@PAUTChunkStackEntry@TArchiveWriteFile@@@detail@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100a9b90 ??$UninitializedCopyOpt@PAIPAI@detail@opt@@YAXPAI00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100a9bc0 ??$MoveOpt@I@detail@opt@@YAXPAI00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH 0x100a9bf0 ??$placement_new@UTEIFFChunkHeader@@U1@@@YAPAUTEIFFChunkHeader@@PAXABU0@@Z
// FUNCTION: SHH 0x100a9c20 ??$placement_new@_K_K@@YAPA_KPAXAB_K@Z
// FUNCTION: SHH 0x100a9c40 ??$placement_new@UTChunkStackEntry@TArchiveWriteFile@@U12@@@YAPAUTChunkStackEntry@TArchiveWriteFile@@PAXABU01@@Z
// FUNCTION: SHH 0x100aa4e0 ??A?$TArray@I@@QAEAAIH@Z
// FUNCTION: SHH 0x100aa4f0 ??A?$TArray@UTEIFFChunkHeader@@@@QAEAAUTEIFFChunkHeader@@H@Z
// FUNCTION: SHH 0x100aa500 ??A?$TArray@_K@@QAEAA_KH@Z
// FUNCTION: SHH 0x100aa510 ??A?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEAAUTChunkStackEntry@TArchiveWriteFile@@H@Z
// FUNCTION: SHH 0x100aa520 ??$Destroy@PAI@opt@@YAXPAI0@Z
// FUNCTION: SHH 0x100aa530 ??$Destroy@PAUTEIFFChunkHeader@@@opt@@YAXPAUTEIFFChunkHeader@@0@Z
// FUNCTION: SHH 0x100aa540 ??$Destroy@PA_K@opt@@YAXPA_K0@Z
// FUNCTION: SHH 0x100aa550 ??$Destroy@PAUTChunkStackEntry@TArchiveWriteFile@@@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@0@Z
// FUNCTION: SHH 0x100aa560 ??$UninitializedCopy@PAIPAI@opt@@YAXPAI00@Z
// FUNCTION: SHH 0x100aa590 ??$Move@PAIPAI@opt@@YAXPAI00@Z
// FUNCTION: SHH 0x100aa5c0 ??$UninitializedCopyOpt@PAUTEIFFChunkHeader@@PAU1@@detail@opt@@YAXPAUTEIFFChunkHeader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa600 ??$UninitializedCopyOpt@PA_KPA_K@detail@opt@@YAXPA_K00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa640 ??$UninitializedCopyOpt@PAUTChunkStackEntry@TArchiveWriteFile@@PAU12@@detail@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa680 ??$MoveOpt@PAUTEIFFChunkHeader@@PAU1@@detail@opt@@YAXPAUTEIFFChunkHeader@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa6c0 ??$MoveOpt@PA_KPA_K@detail@opt@@YAXPA_K00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa700 ??$MoveOpt@PAUTChunkStackEntry@TArchiveWriteFile@@PAU12@@detail@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x100aa820 ??1?$TArray@UTEIFFChunkHeader@@@@UAE@XZ
// FUNCTION: SHH 0x100aa8c0 ?OnHeapReset@?$TArray@UTEIFFChunkHeader@@@@UAEXXZ
// FUNCTION: SHH 0x100aa910 ??1?$TArray@_K@@UAE@XZ
// FUNCTION: SHH 0x100aa9b0 ?OnHeapReset@?$TArray@_K@@UAEXXZ
// FUNCTION: SHH 0x100aaa00 ??1?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@UAE@XZ
// FUNCTION: SHH 0x100aaaa0 ?OnHeapReset@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@UAEXXZ
// FUNCTION: SHH 0x100aaaf0 ??_G?$TArray@UTEIFFChunkHeader@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100aab20 ??_E?$TArray@_K@@UAEPAXI@Z
// FUNCTION: SHH 0x100aab50 ??_E?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100aab80 ?Erase@?$TArray@UTEIFFChunkHeader@@@@QAEXPAUTEIFFChunkHeader@@0@Z
// FUNCTION: SHH 0x100aac00 ?Erase@?$TArray@_K@@QAEXPA_K0@Z
// FUNCTION: SHH 0x100aac80 ?Erase@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEXPAUTChunkStackEntry@TArchiveWriteFile@@0@Z
// FUNCTION: SHH 0x100aad10 ??$UninitializedCopy@PAUTEIFFChunkHeader@@PAU1@@opt@@YAXPAUTEIFFChunkHeader@@00@Z
// FUNCTION: SHH 0x100aad40 ??$UninitializedCopy@PA_KPA_K@opt@@YAXPA_K00@Z
// FUNCTION: SHH 0x100aad80 ??$UninitializedCopy@PAUTChunkStackEntry@TArchiveWriteFile@@PAU12@@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@00@Z
// FUNCTION: SHH 0x100aadb0 ??$Move@PAUTEIFFChunkHeader@@PAU1@@opt@@YAXPAUTEIFFChunkHeader@@00@Z
// FUNCTION: SHH 0x100aade0 ??$Move@PA_KPA_K@opt@@YAXPA_K00@Z
// FUNCTION: SHH 0x100aae20 ??$Move@PAUTChunkStackEntry@TArchiveWriteFile@@PAU12@@opt@@YAXPAUTChunkStackEntry@TArchiveWriteFile@@00@Z
// FUNCTION: SHH 0x100ab1e0 ?Pop@?$TArray@I@@QAEIXZ
// FUNCTION: SHH 0x100ab210 ?Remove@?$TArray@UTEIFFChunkHeader@@@@QAE_NH@Z
// FUNCTION: SHH 0x100ab240 ?Remove@?$TArray@_K@@QAE_NH@Z
// FUNCTION: SHH 0x100ab270 ?Pop@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAE?AUTChunkStackEntry@TArchiveWriteFile@@XZ
// FUNCTION: SHH 0x100ab2b0 ?MoveToNewBuffer@?$TArray@UTEIFFChunkHeader@@@@AAEXXZ
// FUNCTION: SHH 0x100ab320 ?MoveToNewBuffer@?$TArray@_K@@AAEXXZ
// FUNCTION: SHH 0x100ab390 ?MoveToNewBuffer@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@AAEXXZ
// FUNCTION: SHH 0x100ab400 ?SetAllocLength@?$TArray@UTEIFFChunkHeader@@@@QAEXH@Z
// FUNCTION: SHH 0x100ab4f0 ?SetAllocLength@?$TArray@_K@@QAEXH@Z
// FUNCTION: SHH 0x100ab5e0 ?SetAllocLength@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEXH@Z
// FUNCTION: SHH 0x100ac130 ?Push@?$TArray@I@@QAEXABI@Z
// FUNCTION: SHH 0x100ac140 ?Expand@?$TArray@UTEIFFChunkHeader@@@@AAEXH@Z
// FUNCTION: SHH 0x100ac1b0 ?Expand@?$TArray@_K@@AAEXH@Z
// FUNCTION: SHH 0x100ac220 ?Expand@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@AAEXH@Z
// FUNCTION: SHH 0x100ac4f0 ?Add@?$TArray@UTEIFFChunkHeader@@@@QAEHABUTEIFFChunkHeader@@@Z
// FUNCTION: SHH 0x100ac5f0 ?Add@?$TArray@_K@@QAEHAB_K@Z
// FUNCTION: SHH 0x100ac6e0 ?Add@?$TArray@UTChunkStackEntry@TArchiveWriteFile@@@@QAEHABUTChunkStackEntry@TArchiveWriteFile@@@Z
// FUNCTION: SHH 0x100ac7f0 ??_GTArchiveReadFile@@UAEPAXI@Z
// FUNCTION: SHH 0x100acca0 ??_GTArchiveWriteFile@@UAEPAXI@Z

template int TArray<unsigned int>::Length() const;
template void TArray<TEIFFChunkHeader>::OnHeapSwitch();
template int TArray<TEIFFChunkHeader>::Length() const;
template void TArray<unsigned __int64>::OnHeapSwitch();
template int TArray<unsigned __int64>::Length() const;
template void TArray<TArchiveWriteFile::TChunkStackEntry>::OnHeapSwitch();
template int TArray<TArchiveWriteFile::TChunkStackEntry>::Length() const;
template bool type_utils<unsigned int>::IsPtrType();
template bool type_utils<unsigned int>::IsInGlobalHeap(unsigned int const&);
template bool type_utils<TEIFFChunkHeader>::IsPtrType();
template bool type_utils<TEIFFChunkHeader>::IsInGlobalHeap(TEIFFChunkHeader const&);
template bool type_utils<unsigned __int64>::IsPtrType();
template bool type_utils<unsigned __int64>::IsInGlobalHeap(unsigned __int64 const&);
template bool type_utils<TArchiveWriteFile::TChunkStackEntry>::IsPtrType();
template bool type_utils<TArchiveWriteFile::TChunkStackEntry>::IsInGlobalHeap(TArchiveWriteFile::TChunkStackEntry const&);
template unsigned int* TArray<unsigned int>::Begin();
template unsigned int* TArray<unsigned int>::End();
template TEIFFChunkHeader* TArray<TEIFFChunkHeader>::Begin();
template TEIFFChunkHeader* TArray<TEIFFChunkHeader>::End();
template TEIFFChunkHeader& TArray<TEIFFChunkHeader>::At(int);
template unsigned __int64* TArray<unsigned __int64>::Begin();
template unsigned __int64* TArray<unsigned __int64>::End();
template unsigned __int64& TArray<unsigned __int64>::At(int);
template void opt::detail::DestroyOpt(unsigned int*, unsigned int*, opt::detail::IsPODTag<true>);
template TEIFFChunkHeader* TArray<TEIFFChunkHeader>::Allocate(int);
template void opt::detail::DestroyOpt(TEIFFChunkHeader*, TEIFFChunkHeader*, opt::detail::IsPODTag<false>);
template unsigned __int64* TArray<unsigned __int64>::Allocate(int);
template void opt::detail::DestroyOpt(unsigned __int64*, unsigned __int64*, opt::detail::IsPODTag<false>);
template void opt::detail::UninitializedCopyOpt(unsigned int*, unsigned int*, unsigned int*, opt::detail::IsPODTag<true>);
template TEIFFChunkHeader* placement_new<TEIFFChunkHeader, TEIFFChunkHeader>(void*, TEIFFChunkHeader const&);
template unsigned __int64* placement_new<unsigned __int64, unsigned __int64>(void*, unsigned __int64 const&);
template void opt::Destroy(unsigned int*, unsigned int*);
template void opt::Destroy(TEIFFChunkHeader*, TEIFFChunkHeader*);
template void opt::Destroy(unsigned __int64*, unsigned __int64*);
template void opt::UninitializedCopy(unsigned int*, unsigned int*, unsigned int*);
template void opt::Move(unsigned int*, unsigned int*, unsigned int*);
template void opt::detail::UninitializedCopyOpt(TEIFFChunkHeader*, TEIFFChunkHeader*, TEIFFChunkHeader*, opt::detail::IsPODTag<false>);
template void opt::detail::UninitializedCopyOpt(unsigned __int64*, unsigned __int64*, unsigned __int64*, opt::detail::IsPODTag<false>);
template void opt::detail::MoveOpt(TEIFFChunkHeader*, TEIFFChunkHeader*, TEIFFChunkHeader*, opt::detail::IsPODTag<false>);
template void opt::detail::MoveOpt(unsigned __int64*, unsigned __int64*, unsigned __int64*, opt::detail::IsPODTag<false>);
template void TArray<TEIFFChunkHeader>::OnHeapReset();
template void TArray<unsigned __int64>::OnHeapReset();
template void TArray<TArchiveWriteFile::TChunkStackEntry>::OnHeapReset();
template void TArray<TEIFFChunkHeader>::Erase(TEIFFChunkHeader*, TEIFFChunkHeader*);
template void TArray<unsigned __int64>::Erase(unsigned __int64*, unsigned __int64*);
template void TArray<TArchiveWriteFile::TChunkStackEntry>::Erase(TArchiveWriteFile::TChunkStackEntry*, TArchiveWriteFile::TChunkStackEntry*);
template void opt::UninitializedCopy(TEIFFChunkHeader*, TEIFFChunkHeader*, TEIFFChunkHeader*);
template void opt::UninitializedCopy(unsigned __int64*, unsigned __int64*, unsigned __int64*);
template void opt::Move(TEIFFChunkHeader*, TEIFFChunkHeader*, TEIFFChunkHeader*);
template void opt::Move(unsigned __int64*, unsigned __int64*, unsigned __int64*);
template unsigned int TArray<unsigned int>::Pop();
template bool TArray<TEIFFChunkHeader>::Remove(int);
template bool TArray<unsigned __int64>::Remove(int);
template void TArray<TEIFFChunkHeader>::MoveToNewBuffer();
template void TArray<unsigned __int64>::MoveToNewBuffer();
template void TArray<TArchiveWriteFile::TChunkStackEntry>::MoveToNewBuffer();
template void TArray<TEIFFChunkHeader>::SetAllocLength(int);
template void TArray<unsigned __int64>::SetAllocLength(int);
template void TArray<TArchiveWriteFile::TChunkStackEntry>::SetAllocLength(int);
template void TArray<unsigned int>::Push(unsigned int const&);
template void TArray<TEIFFChunkHeader>::Expand(int);
template void TArray<unsigned __int64>::Expand(int);
template void TArray<TArchiveWriteFile::TChunkStackEntry>::Expand(int);
template int TArray<TEIFFChunkHeader>::Add(TEIFFChunkHeader const&);
template int TArray<unsigned __int64>::Add(unsigned __int64 const&);
template int TArray<TArchiveWriteFile::TChunkStackEntry>::Add(TArchiveWriteFile::TChunkStackEntry const&);
template unsigned int& TArray<unsigned int>::operator[](int);
