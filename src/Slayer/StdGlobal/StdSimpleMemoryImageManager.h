#ifndef STDSIMPLEMEMORYIMAGEMANAGER_H
#define STDSIMPLEMEMORYIMAGEMANAGER_H

#include "../Standard/StdDynArray.h"

struct TArchive;
struct TFileName;

struct TSimpleMemoryImageManager
{
	TSimpleMemoryImageManager();
	~TSimpleMemoryImageManager();

	void* ReadFile(TArchive& archive, int length);
	static unsigned int GenerateChecksum(void* pStart, int length);
	static void BufferPointerFixup(void* pStart, int length);
	void PrepareFileImage();
	void Block_Range_Begin(void** ptr);
	void Block_Range_Define(void* pAddress, int len);
	void Block_Range_End();
	void Entry_DefineSelfPointer(void** pAddr);
	unsigned char* QueryBuffer() { return m_pBuffer; }
	int QueryLength() { return m_length; }

protected:
	void MemOutput(void* pSrc, int bytes, int align);
	void AssertValidAddress(void* pAddr);

	unsigned char* m_pBuffer;
	int m_length;
	int m_allocLength;
	TArray<int> m_dOffsetToPointer;

	struct TSimDynArray
	{
		int dummy;
		int dummy2;
		void* pData;
	};

	struct TStackEntry
	{
		int addressBegin;
		int blockLen;
		int imageBegin;
	};

	TArray<TStackEntry> m_dStack;
	TStackEntry m_address;
};

struct TMemoryImageAsset_Base
{
	static TMemoryImageAsset_Base* s_pAllList;
	TMemoryImageAsset_Base* m_pNext;
	unsigned int m_resourceType;

	TMemoryImageAsset_Base(unsigned int);
	virtual void* LoadStandard(const TFileName& filename);
	virtual void* LoadStandard(TArchive&) = 0;
	virtual void Delete(void*) = 0;
	virtual void CreateImage(void*, TSimpleMemoryImageManager*) = 0;
	virtual void PostLoadImage(void*, int) = 0;
	virtual bool IsSuitableForImaging(void*) = 0;
};

#endif
