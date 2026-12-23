// StdColor.cpp -- packing and serializing color channels.
// flags: /O2 /Ob2
#include "StdColor.h"
#include "StdArchive.h"
#include "Standard.h"
#include <exception>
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
// Reads or writes the color packed in 32 bits. Red comes out wrong, because the alpha byte is not masked out.
void TRGB::SerializeLong(TArchive& aArchive) // FUNCTION: SHH 0x10c94800
{
	unsigned int nColor = ConvertToLong();
	aArchive << nColor;
	Set(nColor);
}
// Reads or writes the color as three bytes: red, green, blue. Values above 1 are written as 255.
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
// Converts an array of float colors to packed 8-bit colors, with SSE where the processor has it.
// ORIGINAL-ASM: the SSE/MMX path is a hand-written __asm block (X360 skips lines 58-164); the C fallback beside it is compiled.
void cvtColorSource(TColor* dstColors, TRGBA* srcColors, int ColorCount) // FUNCTION: SHH 0x10c94a30 // ORIGINAL-ASM: original PC inline __asm SSE/MMX color packer (checked <xmmintrin.h>/<mmintrin.h> under /O2 /Ob2: forces and esp,-16, allocates xmm0-xmm1, stores via movd reg+mov; retail keeps unaligned frame, xmm6-xmm7, direct movd/movq [mem],mm0, dec ecx, negative-offset loop; X360 skips lines 60-163); needs owner ruling on counting ORIGINAL-ASM functions
{
	if (!ColorCount)
	{
		return;
	}

	if (g_bUseSSE)
	{
		static float s_scaleAndZero[8] = { 255.0f, 255.0f, 255.0f, 255.0f, 0.0f, 0.0f, 0.0f, 0.0f };
		__asm
		{
			lea esi, s_scaleAndZero
			movups xmm6, [esi]
			movups xmm7, [esi + 0x10]
			mov edi, dstColors
			mov esi, srcColors
			mov ecx, ColorCount
			test ecx, 1
			je EvenCount
			movups xmm0, [esi]
			shufps xmm0, xmm0, 0x1b
			mulps xmm0, xmm6
			minps xmm0, xmm6
			maxps xmm0, xmm7
			movhlps xmm1, xmm0
			cvtps2pi mm0, xmm0
			cvtps2pi mm1, xmm1
			packssdw mm0, mm1
			packuswb mm0, mm0
			movd [edi], mm0
			add esi, 0x10
			add edi, 4
			dec ecx
		EvenCount:
			shl ecx, 2
			je Done
			lea edi, [edi + ecx]
			lea esi, [esi + ecx * 4]
			neg ecx
		PairLoop:
			movups xmm0, [esi + ecx * 4]
			movups xmm2, [esi + ecx * 4 + 0x10]
			shufps xmm0, xmm0, 0x1b
			shufps xmm2, xmm2, 0x1b
			mulps xmm0, xmm6
			minps xmm0, xmm6
			maxps xmm0, xmm7
			mulps xmm2, xmm6
			minps xmm2, xmm6
			maxps xmm2, xmm7
			movhlps xmm1, xmm0
			cvtps2pi mm0, xmm0
			cvtps2pi mm1, xmm1
			packssdw mm0, mm1
			movhlps xmm3, xmm2
			cvtps2pi mm2, xmm2
			cvtps2pi mm3, xmm3
			packssdw mm2, mm3
			packuswb mm0, mm2
			movq [edi + ecx], mm0
			add ecx, 8
			jne PairLoop
		Done:
			emms
		}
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
