#include "RenderAPI.h"
#include "RndGeometry.h"
#include "../system/RndResourceManager.h"
#include "System/RndCameraState.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "RndMesh.h"
#include "RndVtxFormat.h"
#include "StdTrivialMemoryPool.h"
#include "../../../Standard/StdArchive.h"
#include <d3d9.h>
enum TRndPrimitiveTypeCrossPlatform { RND_PTCP_TRIANGLELIST = 0, RND_PTCP_TRIANGLESTRIP = 1 };

#include "../../../Standard/StdStatistics.h"
#include "../system/RndDriver.h"
// Starts as an empty stream without a vertex buffer.
TRndVtxStream::TRndVtxStream() // FUNCTION: SHH 0x11041110
{
	m_vtxSize = 0;
	m_vertexBufferOffset = 0;
	m_pVertexBuffer = 0;
	m_originalVtxDataLength = 0;
	m_pOriginalVtxData = 0;
	m_originalVertexBufferOffset = 0;
	m_pOriginalVertexBuffer = 0;

}


// Releases the vertex buffers and the copy of the original vertex data that this stream still points to.
TRndVtxStream::~TRndVtxStream() // FUNCTION: SHH 0x11041170
{
	if (m_pVertexBuffer)
	{
		TRndResourceManager::Destroy(m_pVertexBuffer);
		m_pVertexBuffer = 0;
	}
	if (m_pOriginalVtxData)
	{
		delete[] m_pOriginalVtxData;
		m_pOriginalVtxData = 0;
	}
	if (m_pOriginalVertexBuffer)
	{
		TRndResourceManager::Destroy(m_pOriginalVertexBuffer);
		m_pOriginalVertexBuffer = 0;
	}
}


#include "System/RndMemory.h"
#include "Geometry/rndModel.h"








// Starts empty: no vertices, no index buffer, and a render range that means "draw everything".
TRndGeometry::TRndGeometry() // FUNCTION: SHH 0x110411f0
{
	SetRenderableType(RND_RENDERABLE_GEOMETRY);
	m_flags = 0;
	m_renderRangeStart = 0xffffffff;
	m_renderRangeCount = 0xffffffff;
	m_numVtx = 0;
	m_pVtxFormat = 0;
	m_numVtxStreams = 0;
	m_pVtxStreams = 0;
	m_numPrimitives = 0;
	m_primitiveType = D3DPT_TRIANGLELIST;
	m_pIndexBuffer = 0;
	m_useIndex16 = false;
	m_profileNumPolys = 0;
}









// Clears the stream pointers that must not be released with this geometry: all buffers of an instance, which
// belong to its template, and the buffer that merely repeats the original one of a cloth or blend shape
// geometry. Also releases the vertex format, unless this is an instance.
void TRndGeometry::PreDeleteVtxStreamCleanup() // FUNCTION: SHH 0x11041330
{
	if ((m_stateFlags & 0x200) || (m_flags & 1))
	{
		if (m_pVtxStreams)
		{
			for (unsigned int i = 0; i < m_numVtxStreams; ++i)
			{
				if (m_flags & 1)
				{
					m_pVtxStreams[i].m_pVertexBuffer = 0;
					m_pVtxStreams[i].m_pOriginalVtxData = 0;
					m_pVtxStreams[i].m_pOriginalVertexBuffer = 0;
				}
				else if (m_pVtxStreams[i].m_pOriginalVertexBuffer)
				{
					m_pVtxStreams[i].m_pVertexBuffer = 0;
				}
			}
		}
	}
	if (!(m_flags & 1) && m_pVtxFormat)
	{
		TRndVtxFormat::Destroy(m_pVtxFormat);
		m_pVtxFormat = 0;
	}
}












// Releases the vertex streams. The index buffer, blend shapes and small bounding boxes are released only if
// this is not an instance, because an instance shares them with its template.
TRndGeometry::~TRndGeometry() // FUNCTION: SHH 0x11041440
{
	PreDeleteVtxStreamCleanup();
	if (m_pVtxStreams)
	{
		delete[] m_pVtxStreams;
		m_pVtxStreams = 0;
	}
	if (!(m_flags & 1))
	{
		if (m_pIndexBuffer)
		{
			TRndResourceManager::Destroy(static_cast<TRndIndexBufferResource*>(m_pIndexBuffer));
			m_pIndexBuffer = 0;
		}
		if (m_blendShapeData.m_pBlendShapes)
		{
			for (unsigned int i = 0; i < m_blendShapeData.m_numBlendShapes; ++i)
			{
				if (m_blendShapeData.m_pBlendShapes[i].m_pVectors)
				{
					delete[] m_blendShapeData.m_pBlendShapes[i].m_pVectors;
					m_blendShapeData.m_pBlendShapes[i].m_pVectors = 0;
				}
			}
			delete[] m_blendShapeData.m_pBlendShapes;
			m_blendShapeData.m_pBlendShapes = 0;
		}
		if (m_boundData.m_pMiniBBoxes)
		{
			delete[] m_boundData.m_pMiniBBoxes;
			m_boundData.m_numMiniBBoxes = 0;
			m_boundData.m_pMiniBBoxes = 0;
		}
	}
}

















// Reads the blend shapes, which store how far each affected vertex moves and how its normal changes. If there
// are any, the geometry, its mesh and its model are marked as needing vertex updates.
void TRndGeometry::LoadBlendShapeData(TArchive& archive) // FUNCTION: SHH 0x11041600
{
	archive << m_blendShapeData.m_numBlendShapes;
	if (m_blendShapeData.m_numBlendShapes)
	{
		m_stateFlags += 0x600;
		if (m_pParent)
		{
			TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
			pParent->m_stateFlags += 0x600;
			if (m_pParent->m_pParent)
			{
				pParent = const_cast<TRndStaticRenderable*>(pParent->m_pParent);
				pParent->m_stateFlags += 0x600;
			}
		}
		m_blendShapeData.m_pBlendShapes = array_pool_new<TRndBlendShape>(m_blendShapeData.m_numBlendShapes);
		for (unsigned int i = 0; i < m_blendShapeData.m_numBlendShapes; ++i)
		{
			archive << m_blendShapeData.m_pBlendShapes[i].m_modelBlendShapeID;
			unsigned int numMoprhVectors;
			archive << numMoprhVectors;
			m_blendShapeData.m_pBlendShapes[i].m_numVectors = numMoprhVectors;
			m_blendShapeData.m_pBlendShapes[i].m_pVectors = array_pool_new<TRndBlendVector>(numMoprhVectors);
			for (unsigned int j = 0; j < numMoprhVectors; ++j)
			{
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_vtxIDToAffect;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_posDiff.x;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_posDiff.y;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_posDiff.z;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_normalAndAODiff;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_binormalDiff;
				archive << m_blendShapeData.m_pBlendShapes[i].m_pVectors[j].m_tangentDiff;
			}
		}
	}
}














// Finishes a geometry that was loaded as part of a memory image: resolves the vertex format, converts the
// primitive type to its Direct3D value and looks up the vertex offsets that blend shapes need.
void TRndGeometry::MemoryImagePostLoad() // FUNCTION: SHH 0x110418a0
{
	m_pVtxFormat = m_pVtxFormat->MemoryImagePostLoad();
	TRndPrimitiveTypeCrossPlatform ptcp = static_cast<TRndPrimitiveTypeCrossPlatform>(m_primitiveType);
	switch (ptcp)
	{
	case RND_PTCP_TRIANGLELIST:
		m_primitiveType = D3DPT_TRIANGLELIST;
		break;
	case RND_PTCP_TRIANGLESTRIP:
		m_primitiveType = D3DPT_TRIANGLESTRIP;
		break;
	default:







		ASSERTMSG(NULL, TString("Unsupported primitive type!"));
		break;
	}
	if (m_blendShapeData.m_numBlendShapes)
	{
		m_blendShapeData.m_positionOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, 0, 0);
		m_blendShapeData.m_normalAndAOOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0);
		m_blendShapeData.m_binormalOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0);
		m_blendShapeData.m_tangentOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0);
	}
	TRndRenderable* pParentRenderable = const_cast<TRndStaticRenderable*>(m_pParent);
	TRndMeshStatic* pParentMesh = static_cast<TRndMeshStatic*>(pParentRenderable);
	if (pParentRenderable && pParentRenderable->m_type == RND_RENDERABLE_MESH && pParentMesh->GetFlags(0x1000))
	{
		SetLightmappedSortFlag();
	}
}



// Reads one geometry from a model file: vertex format, bone group, blend shapes, bounds, vertices and indices.
// Triangle strips become triangle lists if the client settings ask for it. Without a Direct3D device the
// vertices and indices are read but dropped; only the polygon count is kept.
void TRndGeometry::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x11041aa0
{
	unsigned int tag;
	archive << tag;
	if (m_pParent && (m_pParent->m_stateFlags & 0x800))
	{
		m_stateFlags += 0xa00;
	}
	m_pVtxFormat = TRndVtxFormat::LoadFromArchive(archive, true);
	if (archive.version > 0xb001f)
	{
		archive << m_boneGroupID;
		if (m_boneGroupID != -1)
		{
			m_stateFlags += 0x4001000;
			if (m_pParent)
			{
				TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
				pParent->m_stateFlags += 0x4001000;
				if (m_pParent->m_pParent)
				{
					pParent = const_cast<TRndStaticRenderable*>(pParent->m_pParent);
					pParent->m_stateFlags += 0x4001000;
				}
			}
		}
	}
	else
	{
		unsigned int numBones;
		archive << numBones;
		if (numBones)
		{
			for (int i = 0; i < numBones; i++)
			{
				unsigned int dummy;
				archive << dummy;
			}
			const char* nameOfModel = 0;
			if (m_pTransformParent && m_pTransformParent->m_type == RND_RENDERABLE_MODEL)
			{
				const TRndModel* pModel = static_cast<const TRndModel*>(m_pTransformParent);
				nameOfModel = pModel->GetNameID().ToCharPtr();
			}
			if (!nameOfModel)
				Warning((TWarningCategory)9, "***>>>This MDL is too old and needs to be re-exported (unknown model name - talk to panos");
			else
				Warning((TWarningCategory)9, TString("***>>>This MDL (%s) is too old and needs to be re-exported. Talk to an art lead and panos", nameOfModel));
		}
	}
	if (archive.version > 0xb0000)
		LoadBlendShapeData(archive);
	if (archive.version > 0xb0016)
	{
		archive << m_boundData.m_boundSphere.m_center.x;
		archive << m_boundData.m_boundSphere.m_center.y;
		archive << m_boundData.m_boundSphere.m_center.z;
		archive << m_boundData.m_boundSphere.m_radius;
		archive << m_boundData.m_boundBox.m_vMin.x;
		archive << m_boundData.m_boundBox.m_vMin.y;
		archive << m_boundData.m_boundBox.m_vMin.z;
		archive << m_boundData.m_boundBox.m_vMax.x;
		archive << m_boundData.m_boundBox.m_vMax.y;
		archive << m_boundData.m_boundBox.m_vMax.z;
		archive << m_boundData.m_numMiniBBoxes;
		m_boundData.m_pMiniBBoxes = array_pool_new<TTRndMiniBBox>(m_boundData.m_numMiniBBoxes);
		for (unsigned int i = 0; i < m_boundData.m_numMiniBBoxes; i++)
		{
			archive << m_boundData.m_pMiniBBoxes[i].m_firstPrimitiveID;
			archive << m_boundData.m_pMiniBBoxes[i].m_numPrimitives;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMin.x;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMin.y;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMin.z;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMax.x;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMax.y;
			archive << m_boundData.m_pMiniBBoxes[i].m_vMax.z;
		}
	}
	archive << m_numVtx;
	unsigned short numVtxStreams;
	archive << numVtxStreams;
	m_numVtxStreams = numVtxStreams;
	m_pVtxStreams = array_pool_new<TRndVtxStream>(m_numVtxStreams);
	TRndHeap::PushCategory("RndGeometry");
	for (unsigned short i = 0; i < m_numVtxStreams; i++)
	{
		archive << m_pVtxStreams[i].m_vtxSize;
		unsigned int streamSize = m_numVtx * m_pVtxStreams[i].m_vtxSize;
		void* vtxBufferData;
		if (gpD3DDevice)
		{
			unsigned int allocStreamSize = streamSize;
			m_pVtxStreams[i].m_pVertexBuffer = TRndResourceManager::CreateVertexBuffer(streamSize, 0, D3DPOOL_MANAGED, false);




































































			ASSERTMSG(m_pVtxStreams[i].m_pVertexBuffer, TString("Error creating vertex buffer of stream size %d", streamSize));
			m_pVtxStreams[i].m_pVertexBuffer->Lock(0, 0, &vtxBufferData, 0);
			if (archive.GetRequiresEndianSwap())
			{
				unsigned char* vt = static_cast<unsigned char*>(vtxBufferData);
				archive.Serialize(vt, streamSize);
				for (unsigned int j = 0; j < m_numVtx; j++)
				{
					if (m_pVtxFormat->SwapVertexStreamEndian(vt) != m_pVtxStreams[i].m_vtxSize)




















						ASSERTMSG(0, "Vertex Format doesn't match!\n");
					vt += m_pVtxStreams[i].m_vtxSize;
				}
			}
			else
			{
				archive.Serialize(vtxBufferData, streamSize);
			}
			if ((m_stateFlags & 0xc00) && i == 0)
			{
				m_pVtxStreams[i].m_originalVtxDataLength = streamSize;
				m_pVtxStreams[i].m_pOriginalVtxData = array_pool_new<unsigned char>(allocStreamSize);
				MemCpy(m_pVtxStreams[i].m_pOriginalVtxData, vtxBufferData, streamSize);
				if (m_blendShapeData.m_numBlendShapes)
				{
					m_blendShapeData.m_positionOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_POSITION, 0, 0);
					m_blendShapeData.m_normalAndAOOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_NORMAL, 0, 0);
					m_blendShapeData.m_binormalOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_BINORMAL, 0, 0);
					m_blendShapeData.m_tangentOffset = m_pVtxFormat->GetByteOffsetForUsage(RND_VTXATTRIBUTEUSAGE_TANGENT, 0, 0);
				}
				m_pVtxStreams[i].m_pOriginalVertexBuffer = m_pVtxStreams[i].m_pVertexBuffer;
			}
			m_pVtxStreams[i].m_pVertexBuffer->Unlock();
		}
		else
		{
			void* pTemp = new unsigned char[streamSize];
			archive.Serialize(pTemp, streamSize);
			delete pTemp;
		}
	}
	unsigned short numIndexBuffers;
	archive << numIndexBuffers;
	unsigned int numIndices;
	archive << numIndices;
	m_numIndices = numIndices;
	unsigned int primitiveTypeUlong;
	archive << primitiveTypeUlong;
	TRndPrimitiveTypeCrossPlatform ptcp = static_cast<TRndPrimitiveTypeCrossPlatform>(primitiveTypeUlong);
	switch (ptcp)
	{
	case RND_PTCP_TRIANGLELIST:
		m_primitiveType = D3DPT_TRIANGLELIST;
		m_numPrimitives = numIndices / 3;
		break;
	case RND_PTCP_TRIANGLESTRIP:
		m_primitiveType = D3DPT_TRIANGLESTRIP;
		m_numPrimitives = numIndices - 2;
		break;
	default:

































		ASSERTMSG(NULL, TString("Unsupported primitive type!"));
		break;
	}
	void* indexBufferData;
	if (gpD3DDevice)
	{
		if (TRndDeviceManager::s_clientParams.m_convertTriStripsIntoTriLists && m_primitiveType == D3DPT_TRIANGLESTRIP)
		{
			if (numIndices)
			{
				unsigned int* pIndexBufferData = new unsigned int[numIndices];
				if (archive.GetRequiresEndianSwap())
				{
					unsigned int* pIndex = pIndexBufferData;
					archive.Serialize(pIndex, numIndices * sizeof(unsigned int));
					for (int j = 0; j < numIndices; j++)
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
				else
				{
					archive.Serialize(pIndexBufferData, numIndices * sizeof(unsigned int));
				}
				unsigned int numRealTriangles = 0;
				for (unsigned int j = 0; j < numIndices - 2; j++)
				{
					if (pIndexBufferData[j] != pIndexBufferData[j + 1] && pIndexBufferData[j] != pIndexBufferData[j + 2] && pIndexBufferData[j + 1] != pIndexBufferData[j + 2])
						numRealTriangles++;
				}
				m_pIndexBuffer = TRndResourceManager::CreateIndexBuffer(numRealTriangles * 3 * sizeof(unsigned int), 0, D3DFMT_INDEX32, D3DPOOL_MANAGED, false);
				m_pIndexBuffer->Lock(0, 0, &indexBufferData, 0);
				m_primitiveType = D3DPT_TRIANGLELIST;
				m_numPrimitives = numRealTriangles;
				m_numIndices = numRealTriangles * 3;
				unsigned int currentIndex = 0;
				bool even = true;
				for (unsigned int j = 0; j < numIndices - 2; j++)
				{
					if (pIndexBufferData[j] != pIndexBufferData[j + 1] && pIndexBufferData[j] != pIndexBufferData[j + 2] && pIndexBufferData[j + 1] != pIndexBufferData[j + 2])
					{
						if (even)
						{
							static_cast<unsigned int*>(indexBufferData)[currentIndex] = pIndexBufferData[j];
							static_cast<unsigned int*>(indexBufferData)[currentIndex + 1] = pIndexBufferData[j + 1];
							static_cast<unsigned int*>(indexBufferData)[currentIndex + 2] = pIndexBufferData[j + 2];
						}
						else
						{
							static_cast<unsigned int*>(indexBufferData)[currentIndex] = pIndexBufferData[j];
							static_cast<unsigned int*>(indexBufferData)[currentIndex + 1] = pIndexBufferData[j + 2];
							static_cast<unsigned int*>(indexBufferData)[currentIndex + 2] = pIndexBufferData[j + 1];
						}
						currentIndex += 3;
						m_profileNumPolys++;
					}
					even = !even;
				}
				delete[] pIndexBufferData;
				m_pIndexBuffer->Unlock();
			}
		}
		else
		{
			if (numIndices)
			{
				m_pIndexBuffer = TRndResourceManager::CreateIndexBuffer(numIndices * sizeof(unsigned int), 0, D3DFMT_INDEX32, D3DPOOL_MANAGED, false);
				m_pIndexBuffer->Lock(0, 0, &indexBufferData, 0);
				if (archive.GetRequiresEndianSwap())
				{
					unsigned int* pIndex = static_cast<unsigned int*>(indexBufferData);
					archive.Serialize(pIndex, numIndices * sizeof(unsigned int));
					for (int j = 0; j < numIndices; j++)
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
				else
				{
					archive.Serialize(indexBufferData, numIndices * sizeof(unsigned int));
				}
				if (m_primitiveType == D3DPT_TRIANGLELIST)
				{
					m_profileNumPolys = numIndices / 3;
				}
				else
				{
					unsigned int* indices = static_cast<unsigned int*>(indexBufferData);
					for (unsigned int j = 0; j < numIndices - 2; j++)
					{
						if (indices[j] != indices[j + 1] && indices[j] != indices[j + 2] && indices[j + 1] != indices[j + 2])
							m_profileNumPolys++;
					}
				}
				m_pIndexBuffer->Unlock();
			}
		}
	}
	else
	{
		if (numIndices)
		{
			void* pTemp = new unsigned char[numIndices * sizeof(unsigned int)];
			archive.Serialize(pTemp, numIndices * sizeof(unsigned int));
			unsigned int* pIndexBufferData = static_cast<unsigned int*>(pTemp);
			unsigned int numRealTriangles = 0;
			if (m_primitiveType == D3DPT_TRIANGLESTRIP)
			{
				for (unsigned int j = 0; j < numIndices - 2; j++)
				{
					if (pIndexBufferData[j] != pIndexBufferData[j + 1] && pIndexBufferData[j] != pIndexBufferData[j + 2] && pIndexBufferData[j + 1] != pIndexBufferData[j + 2])
						m_profileNumPolys++;
				}
			}
			else if (m_primitiveType == D3DPT_TRIANGLELIST)
			{
				m_profileNumPolys = numIndices / 3;
			}
			else
			{
				m_profileNumPolys = 0;
			}
			delete pTemp;
		}
	}
	TRndHeap::PopCategory();
	if (m_pParent)
	{
		if (m_pParent->m_stateFlags & 0x2000)
			m_stateFlags += 0x2000;
		else
			m_stateFlags -= 0x2000;
	}
	TRndRenderable* pParentRenderable = const_cast<TRndStaticRenderable*>(m_pParent);
	TRndMeshStatic* pParentMesh = static_cast<TRndMeshStatic*>(static_cast<TRndStaticRenderable*>(pParentRenderable));
	if (pParentRenderable && pParentRenderable->m_type == RND_RENDERABLE_MESH && (pParentMesh->m_flags & 0x1000))
	{
		SetLightmappedSortFlag();
	}
	if (m_pParent)
	{
		TRndRenderable* pParent = const_cast<TRndStaticRenderable*>(m_pParent);
		if (m_pParent->m_pParent)
		{
			pParent = const_cast<TRndStaticRenderable*>(pParent->m_pParent);
		}
	}
	LoadHackForVertexBufferSkinning();
}

































































































// Does nothing on PC.
void TRndGeometry::LoadHackForVertexBufferSkinning() // FUNCTION: SHH 0x11042fc0
{








































}

// Returns whether the blend shapes must be applied this frame, which is when any of them has a visible weight.
// Also true once after all weights have dropped to zero, so that the vertices return to their original shape.
bool TRndGeometry::BlendShapesActive() // FUNCTION: SHH 0x11042fd0
{
	if (m_blendShapeData.m_numBlendShapes)
	{
		float lodBlendAmount = 0.0f;
		unsigned int streamSize = m_pVtxStreams[0].m_originalVtxDataLength;
		if (m_pTransformParent->m_pTransformParent->IsDisabledBlendShapeFade())
		{
			lodBlendAmount = 1.0f;
		}
		else
		{
			lodBlendAmount = m_pParent->m_lodBlendAmount;
		}
		bool nonZeroWeights = false;
		float* modelWeights = m_pTransformParent->m_pTransformParent->m_pBlendShapeData->GetBlendShapeWeights();
		if (lodBlendAmount > 0.0001f)
		{
			for (unsigned int i = 0; i < m_blendShapeData.m_numBlendShapes; ++i)
			{
				if (modelWeights[m_blendShapeData.m_pBlendShapes[i].m_modelBlendShapeID] > 0.0001f)
				{
					nonZeroWeights = true;
					break;
				}
			}
		}
		bool oldNonZeroWeights = (m_flags & 2) != 0 ? true : false;
		if (nonZeroWeights)
		{
			m_flags |= 2;
		}
		else
		{
			m_flags &= ~2;
		}
		nonZeroWeights |= oldNonZeroWeights;
		if (nonZeroWeights)
		{
			return true;
		}
	}
	return false;
}







// Sets the world matrix for drawing: the parent's transform, or none if the vertices are already in world space
// or there is no parent.
void TRndGeometry::PrepareRender() // FUNCTION: SHH 0x11043110
{
	const TRndDynamicRenderable* pParent = GetTransformParent();
	const bool bGeometryInWorldSpace = IsGeometryInWorldSpace();
	if (pParent && !bGeometryInWorldSpace)
	{
		pParent->SetUpMatrix();
	}
	else
	{
		TRndCameraState::SetWorldMtx(0);
	}
}














#define STAT_INC_GEOM(name, val) { static TStatisticsManager::TStatisticsNode* __s_pStatNode = 0; static TIDString __s_statName(name); __s_pStatNode = TStatisticsManager::Increment(__s_pStatNode, __s_statName, ESTATCATEGORY_RENDER_GEOMETRY, (val)); }
void TRndGeometry::Render() // FUNCTION: SHH 0x110431a0
{
	if (!m_numVtx || !m_numVtxStreams)
		return;
	TRndMode renderMode = TRndDriver::GetRenderMode();
	if (renderMode == RND_MODE_NORMAL)
	{
		STAT_INC_GEOM("Normal Rendering - Geometries Total", 1);
		if (m_boneGroupID != -1)
			STAT_INC_GEOM("Normal Rendering - Geometries Skinned", 1)
		else if (!IsStatic())
			STAT_INC_GEOM("Normal Rendering - Geometries Dynamic", 1)
		else
			STAT_INC_GEOM("Normal Rendering - Geometries Static", 1)
	}
	else if (renderMode == RND_MODE_SHADOWMAP || renderMode == RND_MODE_SHADOWMAP_DYNAMIC)
	{
		STAT_INC_GEOM("Shadowmap Rendering - Geometries Total", 1);
		if (m_boneGroupID != -1)
			STAT_INC_GEOM("Shadowmap Rendering - Geometries Skinned", 1)
		else if (!IsStatic())
			STAT_INC_GEOM("Shadowmap Rendering - Geometries Dynamic", 1)
		else
			STAT_INC_GEOM("Shadowmap Rendering - Geometries Static", 1)
	}
	else if (renderMode == RND_MODE_ZPREPASS)
	{
		STAT_INC_GEOM("ZPrepass Rendering - Geometries Total", 1);
		if (m_boneGroupID != -1)
			STAT_INC_GEOM("ZPrepass Rendering - Geometries Skinned", 1)
		else if (!IsStatic())
			STAT_INC_GEOM("ZPrepass Rendering - Geometries Dynamic", 1)
		else
			STAT_INC_GEOM("ZPrepass Rendering - Geometries Static", 1)
	}
	for (unsigned int streamID = 0; streamID < m_numVtxStreams; streamID++)
	{
		TRndDriver::SetStreamSource(static_cast<unsigned char>(streamID), m_pVtxStreams[streamID].m_pVertexBuffer, m_pVtxStreams[streamID].m_vertexBufferOffset, static_cast<unsigned short>(m_pVtxStreams[streamID].m_vtxSize));
	}































	ASSERTMSG(m_pVtxFormat, TString("Vertex format not set for this geometry!"));
	TRndDriver::SetVertexDeclaration(reinterpret_cast<IDirect3DVertexDeclaration9*>(m_pVtxFormat->GetPlatformSpecificHandle()));
	if (m_pIndexBuffer)
	{
		if (m_useIndex16)
			TRndDriver::SetIndices(m_pIndexBuffer);
		else
			TRndDriver::SetIndices(m_pIndexBuffer);
		if (m_renderRangeStart == -1)
			m_renderRangeStart = 0;
		if (m_renderRangeCount == -1)
			m_renderRangeCount = m_numPrimitives;
		TRndDriver::DrawIndexedPrimitive(m_primitiveType, 0, 0, unk90, m_renderRangeStart, m_renderRangeCount);
	}
	else
	{
		if (m_renderRangeStart == -1)
			m_renderRangeStart = 0;
		if (m_renderRangeCount == -1)
			m_renderRangeCount = m_numVtx / 3;
		TRndDriver::DrawPrimitive(D3DPT_TRIANGLELIST, m_renderRangeStart, m_renderRangeCount);
	}
	if (renderMode == RND_MODE_NORMAL)
	{
		STAT_INC_GEOM("Normal Rendering - Total Num Primitives", m_profileNumPolys);
		STAT_INC_GEOM("Normal Rendering - Total Num Vertices", m_numVtx);
	}
	else if (renderMode == RND_MODE_SHADOWMAP || renderMode == RND_MODE_SHADOWMAP_DYNAMIC)
	{
		STAT_INC_GEOM("Shadowmap Rendering - Total Num Primitives", m_profileNumPolys);
		STAT_INC_GEOM("Shadowmap Rendering - Total Num Vertices", m_numVtx);
	}
	else if (renderMode == RND_MODE_ZPREPASS)
	{
		STAT_INC_GEOM("ZPrepass Rendering - Total Num Primitives", m_profileNumPolys);
		STAT_INC_GEOM("ZPrepass Rendering - Total Num Vertices", m_numVtx);
	}
}









// Starts without a template; SetTemplate() must be called before it is rendered.
TRndGeometryRef::TRndGeometryRef() // FUNCTION: SHH 0x11043d20
{
	m_type = RND_RENDERABLE_GEOMETRY;

	m_pTemplate = 0;
}


// Sets the world matrix of this reference, not of its template, so each reference is drawn in its own place.
void TRndGeometryRef::PrepareRender() // FUNCTION: SHH 0x11043d60
{
	const TRndDynamicRenderable* pParent = GetTransformParent();
	const bool bGeometryInWorldSpace = IsGeometryInWorldSpace();
	if (pParent && !bGeometryInWorldSpace)
	{
		pParent->SetUpMatrix();
	}
	else
	{
		TRndCameraState::SetWorldMtx(0);
	}
}

// Draws the template geometry with the world matrix that PrepareRender() has set.
void TRndGeometryRef::Render() // FUNCTION: SHH 0x11043df0
{
	m_pTemplate->Render();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11044a80 ??_GTRndGeometry@@UAEPAXI@Z
// FUNCTION: SHH 0x11044ac0 ??_ETRndVtxStream@@QAEPAXI@Z
// FUNCTION: SHH 0x11044b50 ??_GTRndGeometryRef@@UAEPAXI@Z
// FUNCTION: SHH 0x11044ba0 ??$array_pool_new@UTRndBlendShape@@@@YAPAUTRndBlendShape@@I@Z
// FUNCTION: SHH 0x11044c00 ??$array_pool_new@UTRndBlendVector@@@@YAPAUTRndBlendVector@@I@Z
// FUNCTION: SHH 0x11044cc0 ??$array_pool_new@UTTRndMiniBBox@@@@YAPAUTTRndMiniBBox@@I@Z
// FUNCTION: SHH 0x11044d80 ??$array_pool_new@UTRndVtxStream@@@@YAPAUTRndVtxStream@@I@Z
