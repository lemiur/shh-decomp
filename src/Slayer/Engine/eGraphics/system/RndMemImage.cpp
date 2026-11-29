#include "RndMemImage.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdMem_Track.h"


TRndMemImage::TRndMemImage() // FUNCTION: SHH 0x1114fcb0
{
	m_pHeader = 0;
}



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


















void TRndMemImage::Init() // STUB: SHH 0x1114fdb0 // The class-to-vtable initialization table remains incomplete.
{
	// The class-to-vtable initialization table needs recovery.






















































}



void TRndMemImage::Shutdown() // FUNCTION: SHH 0x11150170
{
	for (unsigned int i = 0; i < sizeof(s_pNumVTablePointers) / sizeof(s_pNumVTablePointers[0]); ++i)
	{
		s_pNumVTablePointers[i] = 0;
		if (s_ppVTablePointers[i])
			delete[] s_ppVTablePointers[i];
	}
}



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



void TRndMemImage::LoadAndInitAllocationGroup(TArchive& archive, unsigned int allocationGroupID, void* pData, unsigned int archivePos) // STUB: SHH 0x11150410 // Class-specific object construction and pointer fixups remain incomplete.
{
	// Class-specific object construction and pointer patching need recovery.




























































































































































}



void TRndMemImage::PatchGlobalPointers(TArchive& archive) // STUB: SHH 0x11150b10 // Global-pointer records and the archive read-and-patch sequence remain incomplete.
{
	// The global-pointer records and archive reads need recovery.
















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11151230 ??_GTRndMemImage@@UAEPAXI@Z

unsigned int TRndMemImage::s_pNumVTablePointers[8];
unsigned int* TRndMemImage::s_ppVTablePointers[8];
