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
	void Set(const TVector& src) { x = F2I(src.x); y = F2I(src.y); z = F2I(src.z); } // FUNCTION: SHH 0x11009610 // MATCH-PENDING: R18, inlined TRFNormal::F2I rounds via original __asm fld/fistp (checked C cast and _mm_cvt_ss2si under /Od /Ob1 /arch:SSE2: C emits cvttss2si, intrinsic emits and esp,-16 + cvtss2si, never x87 fld/fistp; X360 stdnormal.h F2I skips lines 29-48); needs owner ruling on counting ORIGINAL-ASM inline helpers
};
inline unsigned char TRFNormal::F2I(float f) { int i; float t = f * 127.0f; __asm { fld t } __asm { fistp i } if ((i += 128) < 0) i = 0; if (i > 255) i = 255; return i; } // ORIGINAL-ASM: the rounding is an __asm fld/fistp pair, which /arch:SSE2 C code cannot emit
#endif
