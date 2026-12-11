#ifndef STDNORMAL_H
#define STDNORMAL_H

struct TVector;

struct TRFNormal
{
	unsigned char x;
	unsigned char y;
	unsigned char z;
	unsigned char w;

	TRFNormal() {}
	TRFNormal(const TVector& src);
	unsigned char F2I(float f);
	operator TVector() const;
	void Set(float x, float y, float z);
	void Set(const TVector& src) { x = F2I(src.x); y = F2I(src.y); z = F2I(src.z); } // FUNCTION: SHH 0x11009610 // MATCH-PENDING: R18, the inline F2I rounds with the original __asm fld/fistp pair
};
inline unsigned char TRFNormal::F2I(float f) { int i; float t = f * 127.0f; __asm { fld t } __asm { fistp i } if ((i += 128) < 0) i = 0; if (i > 255) i = 255; return i; } // ORIGINAL-ASM: the rounding is an __asm fld/fistp pair, which /arch:SSE2 C code cannot emit
#endif
