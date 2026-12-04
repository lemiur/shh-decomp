#ifndef RNDDYNAMICTEXTURE_H
#define RNDDYNAMICTEXTURE_H

#include "RndTexture.h"

enum TRndDynamicTextureType
{
	RND_PROCTEXTURETYPE_DISPOSABLE = 0,
	RND_PROCTEXTURETYPE_EXTERNAL = 1,
	RND_PROCTEXTURETYPE_NUMTYPES = 2,
};

enum TRndDynamicTextureMaskChannel
{
	RND_PROCTEXTUREMASKCHANNEL_RED = 0,
	RND_PROCTEXTUREMASKCHANNEL_GREEN = 1,
	RND_PROCTEXTUREMASKCHANNEL_BLUE = 2,
	RND_PROCTEXTUREMASKCHANNEL_ALPHA = 3,
	RND_PROCTEXTUREMASKCHANNEL_NUMTYPES = 4,
};

enum TRndDynamicTextureFormat
{
	RND_PROCTEXTURE_FORMAT_8BITINTEGER_64x64 = 0,
	RND_PROCTEXTURE_FORMAT_8BITINTEGER_128x128 = 1,
	RND_PROCTEXTURE_FORMAT_8BITINTEGER_256x256 = 2,
	RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512 = 3,
	RND_PROCTEXTURE_FORMAT_8BITINTEGER_1024x1024 = 4,
	RND_PROCTEXTURE_FORMAT_32BITINTEGER_64x64 = 5,
	RND_PROCTEXTURE_FORMAT_32BITINTEGER_128x128 = 6,
	RND_PROCTEXTURE_FORMAT_32BITINTEGER_256x256 = 7,
	RND_PROCTEXTURE_FORMAT_32BITINTEGER_512x512 = 8,
	RND_PROCTEXTURE_FORMAT_32BITINTEGER_1024x1024 = 9,
	RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_64x64 = 10,
	RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_128x128 = 11,
	RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_256x256 = 12,
	RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_512x512 = 13,
	RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_1024x1024 = 14,
	RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_64x64 = 15,
	RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_128x128 = 16,
	RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_256x256 = 17,
	RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_512x512 = 18,
	RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_1024x1024 = 19,
	RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_64x64 = 20,
	RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_128x128 = 21,
	RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_256x256 = 22,
	RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_512x512 = 23,
	RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_1024x1024 = 24,
	RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_64x64 = 25,
	RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_128x128 = 26,
	RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_256x256 = 27,
	RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_512x512 = 28,
	RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_1024x1024 = 29,
	RND_PROCTEXTURE_FORMAT_NUMTYPES = 30,
};

enum TRndPixelFormat
{
	RND_PIXELFORMAT_8BIT_PALETTIZED = 0,
	RND_PIXELFORMAT_8BIT_INTEGER = 1,
	RND_PIXELFORMAT_16BIT_INTEGER = 2,
	RND_PIXELFORMAT_32BIT_INTEGER = 3,
	RND_PIXELFORMAT_64BIT_INTEGER = 4,
	RND_PIXELFORMAT_FRONTBUFFER_INTEGER = 5,
	RND_PIXELFORMAT_FRONTBUFFER_101010 = 6,
	RND_PIXELFORMAT_16BIT_HALF = 7,
	RND_PIXELFORMAT_32BIT_HALF = 8,
	RND_PIXELFORMAT_64BIT_HALF = 9,
	RND_PIXELFORMAT_32BIT_FLOAT = 10,
	RND_PIXELFORMAT_64BIT_FLOAT = 11,
	RND_PIXELFORMAT_128BIT_FLOAT = 12,
	RND_PIXELFORMAT_16BIT_SIGNED = 13,
	RND_PIXELFORMAT_32BIT_SIGNED = 14,
	RND_PIXELFORMAT_32BIT_D24S8 = 15,
	RND_PIXELFORMAT_32BIT_D24FS8 = 16,
	RND_PIXELFORMAT_16BIT_D16 = 17,
	RND_PIXELFORMAT_32BIT_HDR = 18,
	RND_NUM_PIXELFORMATS = 19,
};

struct TProcTextureNode;
struct TRndDynamicTexturePool;
struct TRndDynamicTexture
{
private:
	friend struct TRndDynamicTextureManager;
	friend struct TRndDynamicTexturePool;
	friend struct TProcTextureNode;

	TRndDynamicTexture();
	TRndDynamicTexture(TRndTexture* texture, TRndDynamicTextureType type); // rnddynamictexture.h:128
	~TRndDynamicTexture(); // rnddynamictexture.h:135
public:
	TRndDynamicTextureType GetType() const; // rnddynamictexture.h:155
	void SetTexture(TRndTexture* pTexture); // rnddynamictexture.h:160
	TRndTexture* GetTexture(); // rnddynamictexture.h:166
	TResource<TRndTexture>& GetTextureResourceHandle(); // rnddynamictexture.h:171
	const char* GetName();
	bool IsInternalTextureShared() const { return m_bInternalTextureShared; } // rnddynamictexture.h:182
	TRndDynamicTextureMaskChannel GetMaskChannel() const { return m_TextureMaskChannel; } // rnddynamictexture.h:187
	void SetMaskChannel(TRndDynamicTextureMaskChannel channel); // rnddynamictexture.h:192
	static TRndPixelFormat GetInternalPixelFormat(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:106
	static bool IsInternallySharedFormat(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:145
	static unsigned int GetNumberOfTextureChannels(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:156
	static unsigned int GetWidthOfFormat(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:256
	static unsigned int GetHeightOfFormat(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:261
	static const char* GetStringFromFormat(TRndDynamicTextureFormat format); // rnddynamictexture.cpp:223
	static TRndDynamicTextureFormat GetFormatFromString(const char* strFormat); // rnddynamictexture.cpp:233
	static void GetPixelShaderMask(const TRndDynamicTextureMaskChannel mask, float* pDestFloatMask); // rnddynamictexture.cpp:185
	static void GetDriverMask(const TRndDynamicTextureMaskChannel mask, unsigned int& destDriverMask); // rnddynamictexture.cpp:205
private:
	unsigned int GetReferenceCount(); // rnddynamictexture.h:216
	void SetReferenceCount(unsigned int);
	void IncrementReferenceCount(); // rnddynamictexture.h:218
	void DecrementReferenceCount(); // rnddynamictexture.h:220
	void SetType(TRndDynamicTextureType);
	TRndDynamicTextureType m_Type; /* +0x000 */
	TRndDynamicTextureFormat m_Format; /* +0x004 */
	TRndTexture* m_pTexture; /* +0x008 */
	unsigned int m_ReferenceCounter; /* +0x00C */
	bool m_bInternalTextureShared; /* +0x010 */
	TRndDynamicTextureMaskChannel m_TextureMaskChannel; /* +0x014 */
	TProcTextureNode* __pProcTextureNode; /* +0x018 */
	TRndDynamicTexturePool* __pProcTexturePool; /* +0x01C */
	TResource<TRndTexture>* __pTResourceHandle; /* +0x020 */
	unsigned int __ExternalTextureHashKey; /* +0x024 */
}; // sizeof 0x28

inline TResource<TRndTexture>& TRndDynamicTexture::GetTextureResourceHandle()
{
	__pTResourceHandle->SetPtr(m_pTexture);
	return *__pTResourceHandle;
}

inline TRndTexture* TRndDynamicTexture::GetTexture()
{
	return m_pTexture;
}

inline TRndDynamicTexture::TRndDynamicTexture(TRndTexture* texture, TRndDynamicTextureType type)
	: m_Type(type), m_ReferenceCounter(0), m_bInternalTextureShared(false),
	  m_TextureMaskChannel(RND_PROCTEXTUREMASKCHANNEL_NUMTYPES),
	  __pProcTextureNode(0), __pProcTexturePool(0), __pTResourceHandle(0)
{
	__pTResourceHandle = new TResource<TRndTexture>;
	__pTResourceHandle->Allocate(texture, RESOURCETYPE_TEXTURE);
	SetTexture(texture);
}

inline TRndDynamicTexture::~TRndDynamicTexture()
{
	__pTResourceHandle->SetPtr(0);
	__pTResourceHandle->Free(true);
	delete __pTResourceHandle;
}

inline void TRndDynamicTexture::SetTexture(TRndTexture* pTexture)
{
	m_pTexture = pTexture;
	__pTResourceHandle->SetPtr(pTexture);
}

inline TRndDynamicTextureType TRndDynamicTexture::GetType() const { return m_Type; }
inline unsigned int TRndDynamicTexture::GetReferenceCount() { return m_ReferenceCounter; }
inline void TRndDynamicTexture::IncrementReferenceCount() { ++m_ReferenceCounter; }
inline void TRndDynamicTexture::DecrementReferenceCount() { --m_ReferenceCounter; }
inline void TRndDynamicTexture::SetMaskChannel(TRndDynamicTextureMaskChannel channel) { m_TextureMaskChannel = channel; }

#endif
