#ifndef RNDVTXFORMAT_H
#define RNDVTXFORMAT_H

#include "../../../Standard/StdIDString.hpp"

enum TRndVtxAttributeUsage
{
	RND_VTXATTRIBUTEUSAGE_STREAMDELIMITER = 0,
	RND_VTXATTRIBUTEUSAGE_UNKNOWN = 1,
	RND_VTXATTRIBUTEUSAGE_POSITION = 2,
	RND_VTXATTRIBUTEUSAGE_COLOR = 3,
	RND_VTXATTRIBUTEUSAGE_TEXCOORD = 4,
	RND_VTXATTRIBUTEUSAGE_SKINNINGINDICES = 5,
	RND_VTXATTRIBUTEUSAGE_SKINNINGWEIGHTS = 6,
	RND_VTXATTRIBUTEUSAGE_NORMAL = 7,
	RND_VTXATTRIBUTEUSAGE_BINORMAL = 8,
	RND_VTXATTRIBUTEUSAGE_TANGENT = 9,
	RND_VTXATTRIBUTEUSAGE_AMBIENTOCCLUSIONFACTOR = 10,
	RND_VTXATTRIBUTEUSAGE_AMBIENTOCCLUSIONVECTOR = 11,
	RND_VTXATTRIBUTEUSAGE_SKINNINGMATRICES = 12,
	RND_VTXATTRIBUTEUSAGE_NUMTYPES = 13,
};

enum TRndVtxAttributeSize
{
	RND_VTXATTRIBUTESIZE_FLOAT16_1 = 0,
	RND_VTXATTRIBUTESIZE_FLOAT16_2 = 1,
	RND_VTXATTRIBUTESIZE_FLOAT16_3 = 2,
	RND_VTXATTRIBUTESIZE_FLOAT16_4 = 3,
	RND_VTXATTRIBUTESIZE_FLOAT32_1 = 4,
	RND_VTXATTRIBUTESIZE_FLOAT32_2 = 5,
	RND_VTXATTRIBUTESIZE_FLOAT32_3 = 6,
	RND_VTXATTRIBUTESIZE_FLOAT32_4 = 7,
	RND_VTXATTRIBUTESIZE_BYTE_1 = 8,
	RND_VTXATTRIBUTESIZE_BYTE_2 = 9,
	RND_VTXATTRIBUTESIZE_BYTE_3 = 10,
	RND_VTXATTRIBUTESIZE_BYTE_4 = 11,
	RND_VTXATTRIBUTESIZE_SHORT_1 = 12,
	RND_VTXATTRIBUTESIZE_SHORT_2 = 13,
	RND_VTXATTRIBUTESIZE_SHORT_3 = 14,
	RND_VTXATTRIBUTESIZE_SHORT_4 = 15,
	RND_VTXATTRIBUTESIZE_D3DCOLOR = 16,
	RND_VTXATTRIBUTESIZE_BYTE_4N = 17,
	RND_VTXATTRIBUTESIZE_SHORT_2N = 18,
	RND_VTXATTRIBUTESIZE_SHORT_4N = 19,
	RND_VTXATTRIBUTESIZE_NUMTYPES = 20,
};

struct D3DVertexDeclaration;
struct TRndVtxAttribute;
struct TArchive;

struct TRndVtxFormat
{
private:
	TIDString m_name;
	unsigned int m_numVtxAttributes;
	TRndVtxAttribute* m_pVtxAttributes;
	D3DVertexDeclaration* m_platformSpecificHandle;
	unsigned int m_refCount;
	TRndVtxFormat* unk1C; // The PC destructor releases this format.
	void InitPlatformSpecific();
	void ShutdownPlatformSpecific();
	void ConvertToPlatformSpecific();
	void DeletePlatformSpecific();
	void RemoveReference();
	unsigned int GetRefCount();
	static TRndVtxFormat* Register(bool createPlatformData, const TRndVtxAttribute* pAttributes, int numAttributes);
	static void UnRegister(TRndVtxFormat* pVtxFormat);
	static TRndVtxFormat* Register(bool createPlatformData, const TRndVtxAttribute* pAttributes, int numAttributes, bool streamOffsets);
	TRndVtxFormat(const TRndVtxFormat&);
	TRndVtxFormat();
	TRndVtxFormat(unsigned short numAttributes);
	~TRndVtxFormat();
public:
	void AddReference();
	static void Begin(unsigned short numAttributes);
	static void AddVtxAttribute(TRndVtxAttributeUsage usage, TRndVtxAttributeSize size);
	static void AddStreamDelimiter(unsigned short streamIdx);
	static TRndVtxFormat* EndAndRegister(bool createPlatformData, bool streamOffsets);
	static TRndVtxFormat* CreateStaticVtxFormat(const TRndVtxFormat* pSrcVtxFormat);
	static TRndVtxFormat* CreateStaticLightmappedVtxFormat(const TRndVtxFormat* pSrcVtxFormat);
	static TRndVtxFormat* CreateSkinnedVtxFormat(const TRndVtxFormat* pSrcVtxFormat);
	TRndVtxFormat* MemoryImagePostLoad();
	static void Init();
	static void ShutDown();
	static void Destroy(TRndVtxFormat* pVtxFormat);
	static TRndVtxFormat* LoadFromArchive(TArchive& archive, bool addToDB);
	const TRndVtxAttribute* GetAttributes() const { return m_pVtxAttributes; }
	unsigned short GetNumAttributes() const { return m_numVtxAttributes; }
	unsigned short CalculateVtxSizeForStream(unsigned short streamIdx);
	bool StreamContainsSkinningMatrices(unsigned short streamIdx);
	unsigned int GetByteOffsetForUsage(TRndVtxAttributeUsage usage, unsigned short streamID, unsigned short ordinal) const;
	unsigned int GetByteOffsetForUsageLastOrdinal(TRndVtxAttributeUsage usage, unsigned int& lastOrdinalCount, unsigned short streamID) const;
	D3DVertexDeclaration* GetPlatformSpecificHandle() { return m_platformSpecificHandle; }
	unsigned int SwapVertexStreamEndian(void* streamVx);
};

inline void TRndVtxFormat::RemoveReference()
{
	if (m_refCount)
	{
		--m_refCount;
	}
}

inline unsigned int TRndVtxFormat::GetRefCount()
{
	return m_refCount;
}

extern const char* s_vtxAttribUsageName[RND_VTXATTRIBUTEUSAGE_NUMTYPES];
extern const char* s_vtxAttribSizeName[];
extern unsigned short gpVtxAttributeByteSizesLookupTable[RND_VTXATTRIBUTESIZE_NUMTYPES];

struct TRndVtxAttribute
{
	TRndVtxAttributeUsage m_usage;
	union
	{
		TRndVtxAttributeSize m_size;
		struct
		{
			unsigned char m_streamID;
			unsigned char m_sizeBytes;
		} a;
	};

	unsigned short GetByteLengthOfVtxAttributeSize() const
	{
		return gpVtxAttributeByteSizesLookupTable[m_size];
	}
};

#endif
