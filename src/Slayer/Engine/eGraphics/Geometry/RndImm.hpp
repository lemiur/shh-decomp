#ifndef RNDIMM_HPP
#define RNDIMM_HPP
#include "RndVtxFormat.h"
// The inline material setters, the TRndImm begin/end pair and the vertex writers of TRndImmStreamAPI. The bodies
// sit on the lines of the original header (rndimm.hpp in the X360 PDB), which the asserts record.
inline bool TRndImmGeometry::SetMaterial(TRndTexture* pTexture, const unsigned int materialType, TRndFinalBlendType blendMode, TRndAlphaTestType alphaTestType, float alphaTestThreshold)
{
	TRndImmMaterial* pImmMaterial = CreateMaterial(pTexture, materialType, blendMode, alphaTestType, alphaTestThreshold);

	if (pImmMaterial)
	{
		SetMaterial(TResource<TRndMaterial>::Null, pImmMaterial);
		return true;
	}

	return false;
}














// Opens a one-frame batch with the material chosen by SetMaterial() and returns the stream to write up to
// maxVertices vertices to. Returns NULL if no batch, material or buffer space is available, and then End() must
// not be called.
inline TRndImmStreamAPI* TRndImm::Begin(const int renderPipeID, const unsigned int primType, const int maxVertices, const eRndCoordSystem coordSystem, const unsigned int vtxComponents) // FUNCTION: SHH 0x10199a40
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom==NULL);




	tmpData.m_IMMRenderPipe = renderPipeID;
	tmpData.m_pIMMGeom = CreateBatch(primType, maxVertices, 0, vtxComponents, coordSystem);



	bool bRet;
	if (tmpData.m_pIMMGeom)
	{
		if (tmpData.m_pIMMGeomMaterial.IsPtrValid())
			bRet = tmpData.m_pIMMGeom->SetMaterial(tmpData.m_pIMMGeomMaterial);
		else
			bRet = tmpData.m_pIMMGeom->SetMaterial(tmpData.m_pIMMTexture, tmpData.m_IMMMaterialType, tmpData.m_FinalBlendType, tmpData.m_alphaTestType, tmpData.m_alphaTestThreshold);
		if (bRet)
		{
			tmpData.m_pIMMStream = &tmpData.m_pIMMGeom->GetStream(IMMSTREAM_VERTEX);
			if (tmpData.m_pIMMStream->Lock(0, -1))
				return tmpData.m_pIMMStream;
		}
	}
	// The batch could not be set up: forget it so that the next Begin starts clean.
	tmpData.m_pIMMGeom = NULL;
	tmpData.m_pIMMStream = NULL;
	return NULL;
}












// Chooses the texture, render state bits, blending and alpha test for the next batch. Call it before Begin();
// the choice stays in effect for later batches too.
inline void TRndImm::SetMaterial(TRndTexture* pTexture, const unsigned int materialType, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold) // FUNCTION: SHH 0x107d5fa0
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom==NULL);
	ASSERT(materialType != IMMMATERIAL_INVALID);

	tmpData.m_pIMMTexture = pTexture;
	tmpData.m_IMMMaterialType = materialType;
	tmpData.m_pIMMGeomMaterial = NULL;
	tmpData.m_FinalBlendType = blendType;
	tmpData.m_alphaTestType = alphaTestType;
	tmpData.m_alphaTestThreshold = alphaTestThreshold;
}


// Same as the version with a plain texture pointer, for a texture resource. Call it before Begin().
inline void TRndImm::SetMaterial(TResource<TRndTexture> pTexture, const unsigned int materialType, TRndFinalBlendType blendType, TRndAlphaTestType alphaTestType, float alphaTestThreshold) // FUNCTION: SHH 0x10199c60
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom==NULL);
	ASSERT(materialType != IMMMATERIAL_INVALID);

	tmpData.m_pIMMTexture = pTexture.GetPtr();
	tmpData.m_IMMMaterialType = materialType;
	tmpData.m_pIMMGeomMaterial = NULL;
	tmpData.m_FinalBlendType = blendType;
	tmpData.m_alphaTestType = alphaTestType;
	tmpData.m_alphaTestThreshold = alphaTestThreshold;
}

// Chooses a complete material for the next batch, instead of a texture with render states. Call it before
// Begin().
inline void TRndImm::SetMaterial(TResource<TRndMaterial> pMaterial) // FUNCTION: SHH 0x102e2340
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom==NULL);
	ASSERT(pMaterial.IsPtrValid());

	tmpData.m_pIMMGeomMaterial = pMaterial;
	tmpData.m_pIMMTexture = NULL;
	tmpData.m_IMMMaterialType = IMMMATERIAL_INVALID;
}


// Closes the batch and queues it in the render list that was given to Begin().
inline void TRndImm::End() // FUNCTION: SHH 0x10199d80
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);
	ASSERT(tmpData.m_pIMMStream);

	tmpData.m_pIMMStream->Unlock();

	tmpData.m_pIMMGeom->AddToRenderList(tmpData.m_IMMRenderPipe, -1);

	tmpData.m_pIMMGeom = NULL;
	tmpData.m_pIMMStream = NULL;
}


// Closes the batch and draws it immediately instead of queueing it. For code that already runs inside the
// rendering of a frame.
inline void TRndImm::EndAndRenderNow() // FUNCTION: SHH 0x1107cf10
{
	TRndImmHelperData& tmpData = s_helperData[0];
	ASSERT(tmpData.m_pIMMGeom);
	ASSERT(tmpData.m_pIMMStream);

	tmpData.m_pIMMStream->Unlock();
	tmpData.m_pIMMGeom->PrepareRender();
	tmpData.m_pIMMGeom->GetMaterial()->Enable();
	tmpData.m_pIMMGeom->GetMaterial()->Render(tmpData.m_pIMMGeom);

	tmpData.m_pIMMGeom = NULL;
	tmpData.m_pIMMStream = NULL;
}

// A normal or similar vector packed into four bytes for a vertex.
struct TRndImmPByte
{
	union
	{
		unsigned char m_data[4];
		unsigned int m_dataUlong;
	};
	// Packs a vector with components from -1 to 1 into bytes 0 to 255. The fourth byte is set to 255.
	TRndImmPByte(const TVector& nrm) // FUNCTION: SHH 0x1110bad0
	{
		m_dataUlong = (static_cast<unsigned char>(nrm.z * 127.5 + 127.5) << 16) | 0xff000000
			| (static_cast<unsigned char>(nrm.y * 127.5 + 127.5) << 8)
			| static_cast<unsigned char>(nrm.x * 127.5 + 127.5);
	}
	// Packs x, y and z from -1..1 and w from 0..1 into bytes 0 to 255.
	TRndImmPByte(const TVector4& nrm) // FUNCTION: SHH 0x101b1280
	{
		m_dataUlong = (static_cast<unsigned char>(nrm.w * 255.0) << 24)
			| (static_cast<unsigned char>(nrm.z * 127.5 + 127.5) << 16)
			| (static_cast<unsigned char>(nrm.y * 127.5 + 127.5) << 8)
			| static_cast<unsigned char>(nrm.x * 127.5 + 127.5);
	}
};









// Sets the transform of the open batch; 0 removes it. Has no effect on batches in screen coordinates.
inline void TRndImm::SetWorldMtx(const TMatrix4* pMatrix) // FUNCTION: SHH 0x10288720
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);

	tmpData.m_pIMMGeom->SetWorldMtx(pMatrix);
}


// Turns wireframe drawing on or off for the open batch, for debugging.
inline void TRndImm::SetDebugVisualHintWireFrame(bool w)
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);
	tmpData.m_pIMMGeom->VisualHint_SetDebugWireFrame(w);
}























#include "../VisualHints/RndVisualHint_Texture.h"
inline void TRndImm::SetTextureOverride(TResource<TRndTexture>& pTexture)
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);

	tmpData.m_pIMMGeom->VisualHint_Texture(pTexture, TResource<TRndMaterial>::Null, 0, false);
}


// Sets the number of vertices of the stream. Allowed only once, before its buffer is created.
inline void TRndImmStream::SetElementCount(const unsigned short num)
{
	ASSERTMSG(m_numVertsAllocated==0, "This stream has already been created!!!");
	m_numVertsAllocated = num;
}






























// Finishes the current vertex and moves on to the next one, writing its index if the batch is indexed. After
// BreakStrip() it first repeats an index, so that the strips are joined by invisible triangles.
inline void TRndImmStreamAPI::Next() // FUNCTION: SHH 0x10199e50
{

	ASSERT(m_pBuffer);
	ASSERT(m_index < m_maxVertexEditable);

	// A pending strip break repeats the previous index, joining the strips with degenerate triangles.
	if (m_breakStrip)
	{

		ASSERT(m_index > 0);

		*m_pIndex = m_index - 1;
		m_pIndex += m_indexIncrement;

		m_breakStrip--;
	}


	m_pBuffer += m_format.m_stride;
	*m_pIndex = m_index;
	m_index++;
	m_pIndex += m_indexIncrement;

}

// Starts a new triangle strip in the same batch; the next two Next() calls write the joining indices.
inline void TRndImmStreamAPI::BreakStrip()
{

	ASSERT(m_bIsMultiStrip);

	m_breakStrip = 2;

}

// Finishes the last vertex of a strip and starts a new strip in the same batch.
inline void TRndImmStreamAPI::NextAndBreakStrip()
{

	ASSERT(m_pBuffer);

	Next();
	BreakStrip();

}



// Sets the position of the current vertex.
inline void TRndImmStreamAPI::SetPosition(float x, float y, float z) // FUNCTION: SHH 0x10199fe0
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_POSITION][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	float* pPosition = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pPosition[0] = x;
	pPosition[1] = y;
	pPosition[2] = z;

}

// Sets the position of the current vertex.
inline void TRndImmStreamAPI::SetPosition(const TVector& pos)
{
	SetPosition(pos.x, pos.y, pos.z);
}

// Sets the first pair of texture coordinates of the current vertex.
inline void TRndImmStreamAPI::SetUV(float u, float v) // FUNCTION: SHH 0x1019a0d0
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_TEXCOORD][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	float* pUV = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pUV[0] = u;
	pUV[1] = v;

}

// Sets the first pair of texture coordinates of the current vertex.
inline void TRndImmStreamAPI::SetUV(const TVector2& uv)
{
	SetUV(uv.x, uv.y);
}























// Copies a complete vertex, already in the layout of this stream, into the current vertex.
inline void TRndImmStreamAPI::SetData(void* pData)
{
	ASSERT(m_pBuffer);
	MemCpy(m_pBuffer, pData, m_format.m_stride);
}



// Writes any attribute that consists of two floats, such as texture coordinates. ordinal selects one if the
// vertex has several of the same kind.
inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TVector2& attribute, unsigned int ordinal) // FUNCTION: SHH 0x101b1340
{
	const TRndImmVtxElementData& element = m_format.m_element[usage][ordinal];

	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);
	ASSERT(element.m_size == sizeof(attribute));

	float* pDest = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pDest[0] = attribute.x;
	pDest[1] = attribute.y;

}

typedef float Float; // the engine's basic type names (Float, Float32, Uint32, ...) are not reconstructed yet
// Writes any attribute of three floats. ordinal selects one if the vertex has several of the same kind.
inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TVector& attribute, unsigned int ordinal) // FUNCTION: SHH 0x101b1460
{
	const TRndImmVtxElementData& element = m_format.m_element[usage][ordinal];

	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);
	ASSERT(element.m_size == (sizeof(Float)*3));

	float* pDest = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pDest[0] = attribute.x;
	pDest[1] = attribute.y;
	pDest[2] = attribute.z;

}





















// Writes any attribute that is stored in four bytes, such as a packed normal.
inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TRndImmPByte& attribute, unsigned int ordinal) // FUNCTION: SHH 0x101b1590
{
	const TRndImmVtxElementData& element = m_format.m_element[usage][ordinal];

	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);
	ASSERT(element.m_size == sizeof(attribute));

	unsigned int* pDest = reinterpret_cast<unsigned int*>(m_pBuffer + element.m_offset);

	*pDest = attribute.m_dataUlong;

}


// Writes a particle that is drawn as a point: position, color, and its size in the first texture coordinate.
inline void TRndImmStreamAPI::SetPointSprite(const TVectorP& pos, const TColor& color, float size)
{
	ASSERT(m_pBuffer);
	SetPosition(pos.x, pos.y, pos.z);
	SetColor(color);
	SetUV(size, 0.0f);
}
#endif
