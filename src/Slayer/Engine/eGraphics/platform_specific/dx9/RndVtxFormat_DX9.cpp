#include "RenderAPI.h"
#include "../../Geometry/RndVtxFormat.h"
#include "RndDriver_DX9.hpp"
#include "../../../../Standard/StdMem_Track.h"
#include "../../../../Standard/StdEndian.h"
static BYTE gpUsageTranslationLookupTable[RND_VTXATTRIBUTEUSAGE_NUMTYPES] =
{
	0, 0, D3DDECLUSAGE_POSITION, D3DDECLUSAGE_COLOR, D3DDECLUSAGE_TEXCOORD,
	D3DDECLUSAGE_BLENDINDICES, D3DDECLUSAGE_BLENDWEIGHT, D3DDECLUSAGE_NORMAL,
	D3DDECLUSAGE_BINORMAL, D3DDECLUSAGE_TANGENT, D3DDECLUSAGE_COLOR,
	D3DDECLUSAGE_NORMAL, 0
};

static D3DDECLTYPE gpTypeTranslationLookupTable[RND_VTXATTRIBUTESIZE_NUMTYPES] =
{
	D3DDECLTYPE_UNUSED, D3DDECLTYPE_FLOAT16_2, D3DDECLTYPE_UNUSED, D3DDECLTYPE_FLOAT16_4,
	D3DDECLTYPE_FLOAT1, D3DDECLTYPE_FLOAT2, D3DDECLTYPE_FLOAT3, D3DDECLTYPE_FLOAT4,
	D3DDECLTYPE_UNUSED, D3DDECLTYPE_UNUSED, D3DDECLTYPE_UNUSED, D3DDECLTYPE_UBYTE4,
	D3DDECLTYPE_UNUSED, D3DDECLTYPE_SHORT2, D3DDECLTYPE_UNUSED, D3DDECLTYPE_SHORT4,
	D3DDECLTYPE_D3DCOLOR, D3DDECLTYPE_UBYTE4N, D3DDECLTYPE_SHORT2N, D3DDECLTYPE_SHORT4N
};





























































// Starts without a Direct3D vertex declaration; ConvertToPlatformSpecific creates it.
void TRndVtxFormat::InitPlatformSpecific() // FUNCTION: SHH 0x11167820
{
	m_platformSpecificHandle = 0;
}


// Releases the Direct3D vertex declaration, if there is one, and clears the handle.
void TRndVtxFormat::ShutdownPlatformSpecific() // FUNCTION: SHH 0x11167840
{
	if (m_platformSpecificHandle)
	{
		reinterpret_cast<IDirect3DVertexDeclaration9*>(m_platformSpecificHandle)->Release();
		m_platformSpecificHandle = 0;
	}
}

// Builds the Direct3D vertex declaration from the attribute list. Attributes of the same kind, such as several
// sets of texture coordinates, are numbered in the order they appear.
void TRndVtxFormat::ConvertToPlatformSpecific() // FUNCTION: SHH 0x11167880
{
	unsigned short numD3DVtxElements = 1;
	for (unsigned short i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage != RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
			++numD3DVtxElements;
	}

	D3DVERTEXELEMENT9* pD3DVtxElements = new D3DVERTEXELEMENT9[numD3DVtxElements];
	unsigned short numD3DVtxElementsAdded = 0;
	unsigned short currentStreamIdx = 0;
	unsigned short currentTexCoordChannel = 0;
	unsigned short currentColorChannel = 0;
	unsigned short currentNormalChannel = 0;
	unsigned short currentBinormalChannel = 0;
	unsigned short currentTangentChannel = 0;
	unsigned short currentPositionChannel = 0;
	unsigned short currentOffset;

	for (unsigned short i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER
			|| m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_UNKNOWN)
		{
			if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
			{
				currentStreamIdx = m_pVtxAttributes[i].a.m_streamID;
				currentOffset = 0;
			}
		}
		else
		{
			unsigned long type = gpTypeTranslationLookupTable[m_pVtxAttributes[i].m_size];
			unsigned long usage = gpUsageTranslationLookupTable[m_pVtxAttributes[i].m_usage];
			pD3DVtxElements[numD3DVtxElementsAdded].Stream = currentStreamIdx;
			pD3DVtxElements[numD3DVtxElementsAdded].Offset = currentOffset;
			pD3DVtxElements[numD3DVtxElementsAdded].Type = BYTE(type);
			pD3DVtxElements[numD3DVtxElementsAdded].Method = D3DDECLMETHOD_DEFAULT;
			pD3DVtxElements[numD3DVtxElementsAdded].Usage = BYTE(usage);
			if (usage == D3DDECLUSAGE_TEXCOORD)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentTexCoordChannel);
				++currentTexCoordChannel;
			}
			else if (usage == D3DDECLUSAGE_POSITION)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentPositionChannel);
				++currentPositionChannel;
			}
			else if (usage == D3DDECLUSAGE_COLOR)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentColorChannel);
				++currentColorChannel;
			}
			else if (usage == D3DDECLUSAGE_NORMAL)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentNormalChannel);
				++currentNormalChannel;
			}
			else if (usage == D3DDECLUSAGE_BINORMAL)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentBinormalChannel);
				++currentBinormalChannel;
			}
			else if (usage == D3DDECLUSAGE_TANGENT)
			{
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = BYTE(currentTangentChannel);
				++currentTangentChannel;
			}
			else
				pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = 0;

			++numD3DVtxElementsAdded;
			currentOffset += m_pVtxAttributes[i].GetByteLengthOfVtxAttributeSize();
		}
	}

	pD3DVtxElements[numD3DVtxElementsAdded].Stream = 0xff;
	pD3DVtxElements[numD3DVtxElementsAdded].Offset = 0;
	pD3DVtxElements[numD3DVtxElementsAdded].Type = D3DDECLTYPE_UNUSED;
	pD3DVtxElements[numD3DVtxElementsAdded].Method = D3DDECLMETHOD_DEFAULT;
	pD3DVtxElements[numD3DVtxElementsAdded].Usage = 0;
	pD3DVtxElements[numD3DVtxElementsAdded].UsageIndex = 0;
	if (gpD3DDevice)
		gpD3DDevice->CreateVertexDeclaration(pD3DVtxElements, reinterpret_cast<IDirect3DVertexDeclaration9**>(&m_platformSpecificHandle));
	delete[] pD3DVtxElements;

































































































}


// Releases the Direct3D vertex declaration but keeps the old handle, unlike ShutdownPlatformSpecific.
void TRndVtxFormat::DeletePlatformSpecific() // FUNCTION: SHH 0x11167bc0
{
	if (m_platformSpecificHandle)
		reinterpret_cast<IDirect3DVertexDeclaration9*>(m_platformSpecificHandle)->Release();
}



// Reverses the byte order of a four-byte value in place.
static inline void SwapVertexDwordEndian(unsigned char* p)
{
	unsigned char byte = p[0];
	p[0] = p[3];
	p[3] = byte;
	byte = p[1];
	p[1] = p[2];
	p[2] = byte;
}
// Swaps the byte order of one vertex in place and returns its size; normalised types are left out of both.
unsigned int TRndVtxFormat::SwapVertexStreamEndian(void* streamVx) // FUNCTION: SHH 0x11167bf0
{
	unsigned char* pData = static_cast<unsigned char*>(streamVx);
	for (unsigned short i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER
			|| m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_UNKNOWN)
			continue;

		D3DDECLTYPE type = gpTypeTranslationLookupTable[m_pVtxAttributes[i].m_size];
		unsigned int usage = gpUsageTranslationLookupTable[m_pVtxAttributes[i].m_usage];
		switch (type)
		{
		case D3DDECLTYPE_FLOAT16_2:
		{
			unsigned char* p = pData;
			SwapEndian16(p); p += 2;
			SwapEndian16(p);
			pData += 4;
			break;
		}
		case D3DDECLTYPE_FLOAT16_4:
		{
			unsigned char* p = pData;
			SwapEndian16(p); p += 2;
			SwapEndian16(p); p += 2;
			SwapEndian16(p); p += 2;
			SwapEndian16(p);
			pData += 8;
			break;
		}
		case D3DDECLTYPE_FLOAT1:
		{
			unsigned char* p = pData;
			SwapVertexDwordEndian(p);
			pData += 4;
			break;
		}
		case D3DDECLTYPE_FLOAT2:
		{
			unsigned char* p = pData;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p);
			pData += 8;
			break;
		}
		case D3DDECLTYPE_FLOAT3:
		{
			unsigned char* p = pData;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p);
			pData += 12;
			break;
		}
		case D3DDECLTYPE_FLOAT4:
		{
			unsigned char* p = pData;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p); p += 4;
			SwapVertexDwordEndian(p);
			pData += 16;
			break;
		}
		case D3DDECLTYPE_UBYTE4:
			if (usage == D3DDECLUSAGE_COLOR || usage == D3DDECLUSAGE_NORMAL || usage == D3DDECLUSAGE_TANGENT || usage == D3DDECLUSAGE_BINORMAL)
			{
				unsigned char* p = pData;
				SwapVertexDwordEndian(p);
			}
			pData += 4;
			break;
		case D3DDECLTYPE_SHORT2:
		{
			unsigned char* p = pData;
			SwapEndian16(p); p += 2;
			SwapEndian16(p);
			pData += 4;
			break;
		}
		case D3DDECLTYPE_SHORT4:
		{
			unsigned char* p = pData;
			SwapEndian16(p); p += 2;
			SwapEndian16(p); p += 2;
			SwapEndian16(p); p += 2;
			SwapEndian16(p);
			pData += 8;
			break;
		}
		case D3DDECLTYPE_D3DCOLOR:
		{
			unsigned char* p = pData;
			SwapVertexDwordEndian(p);
			pData += 4;
			break;
		}
		default:
			continue;
		}
	}
	return pData - static_cast<unsigned char*>(streamVx);































































































































}
