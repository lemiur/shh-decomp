#include "RenderAPI.h"
#include "RndModel.hpp"
#include "RndGeometry.h"
#include "System/RndCameraState.hpp"
#include "StdDynArray.hpp"
#include <d3d9.h>
#include <stdio.h>
#include "../../../StdGlobal/StdGlobalParams.h"
namespace { enum { RND_MESH_RENDER_LINKED = 0x200, HAS_VISUAL_HINTS = 0x200000 }; }
#include "Material/RndMaterial.h"
#include "StdTrivialMemoryPool.h"
TRndModel::TRndModel() // FUNCTION: SHH 0x110505c0
{
	m_type = RND_RENDERABLE_MODEL;
	m_flags = 0;
	m_pName = 0;
	m_pFilename = 0;
	m_numModelMaterials = 0;
	m_pModelMaterials = 0;
	m_numMeshes = 0;
	m_pMeshes = 0;
	m_pTemplate = 0;
	m_numCapsules = 0;
	m_pCapsules = 0;
	m_pLightmap = 0;

	for (int i = 0; i < static_cast<int>(sizeof(m_worldTransform) / sizeof(m_worldTransform[0])); ++i)
	{
		m_worldTransform[i].Identity();
	}

	m_lightReceiverExclusionFlags.SetBits(0);
	m_shadowCasterExclusionFlags.SetBits(0);

	m_resource.Allocate(this, RESOURCETYPE_MODEL);






}
#include "../../../StdGlobal/EGInterface.h"
#include "../system/RndResourceManager.h"
// Releases the lightmap, the meshes and all other data that this model does not share with a template.
TRndModel::~TRndModel() // FUNCTION: SHH 0x110507d0
{
	if (!(m_flags & 2))
	{
		for (unsigned int i = 0; i < m_numModelMaterials; ++i)
		{
			if (m_pModelMaterials[i].IsPtrValid())
			{
				if (TResourceManager::s_bUseResourceManager)
					IStandard->base.pIF->Res()->Unlock(m_pModelMaterials[i]);
				else
					m_pModelMaterials[i].Free(false);
			}
		}
	}

	if (m_pLightmap.IsPtrValid())
	{
		if (TResourceManager::s_bUseResourceManager)
			IStandard->base.pIF->Res()->Unlock(m_pLightmap.m_pResBase, false, false);
		else
			m_pLightmap.Free(false);
	}

	m_resource.Free(true);
	CleanUpProceduralGeometryData();

	if (!(m_flags & 2) && (m_flags & 0x80))
	{
		if (m_pBoneData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pBoneData->m_pBoneMatrices[i])
				{
					delete[] m_pBoneData->m_pBoneMatrices[i];
					m_pBoneData->m_pBoneMatrices[i] = 0;
				}
			}
		}
		if (m_pBlendShapeData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pBlendShapeData->m_pBlendShapeWeights[i])
				{
					delete[] m_pBlendShapeData->m_pBlendShapeWeights[i];
					m_pBlendShapeData->m_pBlendShapeWeights[i] = 0;
				}
			}
		}
		if (m_pPSDData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pPSDData->m_pDriverBoneAngles[i])
				{
					delete[] m_pPSDData->m_pDriverBoneAngles[i];
					m_pPSDData->m_pDriverBoneAngles[i] = 0;
				}
			}
		}
		if (m_pModelMaterials)
		{
			delete[] m_pModelMaterials;
			m_pModelMaterials = 0;
		}
		TArray<void*> dAlreadyReleasedBuffers;
		for (unsigned int i = 0; i < m_numMeshes; ++i)
		{
			for (unsigned int j = 0; j < m_pMeshes[i].m_numGeometries; ++j)
			{
				TRndGeometry* pGeometry = &m_pMeshes[i].m_pGeometries[j];
				pGeometry->PreDeleteVtxStreamCleanup();
				if (pGeometry->m_pIndexBuffer)
				{
					if (!dAlreadyReleasedBuffers.Contains(pGeometry->m_pIndexBuffer))
					{
						dAlreadyReleasedBuffers.Add(pGeometry->m_pIndexBuffer);
						TRndResourceManager::Destroy(pGeometry->m_pIndexBuffer);
					}
					pGeometry->m_pIndexBuffer = 0;
				}
				for (unsigned int k = 0; k < pGeometry->m_numVtxStreams; ++k)
				{
					if (pGeometry->m_pVtxStreams[k].m_pVertexBuffer)
					{
						if (!dAlreadyReleasedBuffers.Contains(pGeometry->m_pVtxStreams[k].m_pVertexBuffer))
						{
							dAlreadyReleasedBuffers.Add(pGeometry->m_pVtxStreams[k].m_pVertexBuffer);
							TRndResourceManager::Destroy(pGeometry->m_pVtxStreams[k].m_pVertexBuffer);
						}
						pGeometry->m_pVtxStreams[k].m_pVertexBuffer = 0;
					}
					if (pGeometry->m_pVtxStreams[k].m_pOriginalVertexBuffer)
					{
						if (!dAlreadyReleasedBuffers.Contains(pGeometry->m_pVtxStreams[k].m_pOriginalVertexBuffer))
						{
							dAlreadyReleasedBuffers.Add(pGeometry->m_pVtxStreams[k].m_pOriginalVertexBuffer);
							TRndResourceManager::Destroy(pGeometry->m_pVtxStreams[k].m_pOriginalVertexBuffer);
						}
						pGeometry->m_pVtxStreams[k].m_pOriginalVertexBuffer = 0;
					}
				}
			}
			m_pMeshes[i].m_name = TIDString();
		}
	}
	else
	{
		if (!(m_flags & 2))
		{
			if (m_pName)
			{
				delete[] m_pName;
				m_pName = 0;
			}
			if (m_pFilename)
			{
				delete[] m_pFilename;
				m_pFilename = 0;
			}
			delete[] m_pModelMaterials;
			m_pModelMaterials = 0;
		}
		if (m_pMeshes)
		{
			delete[] m_pMeshes;
			m_pMeshes = 0;
		}
		if (m_pBoneData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pBoneData->m_pBoneMatrices[i])
				{
					delete[] m_pBoneData->m_pBoneMatrices[i];
					m_pBoneData->m_pBoneMatrices[i] = 0;
				}
			}
			if (!(m_flags & 2))
			{
				if (m_pBoneData->m_pBoneNames)
				{
					delete[] m_pBoneData->m_pBoneNames[0];
					delete[] m_pBoneData->m_pBoneNames;
					m_pBoneData->m_pBoneNames = 0;
				}
				if (m_pBoneData->m_pBoneEulerRotOrders)
				{
					delete[] m_pBoneData->m_pBoneEulerRotOrders;
					m_pBoneData->m_pBoneEulerRotOrders = 0;
				}
				if (m_pBoneData->m_pBoneGroupIndexCounts)
				{
					delete[] m_pBoneData->m_pBoneGroupIndexCounts;
					m_pBoneData->m_pBoneGroupIndexCounts = 0;
				}
				if (m_pBoneData->m_pBoneGroupIndices)
				{
					for (unsigned int i = 0; i < m_pBoneData->m_numBoneGroups; ++i)
						delete[] m_pBoneData->m_pBoneGroupIndices[i];
					delete[] m_pBoneData->m_pBoneGroupIndices;
					m_pBoneData->m_pBoneGroupIndices = 0;
				}
			}
			delete m_pBoneData;
			m_pBoneData = 0;
		}
		if (m_pBlendShapeData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pBlendShapeData->m_pBlendShapeWeights[i])
				{
					delete[] m_pBlendShapeData->m_pBlendShapeWeights[i];
					m_pBlendShapeData->m_pBlendShapeWeights[i] = 0;
				}
			}
			if (m_pBlendShapeData->m_pBlendShapeNames && !(m_flags & 2))
			{
				delete[] m_pBlendShapeData->m_pBlendShapeNames[0];
				delete[] m_pBlendShapeData->m_pBlendShapeNames;
				m_pBlendShapeData->m_pBlendShapeNames = 0;
			}
			delete m_pBlendShapeData;
			m_pBlendShapeData = 0;
		}
		if (m_pPSDData)
		{
			for (int i = 0; i < 1; ++i)
			{
				if (m_pPSDData->m_pDriverBoneAngles[i])
				{
					delete[] m_pPSDData->m_pDriverBoneAngles[i];
					m_pPSDData->m_pDriverBoneAngles[i] = 0;
				}
			}
			if (!(m_flags & 2))
			{
				for (unsigned int i = 0; i < m_pPSDData->m_numDriverBoneEntries; ++i)
				{
					if (m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries)
					{
						delete[] m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries;
						m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries = 0;
					}
				}
				delete[] m_pPSDData->m_pDriverBoneEntries;
				m_pPSDData->m_pDriverBoneEntries = 0;
			}
			delete m_pPSDData;
			m_pPSDData = 0;
		}
		if (m_pCapsules)
		{
			delete[] m_pCapsules;
			m_pCapsules = 0;
			m_numCapsules = 0;
		}
	}

























































}
#include "StdFile.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "RndClothMesh.h"
void TRndModel::CleanUpProceduralGeometryData() // FUNCTION: SHH 0x110515a0
{





























	enum { RND_MODEL_MEMORY_IMAGE = 0x80 };
	for (unsigned int i = 0; i < m_numMeshes; ++i)
	{
		m_pMeshes[i].DestroyPlatformSpecificBlendShapeData();

		if (m_flags & RND_MODEL_MEMORY_IMAGE)
		{
			if (m_pMeshes[i].m_pClothMesh)
				m_pMeshes[i].m_pClothMesh->MemoryImagePreUnload();
		}
	}
}
#include "../system/RndMemImage.h"
#include "System/RndMemory.h"
// Returns the number of meshes, whether or not they are being drawn.
unsigned short TRndModel::GetNumMeshes() const // FUNCTION: SHH 0x11051630
{
	return m_numMeshes;
}

// Returns whether any view or reflection camera has seen the model as a whole this frame, not only the current
// one. Single meshes can still be hidden.
bool TRndModel::IsCurrentlyVisibleToCamera() const // FUNCTION: SHH 0x11051650
{
	TRndSMData eyeMask(0);
	eyeMask.SetBit(127);
	return (m_smFlags & eyeMask) != 0;
}
// Chooses the reflection plane that the model and all its meshes take their mirror image from.
void TRndModel::SetReflectionPlane(TRndReflectionPlane* plane) // FUNCTION: SHH 0x110516f0
{
	for (int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].SetReflectionPlane(plane);

	m_pReflectionPlane = plane;




}
// Creates the meshes of the model; those of a static model get no transform, except in a skybox.
void TRndModel::SetNumMeshes(unsigned short numMeshes) // FUNCTION: SHH 0x11051770
{

	ASSERTMSG(m_pMeshes==NULL, "Meshes already set for this model!!!It might cause memory leaking and mesh overwritten!!!");
	m_numMeshes = numMeshes;
	m_pMeshes = array_pool_new<TRndMeshStatic>(m_numMeshes);

	TRndModel* pTransParent = this;
	unsigned int meshStaticFlag = (m_flags & 4) ? 0x400 : 0;

	if (m_flags & 1)
	{
		meshStaticFlag |= 2;
		if (!(m_flags & 4))
			pTransParent = 0;
	}

	for (unsigned short i = 0; i < m_numMeshes; ++i)
	{
		m_pMeshes[i].SetTransformParent(pTransParent);
		m_pMeshes[i].SetParent(this);
		m_pMeshes[i].m_flags |= meshStaticFlag;
		if (meshStaticFlag & 2)
			m_pMeshes[i].SetAsStaticProp();
	}


}


// Draws all meshes of the model at once, each geometry with its own material.
void TRndModel::Render() // FUNCTION: SHH 0x11051970
{
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].Render();


}
// Loads a model file, or its .pc_mdl version if memory images are on. NULL if it cannot be opened.
TRndModel* TRndModel::LoadFromFileAndReturnNewModel(const char* name) // FUNCTION: SHH 0x110519e0
{
	TRndModel* pNewModel = 0;
	TFileName filename(name, LOWERCASE);
	if (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages))
	{
		filename.SetExt("pc_mdl");
	}
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, filename.GetFullFilePath(), false);
	if (!StdFile::GetError(fileHandle))
	{
		TArchiveReadFile tArchive(fileHandle, false);
		pNewModel = LoadFromArchive(tArchive, false);
		StdFile::Close(fileHandle);
	}
	return pNewModel;
}



















// Loads the model file with exactly this name into an existing resource. Returns false if the file cannot be
// opened.
bool TRndModel::LoadFromFileIntoResource(const char* name, TResource<TRndModel>& returnedResource) // FUNCTION: SHH 0x11051af0
{

	TRndModel* model = 0;
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, name, false);

	if (!StdFile::GetError(fileHandle))
	{

		TArchiveReadFile tArchive(fileHandle, false);

		model = LoadFromArchive(tArchive, false);



		StdFile::Close(fileHandle);
		returnedResource.SetPtr(model);
		return true;
	}


	return false;
}


// Loads a model in the format that the game is set to use: ready-made memory images by default, or the slower
// intermediate format if memory images are disabled.
TRndModel* TRndModel::LoadFromArchive(TArchive& archive, bool ignoreMaterials) // FUNCTION: SHH 0x11051bb0
{
	TRndModel* pNewModel = 0;
	if (!IStandard->base.pIF->pStaticParams || (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages))
	{
		pNewModel = LoadFromArchiveMemoryImage(archive, ignoreMaterials);
	}
	else
	{
		pNewModel = pool_new<TRndModel>();
		pNewModel->LoadFromArchiveIntermediate(archive, ignoreMaterials);
	}
	return pNewModel;
}



// Returns the triangle strip geometry whose part of the shared index buffer starts at the given index, or NULL
// if there is none.
TRndGeometry* TRndModel::FindGeometryStaringAtIndexLocation(unsigned int indexLocation) // FUNCTION: SHH 0x11051c30
{

	for (unsigned int i = 0; i < m_numMeshes; ++i)
	{
		TRndMeshStatic* pMesh = &m_pMeshes[i];
		for (unsigned int j = 0; j < pMesh->m_numGeometries; ++j)
		{
			TRndGeometry* pGeometry = &pMesh->m_pGeometries[j];
			if (pGeometry->m_numIndices && pGeometry->m_primitiveType == D3DPT_TRIANGLESTRIP &&
			    pGeometry->m_renderRangeStart == indexLocation)
				return pGeometry;
		}
	}
	return 0;

}

#include "../platform_specific/dx9/RndResource_DX9.h"
#include "../system/RndDriver.h"

// Makes a triangle list of all strips and adjusts the geometries to it. The caller deletes the result.
unsigned char* TRndModel::ConvertIndexBufferFromTriStripToTriList(unsigned char* pOriginalIndexBufferData, unsigned int numOriginalIndices, bool index16, unsigned int& convertedLength) // FUNCTION: SHH 0x11051ce0
{
	unsigned char* pNewIndexBufferData = NULL;
	unsigned int numTriListTriangles = 0;


	for (unsigned int i = 0; i < numOriginalIndices - 2; i++)
	{
		if (index16)
		{
			unsigned short* pIndexBuffer = (unsigned short*)pOriginalIndexBufferData;
			unsigned short i0 = pIndexBuffer[i];
			unsigned short i1 = pIndexBuffer[i + 1];
			unsigned short i2 = pIndexBuffer[i + 2];

			if (i0 != i1 && i1 != i2 && i0 != i2)
				numTriListTriangles++;
		}
		else
		{
			unsigned int* pIndexBuffer = (unsigned int*)pOriginalIndexBufferData;
			unsigned int i0 = pIndexBuffer[i];
			unsigned int i1 = pIndexBuffer[i + 1];
			unsigned int i2 = pIndexBuffer[i + 2];

			if (i0 != i1 && i1 != i2 && i0 != i2)
				numTriListTriangles++;
		}
	}


	if (index16)
		pNewIndexBufferData = (unsigned char*)new unsigned short[numTriListTriangles * 3];
	else
		pNewIndexBufferData = (unsigned char*)new unsigned int[numTriListTriangles * 3];


	numTriListTriangles = 0;
	unsigned int numTriListTrianglesBefore = 0;
	for (unsigned int i = 0; i < numOriginalIndices - 2; i++)
	{
		TRndGeometry* pGeometry = FindGeometryStaringAtIndexLocation(i);
		ASSERT(pGeometry);

		bool even = true;

		numTriListTrianglesBefore = numTriListTriangles;

		unsigned int firstIndexLocation = pGeometry->m_renderRangeStart;



		unsigned int lastIndexLocation = firstIndexLocation + pGeometry->m_renderRangeCount + 2;




		pGeometry->m_primitiveType = static_cast<unsigned int>(-1);
		pGeometry->m_renderRangeStart = numTriListTriangles * 3;

		for (unsigned int j = firstIndexLocation; j < lastIndexLocation - 2; j++)
		{
			if (index16)
			{
				unsigned short* pIndexBuffer = (unsigned short*)pOriginalIndexBufferData;
				unsigned short* pNewIndexBuffer = (unsigned short*)pNewIndexBufferData;
				unsigned short i0 = pIndexBuffer[j];
				unsigned short i1 = pIndexBuffer[j + 1];
				unsigned short i2 = pIndexBuffer[j + 2];

				if (i0 != i1 && i1 != i2 && i0 != i2)
				{
					if (even)
					{
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 0] = i0;
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 1] = i1;
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 2] = i2;
					}
					else
					{
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 0] = i0;
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 1] = i2;
						((unsigned short*)pNewIndexBufferData)[numTriListTriangles * 3 + 2] = i1;
					}
					numTriListTriangles++;
				}
			}
			else
			{
				unsigned int* pIndexBuffer = (unsigned int*)pOriginalIndexBufferData;
				unsigned int* pNewIndexBuffer = (unsigned int*)pNewIndexBufferData;
				unsigned int i0 = pIndexBuffer[j];
				unsigned int i1 = pIndexBuffer[j + 1];
				unsigned int i2 = pIndexBuffer[j + 2];

				if (i0 != i1 && i1 != i2 && i0 != i2)
				{
					if (even)
					{
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 0] = i0;
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 1] = i1;
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 2] = i2;
					}
					else
					{
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 0] = i0;
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 1] = i2;
						((unsigned int*)pNewIndexBufferData)[numTriListTriangles * 3 + 2] = i1;
					}
					numTriListTriangles++;
				}
			}

			even = !even;
		}


		unsigned int numTriListTrianglesForThisGeometry = numTriListTriangles - numTriListTrianglesBefore;



		pGeometry->m_renderRangeCount = numTriListTrianglesForThisGeometry;

		pGeometry->m_numIndices = numTriListTrianglesForThisGeometry * 3;
		pGeometry->m_numPrimitives = numTriListTrianglesForThisGeometry;

		i = lastIndexLocation - 1;
	}

	convertedLength = index16 ? numTriListTriangles * 3 * sizeof(unsigned short) : numTriListTriangles * 3 * sizeof(unsigned int);
	return pNewIndexBufferData;
}
// Loads a ready-made memory image of a model, then creates its shared vertex and index buffers.
TRndModel* TRndModel::LoadFromArchiveMemoryImage(TArchive& archive, bool ignoreMaterials) // FUNCTION: SHH 0x11052160
{
	enum { RND_MODEL_MEM_IMAGE_VERSION = 4 };
	unsigned int archivePos = archive.Pos();
	archive.BeginEIFFMode();
	archive.ChunkBegin("MODL", -1, 0xff, false);
	unsigned int memImageVersion;
	archive << memImageVersion;







	ASSERTMSG(memImageVersion==RND_MODEL_MEM_IMAGE_VERSION, *TString("Expected MDL mem image version to be %ld", RND_MODEL_MEM_IMAGE_VERSION));
	unsigned char guid[16];
	archive.Serialize(guid, 16);
	TRndMemImage memImage;
	memImage.LoadHeader(archive);
	unsigned int allocGroup0Size = memImage.GetAllocationGroupSize(0);











	void* pData = __Mem_Allocate(allocGroup0Size, 128, __FILE__, __LINE__);
	memImage.LoadAndInitAllocationGroup(archive, 0, pData, archivePos);
	unsigned int allocGroup1Size = memImage.GetAllocationGroupSize(1);
	void* pTempData = array_pool_new<unsigned char>(allocGroup1Size);
	memImage.LoadAndInitAllocationGroup(archive, 1, pTempData, archivePos);
	memImage.PatchGlobalPointers(archive);
	TRndModel* pNewModel = static_cast<TRndModel*>(pData);
	pNewModel->MemoryImagePostLoad(ignoreMaterials);
	delete[] static_cast<unsigned char*>(pTempData);
	unsigned int allocGroup2Size = memImage.GetAllocationGroupSize(2);
	void* pVertexIndexInfo = array_pool_new<unsigned char>(allocGroup2Size);
	memImage.LoadAndInitAllocationGroup(archive, 2, pVertexIndexInfo, archivePos);
	struct TRndVerteIndexBufferInfo
	{
		unsigned int byteLength;
		bool isVertexBuffer;
		bool isIndex16;
		bool isStripped;
	};
	unsigned int numEntries = *static_cast<unsigned int*>(pVertexIndexInfo);
	TRndVerteIndexBufferInfo* pVertexIndexInfoArray = reinterpret_cast<TRndVerteIndexBufferInfo*>(static_cast<unsigned char*>(pVertexIndexInfo) + 4);
	unsigned int groupID = 3;
	TRndIndexBufferResource* strippedIndexBuffer = 0;
	TRndIndexBufferResource* unstrippedIndexBuffer = 0;
	TRndVertexBufferResource* vtxBuffer[32];
	unsigned int numVtxBuffers = 0;
	for (unsigned int i = 0; i < numEntries; i++)
	{
		if (pVertexIndexInfoArray[i].isVertexBuffer)
		{
			TRndHeap::PushCategory((pNewModel->m_flags & 1) ? "Sector Vertex Buffer" : "Model Vertex Buffer");
			unsigned int allocStreamSize = pVertexIndexInfoArray[i].byteLength;
			void* vtxBufferData;
			if (gpD3DDevice)
			{
				vtxBuffer[numVtxBuffers] = TRndResourceManager::CreateVertexBuffer(allocStreamSize, 0, D3DPOOL_MANAGED, false);
				vtxBuffer[numVtxBuffers]->Lock(0, 0, &vtxBufferData, 0);
			}
			else
			{
				vtxBufferData = new unsigned char[allocStreamSize];
			}
			memImage.LoadAndInitAllocationGroup(archive, groupID, vtxBufferData, archivePos);
			if (gpD3DDevice)
				vtxBuffer[numVtxBuffers]->Unlock();
			else
				delete[] static_cast<unsigned char*>(vtxBufferData);
			numVtxBuffers++;
















































			ASSERT(numVtxBuffers <= 32);
			groupID++;
			TRndHeap::PopCategory();
		}
		else
		{
			TRndIndexBufferResource** pIndexBuffer;
			if (pVertexIndexInfoArray[i].isStripped)
				pIndexBuffer = &strippedIndexBuffer;
			else
				pIndexBuffer = &unstrippedIndexBuffer;
			TRndHeap::PushCategory((pNewModel->m_flags & 1) ? "Sector Index Buffer" : "Model Index Buffer");
			void* indexBufferData;
			unsigned int stride;
			if (TRndDeviceManager::s_clientParams.m_convertTriStripsIntoTriLists && pVertexIndexInfoArray[i].isStripped)
			{
				unsigned int numOriginalIndices = pVertexIndexInfoArray[i].isIndex16 ? (pVertexIndexInfoArray[i].byteLength / 2) : (pVertexIndexInfoArray[i].byteLength / 4);
				unsigned char* pOriginalIndexBufferData = array_pool_new<unsigned char>(pVertexIndexInfoArray[i].byteLength);
				unsigned char* pConvertedIndexBufferData = 0;
				unsigned int convertedIndexBufferDataLength = 0;
				memImage.LoadAndInitAllocationGroup(archive, groupID, pOriginalIndexBufferData, archivePos);
				pConvertedIndexBufferData = pNewModel->ConvertIndexBufferFromTriStripToTriList(pOriginalIndexBufferData, numOriginalIndices, pVertexIndexInfoArray[i].isIndex16, convertedIndexBufferDataLength);





















				ASSERTMSG(*pIndexBuffer == NULL, "Index buffer already set!");
				if (pVertexIndexInfoArray[i].isIndex16) stride = D3DFMT_INDEX16; else stride = D3DFMT_INDEX32;
				if (gpD3DDevice)
				{
					*pIndexBuffer = TRndResourceManager::CreateIndexBuffer(convertedIndexBufferDataLength, 0, stride, D3DPOOL_MANAGED, false);
					(*pIndexBuffer)->Lock(0, 0, &indexBufferData, 0);
				}
				else
				{
					indexBufferData = new unsigned char[convertedIndexBufferDataLength];
				}
				memcpy(indexBufferData, pConvertedIndexBufferData, convertedIndexBufferDataLength);
				delete[] pOriginalIndexBufferData;
				delete[] pConvertedIndexBufferData;
			}
			else
			{














				ASSERTMSG(*pIndexBuffer == NULL, "Index buffer already set!");
				if (pVertexIndexInfoArray[i].isIndex16) stride = D3DFMT_INDEX16; else stride = D3DFMT_INDEX32;
				if (gpD3DDevice)
				{
					*pIndexBuffer = TRndResourceManager::CreateIndexBuffer(pVertexIndexInfoArray[i].byteLength, 0, stride, D3DPOOL_MANAGED, false);
					(*pIndexBuffer)->Lock(0, 0, &indexBufferData, 0);
				}
				else
				{
					indexBufferData = new unsigned char[pVertexIndexInfoArray[i].byteLength];
				}
				memImage.LoadAndInitAllocationGroup(archive, groupID, indexBufferData, archivePos);
			}
			if (gpD3DDevice)
				(*pIndexBuffer)->Unlock();
			else
				delete[] static_cast<unsigned char*>(indexBufferData);
			groupID++;
			TRndHeap::PopCategory();
		}
	}
	for (unsigned int i = 0; i < pNewModel->m_numMeshes; i++)
	{
		TRndMeshStatic* pMesh = &pNewModel->m_pMeshes[i];
		for (unsigned int j = 0; j < pMesh->m_numGeometries; j++)
		{
			TRndGeometry* pGeometry = &pMesh->m_pGeometries[j];
			if (pGeometry->m_numIndices)
			{
				if (pGeometry->m_primitiveType == D3DPT_TRIANGLESTRIP || pGeometry->m_primitiveType == -1)
				{
					pGeometry->m_pIndexBuffer = strippedIndexBuffer;
					if (pGeometry->m_primitiveType == -1)
						pGeometry->m_primitiveType = D3DPT_TRIANGLELIST;
				}
				else
				{
					pGeometry->m_pIndexBuffer = unstrippedIndexBuffer;
				}
			}
			else
			{
				pGeometry->m_pIndexBuffer = 0;
			}
			for (unsigned int streamID = 0; streamID < pGeometry->m_numVtxStreams; streamID++)
			{
				pGeometry->m_pVtxStreams[streamID].m_pVertexBuffer = vtxBuffer[streamID];
				if (pGeometry->m_stateFlags & 0xc00)
				{
					pGeometry->m_pVtxStreams[streamID].m_pOriginalVertexBuffer = vtxBuffer[streamID];
				}
			}
		}
	}
	delete[] static_cast<unsigned char*>(pVertexIndexInfo);
	archive.ChunkEnd("MODL");
	archive.EndEIFFMode();
	return pNewModel;
}



































// Finishes a model that was loaded as a memory image. Allocates the data that changes at run time (bone
// matrices, blend shape weights, driver angles), loads the materials and the lightmap by name, and completes
// the meshes.
void TRndModel::MemoryImagePostLoad(bool ignoreMaterials) // FUNCTION: SHH 0x11052d20
{
	m_flags |= 0x80;
	m_name = TIDString(m_pName);
	m_resource.Allocate(this, RESOURCETYPE_MODEL);

	if (m_pBoneData)
	{
		for (int i = 0; i < 1; ++i)
		{
			m_pBoneData->m_pBoneMatrices[i] = array_pool_new<TMatrix4>(m_pBoneData->m_numBones);
			for (unsigned int j = 0; j < m_pBoneData->m_numBones; ++j)
				m_pBoneData->m_pBoneMatrices[i][j].Identity();
		}
	}

	if (m_pBlendShapeData)
	{
		for (int i = 0; i < 1; ++i)
		{
			m_pBlendShapeData->m_pBlendShapeWeights[i] = array_pool_new<float>(m_pBlendShapeData->m_numBlendShapes);
			memset(m_pBlendShapeData->m_pBlendShapeWeights[i], 0, m_pBlendShapeData->m_numBlendShapes * sizeof(float));
		}
	}

	if (m_pPSDData)
	{
		for (int i = 0; i < 1; ++i)
		{
			m_pPSDData->m_pDriverBoneAngles[i] = array_pool_new<float>(m_pPSDData->m_numDriverBoneEntries);
			memset(m_pPSDData->m_pDriverBoneAngles[i], 0, m_pPSDData->m_numDriverBoneEntries * sizeof(float));
		}
	}

	char** pMaterialNames = reinterpret_cast<char**>(m_pModelMaterials);
	m_pModelMaterials = array_pool_new<TResource<TRndMaterial> >(m_numModelMaterials);
	if (!ignoreMaterials)
	{
		for (unsigned int i = 0; i < m_numModelMaterials; ++i)
			m_pModelMaterials[i] = TRndMaterial::CreateFromAsset(pMaterialNames[i]);
	}

	if (!ignoreMaterials && m_pLightmap.GetResourceBase() == reinterpret_cast<TResource_Base*>(-1))
		m_pLightmap = TRndTexture::CreateFromAsset(m_pFilename);

	for (unsigned int i = 0; i < m_numMeshes; ++i)
	{
		TRndMeshStatic* pMesh = &m_pMeshes[i];
		pMesh->SetParent(this);
		pMesh->MemoryImagePostLoad();
	}

	if (m_flags & 1)
		SetAsStaticProp();
	else
		SetAsProp();

	if (m_numCapsules)
		AddStateFlag(0x8000200, 0);

	if (!ignoreMaterials)
		TRndTextureProcedureManager::InstantiateTemplatesForModel(this);

	for (unsigned short i = 0; i < m_numMeshes; ++i)
	{
		if (m_pMeshes[i].m_lodBitField != 0xffffffff || (m_pMeshes[i].m_flags & 0x800))
			m_lodBitField = 1;
	}







































}

// Loads a model from the intermediate format, item by item: materials, meshes, bones, blend shapes, the bones
// that drive blend shapes, and collision capsules.
void TRndModel::LoadFromArchiveIntermediate(TArchive& archive, bool ignoreMaterials) // FUNCTION: SHH 0x110531d0
{
	if (IStandard->base.pIF->pStaticParams && !IStandard->base.pIF->pStaticParams->disableMemoryImages)
	{


		ASSERTMSG(NULL, "Loading intermediate MDLs has been disabled. If you see this message, talk to panos!");
	}
	archive.BeginEIFFMode();
	archive.ChunkBegin("MODL", -1, 0xff, false);
	if (archive.version > 0xb002e)
	{
		unsigned char guid[16];
		unsigned char mmTime[12];
		char userName[1024];
		unsigned int sizeUlong;
		archive.Serialize(guid, 16);
		archive.Serialize(mmTime, 12);
		archive << sizeUlong;
		archive.Serialize(userName, sizeUlong);
	}
	unsigned int nameLength;
	archive << nameLength;
	if (m_pName)
		delete[] m_pName;
	m_pName = array_pool_new<char>(nameLength);
	archive.Serialize(m_pName, nameLength);
	m_name = TIDString(m_pName);
	if (archive.version > 0xb0019)
	{
		unsigned int filenameLength;
		archive << filenameLength;
		if (m_pFilename)
			delete[] m_pFilename;
		m_pFilename = array_pool_new<char>(filenameLength);
		archive.Serialize(m_pFilename, filenameLength);
		bool usingLightmaps;
		archive << usingLightmaps;
		if (usingLightmaps && !ignoreMaterials)
		{
			m_pLightmap = TRndTexture::CreateFromAsset(m_pFilename);
		}
	}
	bool isStatic;
	archive << isStatic;
	if (isStatic)
		m_flags |= 1;
	TBoundSphere sphere;
	TBoundBox box;
	archive << sphere.m_center.x;
	archive << sphere.m_center.y;
	archive << sphere.m_center.z;
	archive << sphere.m_radius;
	archive << box.m_vMin.x;
	archive << box.m_vMin.y;
	archive << box.m_vMin.z;
	archive << box.m_vMax.x;
	archive << box.m_vMax.y;
	archive << box.m_vMax.z;
	SetTemplateBoundSphere(sphere);
	InitBoundSphereAndBoundBox(sphere, box);
	unsigned int numMaterialsUlong;
	archive << numMaterialsUlong;
	m_numModelMaterials = static_cast<unsigned short>(numMaterialsUlong);
	char** materialNames = array_pool_new<char*>(m_numModelMaterials);
	m_pModelMaterials = array_pool_new<TResource<TRndMaterial> >(m_numModelMaterials);
	for (unsigned int i = 0; i < m_numModelMaterials; i++)
	{
		unsigned int materialNameLength;
		archive << materialNameLength;
		materialNames[i] = array_pool_new<char>(materialNameLength);
		archive.Serialize(materialNames[i], materialNameLength);
		if (!ignoreMaterials)
			m_pModelMaterials[i] = TRndMaterial::CreateFromAsset(materialNames[i]);
	}
	archive << m_numMeshes;
	SetNumMeshes(m_numMeshes);
	for (unsigned short i = 0; i < m_numMeshes; i++)
	{
		m_pMeshes[i].LoadFromArchive(archive, m_pModelMaterials, ignoreMaterials);
		if (m_pMeshes[i].m_lodBitField != -1 || (m_pMeshes[i].m_flags & 0x800))
			m_lodBitField = 1;
		if (m_pMeshes[i].m_flags & 0x60)
			m_flags |= 0x20;
	}
	unsigned short numBones;
	archive << numBones;
	if (numBones)
	{
		unsigned int numStringTableBytes;
		archive << numStringTableBytes;
		char* stringTable = array_pool_new<char>(numStringTableBytes);
		archive.Serialize(stringTable, numStringTableBytes);
		m_pBoneData = pool_new<TRndBoneData>();
		m_pBoneData->m_numBoneGroups = 0;
		m_pBoneData->m_pBoneGroupIndexCounts = 0;
		m_pBoneData->m_pBoneGroupIndices = 0;
		m_pBoneData->m_numBones = numBones;
		for (int i = 0; i < 1; i++)
			m_pBoneData->m_pBoneMatrices[i] = array_pool_new<TMatrix4>(numBones);
		m_pBoneData->m_pBoneNames = array_pool_new<char*>(numBones);
		m_pBoneData->m_pBoneEulerRotOrders = array_pool_new<TRndEulerRotOrder>(numBones);
		m_pBoneData->m_numBoneGroups = 0;
		m_pBoneData->m_pBoneGroupIndexCounts = 0;
		m_pBoneData->m_pBoneGroupIndices = 0;
		for (unsigned int i = 0; i < numBones; i++)
		{
			int offset;
			archive << offset;
			m_pBoneData->m_pBoneNames[i] = stringTable + offset;
		}
		if (archive.version > 0xb0001)
		{
			for (unsigned int i = 0; i < numBones; i++)
			{
				unsigned int eulerOrderUlong;
				archive << eulerOrderUlong;
				m_pBoneData->m_pBoneEulerRotOrders[i] = static_cast<TRndEulerRotOrder>(eulerOrderUlong);
			}
		}
		if (archive.version > 0xb001f)
		{
			unsigned int numBoneGroups;
			archive << numBoneGroups;
			m_pBoneData->m_numBoneGroups = numBoneGroups;
			m_pBoneData->m_pBoneGroupIndices = array_pool_new<unsigned int*>(m_pBoneData->m_numBoneGroups);
			m_pBoneData->m_pBoneGroupIndexCounts = array_pool_new<unsigned char>(m_pBoneData->m_numBoneGroups);
			for (unsigned int i = 0; i < m_pBoneData->m_numBoneGroups; i++)
			{
				unsigned int numBoneIndices;
				archive << numBoneIndices;
				m_pBoneData->m_pBoneGroupIndexCounts[i] = static_cast<unsigned char>(numBoneIndices);
				m_pBoneData->m_pBoneGroupIndices[i] = array_pool_new<unsigned int>(numBoneIndices);
				archive.Serialize(m_pBoneData->m_pBoneGroupIndices[i], numBoneIndices * sizeof(unsigned int));
				if (archive.GetRequiresEndianSwap())
				{
					unsigned int* pIndex = m_pBoneData->m_pBoneGroupIndices[i];
					for (int j = 0; j < numBoneIndices; j++)
					{
						unsigned char temp;
						temp = reinterpret_cast<unsigned char*>(pIndex)[0];
						reinterpret_cast<unsigned char*>(pIndex)[0] = reinterpret_cast<unsigned char*>(pIndex)[3];
						reinterpret_cast<unsigned char*>(pIndex)[3] = temp;
						temp = reinterpret_cast<unsigned char*>(pIndex)[1];
						reinterpret_cast<unsigned char*>(pIndex)[1] = reinterpret_cast<unsigned char*>(pIndex)[2];
						reinterpret_cast<unsigned char*>(pIndex)[2] = temp;
						pIndex++;
					}
				}
			}
		}
	}
	if (archive.version > 0xb0000)
	{
		unsigned int numBlendShapes;
		archive << numBlendShapes;
		if (numBlendShapes)
		{
			unsigned int numStringTableBytes;
			archive << numStringTableBytes;
			char* stringTable = array_pool_new<char>(numStringTableBytes);
			archive.Serialize(stringTable, numStringTableBytes);
			m_pBlendShapeData = pool_new<TRndBlendShapeData>();
			m_pBlendShapeData->m_numBlendShapes = numBlendShapes;
			m_pBlendShapeData->m_pBlendShapeNames = array_pool_new<char*>(numBlendShapes);
			for (int i = 0; i < 1; i++)
				m_pBlendShapeData->m_pBlendShapeWeights[i] = array_pool_new<float>(numBlendShapes);
			for (unsigned int i = 0; i < numBlendShapes; i++)
			{
				int offset;
				archive << offset;
				m_pBlendShapeData->m_pBlendShapeNames[i] = stringTable + offset;
				for (int j = 0; j < 1; j++)
					m_pBlendShapeData->m_pBlendShapeWeights[j][i] = 0.0f;
			}
		}
	}
	if (archive.version > 0xb0001)
	{
		unsigned int numPSDEntries;
		archive << numPSDEntries;
		if (numPSDEntries)
		{
			m_pPSDData = pool_new<TRndPSDData>();
			m_pPSDData->m_numDriverBoneEntries = numPSDEntries;
			m_pPSDData->m_pDriverBoneEntries = new TRndPSDDriverBoneEntry[numPSDEntries];
			for (int i = 0; i < 1; i++)
				m_pPSDData->m_pDriverBoneAngles[i] = array_pool_new<float>(numPSDEntries);
			for (unsigned int i = 0; i < numPSDEntries; i++)
			{
				unsigned short driverBoneID;
				archive << driverBoneID;
				m_pPSDData->m_pDriverBoneEntries[i].m_driverBoneID = driverBoneID;
				unsigned int boneAxisUlong;
				archive << boneAxisUlong;
				m_pPSDData->m_pDriverBoneEntries[i].m_axis = static_cast<TRndPSDDriverBoneOperation>(boneAxisUlong);
				unsigned short blendShapeID;
				archive << blendShapeID;
				m_pPSDData->m_pDriverBoneEntries[i].m_blendShapeID = blendShapeID;
				archive << m_pPSDData->m_pDriverBoneEntries[i].m_minAngle;
				archive << m_pPSDData->m_pDriverBoneEntries[i].m_maxAngle;
				unsigned int numTableEntries;
				archive << numTableEntries;
				m_pPSDData->m_pDriverBoneEntries[i].m_numTableEntries = numTableEntries;
				m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries = array_pool_new<float>(numTableEntries);
				for (unsigned int j = 0; j < numTableEntries; j++)
					archive << m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries[j];
				m_pPSDData->m_pDriverBoneEntries[i].m_ooStep = static_cast<float>(numTableEntries - 1) / (m_pPSDData->m_pDriverBoneEntries[i].m_maxAngle - m_pPSDData->m_pDriverBoneEntries[i].m_minAngle);
			}
		}
	}
	if (archive.version > 0xb002c)
	{
		unsigned int numCapsules;
		archive << numCapsules;
		m_numCapsules = static_cast<unsigned short>(numCapsules);
		if (m_numCapsules)
		{
			m_pCapsules = array_pool_new<TRndCapsule>(m_numCapsules);
			m_stateFlags += 0x8000200;
		}
		for (unsigned int i = 0; i < m_numCapsules; i++)
		{
			TRndCapsule* pCapsule = &m_pCapsules[i];
			archive << pCapsule->m_center[0];
			archive << pCapsule->m_center[1];
			archive << pCapsule->m_radius[0];
			archive << pCapsule->m_radius[1];
			for (unsigned int j = 0; j < 4; j++)
				archive << pCapsule->m_skinningWeights[j];
			for (unsigned int j = 0; j < 4; j++)
				archive << pCapsule->m_skinningIndices[j];
			archive << pCapsule->m_meshIndex;
		}
	}
	if (materialNames)
	{
		for (unsigned int i = 0; i < m_numModelMaterials; i++)
			delete[] materialNames[i];
		delete[] materialNames;
		materialNames = 0;
	}
	archive.ChunkEnd("MODL");
	archive.EndEIFFMode();
	if (!ignoreMaterials)
		TRndTextureProcedureManager::InstantiateTemplatesForModel(this);
	if (m_flags & 1)
		SetAsStaticProp();
	else
		SetAsProp();
}




























































































































// Makes this model an instance of a template: names, bone names and materials are shared, while the meshes,
// bone matrices, blend shape weights and capsules are its own. If the template is streamed and not in memory
// yet, only the link and the name are set, and the call must be repeated after it has loaded.
void TRndModel::CreateFromTemplate(TResource<TRndModel>& pTemplateModel, char* pStreamingName) // FUNCTION: SHH 0x11054740
{


	ASSERTMSG(pTemplateModel.IsPtrValid() || pTemplateModel.CanBeStreamed(), TString("pTemplateModel is NULL"));




	if (pTemplateModel.CanBeStreamed())
	{






		TResource_Base* pMasterResource = pTemplateModel.GetResourceBase();
		TResource_Base* pInstanceResource = m_resource.GetResourceBase();

		if (pStreamingName && !m_pName)
		{
			TResource_Base TempResource;
			TempResource = *pMasterResource;
			TempResource.m_pData = pInstanceResource->m_pData;
			*pInstanceResource = TempResource;


			m_pTemplate = pTemplateModel;
			m_flags |= 2;


			pInstanceResource->m_filename = TIDString("");


			ASSERTMSG(pStreamingName != NULL, "Creating a streamed character from template without specifying a name.");
			m_pName = pStreamingName;
		}


		if (!pTemplateModel.IsPtrValid())
		{
			return;
		}



		m_flags |= pTemplateModel->m_flags;
		int iThread = 1;

		while (iThread--)
		{

			CopyAndMergeFlags(pTemplateModel.GetPtr());
		}
	}



	else
	{
		m_flags = pTemplateModel->m_flags;
		CopyFlags(pTemplateModel.GetPtr());
	}


	m_lodBitField = pTemplateModel->m_lodBitField;
	m_lodScale = pTemplateModel->m_lodScale;
	m_pTemplate = pTemplateModel;
	m_pName = pTemplateModel->m_pName;
	m_pFilename = pTemplateModel->m_pFilename;
	m_name = pTemplateModel->m_name;

	m_flags |= 2;


	SetTemplateBoundSphere(pTemplateModel->GetTemplateBoundSphere());
	InitBoundSphereAndBoundBox(pTemplateModel->GetTemplateBoundSphere(), pTemplateModel->m_boundBox[0]);

	SetNumMeshes(m_pTemplate->GetNumMeshes());



	if (pTemplateModel->m_pBoneData)
	{
		m_pBoneData = new TRndBoneData;
		m_pBoneData->m_numBones = pTemplateModel->m_pBoneData->m_numBones;
		for (int i = 0; i < 1; i++)
			m_pBoneData->m_pBoneMatrices[i] = new TMatrix4[m_pBoneData->m_numBones];
		m_pBoneData->m_pBoneNames = pTemplateModel->m_pBoneData->m_pBoneNames;
		m_pBoneData->m_pBoneEulerRotOrders = pTemplateModel->m_pBoneData->m_pBoneEulerRotOrders;

		m_pBoneData->m_numBoneGroups = pTemplateModel->m_pBoneData->m_numBoneGroups;
		m_pBoneData->m_pBoneGroupIndexCounts = pTemplateModel->m_pBoneData->m_pBoneGroupIndexCounts;
		m_pBoneData->m_pBoneGroupIndices = pTemplateModel->m_pBoneData->m_pBoneGroupIndices;
	}
	else
	{
		m_pBoneData = 0;
	}




	if (pTemplateModel->m_pBlendShapeData)
	{
		m_pBlendShapeData = new TRndBlendShapeData;
		m_pBlendShapeData->m_numBlendShapes = pTemplateModel->m_pBlendShapeData->m_numBlendShapes;

		for (int i = 0; i < 1; i++)
		{
			m_pBlendShapeData->m_pBlendShapeWeights[i] = new float[m_pBlendShapeData->m_numBlendShapes];

			MemSet(m_pBlendShapeData->m_pBlendShapeWeights[i], 0, sizeof(float) * m_pBlendShapeData->m_numBlendShapes);
		}

		m_pBlendShapeData->m_pBlendShapeNames = pTemplateModel->m_pBlendShapeData->m_pBlendShapeNames;
	}
	else
	{
		m_pBlendShapeData = 0;
	}



	if (pTemplateModel->m_pPSDData)
	{
		m_pPSDData = new TRndPSDData;
		m_pPSDData->m_numDriverBoneEntries = pTemplateModel->m_pPSDData->m_numDriverBoneEntries;
		m_pPSDData->m_pDriverBoneEntries = pTemplateModel->m_pPSDData->m_pDriverBoneEntries;

		for (int j = 0; j < 1; j++)
		{
			float* pDriverBoneAnglesDest = new float[m_pPSDData->m_numDriverBoneEntries];
			float* pDriverBoneAnglesSrc = pTemplateModel->m_pPSDData->m_pDriverBoneAngles[j];

			m_pPSDData->m_pDriverBoneAngles[j] = pDriverBoneAnglesDest;

			for (unsigned int i = 0; i < m_pPSDData->m_numDriverBoneEntries; i++)
				pDriverBoneAnglesDest[i] = pDriverBoneAnglesSrc[i];
		}
	}


	if (pTemplateModel->m_pCapsules)
	{
		m_numCapsules = pTemplateModel->m_numCapsules;
		m_pCapsules = new TRndCapsule[m_numCapsules];
		for (unsigned int i = 0; i < m_numCapsules; i++)
			m_pCapsules[i] = pTemplateModel->m_pCapsules[i];
	}


	for (unsigned short i = 0; i < m_numMeshes; i++)
	{
		m_pMeshes[i].CreateFromTemplate(m_pTemplate->GetMesh(i), m_resource);
	}


	TRndTextureProcedureManager::InstantiateTemplatesForModel(this);
}

// Drops the meshes, bones and blend shapes this instance took from a streamed template that is being unloaded.
// The model object stays, so CreateFromTemplate() can fill it again. Does nothing for other models.
void TRndModel::ReleaseStreamingInstance() // FUNCTION: SHH 0x11055480
{
	if (!m_resource.CanBeStreamed() || !(m_flags & 2))
		return;

	m_pName = 0;
	m_pFilename = 0;
	CleanUpProceduralGeometryData();

	if (m_pMeshes)
	{
		delete[] m_pMeshes;
		m_pMeshes = 0;
		m_numMeshes = 0;
	}

	if (m_pBoneData)
	{
		for (int i = 0; i < 1; ++i)
		{
			if (m_pBoneData->m_pBoneMatrices[i])
			{
				delete[] m_pBoneData->m_pBoneMatrices[i];
				m_pBoneData->m_pBoneMatrices[i] = 0;
			}
		}
		m_pBoneData->m_pBoneNames = 0;
		m_pBoneData->m_pBoneEulerRotOrders = 0;
		delete m_pBoneData;
		m_pBoneData = 0;
	}

	if (m_pBlendShapeData)
	{
		for (int i = 0; i < 1; ++i)
		{
			if (m_pBlendShapeData->m_pBlendShapeWeights[i])
			{
				delete[] m_pBlendShapeData->m_pBlendShapeWeights[i];
				m_pBlendShapeData->m_pBlendShapeWeights[i] = 0;
			}
		}
		if (m_pBlendShapeData->m_pBlendShapeNames)
		{
			m_pBlendShapeData->m_pBlendShapeNames = 0;
		}
		delete m_pBlendShapeData;
		m_pBlendShapeData = 0;
	}

	if (m_pPSDData)
	{
		for (int i = 0; i < 1; ++i)
		{
			if (m_pPSDData->m_pDriverBoneAngles[i])
			{
				delete[] m_pPSDData->m_pDriverBoneAngles[i];
				m_pPSDData->m_pDriverBoneAngles[i] = 0;
			}
		}
		m_pPSDData->m_pDriverBoneEntries = 0;
		delete m_pPSDData;
		m_pPSDData = 0;
	}

	TRndTextureProcedureManager::RemoveTextureProcedureList(this, 0);
















}

// Called by the resource system to load a model file. Its memory is counted under "Models", in the memory group
// that belongs to the file's folder.
void* TRndModel::Resource_Load(TArchive& archive, int archiveLength, const TFileName& filename, void* pExtendedData) // FUNCTION: SHH 0x110557a0
{
	TMemoryGroup group;
	bool bHeapPushed = false; // R36: Retail sets this flag for FX/UI resources and never reads it.
	const bool bPushNewGroup = IStandard->base.pIF->Res()->QueryResourceMemCategory(filename.GetPath(), "Models", group);
	if (bPushNewGroup) Mem_PushCategory("Models", group);
	switch (group) { case MEMORYGROUP_FX_UI: bHeapPushed = true; break; }
	TRndModel* model = LoadFromArchive(archive, false);
	if (bPushNewGroup) Mem_PopCategory("Models");
	return model;
}

// Called by the resource system to drop a model; it is queued for deletion, not deleted at once.
void TRndModel::Resource_Unload(void* pData) // FUNCTION: SHH 0x11055830
{
	TRndModel* pModel = static_cast<TRndModel*>(pData);
	pModel->MarkForDeletion();


}

// Writes statistic number iter (1 to 4) into output and returns its label, or 0 if there are no more.
const char* TRndModel::Resource_Stat(void* pData, int bytes, int iter, char* output) // FUNCTION: SHH 0x11055850
{
	TRndModel* pModel = static_cast<TRndModel*>(pData);
	int nGeometry = 0;
	int nPoly = 0;
	if (pModel->m_pMeshes)
	{
		for (int i = 0; i < pModel->m_numMeshes; ++i)
		{
			nGeometry += pModel->m_pMeshes[i].m_numGeometries;
			for (int j = 0; j < pModel->m_pMeshes[i].m_numGeometries; ++j)
			{
				nPoly += pModel->m_pMeshes[i].GetGeometry(j)->m_profileNumPolys;
			}
		}
	}
	switch (iter)
	{
	case 1: sprintf(output, "%d", pModel->m_numModelMaterials); return "Materials";
	case 2: sprintf(output, "%d", pModel->m_numMeshes); return "Meshes";
	case 3: sprintf(output, "%d", nGeometry); return "Geometries";
	case 4: sprintf(output, "%d", nPoly); return "Polys";
	}
	return 0;
}

// Called by the resource system to read which other files a model needs, without loading the model. Older files
// have no such list and give none.
void TRndModel::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x110559d0
{
	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xB0015)
		{
			archive.ChunkBegin("MODL", 0, 255, false);
			archive.ChunkEnd("MODL");
			archive.ChunkBegin("DPND", -1, 255, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (unsigned int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				char nameBuf[1024];
				unsigned int nameLength = 0;
				archive << nameLength;
				archive.Serialize(nameBuf, nameLength);
				TFileDependency& fileDependency = fileDependencies.AddAndGet(TFileDependency());
				fileDependency.m_iStreamGroup = IStandard->base.pIF->Res()->QueryStreamingGroup();
				fileDependency.m_iFileType = resourceType;
				fileDependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}













}



// Makes this object's transform the world matrix for the geometry that is drawn next.
void TRndDynamicRenderable::SetUpMatrix() const // FUNCTION: SHH 0x11055c00
{
	TRndCameraState::SetWorldMtx(m_worldTransform);



}
// Adds the model to the render list with index groupBitVector, for one frame only if addPerFrame is set.
bool TRndModel::AddToRenderList(unsigned int groupBitVector, unsigned int addPerFrame) // FUNCTION: SHH 0x11055c70
{
	TRndSceneList* pList = TRndScene::GetSceneList(groupBitVector);
	if (pList)
	{
		pList->AddRenderable(this, addPerFrame);
		return true;
	}
	return false;



}

// Finds a mesh by name and puts its index in meshOut. Returns false, and leaves meshOut unchanged, if the model
// has no such mesh.
bool TRndModel::GetMesh(const TIDString& name, unsigned short& meshOut) const // FUNCTION: SHH 0x11055cb0
{
	unsigned short numMeshes = m_numMeshes;


	TRndMeshStatic* pMesh = m_pMeshes;

	for (unsigned short i = 0; i < numMeshes; ++i)
	{
		if (pMesh->GetNameID() == name)
		{
			meshOut = i;
			return true;
		}
		++pMesh;
	}
	return false;
}



// Lists the meshes that are linked for drawing (see RenderMeshLink), starting at baseIndex.
void TRndModel::GetRenderableMeshes(unsigned short baseIndex, TArray<unsigned short>& dOut) const // FUNCTION: SHH 0x11055d30
{
	unsigned short numMeshes = m_numMeshes;
	for (unsigned short i = baseIndex; i < numMeshes; ++i)
	{
		if (m_pMeshes[i].GetFlags(RND_MESH_RENDER_LINKED))
			dOut.Add(i);
	}


}

// Shows or hides all meshes for all cameras except reflection cameras.
void TRndModel::SetVisibilityForNormalCameras(bool bIsVisible) // FUNCTION: SHH 0x11055da0
{
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].SetVisibilityForNormalCameras(bIsVisible);


}
// Shows or hides all meshes in reflections.
void TRndModel::SetVisibilityForReflectionCameras(bool bIsVisible) // FUNCTION: SHH 0x11055e10
{
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].SetVisibilityForReflectionCameras(bIsVisible);


}

// Moves a point from the bind pose to the current pose, as the weighted sum of the bones that influence it.
// With pBoneIndices, the point's bone numbers refer to that list instead of directly to the skeleton.
void TRndModel::SkinPoint(const TRndBoneData* pBoneData, const unsigned int* pBoneIndices, const float* pSkinningWeights, const unsigned int* pSkinningIndices, unsigned int numInfluences, const TVector* pSrcPos, TVector* pOutPos) // FUNCTION: SHH 0x11055e80 // MATCH-PENDING: R17, grouped matrix products preserve 0x111253a0 only with an unconfirmed TVector(n) conversion in one TPlane::Compute branch.
{

	ASSERT(pBoneData != NULL);
	ASSERT(pSkinningWeights != NULL);
	ASSERT(pSkinningIndices != NULL);
	ASSERT(pSrcPos != NULL);
	ASSERT(pOutPos != NULL);


	*pOutPos = TVector(0.0f, 0.0f, 0.0f);


	const TMatrix4* pBoneMatrices = pBoneData->m_pBoneMatrices[0];
	for (unsigned int i = 0; i < numInfluences; ++i)
	{

		unsigned int matIndex = 0;
		if (pBoneIndices)
		{

			matIndex = pBoneIndices[pSkinningIndices[i]];
		}
		else
		{

			matIndex = pSkinningIndices[i];
		}


		float matWeight = pSkinningWeights[i];


		*pOutPos += (pBoneMatrices[matIndex] * *pSrcPos) * matWeight;
	}
}

// Moves the collision capsules to the current pose or transform, and keeps their previous positions.
void TRndModel::SkinCapsules() // FUNCTION: SHH 0x11056080
{
	if (!m_numCapsules)
		return;

	if (IsSkinned())
	{
		const TRndBoneData* pBoneData = m_pBoneData;
		const unsigned int* pBoneIndices = 0;
		for (unsigned int i = 0; i < m_numCapsules; ++i)
		{
			TRndCapsule* pCapsule = &m_pCapsules[i];

			pCapsule->m_previousSkinnedCenter[0] = pCapsule->m_skinnedCenter[0];
			pCapsule->m_previousSkinnedCenter[1] = pCapsule->m_skinnedCenter[1];

			SkinPoint(pBoneData, pBoneIndices, pCapsule->m_skinningWeights, pCapsule->m_skinningIndices, 1, &pCapsule->m_center[0], &pCapsule->m_skinnedCenter[0]);
			SkinPoint(pBoneData, pBoneIndices, pCapsule->m_skinningWeights, pCapsule->m_skinningIndices, 1, &pCapsule->m_center[1], &pCapsule->m_skinnedCenter[1]);
		}
	}
	else
	{
		for (unsigned int i = 0; i < m_numCapsules; ++i)
		{
			const TMatrix4& worldTransform = m_worldTransform[0];
			TRndCapsule* pCapsule = &m_pCapsules[i];

			pCapsule->m_previousSkinnedCenter[0] = pCapsule->m_skinnedCenter[0];
			pCapsule->m_previousSkinnedCenter[1] = pCapsule->m_skinnedCenter[1];

			pCapsule->m_skinnedCenter[0] = worldTransform * pCapsule->m_center[0];
			pCapsule->m_skinnedCenter[1] = worldTransform * pCapsule->m_center[1];
		}
	}









}


// Links mesh linkTo for drawing: GetRenderableMeshes() lists it and Update() keeps its bounds current. base is
// not used.
void TRndModel::RenderMeshLink(unsigned short base, unsigned short& linkTo) // FUNCTION: SHH 0x11056340
{
	m_pMeshes[linkTo].m_flags |= RND_MESH_RENDER_LINKED;



}
void TRndModel::RenderMeshUnlink(unsigned short base, unsigned short& linkTo) // FUNCTION: SHH 0x11056390
{
	m_pMeshes[linkTo].m_flags &= ~RND_MESH_RENDER_LINKED;



}
void TRndModel::RenderMeshUnlinkAll() // FUNCTION: SHH 0x110563e0
{
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].m_flags &= ~RND_MESH_RENDER_LINKED;



}
void TRndModel::Update() // FUNCTION: SHH 0x11056450
{
	if (m_numMeshes)
	{
		TMatrix4& worldMtx = m_worldTransform[0];
		TVector modelScale;
		worldMtx.Get_Matrix3()->RetrieveScale(&modelScale);
		float maxAxisScale = MathMax(MathMax(modelScale.x, modelScale.y), modelScale.z);
		int meshCnt = m_numMeshes;
		TRndMeshStatic* pMesh = m_pMeshes;
		while (meshCnt--)
		{
			if (pMesh->m_flags & RND_MESH_RENDER_LINKED)
			{
				TBoundSphere bound;
				pMesh->GetTemplate()->GetBoundSphere(bound);
				bound.m_center.Set(worldMtx * bound.GetCenter());
				bound.m_radius *= maxAxisScale;
				pMesh->SetBoundSphere(bound);
			}
			++pMesh;
		}
	}







}

// Sets every blend shape weight that is driven by the angle of a bone to zero. ProcessPSDs() then adds the new
// values.
void TRndModel::ClearPSDs() // FUNCTION: SHH 0x110566f0
{
	if (!m_pPSDData)
		return;






	ASSERTMSG(m_pBoneData, TString("PSD data found but no bone data!"));


	ASSERTMSG(m_pBlendShapeData, TString("PSD data found but no blend shape data!"));


	float* pWeights = m_pBlendShapeData->GetBlendShapeWeights();

	for (unsigned int i = 0; i < m_pPSDData->m_numDriverBoneEntries; ++i)
	{
		unsigned int blendShapeID = m_pPSDData->m_pDriverBoneEntries[i].m_blendShapeID;

		ASSERTMSG(blendShapeID < m_pBlendShapeData->m_numBlendShapes, TString("PSD Driver Bone Entry Corrupted."));
		pWeights[blendShapeID] = 0.0f;
	}
}

// Adds to each driven blend shape the weight that its table gives for the driver bone's current angle.
void TRndModel::ProcessPSDs() // FUNCTION: SHH 0x110569a0
{
	if (!m_pPSDData)
		return;





	ASSERTMSG(m_pBoneData, TString("PSD data found but no bone data!"));


	ASSERTMSG(m_pBlendShapeData, TString("PSD data found but no blend shape data!"));

	if (!ArePSDsEnabled())
		return;

	const unsigned int threadIdx = 0;
	float* pWeights = m_pBlendShapeData->GetBlendShapeWeights();
	float* pAngles = m_pPSDData->m_pDriverBoneAngles[threadIdx];

	for (unsigned int i = 0; i < m_pPSDData->m_numDriverBoneEntries; ++i)
	{
		float angle = pAngles[i];
		float minAngle = m_pPSDData->m_pDriverBoneEntries[i].m_minAngle;
		float floatIdx = (angle - minAngle) * m_pPSDData->m_pDriverBoneEntries[i].m_ooStep;
		int idx = static_cast<int>(floatIdx);
		float result;
		if (floatIdx < 0.0)
		{
			result = m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries[0];
		}
		else if (static_cast<unsigned int>(idx) >= m_pPSDData->m_pDriverBoneEntries[i].m_numTableEntries - 1)
		{
			result = m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries[m_pPSDData->m_pDriverBoneEntries[i].m_numTableEntries - 1];
		}
		else
		{
			float a = m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries[idx];
			float b = m_pPSDData->m_pDriverBoneEntries[i].m_pTableEntries[idx + 1];
			float interpolate = floatIdx - static_cast<float>(idx);
			result = a + interpolate * (b - a);
		}
		pWeights[m_pPSDData->m_pDriverBoneEntries[i].m_blendShapeID] += result;
	}



}


// Not implemented: does nothing and always returns true, so materials cannot be hidden this way.
bool TRndModel::SetMaterialVisibility(const TIDString& name, bool) // FUNCTION: SHH 0x11056d70
{
	return true;


}
// Marks the model and its meshes as belonging to a character instead of a prop or static object.
void TRndModel::SetAsCharacter() // FUNCTION: SHH 0x11056d80
{
	unsigned short numMeshes = m_numMeshes;
	TRndMeshStatic* pMesh = m_pMeshes;

	while (numMeshes--)
	{
		pMesh->SetAsCharacter();
		++pMesh;
	}

	enum { STATE_CHARACTER = 0x4000, STATE_STATIC_OR_PROP = 0x18000 };
	m_stateFlags += STATE_CHARACTER;
	m_stateFlags -= STATE_STATIC_OR_PROP;


}

// Adds a render override, such as a texture, to the first geometry in each mesh that uses the given material,
// or to the whole model without a material. Further meshes get a copy, but a tint is shared instead.
void TRndModel::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x11056e10
{
	const unsigned int threadIdx = 0;
	m_stateFlags += HAS_VISUAL_HINTS;
	if (pMaterial.IsPtrValid())
	{
		unsigned short numMeshes = m_numMeshes;
		TRndMeshStatic* pMesh = m_pMeshes;
		TRndVisualHint* pDuplicateHint = 0;
		while (numMeshes--)
		{
			TResource<TRndMaterial>* ppMaterials = pMesh->m_pMaterials;
			TRndGeometry* pGeometry = pMesh->m_pGeometries;
			unsigned short numMaterials = pMesh->m_numGeometries;
			pMesh->m_stateFlags += HAS_VISUAL_HINTS;
			while (numMaterials--)
			{
				if (*ppMaterials == pMaterial)
				{
					if (pDuplicateHint)
					{
						pHint = pDuplicateHint->Duplicate();
					}
					pGeometry->m_stateFlags += HAS_VISUAL_HINTS;
					pGeometry->m_visualHints[threadIdx].Add(pHint);
					pDuplicateHint = pHint;
					break;
				}
				++pGeometry;
				++ppMaterials;
			}
			++pMesh;
		}
	}
	else
	{
		m_visualHints[threadIdx].Add(pHint);
	}
}








// Drops all visual hints, whatever their type, from the first geometry of each mesh that uses the given
// material, or from all geometries if no material is given. The hints of the meshes and the model itself are
// dropped in both cases. The type only selects which persistent hints are also deleted; the others are just
// unlinked.
void TRndModel::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x11056f90
{
	unsigned short numMeshes = m_numMeshes;
	TRndMeshStatic* pMesh = m_pMeshes;
	const unsigned int threadIdx = 0;
	while (numMeshes--)
	{
		TResource<TRndMaterial>* ppMaterials = pMesh->m_pMaterials;
		TRndGeometry* pGeometry = pMesh->m_pGeometries;
		unsigned short numMaterials = pMesh->m_numGeometries;
		while (numMaterials--)
		{
			if (!pMaterial.IsPtrValid())
			{
				pGeometry->m_visualHints[threadIdx].Remove(hintType);
			}
			else if (*ppMaterials == pMaterial)
			{
				pGeometry->m_visualHints[threadIdx].Remove(hintType);
				break;
			}
			++pGeometry;
			++ppMaterials;
		}
		pMesh->m_visualHints[threadIdx].Remove(hintType);
		++pMesh;
	}
	m_visualHints[threadIdx].Remove(hintType);
}











// Deletes the persistent visual hints of the model, its meshes and their geometries when the map is unloaded,
// except those in the global heap.
void TRndModel::MapUnloadCleanup() // FUNCTION: SHH 0x11057120
{
	enum { NUM_VISUAL_HINT_MANAGERS = sizeof(m_visualHints) / sizeof(m_visualHints[0]) };
	unsigned short numMeshes = m_numMeshes;
	TRndMeshStatic* pMesh = m_pMeshes;
	const unsigned int threadIdx = 0; // The PC build keeps this initialization while clearing every visual-hint slot.


	while (numMeshes--)
	{
		TRndGeometry* pGeometry = pMesh->m_pGeometries;
		unsigned int numGeometries = pMesh->m_numGeometries;


		while (numGeometries--)
		{
			pGeometry->MapUnloadCleanup();
			++pGeometry;
		}


		pMesh->MapUnloadCleanup();
		++pMesh;
	}
	for (int i = 0; i < NUM_VISUAL_HINT_MANAGERS; ++i)
		m_visualHints[i].OnMapUnload();
}
// Queues the model for deletion by the device manager instead of deleting it at once.
void TRndModel::MarkForDeletion() // FUNCTION: SHH 0x110571f0
{
	TRndDeviceManager::AddDeadRenderable(this);
}

// Picks 1 of 8 detail levels as a bit (1 is nearest). blendScale fades from 1 to 0 within level 1.
inline unsigned int CalcLODBit(float inputScale, float& blendScale) // FUNCTION: SHH 0x11059790
{
	union
	{
		float scale;
		unsigned int bits;
	};

	scale = inputScale;
	unsigned int exponent = bits >> 23;
	if (exponent < 127)
	{
		if (scale >= 0.25)
			blendScale = 1.0 - (scale - 0.25) / 0.75;
		else
			blendScale = 1.0f;
		return 1;
	}

	blendScale = 0.0f;
	if (exponent >= 133)
		return 128;
	return 1 << (exponent - 126);



}
// Returns the camera depth divided by the projected radius, or 0 for objects without detail levels.
inline float CalcLODScale(TRndStaticRenderable* pRenderable, const TMatrix4& camMtx, const float yProj) // FUNCTION: SHH 0x11059860
{
	if (pRenderable->m_lodBitField != static_cast<unsigned int>(-1))
	{
		const TBoundSphere& sphere = pRenderable->m_boundSphere[0];
		TVector center = sphere.GetCenter();
		TVector transformedCenter = camMtx * center;

		float distance = MAbs(transformedCenter.z);
		if (distance > 0.0f)
			return distance / (sphere.GetRadius() * yProj);
	}
	return 0.0f;



}

// Selects which meshes are drawn at this distance, and how strongly their blend shapes still show.
void TRndModel::CalculateLODAndBlendScale(const TMatrix4& camMtx, const float verticalScale) // FUNCTION: SHH 0x11057210
{
	if (!IsGhosted() && m_lodBitField != static_cast<unsigned int>(-1))
	{
		float parentBlendScale = CalcLODScale(this, camMtx, verticalScale);
		const unsigned int numMeshes = GetNumMeshes();
		for (unsigned int i = 0; i < numMeshes; ++i)
		{
			TRndMeshStatic* pMesh = GetMesh(static_cast<unsigned short>(i));
			float inputScale = parentBlendScale;
			enum { RND_MESH_USE_MODEL_LOD = 0x800 };
			if (!pMesh->GetFlags(RND_MESH_USE_MODEL_LOD))
				inputScale = CalcLODScale(pMesh, camMtx, verticalScale);
			float blendScale;
			unsigned int lodBit = CalcLODBit(inputScale * pMesh->m_lodScale, blendScale);
			pMesh->m_lodBlendAmount = blendScale;
			enum { RND_LOD_ACTIVE = 0x80000000 };
			if (pMesh->m_lodBitField & lodBit)
				pMesh->m_lodBitField |= RND_LOD_ACTIVE;
			else
				pMesh->m_lodBitField &= ~RND_LOD_ACTIVE;
		}
	}







}
// Does nothing on PC.
void TRndModel::SynchronizeForMultiThreading() // FUNCTION: SHH 0x11057390
{
}
























































































































// Clears the "transparent" and "nearly invisible" flags of the model and all its meshes. A tint sets them
// according to its opacity.
void TRndModel::ClearTemporaryFlags() // FUNCTION: SHH 0x110573a0
{
	enum { TEMPORARY_STATE_FLAGS = 0x3 };
	ClearFlags(0, TEMPORARY_STATE_FLAGS);
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].ClearTemporaryFlags();








}


// Clears the visibility results of all cameras, for the model and all its meshes.
void TRndModel::ClearSceneManagementFlags() // FUNCTION: SHH 0x11057440
{
	m_smFlags.SetBits(0);

	for (unsigned int i = 0; i < m_numMeshes; ++i)
	{
		m_pMeshes[i].m_smFlags.SetBits(0);
	}

}


// Sets state flags on the model, its meshes and their geometries.
void TRndModel::AddStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x110574f0
{
	m_stateFlags[threadIndex] += flag;
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].AddStateFlag(flag, threadIndex);





}
// Clears state flags on the model, its meshes and their geometries.
void TRndModel::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) // FUNCTION: SHH 0x11057580
{
	m_stateFlags[threadIndex] -= flag;
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].RemoveStateFlag(flag, threadIndex);





}
// Clears one set of state flags, then sets another, on the model, its meshes and their geometries.
void TRndModel::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x11057610
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
	for (unsigned int i = 0; i < m_numMeshes; ++i)
		m_pMeshes[i].AddAndRemoveStateFlag(addFlag, removeFlag, threadIndex);






}
// Passes a light to the meshes that receive dynamic light; skips hidden meshes of a visible model.
void TRndModel::VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants) // FUNCTION: SHH 0x110576c0
{
	TRndSMData eyeMask(0);
	eyeMask.SetBit(127);
	unsigned int numMeshes = GetNumMeshes();
	bool bVisible = (m_smFlags & eyeMask) != 0;
	for (unsigned int i = 0; i < numMeshes; ++i)
	{
		TRndMeshStatic* pMesh = GetMesh(i);
		if (pMesh->m_flags & 0x10)
		{
			if (!bVisible || (bVisible && (pMesh->m_smFlags & eyeMask)))
			{
				pMesh->VisualHint_Light(pLight, pProjectorConstants);
			}
		}
	}
}





// Compiler-generated in this object:
// FUNCTION: SHH 0x110594f0 ??_ETRndModel@@UAEPAXI@Z
// FUNCTION: SHH 0x1105a180 ??_ETRndMeshStatic@@UAEPAXI@Z

// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x110595c0 ??0TRndCapsule@@QAE@XZ
// FUNCTION: SHH 0x110599c0 ?Allocate@?$TResource@UTRndModel@@@@QAE_NPAUTRndModel@@W4RESOURCETYPE@@@Z // The model resource allocator needs the canonical Allocate template and constructor call.
// FUNCTION: SHH 0x11059b00 ?Contains@?$TArray@PAX@@QBE_NABQAX@Z

// FUNCTION: SHH 0x11059b60 ??$array_pool_new@UTRndMeshStatic@@@@YAPAUTRndMeshStatic@@I@Z

// FUNCTION: SHH 0x11059c70 ??$pool_new@UTRndModel@@@@YAPAUTRndModel@@XZ

// FUNCTION: SHH 0x11059d20 ??$array_pool_new@UTMatrix4@@@@YAPAUTMatrix4@@I@Z

// FUNCTION: SHH 0x11059de0 ??$array_pool_new@M@@YAPAMI@Z

// FUNCTION: SHH 0x11059e40 ??$array_pool_new@PAD@@YAPAPADI@Z

// FUNCTION: SHH 0x11059ea0 ??$pool_new@UTRndBoneData@@@@YAPAUTRndBoneData@@XZ

// FUNCTION: SHH 0x11059ee0 ??$array_pool_new@W4TRndEulerRotOrder@@@@YAPAW4TRndEulerRotOrder@@I@Z

// FUNCTION: SHH 0x11059f40 ??$array_pool_new@PAI@@YAPAPAII@Z

// FUNCTION: SHH 0x11059fa0 ??$array_pool_new@I@@YAPAII@Z

// FUNCTION: SHH 0x1105a000 ??$pool_new@UTRndBlendShapeData@@@@YAPAUTRndBlendShapeData@@XZ

// FUNCTION: SHH 0x1105a040 ??$pool_new@UTRndPSDData@@@@YAPAUTRndPSDData@@XZ

// FUNCTION: SHH 0x1105a080 ??$array_pool_new@UTRndCapsule@@@@YAPAUTRndCapsule@@I@Z

