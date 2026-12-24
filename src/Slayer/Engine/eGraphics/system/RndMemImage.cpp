#include "RenderAPI.h"
#include "RndMemImage.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdMem_Track.h"
// Starts without a header; LoadHeader reads it.
TRndMemImage::TRndMemImage() // FUNCTION: SHH 0x1114fcb0
{
	m_pHeader = 0;
}

// Frees the header and the saved vtable pointers. The memory with the loaded objects belongs to the caller and
// stays.
TRndMemImage::~TRndMemImage() // FUNCTION: SHH 0x1114fce0
{
	if (m_pHeader)
	{
		for (unsigned int i = 0; i < m_pHeader->m_numAllocationGroups; ++i)
		{
			for (unsigned int j = 0; j < m_pHeader->m_pAllocationGroups[i].m_numBlocks; ++j)
			{
				TRndMemImageBlock& block = m_pHeader->m_pAllocationGroups[i].m_pBlocks[j];
				delete[] block.m_pVTablePointers;
				block.m_pVTablePointers = 0;
			}
		}
		delete[] m_pHeader;
		m_pHeader = 0;
	}

}



#include "Geometry/rndRenderable.h"
#include "Geometry/rndModel.h"
#include "../Geometry/RndMesh.h"
#include "../Geometry/RndGeometry.h"
#include "RndClothMesh.h"
#include <string.h>
#include <new>
// A pointer inside one allocation group, stored as two offsets so that it can be repaired after loading.
struct TRndMemImageLocalPointer
{
	unsigned int m_pointedOffset;
	unsigned int m_pointingOffset;
};

// Records where each class in a memory image has its vtable pointers, so that loading can preserve them.
void TRndMemImage::Init() // FUNCTION: SHH 0x1114fdb0
{
	s_pNumVTablePointers[RND_MEMIMAGECLASS_NONE] = 0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_NONE] = 0;

	TRndRenderable x;
	unsigned int visualHintOffset0 = reinterpret_cast<unsigned char*>(&x.m_visualHints[0].m_hintQueue[0]) - reinterpret_cast<unsigned char*>(&x);
	unsigned int visualHintOffset1 = reinterpret_cast<unsigned char*>(&x.m_visualHints[0].m_hintQueue[1]) - reinterpret_cast<unsigned char*>(&x);

	s_pNumVTablePointers[RND_MEMIMAGECLASS_MODEL] = 3;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_MODEL]];
	s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL][0] = 0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL][1] = s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL][0] + visualHintOffset0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL][2] = s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL][0] + visualHintOffset1;

	s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC] = 4;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC]];
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][0] = 0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][1] = s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][0] + sizeof(TRndMesh);
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][2] = s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][1] + visualHintOffset0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][3] = s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC][1] + visualHintOffset1;

	s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRY] = 3;
	s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRY]];
	s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY][0] = 0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY][1] = s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY][0] + visualHintOffset0;
	s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY][2] = s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY][0] + visualHintOffset1;

	s_pNumVTablePointers[RND_MEMIMAGECLASS_MODELARRAY] = s_pNumVTablePointers[RND_MEMIMAGECLASS_MODEL];
	s_ppVTablePointers[RND_MEMIMAGECLASS_MODELARRAY] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_MODELARRAY]];
	memcpy(s_ppVTablePointers[RND_MEMIMAGECLASS_MODELARRAY], s_ppVTablePointers[RND_MEMIMAGECLASS_MODEL], s_pNumVTablePointers[RND_MEMIMAGECLASS_MODELARRAY] * sizeof(unsigned int));

	s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATICARRAY] = s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC];
	s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATICARRAY] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATICARRAY]];
	memcpy(s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATICARRAY], s_ppVTablePointers[RND_MEMIMAGECLASS_MESHSTATIC], s_pNumVTablePointers[RND_MEMIMAGECLASS_MESHSTATICARRAY] * sizeof(unsigned int));

	s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRYARRAY] = s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRY];
	s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRYARRAY] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRYARRAY]];
	memcpy(s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRYARRAY], s_ppVTablePointers[RND_MEMIMAGECLASS_GEOMETRY], s_pNumVTablePointers[RND_MEMIMAGECLASS_GEOMETRYARRAY] * sizeof(unsigned int));

	s_pNumVTablePointers[RND_MEMIMAGECLASS_CLOTHMESH] = 1;
	s_ppVTablePointers[RND_MEMIMAGECLASS_CLOTHMESH] = new unsigned int[s_pNumVTablePointers[RND_MEMIMAGECLASS_CLOTHMESH]];
	s_ppVTablePointers[RND_MEMIMAGECLASS_CLOTHMESH][0] = 0;
}















// Frees the tables with the vtable offsets. The pointers to them are not cleared, so Init must run before this
// is called again.
void TRndMemImage::Shutdown() // FUNCTION: SHH 0x11150170
{
	for (unsigned int i = 0; i < sizeof(s_pNumVTablePointers) / sizeof(s_pNumVTablePointers[0]); ++i)
	{
		s_pNumVTablePointers[i] = 0;
		if (s_ppVTablePointers[i])
			delete[] s_ppVTablePointers[i];
	}
}

// Reads the image's header with its allocation groups, blocks and global pointers, turns the stored offsets
// into addresses, and makes room for the vtable pointers of every object.
void TRndMemImage::LoadHeader(TArchive& archive) // FUNCTION: SHH 0x111501d0
{
	unsigned int size;
	archive << size;
	m_pHeader = reinterpret_cast<TRndMemImageHeader*>(new char[size]);
	archive.Serialize(m_pHeader, size);

	m_pHeader->m_pGlobalPointers = reinterpret_cast<TRndMemImageGlobalPointer*>(reinterpret_cast<unsigned int>(m_pHeader->m_pGlobalPointers) + reinterpret_cast<unsigned int>(m_pHeader));
	m_pHeader->m_pAllocationGroups = reinterpret_cast<TRndMemImageAllocationGroup*>(reinterpret_cast<unsigned int>(m_pHeader->m_pAllocationGroups) + reinterpret_cast<unsigned int>(m_pHeader));

	for (unsigned int i = 0; i < m_pHeader->m_numAllocationGroups; ++i)
	{
		m_pHeader->m_pAllocationGroups[i].m_pBlocks = reinterpret_cast<TRndMemImageBlock*>(reinterpret_cast<unsigned int>(m_pHeader->m_pAllocationGroups[i].m_pBlocks) + reinterpret_cast<unsigned int>(m_pHeader));
		for (unsigned int j = 0; j < m_pHeader->m_pAllocationGroups[i].m_numBlocks; ++j)
		{
			TRndMemImageBlock& block = m_pHeader->m_pAllocationGroups[i].m_pBlocks[j];
			block.m_pVTablePointers = new unsigned int[block.m_numObjects * s_pNumVTablePointers[block.m_class]];
		}
	}








}
unsigned int TRndMemImage::GetAllocationGroupSize(unsigned int allocationGroupID) // FUNCTION: SHH 0x11150350
{
	ASSERTMSG(allocationGroupID < m_pHeader->m_numAllocationGroups, "Invalid allocation group ID");
	return m_pHeader->m_pAllocationGroups[allocationGroupID].m_size;


}

// Reads one group of objects into pData as a raw image. The objects are constructed first, and their vtable
// pointers are put back after the data has overwritten them. Then pointers within the group are repaired.
void TRndMemImage::LoadAndInitAllocationGroup(TArchive& archive, unsigned int allocationGroupID, void* pData, unsigned int archivePos) // FUNCTION: SHH 0x11150410
{
	ASSERTMSG(allocationGroupID < m_pHeader->m_numAllocationGroups, "Invalid allocation group ID");

	TRndMemImageAllocationGroup& allocGroup = m_pHeader->m_pAllocationGroups[allocationGroupID];
	allocGroup.m_pData = pData;

	unsigned int fileOffset = allocGroup.m_fileOffset + archivePos;
	archive.SeekPosition(fileOffset);

	for (unsigned int i = 0; i < allocGroup.m_numBlocks; ++i)
	{
		TRndMemImageBlock& block = allocGroup.m_pBlocks[i];
		unsigned char* pObj = reinterpret_cast<unsigned char*>(pData) + block.m_allocationGroupOffset;

		switch (block.m_class)
		{
		case RND_MEMIMAGECLASS_MODEL:
		{
			block.m_sizeOfClass = sizeof(TRndModel);
			pObj = reinterpret_cast<unsigned char*>(new (pObj) TRndModel);
			reinterpret_cast<TRndModel*>(pObj)->m_resource.Free(true);
			break;
		}
		case RND_MEMIMAGECLASS_MODELARRAY:
		{
			block.m_sizeOfClass = sizeof(TRndModel);
			TRndModel* pModel = reinterpret_cast<TRndModel*>(pObj);
			for (unsigned int j = 0; j < block.m_numObjects; ++j)
			{
				new (pModel) TRndModel;
				pModel->m_resource.Free(true);
				++pModel;
			}
			break;
		}
		case RND_MEMIMAGECLASS_MESHSTATIC:
		{
			block.m_sizeOfClass = sizeof(TRndMeshStatic);
			pObj = reinterpret_cast<unsigned char*>(new (pObj) TRndMeshStatic);
			break;
		}
		case RND_MEMIMAGECLASS_MESHSTATICARRAY:
		{
			block.m_sizeOfClass = sizeof(TRndMeshStatic);
			TRndMeshStatic* pMesh = reinterpret_cast<TRndMeshStatic*>(pObj);
			for (unsigned int j = 0; j < block.m_numObjects; ++j)
			{
				new (pMesh) TRndMeshStatic;
				++pMesh;
			}
			break;
		}
		case RND_MEMIMAGECLASS_GEOMETRY:
		{
			block.m_sizeOfClass = sizeof(TRndGeometry);
			pObj = reinterpret_cast<unsigned char*>(new (pObj) TRndGeometry);
			break;
		}
		case RND_MEMIMAGECLASS_GEOMETRYARRAY:
		{
			block.m_sizeOfClass = sizeof(TRndGeometry);
			TRndGeometry* pGeom = reinterpret_cast<TRndGeometry*>(pObj);
			for (unsigned int j = 0; j < block.m_numObjects; ++j)
			{
				new (pGeom) TRndGeometry;
				++pGeom;
			}
			break;
		}
		case RND_MEMIMAGECLASS_CLOTHMESH:
		{
			block.m_sizeOfClass = sizeof(TRndClothMesh);
			pObj = reinterpret_cast<unsigned char*>(new (pObj) TRndClothMesh);
			break;
		}
		default:
		{
			block.m_sizeOfClass = 0xFFFFFFFF;
			break;
		}
		}

		if (s_pNumVTablePointers[block.m_class] != 0)
		{
			unsigned int idx = 0;
			for (unsigned int j = 0; j < block.m_numObjects; ++j)
			{
				for (unsigned int k = 0; k < s_pNumVTablePointers[block.m_class]; ++k)
				{
					block.m_pVTablePointers[idx] = *reinterpret_cast<unsigned int*>(pObj + s_ppVTablePointers[block.m_class][k]);
					++idx;
				}
				pObj += block.m_sizeOfClass;
			}
		}
	}

	archive.Serialize(pData, allocGroup.m_size);

	for (unsigned int i = 0; i < allocGroup.m_numBlocks; ++i)
	{
		TRndMemImageBlock& block = allocGroup.m_pBlocks[i];
		if (s_pNumVTablePointers[block.m_class] != 0)
		{
			unsigned int idx = 0;
			unsigned char* pDest = reinterpret_cast<unsigned char*>(pData) + block.m_allocationGroupOffset;
			for (unsigned int j = 0; j < block.m_numObjects; ++j)
			{
				for (unsigned int k = 0; k < s_pNumVTablePointers[block.m_class]; ++k)
				{
					*reinterpret_cast<unsigned int*>(pDest + s_ppVTablePointers[block.m_class][k]) = block.m_pVTablePointers[idx];
					++idx;
				}
				pDest += block.m_sizeOfClass;
			}
		}
	}

	unsigned int numLocalPointers;
	archive << numLocalPointers;
	TRndMemImageLocalPointer* pLocalPointers = new TRndMemImageLocalPointer[numLocalPointers];
	archive.Serialize(pLocalPointers, numLocalPointers * sizeof(TRndMemImageLocalPointer));
	for (unsigned int i = 0; i < numLocalPointers; ++i)
	{
		unsigned int* pPointing = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pData) + pLocalPointers[i].m_pointingOffset);
		unsigned int pointed = reinterpret_cast<unsigned int>(reinterpret_cast<unsigned char*>(pData) + pLocalPointers[i].m_pointedOffset);
		*pPointing = pointed;
	}
	delete[] pLocalPointers;
}






























// Repairs the pointers that lead from one allocation group to another. The groups at both ends of every such
// pointer must be loaded by now. Reads nothing from the archive.
void TRndMemImage::PatchGlobalPointers(TArchive& archive) // FUNCTION: SHH 0x11150b10
{
	for (unsigned int i = 0; i < m_pHeader->m_numGlobalPointers; ++i)
	{
		unsigned int pointingByteOffset = m_pHeader->m_pGlobalPointers[i].m_byteOffsetInPointingBlock;
		unsigned int sourceAllocationGroupID = m_pHeader->m_pGlobalPointers[i].m_pointingBlockID;
		unsigned int destinationOffset = m_pHeader->m_pGlobalPointers[i].m_byteOffsetInPointedBlock;
		unsigned int destinationAllocationGroupID = m_pHeader->m_pGlobalPointers[i].m_pointedBlockID;

		ASSERTMSG(sourceAllocationGroupID < m_pHeader->m_numAllocationGroups, "Allocation group out of range (not loaded?)");
		ASSERTMSG(destinationAllocationGroupID < m_pHeader->m_numAllocationGroups, "Allocation group out of range (not loaded?)");
		ASSERTMSG(m_pHeader->m_pAllocationGroups[sourceAllocationGroupID].m_pData, "Allocation group not loaded");
		ASSERTMSG(m_pHeader->m_pAllocationGroups[destinationAllocationGroupID].m_pData, "Allocation group not loaded");

		unsigned int* pSource = reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(m_pHeader->m_pAllocationGroups[sourceAllocationGroupID].m_pData) + pointingByteOffset);
		unsigned int destinationAddress = reinterpret_cast<unsigned int>(reinterpret_cast<unsigned char*>(m_pHeader->m_pAllocationGroups[destinationAllocationGroupID].m_pData) + destinationOffset);
		*pSource = destinationAddress;
	}
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x11151230 ??_GTRndMemImage@@UAEPAXI@Z

unsigned int TRndMemImage::s_pNumVTablePointers[8];
unsigned int* TRndMemImage::s_ppVTablePointers[8];
