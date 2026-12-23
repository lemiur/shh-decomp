#include "RenderAPI.h"
#include "Geometry/RndImm.h"
#include "../Helpers/Rnd2DPrim.h"
#include "System/RndCameraState.hpp"
#include "../system/rndDeviceManager.h"
#include "../system/RndResourceManager.h"
#include "StdMem_Track.h"
#include "StdMemory.h"
#include "System/RndMemory.h"
#include <d3d9.h>
#include "RndVtxFormat.h"
enum eIMMBankType
{
	IMMBANKTYPE_VERTEX = 0,
	IMMBANKTYPE_INDEX = 1,
	IMMBANKTYPE_MAX = 2
};
#include "../material/RndMaterial_IMM.h"
enum
{
	RND_IMM_NUM_BUFFER_SETS = 1,
	RND_IMM_MAX_BANKS = 33,
	RND_IMM_UNUSED_ELEMENT = 255,
	RND_IMM_UNUSED_HANDLE = 255,
	RND_IMM_HAS_WORLD_MATRIX = 4
};
struct TRndImmBank
{
	unsigned int m_allocatedSpace;
	unsigned int m_totalSpace;
	void* m_pBuffer;
	void Create(int allocatedBytes, eIMMBankType bankType);
	void Destroy(eIMMBankType bankType);
};
// A set of large dynamic vertex or index buffers, from which one-frame batches take their space.
struct TRndImmBankPool
{
	TRndImmBank m_bank[RND_IMM_NUM_BUFFER_SETS][RND_IMM_MAX_BANKS];
	unsigned short m_numBanksAllocated;
	unsigned short m_bankType;
	void Create(unsigned int allocatedBanks, int allocatedBytes, int remainderBytes, eIMMBankType bankType);
	void Destroy();
	void OnMapUnload();
	unsigned int GetBuffer(unsigned int numElements, int elementSize, void** ppBuffer);
};
// A block of batch objects that are allocated together and handed out from a free list.
struct TRndImmGeometryBatch
{
	TRndImmGeometry* m_pHandles;
	TRndImmGeometryBatch* m_pNext;
	unsigned int m_numHandles;
	TRndImmGeometryBatch(unsigned int numHandles);
	~TRndImmGeometryBatch();
};
// A material from the pool that simple textured batches use, linked into the free list.
struct TRndImmMaterial
{
	TResource<TRndMaterial> m_pMaterial;
	TRndImmMaterial* m_pNext;
};

struct TRndMaterial_IMM;
// A block of pool materials that are allocated together.
struct TRndImmMaterialBatch
{
	TRndImmMaterial* m_pImmMaterials;
	TResource<TRndMaterial_IMM>* m_pMaterials;
	unsigned int m_numMaterials;
	TRndImmMaterialBatch* m_pNext;
	TRndImmMaterialBatch(unsigned int numMaterials);
	~TRndImmMaterialBatch();
};
// Keeps the free lists of batches and materials, and the list of batches that live for one frame only.
struct TRndImmHandleCoordinator
{
	TRndImmGeometry* m_pFreeHandle;
	TRndImmGeometry** m_ppDeadHandle;
	TRndImmGeometry* m_pDeadHandle[RND_IMM_NUM_BUFFER_SETS];
	TRndImmGeometryBatch* m_pGeomHandleBatch;
	TRndImmGeometryBatch** m_ppGeomHandleBatch;
	TRndImmMaterial* m_pFreeMaterial;
	TRndImmMaterialBatch* m_pMaterialBatch;
	TRndImmMaterialBatch** m_ppMaterialBatch;
	TRndImmHandleCoordinator();
};












// GLOBAL: SHH 0x11dfd6c0
TRndImmBankPool TRndImmStream::s_bankPool[IMMBANKTYPE_MAX][RND_IMM_NUM_BUFFER_SETS];
// GLOBAL: SHH 0x11dfd9e4
bool TRndImmStream::s_bDiscardDynamicBuffer[RND_IMM_NUM_BUFFER_SETS] = { 0 };


static unsigned int s_bankBufferIndex[RND_IMM_NUM_BUFFER_SETS];

enum { RND_IMM_NUM_VTX_FORMATS = 7, IMMBUFFER_ONESHOT = 0, IMMBUFFER_STATIC = 1, IMMBUFFER_REUSABLE = 2, IMMBUFFER_EDITABLE = 4 };


TRndImmPrim TRndImmGeometry::s_primTranslate[6] = { 0 }; unsigned char TRndImmGeometry::s_vtxFmtLookup[8] = { 0 };
#define Int(value) static_cast<int>(value)

enum { RND_IMM_CONSTRUCTED = 0x10 };
enum { IMM_MAX_ORDINALS = 4 };

// Allocates raw memory for numHandles batches and links them into a free list; no constructor runs yet.
TRndImmGeometryBatch::TRndImmGeometryBatch(unsigned int numHandles) // FUNCTION: SHH 0x11044e80
{
	m_pHandles = reinterpret_cast<TRndImmGeometry*>(new unsigned char[numHandles * sizeof(TRndImmGeometry)]);
	if (m_pHandles)
	{
		m_numHandles = numHandles;

		TRndImmGeometry* pHandle = m_pHandles;
		unsigned int numLinks = numHandles - 1;
		while (numLinks--)
		{
			TRndImmGeometry* pNextHandle = pHandle + 1;
			pHandle->m_flags = 0;
			pHandle->m_pNextToDie = 0;
			pHandle->m_pNextFree = pNextHandle;
			pHandle = pNextHandle;
		}
		pHandle->m_flags = 0;
		pHandle->m_pNextToDie = 0;
		pHandle->m_pNextFree = 0;
	}
	else
	{
		m_numHandles = 0;
	}
	m_pNext = 0;





}

// Destroys the batches that are still in use, then frees the block of memory.
TRndImmGeometryBatch::~TRndImmGeometryBatch() // FUNCTION: SHH 0x11044f70
{
	TRndImmGeometry* pHandle = m_pHandles;
	while (m_numHandles--)
	{
		TRndImmGeometry* pNextHandle = pHandle + 1;
		if (pHandle->m_flags & RND_IMM_CONSTRUCTED)
		{
			pHandle->m_flags &= ~RND_IMM_CONSTRUCTED;
			delete pHandle;
		}
		pHandle = pNextHandle;
	}
	unsigned char* pBuffer = reinterpret_cast<unsigned char*>(m_pHandles);
	delete[] pBuffer;








}


// Sets the size of the bank in bytes. The buffer itself is created on first use, in GetBuffer().
void TRndImmBank::Create(const int allocatedBytes, eIMMBankType bankType) // FUNCTION: SHH 0x11045020
{
	m_totalSpace = allocatedBytes;
	m_allocatedSpace = 0;
	m_pBuffer = 0;
}

// Releases the bank's vertex or index buffer and leaves the bank with no space.
void TRndImmBank::Destroy(eIMMBankType bankType) // FUNCTION: SHH 0x11045050
{
	if (bankType == IMMBANKTYPE_VERTEX)
	{
		TRndResourceManager::Destroy(static_cast<TRndVertexBufferResource*>(m_pBuffer));
	}
	else
	{
		TRndResourceManager::Destroy(static_cast<TRndIndexBufferResource*>(m_pBuffer));
	}
	m_allocatedSpace = 0;
	m_totalSpace = 0;
	m_pBuffer = 0;
}
void TRndImmBankPool::Create(const unsigned int allocatedBanks, const int allocatedBytes, const int remainderBytes, eIMMBankType bankType) // FUNCTION: SHH 0x110450a0
{
	m_numBanksAllocated = static_cast<unsigned short>(allocatedBanks);
	m_bankType = static_cast<unsigned short>(bankType);
	for (unsigned int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		unsigned int j;
		for (j = 0; j < allocatedBanks - 1; ++j)
		{
			m_bank[i][j].Create(allocatedBytes, bankType);
		}
		m_bank[i][j].Create(remainderBytes, bankType);
	}




}
// Releases the buffers of all banks in the pool.
void TRndImmBankPool::Destroy() // FUNCTION: SHH 0x11045150
{
	for (unsigned int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		for (unsigned int j = 0; j < m_numBanksAllocated; ++j)
		{
			m_bank[i][j].Destroy(static_cast<eIMMBankType>(m_bankType));
		}
	}
	m_numBanksAllocated = 0;

}

// Releases the buffers that do not live in the global heap; they are created again when next needed.
void TRndImmBankPool::OnMapUnload() // FUNCTION: SHH 0x110451d0
{
	for (unsigned int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		for (unsigned int j = 0; j < m_numBanksAllocated; ++j)
		{
			void* pBuffer = m_bank[i][j].m_pBuffer;
			if (Mem_DataIsInGlobalHeap(pBuffer))
				continue;
			if (m_bankType == IMMBANKTYPE_VERTEX)
				TRndResourceManager::Destroy(static_cast<TRndVertexBufferResource*>(pBuffer));
			else
				TRndResourceManager::Destroy(static_cast<TRndIndexBufferResource*>(pBuffer));
			m_bank[i][j].m_allocatedSpace = 0;
			m_bank[i][j].m_pBuffer = 0;
		}
	}

}

// Reserves space in the first bank with room; returns the first element's index. No room: *ppBuffer = 0.
unsigned int TRndImmBankPool::GetBuffer(const unsigned int numElements, const int elementSize, void** ppBuffer) // FUNCTION: SHH 0x110452c0
{
	const unsigned int bufferIndex = s_bankBufferIndex[0];
	for (unsigned short i = 0; i < m_numBanksAllocated; ++i)
	{
		TRndImmBank* pImmBank = &m_bank[bufferIndex][i];
		unsigned int usedBytes = pImmBank->m_allocatedSpace;
		unsigned int offsetElements = usedBytes / elementSize;
		if (usedBytes % elementSize)
		{
			++offsetElements;
		}
		unsigned int offsetInBytes = offsetElements * elementSize;
		unsigned int numBytes = numElements * elementSize;
		unsigned int newLength = offsetInBytes + numBytes;
		if (newLength <= pImmBank->m_totalSpace)
		{
			pImmBank->m_allocatedSpace = newLength;
			if (!pImmBank->m_pBuffer)
			{
				Mem_PushCategory("IMM Bank", MEMORYGROUP_RENDERER_SYSTEM);
				TRndHeap::PushCategory("IMM Bank");
				if (m_bankType == IMMBANKTYPE_VERTEX)
				{
					pImmBank->m_pBuffer = TRndResourceManager::CreateVertexBuffer(pImmBank->m_totalSpace, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, true);
				}
				else
				{
					pImmBank->m_pBuffer = TRndResourceManager::CreateIndexBuffer(pImmBank->m_totalSpace, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, 0, true);
				}
				TRndHeap::PopCategory();
				Mem_PopCategory("IMM Bank");
			}
			*ppBuffer = pImmBank->m_pBuffer;
			return offsetElements;
		}
	}
	*ppBuffer = 0;
	return 0;















}

// Splits memoryAllowance bytes of vertex data into banks of 128 KB, plus a smaller last one for the rest, and
// gives each an index bank to match. No buffer is created yet.
void TRndImmStream::Init(const int memoryAllowance) // FUNCTION: SHH 0x11045420
{
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		unsigned int maxVertices;
		unsigned int vertexBudget;
		if (i == 1)
		{
			maxVertices = 8192;
			vertexBudget = memoryAllowance;
		}
		else
		{
			maxVertices = 8192;
			vertexBudget = memoryAllowance;
		}
		unsigned int bankSize = maxVertices * 16;
		unsigned int numBanksAllocated = vertexBudget / bankSize;


		ASSERT(numBanksAllocated < RND_IMM_MAX_BANKS);
		unsigned int remainder;
		if (memoryAllowance % bankSize)
		{
			remainder = memoryAllowance - numBanksAllocated * bankSize;
			++numBanksAllocated;
		}
		else
		{
			remainder = bankSize;
		}
		s_bankPool[IMMBANKTYPE_VERTEX][i].Create(numBanksAllocated, bankSize, remainder, IMMBANKTYPE_VERTEX);
		s_bankPool[IMMBANKTYPE_INDEX][i].Create(numBanksAllocated, maxVertices * sizeof(unsigned short), remainder / 16 * sizeof(unsigned short), IMMBANKTYPE_INDEX);
		s_bDiscardDynamicBuffer[i] = false;
	}


}


// Releases all shared vertex and index buffers.
void TRndImmStream::ShutDown() // FUNCTION: SHH 0x11045540
{
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		s_bankPool[IMMBANKTYPE_VERTEX][i].Destroy();
		s_bankPool[IMMBANKTYPE_INDEX][i].Destroy();
	}

}

// Releases the shared buffers that were allocated for the map being unloaded.
void TRndImmStream::OnMapUnload() // FUNCTION: SHH 0x11045590
{
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		s_bankPool[IMMBANKTYPE_VERTEX][i].OnMapUnload();
		s_bankPool[IMMBANKTYPE_INDEX][i].OnMapUnload();
	}
}

// Sets up immediate mode drawing: pools of batches and materials, matrices for the two screen coordinate
// systems, vertex banks, the five vertex formats and the table of primitive types. numHandles is not used.
void TRndImmGeometry::Init(const int numHandles, const int numPreAllocHandles, const int numPreAllocMaterials, const int memoryAllowance, const int resolutionWidth, const int resolutionHeight, const int virtualScreenWidth, const int virtualScreenHeight) // FUNCTION: SHH 0x110455e0
{
	Mem_PushCategory("IMM Handles", MEMORYGROUP_RENDERER_SYSTEM);
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		TRndImmHandleCoordinator& coordinator = s_handleCoordinator[i];
		TRndImmGeometryBatch* pGeomBatch = new TRndImmGeometryBatch(numPreAllocHandles);
		*coordinator.m_ppGeomHandleBatch = pGeomBatch;
		coordinator.m_ppGeomHandleBatch = &pGeomBatch->m_pNext;
		coordinator.m_pFreeHandle = pGeomBatch->m_pHandles;
		coordinator.m_ppDeadHandle = &coordinator.m_pDeadHandle[0];
	}
	Mem_PopCategory("IMM Handles");

	Mem_PushCategory("IMM Materials", MEMORYGROUP_RENDERER_SYSTEM);
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		TRndImmHandleCoordinator& coordinator = s_handleCoordinator[i];
		TRndImmMaterialBatch* pMatBatch = new TRndImmMaterialBatch(numPreAllocMaterials);
		*coordinator.m_ppMaterialBatch = pMatBatch;
		coordinator.m_ppMaterialBatch = &pMatBatch->m_pNext;
		coordinator.m_pFreeMaterial = pMatBatch->m_pImmMaterials;
	}
	Mem_PopCategory("IMM Materials");

	for (int i = 0; i < 3; ++i)
	{
		s_coordSysMtx[i].Identity();
	}
	s_coordSysMtx[1].rx.x = static_cast<float>(static_cast<float>(resolutionWidth - 1) * 2.0 / static_cast<float>(virtualScreenWidth - 1));
	s_coordSysMtx[1].ry.y = static_cast<float>(static_cast<float>(resolutionHeight - 1) * -2.0 / static_cast<float>(virtualScreenHeight - 1));
	s_coordSysMtx[1].rl.x = -1.0f;
	s_coordSysMtx[1].rl.y = 1.0f;
	s_coordSysMtx[2].rx.x = 2.0f;
	s_coordSysMtx[2].ry.y = -2.0f;
	s_coordSysMtx[2].rl.x = -1.0f;
	s_coordSysMtx[2].rl.y = 1.0f;

	TRndImmStream::Init(memoryAllowance);

	TRndImmVtxFormat* pFmt = &s_vtxFormats[0];
	TRndVtxFormat::Begin(5);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, RND_VTXATTRIBUTESIZE_D3DCOLOR);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, RND_VTXATTRIBUTESIZE_BYTE_4);
	pFmt->SetFormat(TRndVtxFormat::EndAndRegister(true, true));

	pFmt = &s_vtxFormats[3];
	TRndVtxFormat::Begin(4);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_NORMAL, RND_VTXATTRIBUTESIZE_BYTE_4);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	pFmt->SetFormat(TRndVtxFormat::EndAndRegister(true, true));

	pFmt = &s_vtxFormats[1];
	TRndVtxFormat::Begin(4);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, RND_VTXATTRIBUTESIZE_D3DCOLOR);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	pFmt->SetFormat(TRndVtxFormat::EndAndRegister(true, true));

	pFmt = &s_vtxFormats[2];
	TRndVtxFormat::Begin(3);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_COLOR, RND_VTXATTRIBUTESIZE_D3DCOLOR);
	pFmt->SetFormat(TRndVtxFormat::EndAndRegister(true, true));

	pFmt = &s_vtxFormats[4];
	TRndVtxFormat::Begin(3);
	TRndVtxFormat::AddStreamDelimiter(0);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_POSITION, RND_VTXATTRIBUTESIZE_FLOAT32_3);
	TRndVtxFormat::AddVtxAttribute(RND_VTXATTRIBUTEUSAGE_TEXCOORD, RND_VTXATTRIBUTESIZE_FLOAT32_2);
	pFmt->SetFormat(TRndVtxFormat::EndAndRegister(true, true));

	MemSet(s_vtxFmtLookup, 0xff, 8);
	s_vtxFmtLookup[1] = 2;
	s_vtxFmtLookup[3] = 1;
	s_vtxFmtLookup[7] = 0;
	s_vtxFmtLookup[6] = 3;
	s_vtxFmtLookup[2] = 4;

	s_primTranslate[0].m_primitiveType = 4;
	s_primTranslate[0].m_scale = 3.0f;
	s_primTranslate[0].m_add = 0;
	s_primTranslate[1].SetData(5, 1.0f, -2);
	s_primTranslate[2].SetData(2, 2.0f, 0);
	s_primTranslate[3].SetData(3, 1.0f, -1);
	s_primTranslate[4].SetData(1, 1.0f, 0);
	s_primTranslate[5].SetData(5, 1.0f, -2);

	s_bankBufferIndex[0] = 0;
	for (int i = 1; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		s_bankBufferIndex[i] = 0;
	}

























}

// Deletes all batches and materials, including those still in use, and forgets the vertex formats.
void TRndImmGeometry::ShutDown() // FUNCTION: SHH 0x11045bf0
{
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		TRndImmHandleCoordinator& coordinator = s_handleCoordinator[i];

		TRndImmGeometryBatch* pGeomBatch = coordinator.m_pGeomHandleBatch;
		while (pGeomBatch)
		{
			TRndImmGeometryBatch* pNextGeomBatch = pGeomBatch->m_pNext;
			delete pGeomBatch;
			pGeomBatch = pNextGeomBatch;
		}
		coordinator.m_pGeomHandleBatch = 0;
		coordinator.m_pFreeHandle = 0;

		TRndImmMaterialBatch* pBatch = coordinator.m_pMaterialBatch;
		while (pBatch)
		{
			TRndImmMaterialBatch* pNextMaterialBatch = pBatch->m_pNext;
			delete pBatch;
			pBatch = pNextMaterialBatch;
		}
	}

	for (int i = 0; i < RND_IMM_NUM_VTX_FORMATS; ++i)
	{
		s_vtxFormats[i].Destroy();
	}











}

// Deletes the one-frame batches and every pool block that was allocated for the map, not globally.
void TRndImmGeometry::OnMapUnload() // FUNCTION: SHH 0x11045d30
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_HANDLE));

	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		TRndImmHandleCoordinator& coord = s_handleCoordinator[i];

		for (unsigned int j = 0; j < RND_IMM_NUM_BUFFER_SETS; ++j)
		{
			TRndImmGeometry* pHandle = coord.m_pDeadHandle[j];
			while (pHandle)
			{
				TRndImmGeometry* pNext = pHandle->m_pNextToDie;
				delete pHandle;
				pHandle = pNext;
			}
			coord.m_pDeadHandle[j] = 0;
		}
		s_bankBufferIndex[i] = 0;
		coord.m_ppDeadHandle = &coord.m_pDeadHandle[0];

		TRndImmGeometryBatch* pGeomHandleBatch;
		TRndImmGeometry* pFreeHead = coord.m_pFreeHandle;
		TRndImmGeometry** ppFreeGeom = &coord.m_pFreeHandle;
		while (pFreeHead)
		{
			TRndImmGeometry* pNext = pFreeHead->m_pNextFree;
			if (Mem_DataIsInGlobalHeap(pFreeHead))
			{
				*ppFreeGeom = pFreeHead;
				ppFreeGeom = &pFreeHead->m_pNextFree;
			}
			pFreeHead = pNext;
		}
		*ppFreeGeom = 0;

		pGeomHandleBatch = coord.m_pGeomHandleBatch;
		coord.m_ppGeomHandleBatch = &coord.m_pGeomHandleBatch;
		while (pGeomHandleBatch)
		{
			TRndImmGeometryBatch* pNext = pGeomHandleBatch->m_pNext;
			if (Mem_DataIsInGlobalHeap(pGeomHandleBatch))
			{
				*coord.m_ppGeomHandleBatch = pGeomHandleBatch;
				coord.m_ppGeomHandleBatch = &pGeomHandleBatch->m_pNext;
			}
			else
			{
				delete pGeomHandleBatch;
			}
			pGeomHandleBatch = pNext;
		}
		*coord.m_ppGeomHandleBatch = 0;

		TRndImmMaterial* pFreeMat = coord.m_pFreeMaterial;
		TRndImmMaterial** ppFreePtr = &coord.m_pFreeMaterial;
		while (pFreeMat)
		{
			TRndImmMaterial* pNext = pFreeMat->m_pNext;
			if (Mem_DataIsInGlobalHeap(pFreeMat))
			{
				*ppFreePtr = pFreeMat;
				ppFreePtr = &pFreeMat->m_pNext;
			}
			pFreeMat = pNext;
		}
		*ppFreePtr = 0;

		TRndImmMaterialBatch* pMatBatch = coord.m_pMaterialBatch;
		coord.m_ppMaterialBatch = &coord.m_pMaterialBatch;
		while (pMatBatch)
		{
			TRndImmMaterialBatch* pNext = pMatBatch->m_pNext;
			if (Mem_DataIsInGlobalHeap(pMatBatch))
			{
				*coord.m_ppMaterialBatch = pMatBatch;
				coord.m_ppMaterialBatch = &pMatBatch->m_pNext;
			}
			else
			{
				delete pMatBatch;
			}
			pMatBatch = pNext;
		}
		*coord.m_ppMaterialBatch = 0;
	}

	TRndImmStream::OnMapUnload();








































}

// Starts as an empty batch: no material or vertices, static, and never culled by view or sector.
TRndImmGeometry::TRndImmGeometry() // FUNCTION: SHH 0x11046050
{
	m_pImmMaterial = 0;
	m_pMaterial = 0;
	m_pLightmap = TResource<TRndTexture>::Null;
	m_primType = 0;
	m_pVtxFmt = 0;
	m_setConstants = 0;
	m_renderListFlags = 0;

	m_handlePoolIndex = RND_IMM_UNUSED_HANDLE;
	m_renderBufferIndex = 0;
	m_flags = 0;
	m_renderRangeStart = 0xffffffff;
	m_renderRangeCount = 0xffffffff;

	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		m_dataStream[i][IMMSTREAM_VERTEX].Clean();
		m_dataStream[i][IMMSTREAM_CONTROL].Clean();
	}

	SetRenderableType(RND_RENDERABLE_IMMBATCH);
	DisableFrustumCulling();
	DisableSectorable();
	SetAsStatic();
}
// Puts the batch back on the free list of its pool and releases its vertices and material.
TRndImmGeometry::~TRndImmGeometry() // FUNCTION: SHH 0x11046240
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_HANDLE));


	if (m_flags & RND_IMM_CONSTRUCTED)
	{
		if (m_handlePoolIndex != RND_IMM_UNUSED_HANDLE)
		{
			// The handle goes back on its pool's free list.
			TRndImmHandleCoordinator& coordinator = s_handleCoordinator[m_handlePoolIndex];


			m_pNextFree = coordinator.m_pFreeHandle;
			coordinator.m_pFreeHandle = this;
		}

		m_flags &= ~RND_IMM_CONSTRUCTED;
	}


	FreeVtxData();

	m_pNextToDie = 0;
}

// Releases the material and the vertex streams. Does nothing for a batch that is not from the pool.
void TRndImmGeometry::FreeVtxData() // FUNCTION: SHH 0x11046330
{
	if (m_handlePoolIndex != RND_IMM_UNUSED_HANDLE)
	{
		FreeMaterial();
		TRndImmStream* pStream = m_dataStream[m_renderBufferIndex];
		pStream[0].Destroy();
		pStream[1].Destroy();
		m_handlePoolIndex = RND_IMM_UNUSED_HANDLE;
	}




}

// Gives the pool material back to the free list, if this batch uses one.
inline void TRndImmGeometry::FreeMaterial() // FUNCTION: SHH 0x11048d90
{
	if (m_pImmMaterial)
	{
		TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_MATERIAL));
		TRndImmHandleCoordinator& coordinator = s_handleCoordinator[m_handlePoolIndex];
		m_pImmMaterial->m_pNext = coordinator.m_pFreeMaterial;
		coordinator.m_pFreeMaterial = m_pImmMaterial;
		m_pImmMaterial = 0;
	}



}

// Queues the batch for deletion by the device manager instead of deleting it at once.
void TRndImmGeometry::MarkForDeletion() // FUNCTION: SHH 0x110463a0
{
	TRndDeviceManager::AddDeadRenderable(this);
}

// Marks every vertex attribute as absent.
void TRndImmStreamFormat::Clean() // FUNCTION: SHH 0x110463c0
{
	for (int i = 0; i < static_cast<int>(sizeof(m_element) / sizeof(m_element[0])); ++i)
	{
		for (int j = 0; j < static_cast<int>(sizeof(m_element[i]) / sizeof(m_element[i][0])); ++j)
		{
			m_element[i][j].m_offset = RND_IMM_UNUSED_ELEMENT;
		}
	}
	m_stride = 0;

}

// Looks up the offset and size of each vertex attribute in one stream of the format, and the vertex size.
void TRndImmStreamFormat::SetStreamFormat(TRndVtxFormat* pVtxFormat, unsigned short streamID) // FUNCTION: SHH 0x11046420
{
	if (pVtxFormat)
	{
		const TRndVtxAttribute* pAttrib = pVtxFormat->GetAttributes();
		unsigned short numAttributes = pVtxFormat->GetNumAttributes();
		unsigned short currentStream = 0;
		unsigned short numElementOrdinals[RND_VTXATTRIBUTEUSAGE_NUMTYPES];
		for (int i = 0; i < RND_VTXATTRIBUTEUSAGE_NUMTYPES; ++i)
			numElementOrdinals[i] = 0;

		while (numAttributes--)
		{
			if (pAttrib->m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
			{
				if (streamID == currentStream)
				{
					unsigned short offset = 0;
					++pAttrib;
					while (numAttributes > 0 && pAttrib->m_usage != RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
					{
						unsigned short size = pAttrib->GetByteLengthOfVtxAttributeSize();
						unsigned short ordinalIndex = numElementOrdinals[pAttrib->m_usage];
						--numAttributes;




						ASSERTMSG(ordinalIndex < IMM_MAX_ORDINALS, "Too many vertex attribute ordinals");
						m_element[pAttrib->m_usage][ordinalIndex].m_offset = offset;
						m_element[pAttrib->m_usage][ordinalIndex].m_size = size;
						++numElementOrdinals[pAttrib->m_usage];
						offset += size;
						++pAttrib;
					}
					m_stride = offset;
					return;
				}
				++currentStream;
			}
			++pAttrib;
		}
	}










}

// Switches to a custom vertex format; a second stream in the format also makes the batch indexed.
void TRndImmGeometry::SetVertexFormat(const TRndVtxFormat* pFormat) // FUNCTION: SHH 0x11046610
{
	TRndVtxFormat* pVtxFormat = const_cast<TRndVtxFormat*>(pFormat);
	TRndImmStream* pStreams = m_dataStream[m_renderBufferIndex];
	pStreams[0].m_format.SetStreamFormat(pVtxFormat, 0);
	pStreams[1].m_format.SetStreamFormat(pVtxFormat, 1);

	m_pVtxFmt = pVtxFormat;

	if (pStreams[1].m_format.m_stride)
		pStreams[0].m_bIsIndexed = true;





}

// Sets the transform of a 3D batch, or removes it for 0. Ignored for batches in screen coordinates.
void TRndImmGeometry::SetWorldMtx(const TMatrix4* pMatrix) // FUNCTION: SHH 0x11046690
{
	if (m_coordSystem == RND3DCOORD)
	{
		if (pMatrix)
		{
			m_worldTransform[m_renderBufferIndex] = *pMatrix;
			m_stateFlags[m_renderBufferIndex] += 0x10;
			m_flags |= RND_IMM_HAS_WORLD_MATRIX;
		}
		else
		{
			m_worldTransform[m_renderBufferIndex].Identity();
			m_stateFlags[m_renderBufferIndex] -= 0x10;
			m_flags &= ~RND_IMM_HAS_WORLD_MATRIX;
		}
		m_stateFlags[m_renderBufferIndex] += 0x400008;
	}






}

// Sets the bounding sphere and marks it as changed.
void TRndImmGeometry::SetBound(const TBoundSphere& bound) // FUNCTION: SHH 0x110467a0
{
	m_boundSphere[m_renderBufferIndex] = bound;
	m_stateFlags[m_renderBufferIndex] += 0x400000;

	AddStateFlag(0x80, 0);

}

// Takes a pool material and sets its texture, blending and render states. 0 if no memory is left.
TRndImmMaterial* TRndImmGeometry::CreateMaterial(TRndTexture* pTexture, const unsigned int renderStateFlags, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold) // FUNCTION: SHH 0x11046830
{
	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_MATERIAL));


	const int coordinatorIndex = 0;
	TRndImmHandleCoordinator& handleCoordinator = s_handleCoordinator[coordinatorIndex];

	// Out of free materials: chain another batch of them onto the coordinator.
	if (!handleCoordinator.m_pFreeMaterial)
	{

		Mem_PushCategory("IMM Materials", MEMORYGROUP_RENDERER_SYSTEM);

		TRndImmMaterialBatch* pBatch = new TRndImmMaterialBatch(32);

		Mem_PopCategory("IMM Materials");

		if (pBatch && pBatch->m_numMaterials)
		{
			*handleCoordinator.m_ppMaterialBatch = pBatch;
			handleCoordinator.m_ppMaterialBatch = &pBatch->m_pNext;
			handleCoordinator.m_pFreeMaterial = pBatch->m_pImmMaterials;
		}
		else
		{
			return 0;
		}
		Log(TErrorString("RND MEM WARNING: had to allocate an extra IMM material batch!"));
	}


	TRndImmMaterial* pImmMaterial = handleCoordinator.m_pFreeMaterial;



	TResource<TRndMaterial> pMaterial = pImmMaterial->m_pMaterial;
	pMaterial->m_pTextures[0].SetPtr(pTexture);
	pMaterial->m_alphaTestMode = alphaTestType;
	pMaterial->m_alphaTestThreshold = alphaTestThreshold / 255.0f;

	pMaterial->m_finalBlendMode = blendType;
	// Render-state bits: 1 disables the depth test, 2 the depth write, 4 back-face culling; 8 clamps the UVs.
	if (!renderStateFlags)
	{
		pMaterial->m_zTest = true;
		pMaterial->m_zWrite = true;
		pMaterial->m_backfaceCull = true;
		pMaterial->m_pUAddressModes[0] = RND_UVADDRESS_WRAP;
		pMaterial->m_pVAddressModes[0] = RND_UVADDRESS_WRAP;
	}
	else
	{
		pMaterial->m_zTest = !(renderStateFlags & 1);
		pMaterial->m_zWrite = !(renderStateFlags & 2);
		pMaterial->m_backfaceCull = !(renderStateFlags & 4);
		pMaterial->m_pUAddressModes[0] = static_cast<TRndUVAddressType>((renderStateFlags & 8) != 0);
		pMaterial->m_pVAddressModes[0] = static_cast<TRndUVAddressType>((renderStateFlags & 8) != 0);
	}

	handleCoordinator.m_pFreeMaterial = handleCoordinator.m_pFreeMaterial->m_pNext;

	return pImmMaterial;
}

// Prepares a new batch: primitive type and its flag bits, vertex format, buffer type and coordinate system.
void TRndImmGeometry::InitialiseBatch(const unsigned int primType, const int maxVertices, const unsigned int buffType, const unsigned int vtxComponents, const eRndCoordSystem coordSystem) // FUNCTION: SHH 0x11046af0
{
	const unsigned int multiStripMask = primType & 0x40;
	const unsigned int basePrim = primType & 0x3f;
	const bool bMulti = ((basePrim == 1) && (multiStripMask != 0)) ? 1 : 0;
	TRndImmVtxFormat* pVtxFmt = GetVertexFormat(vtxComponents);
	if (buffType == IMMBUFFER_ONESHOT || bMulti)
		ASSERTMSG(maxVertices < 65536, "TRndImmGeometry::InitialiseBatch - maxVertices is greater than 64K");

	ASSERTMSG(((buffType==IMMBUFFER_ONESHOT)||(buffType==IMMBUFFER_STATIC)||(buffType==(IMMBUFFER_STATIC|IMMBUFFER_EDITABLE))||(buffType==(IMMBUFFER_STATIC|IMMBUFFER_REUSABLE))), "Invalid buffer type!");

	m_flags &= RND_IMM_CONSTRUCTED;
	m_pImmMaterial = 0;
	m_pMaterial = 0;
	m_coordSystem = static_cast<unsigned short>(coordSystem);
	m_primType = basePrim;
	m_flags |= (primType & 0x80) ? 1 : 0;
	m_flags |= (primType & 0x100) ? 2 : 0;
	m_flags |= (buffType == IMMBUFFER_ONESHOT) ? 8 : 0;

	if (primType & 0x80)
		SetAsProp();
	if (primType & 0x100)
		SetAsStaticProp();

	m_pVtxFmt = pVtxFmt->m_pVtxFormat;
	TRndImmStream* pStreamArr = m_dataStream[m_renderBufferIndex];
	pStreamArr[IMMSTREAM_VERTEX].Prepare(buffType, bMulti, maxVertices, &pVtxFmt->m_streamData);
	pStreamArr[IMMSTREAM_CONTROL].Prepare(buffType, false, 0, 0);

	if (coordSystem != RND3DCOORD)
	{
		m_worldTransform[m_renderBufferIndex] = s_coordSysMtx[m_coordSystem];
		m_flags |= RND_IMM_HAS_WORLD_MATRIX;
	}
	else
	{
		m_worldTransform[m_renderBufferIndex].Identity();
	}

	m_stateFlags[m_renderBufferIndex] += 0x400008;











}

// Takes a batch from the pool. With buffType 0 it lasts one frame. Returns 0 if no memory is left.
TRndImmGeometry* TRndImmGeometry::CreateBatch(const unsigned int primType, const int maxVertices, const unsigned int buffType, const unsigned int vtxComponents, const eRndCoordSystem coordSystem) // FUNCTION: SHH 0x11046e60
{

	TCriticalSectionLocker locker(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_HANDLE));

	const int poolIndex = 0;
	TRndImmHandleCoordinator& coord = s_handleCoordinator[poolIndex];

	// Out of free handles: chain another batch of them onto the coordinator.
	if (!coord.m_pFreeHandle)
	{
		Mem_PushCategory("IMM Handles", MEMORYGROUP_RENDERER_SYSTEM);

		TRndImmGeometryBatch* pBatch = new TRndImmGeometryBatch(32);

		Mem_PopCategory("IMM Handles");

		if (pBatch && pBatch->m_pHandles)
		{
			*coord.m_ppGeomHandleBatch = pBatch;
			coord.m_ppGeomHandleBatch = &pBatch->m_pNext;
			coord.m_pFreeHandle = pBatch->m_pHandles;
		}
		else
		{
			return 0;
		}

		Log(TErrorString("RND MEM WARNING: had to allocate an extra IMM handle batch!"));
	}











	TRndImmGeometry* pGeom = new (coord.m_pFreeHandle) TRndImmGeometry;







	if (pGeom)
	{














		coord.m_pFreeHandle = pGeom->m_pNextFree;
		pGeom->m_pNextFree = 0;

		pGeom->m_flags = RND_IMM_CONSTRUCTED;
		pGeom->m_handlePoolIndex = poolIndex;
		// A zero buffer type is a one-frame batch: it joins the dead list that SwapBuffers frees.
		if (buffType == 0)
		{
			pGeom->m_pNextToDie = 0;
			pGeom->m_renderBufferIndex = 0;
			*coord.m_ppDeadHandle = pGeom;
			coord.m_ppDeadHandle = &pGeom->m_pNextToDie;
		}
		else
		{
			pGeom->m_renderBufferIndex = 0;
		}

		pGeom->InitialiseBatch(primType, maxVertices, buffType, vtxComponents, coordSystem);
	}
	return pGeom;
}

// Sets the material: pImmMaterial from the pool if given, otherwise pMaterial. Frees the previous one.
void TRndImmGeometry::SetMaterial(const TResource<TRndMaterial>& pMaterial, TRndImmMaterial* pImmMaterial) // FUNCTION: SHH 0x110470a0
{
	FreeMaterial();
	if (pImmMaterial)
	{
		m_pMaterial = pImmMaterial->m_pMaterial;
	}
	else
	{
		m_pMaterial = pMaterial;
	}
	m_pMaterial->AttachToRenderable(this);
	m_pImmMaterial = pImmMaterial;
}
void TRndImmGeometry::AddToRenderList(const int renderPipeID, const int numVerts) // FUNCTION: SHH 0x11047110
{
	ASSERTMSG((renderPipeID > -1) && (renderPipeID < Int(TRndScene::GetNumActiveLists())), TString("Invalid render list!"));
	ASSERTMSG(m_pMaterial.IsPtrValid(), TString("TRndImmGeometry::AddToRenderList::No material defined! You need to set a material for the ImmGeometry before rendering!"));


	if (m_pMaterial.IsPtrValid())
		TRndScene::GetSceneList(renderPipeID)->AddRenderable(this, 1);
}



// Sets the world matrix for drawing, or none if the batch has no transform of its own.
void TRndImmGeometry::PrepareRender() // FUNCTION: SHH 0x11047310
{
	TRndCameraState::SetWorldMtx((m_flags & RND_IMM_HAS_WORLD_MATRIX) ? m_worldTransform : 0);
}

// Called at the end of a frame: empties the shared vertex banks and deletes the one-frame batches.
void TRndImmGeometry::SwapBuffers() // FUNCTION: SHH 0x110473a0
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_IMMEDIATEMODE_HANDLE));



	const int poolIndex = 0;
	unsigned int bufferSet = s_bankBufferIndex[poolIndex];
	if (bufferSet == RND_IMM_NUM_BUFFER_SETS - 1)
		bufferSet = 0;
	else
		++bufferSet;

	// The banks of the buffer set about to be written start empty again.
	for (int bankType = 0; bankType < IMMBANKTYPE_MAX; ++bankType)
	{
		TRndImmBankPool& bankPool = TRndImmStream::s_bankPool[bankType][poolIndex];
		unsigned int numBanks = bankPool.m_numBanksAllocated;
		for (unsigned int bank = 0; bank < numBanks; ++bank)
			bankPool.m_bank[bufferSet][bank].m_allocatedSpace = 0;
	}

	// Handles marked for deletion while this buffer set was in flight can now go.
	TRndImmHandleCoordinator& coord = s_handleCoordinator[poolIndex];
	TRndImmGeometry* pHandle = coord.m_pDeadHandle[bufferSet];
	while (pHandle)
	{
		TRndImmGeometry* pNext = pHandle->m_pNextToDie;
		delete pHandle;
		pHandle = pNext;
	}
	coord.m_ppDeadHandle = &coord.m_pDeadHandle[bufferSet];
	*coord.m_ppDeadHandle = 0;

	s_bankBufferIndex[poolIndex] = bufferSet;
	TRndImmStream::s_bDiscardDynamicBuffer[poolIndex] = true;
}







// Does nothing on PC, which has a single set of buffers.
void TRndImmGeometry::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11047520
{

























}


// Queues the instance for drawing in the given render list, at most once per list.
void TRndInstancedImmGeometry::AddToRenderList(const int renderPipeID) // FUNCTION: SHH 0x11047530
{
	ASSERTMSG((renderPipeID > -1) && (renderPipeID < Int(TRndScene::GetNumActiveLists())), TString("Invalid render list!"));

	if (!(m_renderListFlags & (1 << renderPipeID)))
	{
		TRndScene::GetSceneList(renderPipeID)->AddRenderable(this, 1);
		m_renderListFlags |= (1 << renderPipeID);
	}
}





// Draws the template's vertices with the world matrix that PrepareRender() has set.
void TRndInstancedImmGeometry::Render() // FUNCTION: SHH 0x11047660
{
	m_pTemplateGeometry->Render();
}

// Sets the world matrix of this instance, which replaces that of the template.
void TRndInstancedImmGeometry::PrepareRender() // FUNCTION: SHH 0x11047690
{
	TRndCameraState::SetWorldMtx(m_worldTransform);
}

// Does nothing on PC.
void TRndInstancedImmGeometry::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11047700
{




















}


// Creates numMaterials materials with one texture slot each and no shadow casting, and links them into a free
// list. If memory runs out, the block stays empty with m_numMaterials at 0.
TRndImmMaterialBatch::TRndImmMaterialBatch(unsigned int numMaterials) // FUNCTION: SHH 0x11047710
{
	TRndImmMaterial* pImmMat = new TRndImmMaterial[numMaterials];
	TResource<TRndMaterial_IMM>* pMat = new TResource<TRndMaterial_IMM>[numMaterials];

	m_numMaterials = (pImmMat && pMat) ? numMaterials : 0;
	m_pNext = 0;

	if (m_numMaterials)
	{
		m_pImmMaterials = pImmMat;
		m_pMaterials = pMat;
		unsigned int numLinks = numMaterials - 1;
		while (numLinks--)
		{
			TRndImmMaterial* pNext = pImmMat + 1;
			pMat->Allocate(RESOURCETYPE_MATERIAL);
			(*pMat)->SetNumTextures(1);
			(*pMat)->m_pTextures[0].Allocate(0, RESOURCETYPE_TEXTURE);
			(*pMat)->m_alphaTestThreshold = 0.0f;
			(*pMat)->m_alphaTestMode = RND_ALPHATEST_GREATER;
			(*pMat)->m_shadowmapCastEnable = false;
			pImmMat->m_pMaterial = *reinterpret_cast<TResource<TRndMaterial>*>(pMat);
			pImmMat->m_pNext = pNext;
			pImmMat = pNext;
			++pMat;
		}
		pMat->Allocate(RESOURCETYPE_MATERIAL);
		(*pMat)->SetNumTextures(1);
		(*pMat)->m_pTextures[0].Allocate(0, RESOURCETYPE_TEXTURE);
		(*pMat)->m_alphaTestThreshold = 0.0f;
		(*pMat)->m_alphaTestMode = RND_ALPHATEST_GREATER;
		(*pMat)->m_shadowmapCastEnable = false;
		pImmMat->m_pMaterial = *reinterpret_cast<TResource<TRndMaterial>*>(pMat);
		pImmMat->m_pNext = 0;
	}
	else
	{
		delete[] pImmMat;
		delete[] pMat;
		m_pImmMaterials = 0;
		m_pMaterials = 0;
	}













}

// Frees the materials outside the global heap and the allocated texture slots, but not the textures.
TRndImmMaterialBatch::~TRndImmMaterialBatch() // FUNCTION: SHH 0x11047a00
{
	for (unsigned int i = 0; i < m_numMaterials; ++i)
	{
		TResource<TRndMaterial_IMM>& material = m_pMaterials[i];
		for (int j = 0; j < material->m_numTextures; ++j)
		{
			TResource_Base* pResBase = material->m_pTextures[j].m_pResBase;
			if (pResBase && (pResBase->m_flags & 0x8000))
			{
				material->m_pTextures[j].Free(true);
			}
		}
		if (!Mem_DataIsInGlobalHeap(m_pMaterials[i].GetPtr()))
		{
			m_pMaterials[i].Free(false);
		}
	}
	delete[] m_pImmMaterials;
	delete[] m_pMaterials;
	m_pImmMaterials = 0;
	m_pMaterials = 0;








}


// Adds a quad to the batch that Begin() opened, as four vertices in triangle strip order (p0, p1, p3, p2). The
// corners are given in order around the quad.
void TRndImm::AddSquare(const TVector& p0, const TVector& p1, const TVector& p2, const TVector& p3, const TColor& c0, const TColor& c1, const TColor& c2, const TColor& c3, const TVector2& uv0, const TVector2& uv1, const TVector2& uv2, const TVector2& uv3) // FUNCTION: SHH 0x11047b60
{
	TRndImmHelperData& helperData = s_helperData[0];
	TRndImmStreamAPI* pStream = helperData.m_pIMMStream;

	pStream->SetPosition(p0.x, p0.y, p0.z);
	pStream->SetColor(c0.r, c0.g, c0.b, c0.a);
	pStream->SetUV(uv0.x, uv0.y);
	pStream->Next();

	pStream->SetPosition(p1.x, p1.y, p1.z);
	pStream->SetColor(c1.r, c1.g, c1.b, c1.a);
	pStream->SetUV(uv1.x, uv1.y);
	pStream->Next();

	pStream->SetPosition(p3.x, p3.y, p3.z);
	pStream->SetColor(c3.r, c3.g, c3.b, c3.a);
	pStream->SetUV(uv3.x, uv3.y);
	pStream->Next();

	pStream->SetPosition(p2.x, p2.y, p2.z);
	pStream->SetColor(c2.r, c2.g, c2.b, c2.a);
	pStream->SetUV(uv2.x, uv2.y);
	pStream->Next();
}

// Adds a quad to this batch as two separate triangles, for batches that draw a triangle list.
void TRndImmGeometry::AddSquare(const TVector& p0, const TVector& p1, const TVector& p2, const TVector& p3, const TColor& c0, const TColor& c1, const TColor& c2, const TColor& c3, const TVector2& uv0, const TVector2& uv1, const TVector2& uv2, const TVector2& uv3) // FUNCTION: SHH 0x11047d90
{
	TRndImmStreamAPI* pStream = &GetStream(IMMSTREAM_VERTEX);

	pStream->SetPosition(p0.x, p0.y, p0.z);
	pStream->SetColor(c0.r, c0.g, c0.b, c0.a);
	pStream->SetUV(uv0.x, uv0.y);
	pStream->Next();

	pStream->SetPosition(p1.x, p1.y, p1.z);
	pStream->SetColor(c1.r, c1.g, c1.b, c1.a);
	pStream->SetUV(uv1.x, uv1.y);
	pStream->Next();

	pStream->SetPosition(p3.x, p3.y, p3.z);
	pStream->SetColor(c3.r, c3.g, c3.b, c3.a);
	pStream->SetUV(uv3.x, uv3.y);
	pStream->Next();

	pStream->SetPosition(p1.x, p1.y, p1.z);
	pStream->SetColor(c1.r, c1.g, c1.b, c1.a);
	pStream->SetUV(uv1.x, uv1.y);
	pStream->Next();

	pStream->SetPosition(p2.x, p2.y, p2.z);
	pStream->SetColor(c2.r, c2.g, c2.b, c2.a);
	pStream->SetUV(uv2.x, uv2.y);
	pStream->Next();

	pStream->SetPosition(p3.x, p3.y, p3.z);
	pStream->SetColor(c3.r, c3.g, c3.b, c3.a);
	pStream->SetUV(uv3.x, uv3.y);
	pStream->Next();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11048d70 ??_GTRndImmGeometry@@UAEPAXI@Z
// Starts with no open batch and no material chosen.
inline TRndImm::TRndImmHelperData::TRndImmHelperData() // FUNCTION: SHH 0x11049510
	: m_pIMMTexture(0), m_IMMMaterialType(-1), m_pIMMGeom(0), m_IMMRenderPipe(0), m_pIMMStream(0),
	  m_FinalBlendType(RND_FINALBLEND_INVALID), m_alphaTestType(RND_ALPHATEST_NONE), m_alphaTestThreshold(0.0f)
{
}




// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x11048e30 ?SetColor@TRndImmStreamAPI@@QAEXIIII@Z
// FUNCTION: SHH 0x11048e80 ??C?$TResource@UTRndMaterial_IMM@@@@QAEPAUTRndMaterial_IMM@@XZ
// FUNCTION: SHH 0x11048fe0 ?Allocate@?$TResource@UTRndMaterial_IMM@@@@QAE_NW4RESOURCETYPE@@@Z
// FUNCTION: SHH 0x110491c0 ?Free@?$TResource@UTRndMaterial_IMM@@@@QAE_N_N@Z
// Starts with empty free lists; TRndImmGeometry::Init() fills them.
inline TRndImmHandleCoordinator::TRndImmHandleCoordinator() // FUNCTION: SHH 0x11049460
{
	m_pFreeHandle = 0;
	m_ppDeadHandle = 0;
	for (int i = 0; i < RND_IMM_NUM_BUFFER_SETS; ++i)
	{
		m_pDeadHandle[i] = 0;
	}
	m_pGeomHandleBatch = 0;
	m_ppGeomHandleBatch = &m_pGeomHandleBatch;
	m_pFreeMaterial = 0;
	m_pMaterialBatch = 0;
	m_ppMaterialBatch = &m_pMaterialBatch;
}
TRndImmHandleCoordinator TRndImmGeometry::s_handleCoordinator[RND_IMM_NUM_BUFFER_SETS];
TMatrix4 TRndImmGeometry::s_coordSysMtx[3]; // GLOBAL: SHH 0x11dfdd70
TRndImmVtxFormat TRndImmGeometry::s_vtxFormats[RND_IMM_NUM_VTX_FORMATS]; // GLOBAL: SHH 0x11dfda38
TRndImm::TRndImmHelperData TRndImm::s_helperData[RND_IMM_NUM_BUFFER_SETS];
