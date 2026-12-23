#include "RenderAPI.h"
#include "RndDynamicTexture.h"
#include "../../../Standard/StdAssert.h"
// The driver write mask uses one bit for each RGBA channel.
enum { WRITE_RED = 0x1, WRITE_GREEN = 0x2, WRITE_BLUE = 0x4, WRITE_ALPHA = 0x8 };








// GLOBAL: SHH 0x11900b10
static const char* g_strTextureFormats[RND_PROCTEXTURE_FORMAT_NUMTYPES] =
{
	"RND_PROCTEXTURE_FORMAT_8BITINTEGER_64x64",
	"RND_PROCTEXTURE_FORMAT_8BITINTEGER_128x128",
	"RND_PROCTEXTURE_FORMAT_8BITINTEGER_256x256",
	"RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512",
	"RND_PROCTEXTURE_FORMAT_8BITINTEGER_1024x1024",
	"RND_PROCTEXTURE_FORMAT_32BITINTEGER_64x64",
	"RND_PROCTEXTURE_FORMAT_32BITINTEGER_128x128",
	"RND_PROCTEXTURE_FORMAT_32BITINTEGER_256x256",
	"RND_PROCTEXTURE_FORMAT_32BITINTEGER_512x512",
	"RND_PROCTEXTURE_FORMAT_32BITINTEGER_1024x1024",
	"RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_64x64",
	"RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_128x128",
	"RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_256x256",
	"RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_512x512",
	"RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_1024x1024",
	"RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_64x64",
	"RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_128x128",
	"RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_256x256",
	"RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_512x512",
	"RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_1024x1024",
	"RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_64x64",
	"RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_128x128",
	"RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_256x256",
	"RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_512x512",
	"RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_1024x1024",
	"RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_64x64",
	"RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_128x128",
	"RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_256x256",
	"RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_512x512",
	"RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_1024x1024",
};

// GLOBAL: SHH 0x1175ae48
static const unsigned int g_TextureSizes[RND_PROCTEXTURE_FORMAT_NUMTYPES][2] =
{
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
	{ 64, 64 }, { 128, 128 }, { 256, 256 }, { 512, 512 }, { 1024, 1024 },
};












































// Returns the pixel format of the real texture behind a dynamic texture format. The 8-bit formats also use a
// 32-bit texture; see IsInternallySharedFormat().
TRndPixelFormat TRndDynamicTexture::GetInternalPixelFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106a8f0
{

	TRndPixelFormat pixFormat = RND_NUM_PIXELFORMATS;

	if (format >= RND_PROCTEXTURE_FORMAT_8BITINTEGER_64x64 && format <= RND_PROCTEXTURE_FORMAT_8BITINTEGER_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	}
	else if (format >= RND_PROCTEXTURE_FORMAT_32BITINTEGER_64x64 && format <= RND_PROCTEXTURE_FORMAT_32BITINTEGER_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_32BIT_INTEGER;
	}
	else if (format >= RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_64x64 && format <= RND_PROCTEXTURE_FORMAT_64BITINTEGER_A16R16G16B16_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_64BIT_INTEGER;
	}
	else if (format >= RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_64x64 && format <= RND_PROCTEXTURE_FORMAT_64BITFLOAT_A16R16G16B16_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_64BIT_HALF;
	}
	else if (format >= RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_64x64 && format <= RND_PROCTEXTURE_FORMAT_128BITFLOAT_A32R32G32B32_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_128BIT_FLOAT;
	}
	else if (format >= RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_64x64 && format <= RND_PROCTEXTURE_FORMAT_32BITFLOAT_R16_1024x1024)
	{
		pixFormat = RND_PIXELFORMAT_32BIT_FLOAT;
	}

	ASSERT(pixFormat != RND_NUM_PIXELFORMATS);

	return pixFormat;
}




// Returns true for the 8-bit formats, whose real texture is a 32-bit one that has room for four of them.
bool TRndDynamicTexture::IsInternallySharedFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106a9b0
{

	if (format >= RND_PROCTEXTURE_FORMAT_8BITINTEGER_64x64 &&
		format <= RND_PROCTEXTURE_FORMAT_8BITINTEGER_1024x1024)
		return true;
	return false;
}

// Returns how many channels the real texture behind the format has: 1 for the 32-bit float formats, 4 for all
// others.
unsigned int TRndDynamicTexture::GetNumberOfTextureChannels(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106a9d0
{

	unsigned int numChannels = 0;
	TRndPixelFormat pixFormat = GetInternalPixelFormat(format);
	switch (pixFormat)
	{
	case RND_PIXELFORMAT_32BIT_INTEGER:
	case RND_PIXELFORMAT_64BIT_INTEGER:
	case RND_PIXELFORMAT_64BIT_HALF:
	case RND_PIXELFORMAT_128BIT_FLOAT:
		numChannels = 4;
		break;

	case RND_PIXELFORMAT_32BIT_FLOAT:
		numChannels = 1;
		break;

	default:
		ASSERTMSG(FALSE, "Pixel format unsupported!");
		break;
	}

	return numChannels;
}


// Writes a 4-element mask for a pixel shader: 1 for the selected color channel and 0 for the others. Any other
// mask value leaves all four at 0.
void TRndDynamicTexture::GetPixelShaderMask(const TRndDynamicTextureMaskChannel mask, float* pDestFloatMask) // FUNCTION: SHH 0x1106aad0
{

	for (unsigned int i = 0; i < RND_PROCTEXTUREMASKCHANNEL_NUMTYPES; ++i)
		pDestFloatMask[i] = 0.0f;

	if (mask == RND_PROCTEXTUREMASKCHANNEL_RED)
		pDestFloatMask[RND_PROCTEXTUREMASKCHANNEL_RED] = 1.0f;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_GREEN)
		pDestFloatMask[RND_PROCTEXTUREMASKCHANNEL_GREEN] = 1.0f;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_BLUE)
		pDestFloatMask[RND_PROCTEXTUREMASKCHANNEL_BLUE] = 1.0f;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_ALPHA)
		pDestFloatMask[RND_PROCTEXTUREMASKCHANNEL_ALPHA] = 1.0f;
}



// Returns the driver's write mask bit for one color channel through destDriverMask, or 0 if the mask names no
// single channel.
void TRndDynamicTexture::GetDriverMask(const TRndDynamicTextureMaskChannel mask, unsigned int& destDriverMask) // FUNCTION: SHH 0x1106ab70
{
	destDriverMask = 0;


	if (mask == RND_PROCTEXTUREMASKCHANNEL_RED)
		destDriverMask |= WRITE_RED;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_GREEN)
		destDriverMask |= WRITE_GREEN;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_BLUE)
		destDriverMask |= WRITE_BLUE;
	else if (mask == RND_PROCTEXTUREMASKCHANNEL_ALPHA)
		destDriverMask |= WRITE_ALPHA;

}


// Returns the enum name of a format as text; format must be a valid one.
const char* TRndDynamicTexture::GetStringFromFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106abd0
{
	ASSERT(format < RND_PROCTEXTURE_FORMAT_NUMTYPES);

	return g_strTextureFormats[format];
}


// Returns the format whose enum name matches the text. Asserts when none does and then returns
// RND_PROCTEXTURE_FORMAT_NUMTYPES.
TRndDynamicTextureFormat TRndDynamicTexture::GetFormatFromString(const char* strFormat) // FUNCTION: SHH 0x1106ac10
{

	TRndDynamicTextureFormat format = RND_PROCTEXTURE_FORMAT_NUMTYPES;
	TString temp(strFormat);

	for (unsigned int i = 0; i < RND_PROCTEXTURE_FORMAT_NUMTYPES; ++i)
	{
		if (temp == g_strTextureFormats[i])
		{
			format = static_cast<TRndDynamicTextureFormat>(i);
			break;
		}
	}

	ASSERTMSG(format != RND_PROCTEXTURE_FORMAT_NUMTYPES, "Invalid texture format!");

	return format;
}



// Returns the width in pixels that is part of the format, from 64 to 1024.
unsigned int TRndDynamicTexture::GetWidthOfFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106ad10
{
	return g_TextureSizes[format][0];
}
// Returns the height in pixels that is part of the format; it always equals the width.
unsigned int TRndDynamicTexture::GetHeightOfFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106ad20
{
	return g_TextureSizes[format][1];
}
