#include "StdSimpleMemoryImageManager.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/StdFile.h"
#include "../Standard/StdFileName.h"
#include "../Standard/StdMem_Track.h"

// GLOBAL: SHH 0x11df47b4
TMemoryImageAsset_Base* TMemoryImageAsset_Base::s_pAllList;









TSimpleMemoryImageManager::TSimpleMemoryImageManager() // FUNCTION: SHH 0x10f41960
{
	m_pBuffer = 0;
	m_allocLength = 0;
	m_length = 0;
	m_address.blockLen = 0;
	m_address.addressBegin = 0;
	m_address.imageBegin = 0;
}


TSimpleMemoryImageManager::~TSimpleMemoryImageManager() // FUNCTION: SHH 0x10f419f0
{
	delete m_pBuffer;
}


void* TSimpleMemoryImageManager::ReadFile(TArchive& archive, int length) // FUNCTION: SHH 0x10f41a60
{
	unsigned char* pStart = new unsigned char[length];
	archive.Serialize(pStart, length);
	BufferPointerFixup(pStart, length);
	return pStart;
}


unsigned int TSimpleMemoryImageManager::GenerateChecksum(void* pStart, int length) // FUNCTION: SHH 0x10f41ac0
{
	unsigned short* pWords = static_cast<unsigned short*>(pStart);
	int nCount = length / (int)sizeof(unsigned short);

	unsigned int dwCheckSum = 0;
	unsigned int wordShift = 1;

	while (nCount)
	{
		dwCheckSum += *pWords << wordShift;
		if (++wordShift >= 15)
			wordShift = 0;

		++pWords;
		--nCount;
	}

	return dwCheckSum;
}


void TSimpleMemoryImageManager::BufferPointerFixup(void* pStart, int length) // FUNCTION: SHH 0x10f41b30
{
	int nOffsets = *reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length - sizeof(int));
	int* pOffset = reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length - sizeof(int)) - nOffsets;

	for (int i = 0; i < nOffsets; ++i)
	{
		*reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + pOffset[i]) += reinterpret_cast<int>(pStart);
	}
}



void TSimpleMemoryImageManager::PrepareFileImage() // FUNCTION: SHH 0x10f41ba0
{
	MemOutput(m_dOffsetToPointer.Begin(), m_dOffsetToPointer.Length() * sizeof(int), sizeof(int));

	int length = m_dOffsetToPointer.Length(); MemOutput(&length, sizeof(length), sizeof(length));
}


void TSimpleMemoryImageManager::Block_Range_Begin(void** ptr) // FUNCTION: SHH 0x10f41c00
{
	m_dStack.Push(m_address);
	int offsetInBlock = (long)ptr - m_address.addressBegin;
	ASSERT(offsetInBlock >= 0 && offsetInBlock < m_address.blockLen);
	int offsetInImage = offsetInBlock + m_address.imageBegin;

	m_dOffsetToPointer.Add(offsetInImage);

	*reinterpret_cast<int*>(m_pBuffer + m_address.imageBegin + offsetInBlock) = m_length;
	m_address.imageBegin = m_length;
}


void TSimpleMemoryImageManager::Block_Range_Define(void* pAddress, int len) // FUNCTION: SHH 0x10f41cb0
{
	m_address.addressBegin = reinterpret_cast<int>(pAddress);
	m_address.blockLen = len;
	MemOutput(pAddress, len, 16);
}



void TSimpleMemoryImageManager::Block_Range_End() // STUB: SHH 0x10f41cf0 // The retail body inlines the aggregate TArray::Pop.
{
	m_address = m_dStack.Pop();
}


void TSimpleMemoryImageManager::Entry_DefineSelfPointer(void** pAddr) // FUNCTION: SHH 0x10f41d80
{
	AssertValidAddress(pAddr);
	AssertValidAddress(*pAddr);
	int offsetInBlock = (long)*pAddr - m_address.addressBegin;
	ASSERT(offsetInBlock >= 0 && offsetInBlock < m_address.blockLen);
	m_dOffsetToPointer.Add(offsetInBlock + m_address.imageBegin);
}


void TSimpleMemoryImageManager::MemOutput(void* pSrc, int bytes, int align) // FUNCTION: SHH 0x10f41e10
{
	int alignedBytes = (bytes + align - 1) & ~(align - 1);

	if (alignedBytes + m_length > m_allocLength)
	{
		while (m_allocLength < alignedBytes + m_length)
		{
			if (m_allocLength == 0)
				m_allocLength = 4096;
			else
				m_allocLength *= 2;
		}

		unsigned char* pNewBuffer = new unsigned char[m_allocLength];
		MemSet(pNewBuffer, 0, m_allocLength);
		MemCpy(pNewBuffer, m_pBuffer, m_length);
		delete[] m_pBuffer;
		m_pBuffer = pNewBuffer;
	}

	MemCpy(m_pBuffer + m_length, pSrc, bytes);
	m_length += alignedBytes;





}


void TSimpleMemoryImageManager::AssertValidAddress(void* pAddr) // FUNCTION: SHH 0x10f41f20
{
	ASSERT((Slong)pAddr >= m_address.addressBegin && (Slong)pAddr < m_address.addressBegin + m_address.blockLen);
}










void* TMemoryImageAsset_Base::LoadStandard(const TFileName& filename) // FUNCTION: SHH 0x10f41f80
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, filename.GetFilePath(KEEP_EXT), false);
	if (StdFile::GetError(fileHandle))
	{
		return 0;
	}

	TArchiveReadFile archive(fileHandle, false);
	void* pImage = LoadStandard(archive);

	StdFile::Close(fileHandle);
	return pImage;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f424b0 ??_E?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10f42200 ??0?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAE@XZ
// STUB: SHH 0x10f42280 ??1?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAE@XZ // The inlined element-destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x10f42390 ?OnHeapSwitch@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEXXZ
// STUB: SHH 0x10f423d0 ?OnHeapReset@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@UAEXXZ // The inlined element-destruction temporaries occupy different stack slots.
// STUB: SHH 0x10f424f0 ?Add@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEHABUTStackEntry@TSimpleMemoryImageManager@@@Z // The placement copy and its temporary lifetime still differ.
// FUNCTION: SHH 0x10f42660 ?Erase@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEXPAUTStackEntry@TSimpleMemoryImageManager@@0@Z
// FUNCTION: SHH 0x10f42770 ?Expand@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10f42810 ?MoveToNewBuffer@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@AAEXXZ
// STUB: SHH 0x10f428f0 ?SetAllocLength@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@QAEXH@Z // The allocation and buffer-move inline expansions differ.
// STUB: SHH 0x10f42b30 ?Allocate@?$TArray@UTStackEntry@TSimpleMemoryImageManager@@@@CAPAUTStackEntry@TSimpleMemoryImageManager@@H@Z // The raw byte-array allocation has a different result temporary.
