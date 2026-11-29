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





bool TRndDynamicTexture::IsInternallySharedFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106a9b0
{

	if (format >= RND_PROCTEXTURE_FORMAT_8BITINTEGER_64x64 &&
		format <= RND_PROCTEXTURE_FORMAT_8BITINTEGER_1024x1024)
		return true;
	return false;
}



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
		ASSERTMSG(FALSE, "Pixel format unsupported");
		break;
	}

	return numChannels;
}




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



const char* TRndDynamicTexture::GetStringFromFormat(TRndDynamicTextureFormat format) // STUB: SHH 0x1106abd0 // Relocated static pointer table needs referent support.
{
	ASSERT(format < RND_PROCTEXTURE_FORMAT_NUMTYPES);

	return g_strTextureFormats[format];
}




TRndDynamicTextureFormat TRndDynamicTexture::GetFormatFromString(const char* strFormat) // STUB: SHH 0x1106ac10 // Relocated static pointer table needs referent support.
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




unsigned int TRndDynamicTexture::GetWidthOfFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106ad10
{
	return g_TextureSizes[format][0];
}

unsigned int TRndDynamicTexture::GetHeightOfFormat(TRndDynamicTextureFormat format) // FUNCTION: SHH 0x1106ad20
{
	return g_TextureSizes[format][1];
}
