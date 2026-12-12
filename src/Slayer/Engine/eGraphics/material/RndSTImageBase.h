#ifndef RNDSTIMAGEBASE_H
#define RNDSTIMAGEBASE_H

#include "RndTexture.h"
#include "../../../Standard/StdString.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdSimple.h"

inline void Error(const TErrorString& string) { TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_GLOBAL)); IStandard->base.pError(string.GetBuffer()); } // standard\stdassert.h:98 in the original

enum TImagePlatformType
{
	ST_PLATFORM_NONE = 0,
	ST_PLATFORM_PC = 1,
	ST_PLATFORM_XBOX2 = 2,
	ST_PLATFORM_PS3 = 3,
	ST_PLATFORM_NUMTYPES = 4
};

struct TSYTImageHeader
{
	char m_magicNumber[8];
	unsigned int m_VersionMajor;
	unsigned int m_VersionMinor;
	unsigned int m_NumFrames;
	unsigned int m_Fps;
	unsigned int m_flags;
	unsigned int m_Width;
	unsigned int m_Height;
	unsigned int m_Depth;
	unsigned int m_NumMipmap;
	TImageDimensionType m_Dim;
	TImageCompressionType m_DataType;
	char m_CreationName[32];
	unsigned int m_CreationWidth;
	unsigned int m_CreationHeight;
	float m_fMipLODBias;
	unsigned int m_nMagnificationFilter;
	unsigned int m_nMinificationFilter;
	unsigned int m_Reserved[6];

	void SwapEndian();
	unsigned int GetRowSizeInByte(unsigned int mip);
	unsigned int GetDataSize();
	void ComputeMipmapDim(unsigned int mip, unsigned int* width, unsigned int* height);
	TImagePlatformType GetPlatform() const;
	bool IsPowerOf2Texture() const;
	bool IsDivisibleBy4(unsigned int val) const;
	bool ValidateHeader() const;
};

inline TImagePlatformType TSYTImageHeader::GetPlatform() const // FUNCTION: SHH 0x1106a520
{
	if (!StrICmp("SYT\0\0\0\0\0", m_magicNumber))
	{
		return ST_PLATFORM_PC;
	}
	if (!StrICmp("P3_SYT\0\0", m_magicNumber))
	{
		return ST_PLATFORM_PS3;
	}
	if (!StrICmp("X2_SYT\0\0", m_magicNumber))
	{
		return ST_PLATFORM_XBOX2;
	}
	return ST_PLATFORM_NONE;
}









































































static inline void SwapSYTField4(void* p)
{
	char tmp = *(char*)p;
	*(char*)p = *((char*)p + 3);
	*((char*)p + 3) = tmp;
	tmp = *((char*)p + 1);
	*((char*)p + 1) = *((char*)p + 2);
	*((char*)p + 2) = tmp;
}


inline void TSYTImageHeader::SwapEndian()
{
	SwapSYTField4(&m_VersionMajor);
	SwapSYTField4(&m_VersionMinor);
	SwapSYTField4(&m_NumFrames);
	SwapSYTField4(&m_Fps);
	SwapSYTField4(&m_flags);
	SwapSYTField4(&m_Width);
	SwapSYTField4(&m_Height);
	SwapSYTField4(&m_Depth);
	SwapSYTField4(&m_NumMipmap);
	SwapSYTField4(&m_Dim);
	SwapSYTField4(&m_DataType);
	SwapSYTField4(&m_CreationWidth);
	SwapSYTField4(&m_CreationHeight);
	SwapSYTField4(&m_fMipLODBias);
	SwapSYTField4(&m_nMagnificationFilter);
	SwapSYTField4(&m_nMinificationFilter);
}





inline void TSYTImageHeader::ComputeMipmapDim(unsigned int mip, unsigned int* width, unsigned int* height)
{
	*width = m_Width >> mip;
	if (*width < 8)
		*width = 8;
	*height = m_Height >> mip;
	if (*height < 8)
		*height = 8;
}

























































inline bool TSYTImageHeader::ValidateHeader() const // FUNCTION: SHH 0x1106a270 // MATCH-PENDING: R17, retail tests a compile-time constant as the fifth version term (mov edx, 1; test edx, edx), written here as true: the original constant is not recoverable from the bytes
{
	if (!IsPowerOf2Texture())
	{

		ASSERTMSG(( GetPlatform() == ST_PLATFORM_PC || GetPlatform() == ST_PLATFORM_PS3 || GetPlatform() == ST_PLATFORM_XBOX2 ), "Platform unsupported");



		if (m_DataType != ST_TEXTURECOMPRESSION_NONE && (!IsDivisibleBy4(m_Width) || !IsDivisibleBy4(m_Height)))
		{
			Error("Texture dimensions need to be in blocks of 4 (i.e. width and height need to be divisible by 4).");
			return false;
		}
		enum { IMAGE_SWIZZLED = 0x2 };
		if (m_flags & IMAGE_SWIZZLED)
		{
			Error("Cannot have swizzled textures that are non-power of 2.");
			return false;
		}
	}
	if (m_VersionMajor == 1 && m_VersionMinor == 0 && m_Dim < ST_TEXTURECOLOR_NUMTYPES && m_DataType <= ST_TEXTURECOMPRESSION_NUMTYPES && true)
		return true;
	return false;
}

inline bool TSYTImageHeader::IsPowerOf2Texture() const
{
	return (m_Width & ~(m_Width - 1)) == m_Width && (m_Height & ~(m_Height - 1)) == m_Height;
}

inline bool TSYTImageHeader::IsDivisibleBy4(unsigned int val) const
{
	return val % 4 == 0;
}

#endif
