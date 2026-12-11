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



inline void TRndImm::SetMaterial(TResource<TRndMaterial> pMaterial) // FUNCTION: SHH 0x102e2340
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom==NULL);
	ASSERT(pMaterial.IsPtrValid());

	tmpData.m_pIMMGeomMaterial = pMaterial;
	tmpData.m_pIMMTexture = NULL;
	tmpData.m_IMMMaterialType = IMMMATERIAL_INVALID;
}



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


struct TRndImmPByte
{
	union
	{
		unsigned char m_data[4];
		unsigned int m_dataUlong;
	};

	TRndImmPByte(const TVector& nrm) // FUNCTION: SHH 0x1110bad0
	{
		m_dataUlong = (static_cast<unsigned char>(nrm.z * 127.5 + 127.5) << 16) | 0xff000000
			| (static_cast<unsigned char>(nrm.y * 127.5 + 127.5) << 8)
			| static_cast<unsigned char>(nrm.x * 127.5 + 127.5);
	}

	TRndImmPByte(const TVector4& nrm) // FUNCTION: SHH 0x101b1280
	{
		m_dataUlong = (static_cast<unsigned char>(nrm.w * 255.0) << 24)
			| (static_cast<unsigned char>(nrm.z * 127.5 + 127.5) << 16)
			| (static_cast<unsigned char>(nrm.y * 127.5 + 127.5) << 8)
			| static_cast<unsigned char>(nrm.x * 127.5 + 127.5);
	}
};










inline void TRndImm::SetWorldMtx(const TMatrix4* pMatrix) // FUNCTION: SHH 0x10288720
{
	TRndImmHelperData& tmpData = s_helperData[0]; // the PC build has one buffer set
	ASSERT(tmpData.m_pIMMGeom);

	tmpData.m_pIMMGeom->SetWorldMtx(pMatrix);
}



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



inline void TRndImmStream::SetElementCount(const unsigned short num)
{
	ASSERTMSG(m_numVertsAllocated==0, "This stream has already been created!!!");
	m_numVertsAllocated = num;
}
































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


inline void TRndImmStreamAPI::BreakStrip()
{

	ASSERT(m_bIsMultiStrip);

	m_breakStrip = 2;

}


inline void TRndImmStreamAPI::NextAndBreakStrip()
{

	ASSERT(m_pBuffer);

	Next();
	BreakStrip();

}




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


inline void TRndImmStreamAPI::SetPosition(const TVector& pos)
{
	SetPosition(pos.x, pos.y, pos.z);
}


inline void TRndImmStreamAPI::SetUV(float u, float v) // FUNCTION: SHH 0x1019a0d0
{
	const TRndImmVtxElementData& element = m_format.m_element[RND_VTXATTRIBUTEUSAGE_TEXCOORD][0];


	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);

	float* pUV = reinterpret_cast<float*>(m_pBuffer + element.m_offset);

	pUV[0] = u;
	pUV[1] = v;

}


inline void TRndImmStreamAPI::SetUV(const TVector2& uv)
{
	SetUV(uv.x, uv.y);
}
























inline void TRndImmStreamAPI::SetData(void* pData)
{
	ASSERT(m_pBuffer);
	MemCpy(m_pBuffer, pData, m_format.m_stride);
}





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






















inline void TRndImmStreamAPI::SetAttribute(TRndVtxAttributeUsage usage, const TRndImmPByte& attribute, unsigned int ordinal) // FUNCTION: SHH 0x101b1590
{
	const TRndImmVtxElementData& element = m_format.m_element[usage][ordinal];

	ASSERT(m_pBuffer);
	ASSERT(element.m_offset != IMM_INVALID_OFFSET);
	ASSERT(element.m_size == sizeof(attribute));

	unsigned int* pDest = reinterpret_cast<unsigned int*>(m_pBuffer + element.m_offset);

	*pDest = attribute.m_dataUlong;

}



inline void TRndImmStreamAPI::SetPointSprite(const TVectorP& pos, const TColor& color, float size)
{
	ASSERT(m_pBuffer);
	SetPosition(pos.x, pos.y, pos.z);
	SetColor(color);
	SetUV(size, 0.0f);
}
#endif
