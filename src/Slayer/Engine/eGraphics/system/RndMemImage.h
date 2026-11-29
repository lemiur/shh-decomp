#ifndef RNDMEMIMAGE_H
#define RNDMEMIMAGE_H

enum TRndMemImageClass
{
	RND_MEMIMAGECLASS_NONE = 0,
	RND_MEMIMAGECLASS_MODEL = 1,
	RND_MEMIMAGECLASS_MESHSTATIC = 2,
	RND_MEMIMAGECLASS_GEOMETRY = 3,
	RND_MEMIMAGECLASS_MODELARRAY = 4,
	RND_MEMIMAGECLASS_MESHSTATICARRAY = 5,
	RND_MEMIMAGECLASS_GEOMETRYARRAY = 6,
	RND_MEMIMAGECLASS_CLOTHMESH = 7,
	RND_MEMIMAGECLASS_NUMCLASSES = 8,
};

struct TRndMemImageBlock
{
	TRndMemImageClass m_class;
	unsigned int m_sizeOfClass;
	unsigned int m_numObjects;
	unsigned int* m_pVTablePointers;
	unsigned int m_allocationGroupOffset;
};

struct TRndMemImageGlobalPointer
{
	unsigned int m_pointedBlockID;
	unsigned int m_byteOffsetInPointedBlock;
	unsigned int m_pointingBlockID;
	unsigned int m_byteOffsetInPointingBlock;
};

struct TRndMemImageBlock;
struct TRndMemImageAllocationGroup
{
	unsigned int m_fileOffset;
	void* m_pData;
	unsigned int m_size;
	unsigned int m_numBlocks;
	TRndMemImageBlock* m_pBlocks;
};

struct TRndMemImageAllocationGroup;
struct TRndMemImageGlobalPointer;
struct TRndMemImageHeader
{
	unsigned int m_date;
	unsigned int m_numAllocationGroups;
	TRndMemImageAllocationGroup* m_pAllocationGroups;
	unsigned int m_numGlobalPointers;
	TRndMemImageGlobalPointer* m_pGlobalPointers;
};

struct TRndMemImageHeader;
struct TArchive;
struct TRndMemImage
{
private:
	static unsigned int s_pNumVTablePointers[8];
	static unsigned int* s_ppVTablePointers[8];
	TRndMemImageHeader* m_pHeader;
public:
	TRndMemImage();
	virtual ~TRndMemImage();
	static void Init();
	static void Shutdown();
	void LoadHeader(TArchive& archive);
	unsigned int GetAllocationGroupSize(unsigned int allocationGroupID);
	void LoadAndInitAllocationGroup(TArchive& archive, unsigned int allocationGroupID, void* pData, unsigned int archivePos);
	void PatchGlobalPointers(TArchive& archive);
};

#endif
