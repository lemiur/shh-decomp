// StdColor.cpp -- packing and serializing color channels.
// flags: /O2 /Ob2
#include "StdColor.h"
#include "StdArchive.h"
#include "Standard.h"
#include <xmmintrin.h>
#include <string.h>

// GLOBAL: SHH 0x118f41c4
const TRGBA g_colorRed(1.0f, 1.0f, 0.0f, 0.0f);
// GLOBAL: SHH 0x118f41d4
const TRGBA g_colorGreen(1.0f, 0.0f, 1.0f, 0.0f);
// GLOBAL: SHH 0x118f41e4
const TRGBA g_colorBlue(1.0f, 0.0f, 0.0f, 1.0f);
// GLOBAL: SHH 0x118f41f4
const TRGBA g_colorWhite(1.0f, 1.0f, 1.0f, 1.0f);
// GLOBAL: SHH 0x118f4204
const TRGBA g_colorBlack(1.0f, 0.0f, 0.0f, 0.0f);
// GLOBAL: SHH 0x118f4214
const TRGBA g_colorYellow(1.0f, 1.0f, 1.0f, 0.0f);
// GLOBAL: SHH 0x118f4224
const TRGBA g_colorCyan(1.0f, 0.0f, 1.0f, 1.0f);
// GLOBAL: SHH 0x118f4234
const TRGBA g_colorMagenta(1.0f, 1.0f, 0.0f, 1.0f);
void TRGB::SerializeShort(TArchive& aArchive) // FUNCTION: SHH 0x10c94710
{
	unsigned short nColor = ConvertToShort();
	aArchive << nColor;
	Set(nColor);
}

void TRGB::SerializeLong(TArchive& aArchive) // FUNCTION: SHH 0x10c94800
{
	unsigned int nColor = ConvertToLong();
	aArchive << nColor;
	Set(nColor);
}

void TRGB::Serialize3Byte(TArchive& aArchive) // FUNCTION: SHH 0x10c94890
{
	unsigned char bR, bG, bB;
	if (aArchive.IsReading())
	{
		aArchive << bR << bG << bB;
		Set(bR / 255.0f, bG / 255.0f, bB / 255.0f);
	}
	else
	{
		int lR = static_cast<int>(r * 255.0f);
		int lG = static_cast<int>(g * 255.0f);
		int lB = static_cast<int>(b * 255.0f);
		bR = lR > 255 ? 255 : lR;
		bG = lG > 255 ? 255 : lG;
		bB = lB > 255 ? 255 : lB;
		aArchive << bR << bG << bB;
	}
}

static inline __m64 PackColorChannels(const TRGBA& src, __m128 scale, __m128 zero)
{
	__m128 rgba = _mm_loadu_ps(&src.a);
	rgba = _mm_shuffle_ps(rgba, rgba, _MM_SHUFFLE(0, 1, 2, 3));
	rgba = _mm_max_ps(_mm_min_ps(_mm_mul_ps(rgba, scale), scale), zero);
	__m64 low = _mm_cvtps_pi32(rgba);
	__m64 high = _mm_cvtps_pi32(_mm_movehl_ps(rgba, rgba));
	return _mm_packs_pi32(low, high);
}

void cvtColorSource(TColor* dstColors, TRGBA* srcColors, int ColorCount) // STUB: SHH 0x10c94a30 // Expanding both intrinsic paths gives 261/241 with stack realignment. PC loads xmm6/xmm7 and loops on negative ecx. Review the 241-byte assembly form as ORIGINAL-ASM (R18).
{
	if (!ColorCount)
	{
		return;
	}

	if (g_bUseSSE)
	{
		const __m128 scale = _mm_set1_ps(255.0f);
		const __m128 zero = _mm_setzero_ps();
		if (ColorCount & 1)
		{
			__m64 channels = PackColorChannels(*srcColors++, scale, zero);
			int color = _mm_cvtsi64_si32(_mm_packs_pu16(channels, channels));
			memcpy(dstColors++, &color, sizeof(color));
			--ColorCount;
		}
		for (int i = 0; i < ColorCount; i += 2)
		{
			__m64 first = PackColorChannels(srcColors[i], scale, zero);
			__m64 second = PackColorChannels(srcColors[i + 1], scale, zero);
			__m64 colors = _mm_packs_pu16(first, second);
			memcpy(&dstColors[i], &colors, sizeof(colors));
		}
		_mm_empty();
	}
	else
	{
		for (int i = 0; i < ColorCount; ++i)
		{
			dstColors[i] = TColor(srcColors[i]);
		}
	}
}

// FUNCTION: SHH 0x10c94a10 ??0TColor@@QAE@ABUTRGBA@@@Z
