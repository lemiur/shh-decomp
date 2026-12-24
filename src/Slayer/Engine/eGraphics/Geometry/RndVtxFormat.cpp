#include "RenderAPI.h"
#include "RndVtxFormat.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
enum { MAX_REGISTERED_FORMATS = 256 };
static TRndVtxFormat* s_vtxFormatDB[MAX_REGISTERED_FORMATS];
static unsigned int s_vtxFormatCnt;
static unsigned short s_currentAttributeID = 0;
static unsigned short s_numVtxAttributes = 0;

enum { MAX_VTX_ATTRIBUTES = 64 };
static TRndVtxAttribute s_pVtxAttributes[MAX_VTX_ATTRIBUTES];









// GLOBAL: SHH 0x119008a4
const char* s_vtxAttribUsageName[RND_VTXATTRIBUTEUSAGE_NUMTYPES] =
{
	"SD", "XX", "PN", "CR", "TD", "SI", "SW", "NL", "BL", "TT", "AF", "AV", "SM"
};

// GLOBAL: SHH 0x119008d8
const char* s_vtxAttribSizeName[] =
{
	"H1", "H2", "H3", "H4", "F1", "F2", "F3", "F4", "B1", "B2",
	"B3", "B4", "S1", "S2", "S3", "S4", "DCB4N", "S2N", "S4N"
};
// GLOBAL: SHH 0x11900924
unsigned short gpVtxAttributeByteSizesLookupTable[RND_VTXATTRIBUTESIZE_NUMTYPES] =
{
	2, 4, 6, 8, 4, 8, 12, 16, 1, 2,
	3, 4, 2, 4, 6, 8, 4, 4, 4, 8
};
static TIDString s_name;






























// Empties the vertex format database and the table that Begin and AddVtxAttribute fill.
void TRndVtxFormat::Init() // FUNCTION: SHH 0x1105bb90
{
	s_vtxFormatCnt = 0;
	s_currentAttributeID = 0;
	s_numVtxAttributes = 0;
}

// Empties the format database, but deletes only about every other format: each destructor also takes its format
// out of the list, and the loop then clears the entry that moved into its place.
void TRndVtxFormat::ShutDown() // FUNCTION: SHH 0x1105bbc0
{
	for (unsigned int i = 0; i < s_vtxFormatCnt; ++i)
	{
		delete s_vtxFormatDB[i];
		s_vtxFormatDB[i] = 0;
	}
	s_vtxFormatCnt = 0;
	s_currentAttributeID = 0;
	s_numVtxAttributes = 0;
}



// Creates an empty format with no attributes, no references and no Direct3D declaration.
TRndVtxFormat::TRndVtxFormat() // FUNCTION: SHH 0x1105bc60
{
	m_refCount = 0;
	m_numVtxAttributes = 0;
	m_pVtxAttributes = 0;
	unk1C = 0;
	InitPlatformSpecific();
}


// Creates a format with room for numAttributes attributes; the caller fills them in.
TRndVtxFormat::TRndVtxFormat(unsigned short numAttributes) // FUNCTION: SHH 0x1105bce0
{
	m_refCount = 0;
	m_numVtxAttributes = numAttributes;
	m_pVtxAttributes = new TRndVtxAttribute[numAttributes];
	unk1C = 0;
	InitPlatformSpecific();
}

// Removes the format from the database, frees its attributes and Direct3D declaration, and releases the format
// made for its first stream only.
TRndVtxFormat::~TRndVtxFormat() // FUNCTION: SHH 0x1105bd90
{
	UnRegister(this);
	ShutdownPlatformSpecific();
	if (m_pVtxAttributes)
	{
		delete[] m_pVtxAttributes;
	}
	Destroy(unk1C);
}



























// FUNCTION: SHH 0x1105beb0 static MakeVtxFormatName
static TIDString MakeVtxFormatName(const TRndVtxAttribute* pAttributes, int numAttributes)
{
	char name[512];
	name[0] = 0;
	while (numAttributes--)
	{
		StrCat(name, s_vtxAttribUsageName[pAttributes->m_usage]);
		if (pAttributes->m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			StrCat(name, s_vtxAttribSizeName[pAttributes->a.m_streamID]);
		}
		else
		{
			StrCat(name, s_vtxAttribSizeName[pAttributes->m_size]);
		}
		++pAttributes;
	}
	return TIDString(name);
}
// Registers a format that came from a memory image; the caller must use the shared format it returns.
TRndVtxFormat* TRndVtxFormat::MemoryImagePostLoad() // FUNCTION: SHH 0x1105be20
{
	s_name = MakeVtxFormatName(m_pVtxAttributes, m_numVtxAttributes);
	return Register(true, m_pVtxAttributes, m_numVtxAttributes, true);
}







// Starts the definition of a vertex format with exactly numAttributes entries, stream delimiters included. Add
// the entries with AddVtxAttribute and AddStreamDelimiter, then call EndAndRegister. Only one format can be
// under construction at a time.
void TRndVtxFormat::Begin(unsigned short numAttributes) // FUNCTION: SHH 0x1105bf70
{
	s_numVtxAttributes = numAttributes;
	s_currentAttributeID = 0;
}
// Finishes the format started by Begin and returns the shared registered copy, with a reference added.
TRndVtxFormat* TRndVtxFormat::EndAndRegister(bool createPlatformData, bool streamOffsets) // FUNCTION: SHH 0x1105bf90
{
	Mem_PushCategory("VtxFormat", MEMORYGROUP_RENDERER_SYSTEM);
	s_name = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
	TRndVtxFormat* pFormat = Register(createPlatformData, s_pVtxAttributes, s_numVtxAttributes, streamOffsets);
	Mem_PopCategory("VtxFormat");
	return pFormat;
}





// Releases one reference to a format and deletes it when none are left. Null is ignored, and so are formats
// that live in the global heap.
void TRndVtxFormat::Destroy(TRndVtxFormat* pVtxFormat) // FUNCTION: SHH 0x1105c040
{
	if (!pVtxFormat)
	{
		return;
	}
	if (Mem_DataIsInGlobalHeap(pVtxFormat))
	{
		return;
	}
	pVtxFormat->RemoveReference();
	if (!pVtxFormat->GetRefCount())
	{
		delete pVtxFormat;
	}
}

// Takes a format out of the sorted database without deleting it; does nothing if it isn't there.
void TRndVtxFormat::UnRegister(TRndVtxFormat* pVtxFormat) // FUNCTION: SHH 0x1105c0d0
{
	for (unsigned int i = 0; i < MAX_REGISTERED_FORMATS; ++i)
	{
		if (pVtxFormat == s_vtxFormatDB[i])
		{
			for (unsigned int j = i; j < MAX_REGISTERED_FORMATS - 1; ++j)
			{
				s_vtxFormatDB[j] = s_vtxFormatDB[j + 1];
			}
			s_vtxFormatDB[MAX_REGISTERED_FORMATS - 1] = 0;
			--s_vtxFormatCnt;
			break;
		}
	}
}
// Returns the format named s_name with a reference added, creating it in the name-sorted database if needed.
TRndVtxFormat* TRndVtxFormat::Register(bool createPlatformData, const TRndVtxAttribute* pAttributes, int numAttributes, bool streamOffsets) // FUNCTION: SHH 0x1105c160
{
	unsigned int lower = 0;
	unsigned int limit = s_vtxFormatCnt;
	unsigned int pos = 0;
	if (s_vtxFormatCnt)
	{
		TRndVtxFormat* curFormat;
		while (limit - lower)
		{
			unsigned int mid = (limit + lower) >> 1;
			curFormat = s_vtxFormatDB[mid];
			pos = mid;
			if (s_name == curFormat->m_name)
			{
				TRndVtxFormat* pFound = s_vtxFormatDB[mid];
				if (!pFound->m_platformSpecificHandle && createPlatformData)
				{
					pFound->ConvertToPlatformSpecific();
				}
				++pFound->m_refCount;
				return pFound;
			}
			if (s_name < curFormat->m_name)
				limit = mid;
			else
				lower = mid + 1;
		}
		if (s_vtxFormatDB[pos]->m_name < s_name)
			++pos;
		for (unsigned int i = s_vtxFormatCnt; i > pos; --i)
			s_vtxFormatDB[i] = s_vtxFormatDB[i - 1];
	}
	TTrivialMemoryPool::PushMemoryPool(0);
	TRndVtxFormat* pVtxFormat = new TRndVtxFormat((unsigned short)numAttributes);


	ASSERT(pVtxFormat);
	unsigned int stream0Count = 0;
	unsigned int stream0Inc = 1;
	pVtxFormat->m_name = s_name;
	for (unsigned short i = 0; i < numAttributes; ++i)
	{
		pVtxFormat->m_pVtxAttributes[i].m_usage = pAttributes[i].m_usage;
		if (pVtxFormat->m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			pVtxFormat->m_pVtxAttributes[i].a.m_streamID = pAttributes[i].a.m_streamID;
			if (pAttributes[i].a.m_streamID > 0)
				stream0Inc = 0;
		}
		else
		{
			pVtxFormat->m_pVtxAttributes[i].m_size = pAttributes[i].m_size;
		}
		stream0Count += stream0Inc;
	}
	if (createPlatformData)
		pVtxFormat->ConvertToPlatformSpecific();
	++pVtxFormat->m_refCount;
	s_vtxFormatDB[pos] = pVtxFormat;
	++s_vtxFormatCnt;
	TTrivialMemoryPool::PopMemoryPool();
	if (streamOffsets && stream0Count < (unsigned int)numAttributes)
	{
		s_name = MakeVtxFormatName(pAttributes, stream0Count);
		pVtxFormat->unk1C = Register(createPlatformData, pAttributes, stream0Count, false);
	}
	return pVtxFormat;
}

















// Reads a vertex format from the archive: a count, then a usage and a size (or stream index) per attribute.
// Returns the shared registered format, or null when addToDB is false; the attributes then stay in the
// construction table.
TRndVtxFormat* TRndVtxFormat::LoadFromArchive(TArchive& archive, bool addToDB) // FUNCTION: SHH 0x1105c610
{
	unsigned short numAttributes;
	archive << numAttributes;
	s_numVtxAttributes = numAttributes;
	for (unsigned short i = 0; i < numAttributes; ++i)
	{
		int usage;
		int attributeSize;
		archive << usage;
		archive << attributeSize;
		s_pVtxAttributes[i].m_usage = static_cast<TRndVtxAttributeUsage>(usage);
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = static_cast<unsigned char>(attributeSize);
		}
		else
		{
			s_pVtxAttributes[i].m_size = static_cast<TRndVtxAttributeSize>(attributeSize);
		}
	}
	TRndVtxFormat* pFormat = 0;
	if (addToDB)
	{
		s_name = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
		pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
	}
	return pFormat;
}



















// Appends one attribute to the format being built. Begin must have reserved the room for it.
void TRndVtxFormat::AddVtxAttribute(TRndVtxAttributeUsage usage, TRndVtxAttributeSize size) // FUNCTION: SHH 0x1105c750
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = usage;
	s_pVtxAttributes[s_currentAttributeID].m_size = size;
	++s_currentAttributeID;
}


// Starts a new vertex stream in the format being built; the attributes added after this belong to it.
void TRndVtxFormat::AddStreamDelimiter(unsigned short streamIdx) // FUNCTION: SHH 0x1105c910
{
	ASSERTMSG(s_numVtxAttributes, TString("Cannot set vertex attribute - attributes not allocated"));
	ASSERTMSG(s_currentAttributeID < s_numVtxAttributes, TString("Tried to add too many attributes"));
	s_pVtxAttributes[s_currentAttributeID].m_usage = RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER;
	s_pVtxAttributes[s_currentAttributeID].a.m_streamID = static_cast<unsigned char>(streamIdx);
	s_pVtxAttributes[s_currentAttributeID].a.m_sizeBytes = 0;
	++s_currentAttributeID;
}



































// Returns the size in bytes of one vertex in the given stream, and also stores it in the stream's delimiter.
// The format must contain that stream: a missing one returns 0 but writes past the end of the attributes.
unsigned short TRndVtxFormat::CalculateVtxSizeForStream(unsigned short streamIdx) // FUNCTION: SHH 0x1105cae0
{
	unsigned short vtxSize = 0;
	unsigned short delimiterIdx = 0;
	for (; delimiterIdx < m_numVtxAttributes; ++delimiterIdx)
	{
		if (m_pVtxAttributes[delimiterIdx].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[delimiterIdx].a.m_streamID == streamIdx)
		{
			break;
		}
	}
	unsigned short attribIdx = delimiterIdx + 1;
	while (attribIdx < m_numVtxAttributes && m_pVtxAttributes[attribIdx].m_usage != RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
	{
		vtxSize += m_pVtxAttributes[attribIdx].GetByteLengthOfVtxAttributeSize();
		++attribIdx;
	}
	m_pVtxAttributes[delimiterIdx].a.m_sizeBytes = static_cast<unsigned char>(vtxSize);
	return vtxSize;
}













// Returns true if the given stream, counted by delimiters, starts with skinning matrices. Only the first
// attribute of the stream is checked.
bool TRndVtxFormat::StreamContainsSkinningMatrices(unsigned short streamIdx) // FUNCTION: SHH 0x1105cbc0
{
	unsigned short currentStream = 0;
	bool bContainsMatrices = false;
	for (unsigned int i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			if (currentStream == streamIdx && m_pVtxAttributes[i + 1].m_usage == RND_VTXATTRIBUTEUSAGE_SKINNINGMATRICES)
			{
				bContainsMatrices = true;
				break;
			}
			++currentStream;
		}
	}
	return bContainsMatrices;
}




// Returns the byte offset within a stream's vertex of the given attribute, or 0xffffffff if the stream doesn't
// have it. ordinal picks among attributes of the same usage and counts them from the start of the format, so
// uses in earlier streams are included.
unsigned int TRndVtxFormat::GetByteOffsetForUsage(TRndVtxAttributeUsage usage, unsigned short streamID, unsigned short ordinal) const // FUNCTION: SHH 0x1105cc40
{
	unsigned int i = 0;
	unsigned int usageCount = 0;
	for (i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[i].a.m_streamID == streamID)
		{
			break;
		}
		else if (m_pVtxAttributes[i].m_usage == usage)
		{
			++usageCount;
		}
	}
	++i;
	unsigned int offset = 0;
	for (; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == usage)
		{
			if (usageCount == ordinal)
			{
				return offset;
			}
			else
			{
				++usageCount;
			}
		}
		else if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			return -1;
		}
		offset += m_pVtxAttributes[i].GetByteLengthOfVtxAttributeSize();
	}
	return -1;
}




// Returns the byte offset of the last attribute with the given usage in a stream, or 0xffffffff if there is
// none. On success lastOrdinalCount receives its ordinal, counted from the start of the format; otherwise it is
// left alone.
unsigned int TRndVtxFormat::GetByteOffsetForUsageLastOrdinal(TRndVtxAttributeUsage usage, unsigned int& lastOrdinalCount, unsigned short streamID) const // FUNCTION: SHH 0x1105cd50
{
	unsigned int i = 0;
	unsigned int usageCount = 0;
	for (i = 0; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER && m_pVtxAttributes[i].a.m_streamID == streamID)
		{
			break;
		}
		else if (m_pVtxAttributes[i].m_usage == usage)
		{
			++usageCount;
		}
	}
	++i;
	unsigned int lastOffset = -1;
	unsigned int offset = 0;
	for (; i < m_numVtxAttributes; ++i)
	{
		if (m_pVtxAttributes[i].m_usage == usage)
		{
			lastOffset = offset;
			++usageCount;
		}
		else if (m_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			break;
		}
		offset += m_pVtxAttributes[i].GetByteLengthOfVtxAttributeSize();
	}
	if (lastOffset != static_cast<unsigned int>(-1))
	{
		lastOrdinalCount = usageCount - 1;
	}
	return lastOffset;
}









// Registers a copy of a format for static meshes. The colour and the direction (a packed normal) of the baked
// ambient light are appended to its last stream.
TRndVtxFormat* TRndVtxFormat::CreateStaticVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105ce70
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 2);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_COLOR;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_D3DCOLOR;
	s_pVtxAttributes[i + 1].m_usage = RND_VTXATTRIBUTEUSAGE_NORMAL;
	s_pVtxAttributes[i + 1].m_size = RND_VTXATTRIBUTESIZE_BYTE_4;
	TRndVtxFormat* pFormat = 0;
	s_name = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
	return pFormat;
}





























// Registers a copy of a format for lightmapped static meshes, with a second set of texture coordinates (two
// floats) appended to its last stream.
TRndVtxFormat* TRndVtxFormat::CreateStaticLightmappedVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105cfe0
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 1);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_TEXCOORD;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_2;
	TRndVtxFormat* pFormat = 0;
	s_name = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
	return pFormat;
}



























// Registers a copy of a format for skinned meshes, with four bone indices and four bone weights appended as
// floats to its last stream.
TRndVtxFormat* TRndVtxFormat::CreateSkinnedVtxFormat(const TRndVtxFormat* pSrcVtxFormat) // FUNCTION: SHH 0x1105d130
{
	s_numVtxAttributes = static_cast<unsigned short>(pSrcVtxFormat->m_numVtxAttributes + 2);
	unsigned short i = 0;
	for (i = 0; i < pSrcVtxFormat->m_numVtxAttributes; ++i)
	{
		s_pVtxAttributes[i].m_usage = pSrcVtxFormat->m_pVtxAttributes[i].m_usage;
		if (s_pVtxAttributes[i].m_usage == RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER)
		{
			s_pVtxAttributes[i].a.m_streamID = pSrcVtxFormat->m_pVtxAttributes[i].a.m_streamID;
		}
		else
		{
			s_pVtxAttributes[i].m_size = pSrcVtxFormat->m_pVtxAttributes[i].m_size;
		}
	}
	s_pVtxAttributes[i].m_usage = RND_VTXATTRIBUTEUSAGE_SKINNINGINDICES;
	s_pVtxAttributes[i].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_4;
	s_pVtxAttributes[i + 1].m_usage = RND_VTXATTRIBUTEUSAGE_SKINNINGWEIGHTS;
	s_pVtxAttributes[i + 1].m_size = RND_VTXATTRIBUTESIZE_FLOAT32_4;
	TRndVtxFormat* pFormat = 0;
	s_name = MakeVtxFormatName(s_pVtxAttributes, s_numVtxAttributes);
	pFormat = Register(true, s_pVtxAttributes, s_numVtxAttributes, true);
	return pFormat;
}






































