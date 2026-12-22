#ifndef STDCOLOR_H
#define STDCOLOR_H

#include "StdArchive.h"
#include "IsPOD.h"

struct TRGB;
struct TRGBA;
struct TColor {
	// The PC order, from the 4-argument constructor (0x11137640); the X360 PDB records a, r, g, b.
	unsigned char b; /* +0x000 */
	unsigned char g; /* +0x001 */
	unsigned char r; /* +0x002 */
	unsigned char a; /* +0x003 */
	unsigned int Data() const; // stdcolor.h:34
	unsigned int& Data(); // stdcolor.h:33
	TColor(const TRGB& pSrc); // stdcolor.h:358
	TColor(const TRGBA& pSrc) { Set(pSrc); } // stdcolor.h:344
	TColor(const TColor& pSrc); // stdcolor.h:40
	TColor(unsigned char pR, unsigned char pG, unsigned char pB); // stdcolor.h:39
	TColor(unsigned char pA, unsigned char pR, unsigned char pG, unsigned char pB) { a = pA; r = pR; g = pG; b = pB; } // stdcolor.h:38
	TColor(unsigned int color); // stdcolor.h:37
	TColor() {} // stdcolor.h:36
	void Set(unsigned int col); // stdcolor.h:95
	void Set(const TRGB& pSrc); // stdcolor.h:363
	void Set(const TRGBA& pSrc); // stdcolor.h:349
	void Set(const TColor&);
	void Set(unsigned char pR, unsigned char pG, unsigned char pB) { a = 255; r = pR; g = pG; b = pB; } // stdcolor.h:44
	void Set(unsigned char pA, unsigned char pR, unsigned char pG, unsigned char pB) { a = pA; r = pR; g = pG; b = pB; } // stdcolor.h:43
	bool operator==(const TColor& pSrc) const; // stdcolor.h:48
	bool operator!=(const TColor& pSrc) const; // stdcolor.h:49
	void SetTwoHighBytes(const unsigned short);
	TColor operator+(const TColor&) const;
	TColor& operator+=(const TColor&);
	TColor operator-(const TColor&) const;
	TColor& operator-=(const TColor&);
	TColor operator*(const TColor&) const;
	TColor& operator*=(const TColor&);
	unsigned int GetUlong() const; // stdcolor.h:96
	static const TColor Black();
	static const TColor White(); // stdcolor.h:118
protected:
	static unsigned char Cap(unsigned int);
	static unsigned char Floor(unsigned int);
}; // sizeof 0x4

struct TColor;
struct TRGBAI;
struct TRGBA;
struct TArchive;
struct TRGB {
	float r; /* +0x000 */
	float g; /* +0x004 */
	float b;
	TRGB() { r = 1.0f; g = 1.0f; b = 1.0f; } // stdcolor.h:136
	TRGB(const TRGB& source) { r = source.r; g = source.g; b = source.b; } // stdcolor.h:137
	TRGB(const TRGBA& source); // stdcolor.h:382
	TRGB(const TRGBAI&);
	TRGB(float _r, float _g, float _b) { r = _r; g = _g; b = _b; } // stdcolor.h:140
	TRGB(unsigned short);
	TRGB(unsigned int); /* +0x008 */
	TRGB(const TColor& tcColor); // stdcolor.h:143
	void Set(const TRGB&);
	void Set(float _r, float _g, float _b); // stdcolor.h:146
	void Set(unsigned short nColor); // stdcolor.h:147
	void Set(unsigned int nColor); // stdcolor.h:148
	void Set(const TColor& tcColor); // stdcolor.h:150
	void Cap();
	void Clamp(); // stdcolor.h:158
	unsigned short ConvertToShort() const; // stdcolor.h:160
	unsigned int ConvertToLong() const; // stdcolor.h:161
	bool operator==(const TRGB& other) const { return r == other.r && g == other.g && b == other.b; } // stdcolor.h:163
	bool operator!=(const TRGB& other) const { return r != other.r || g != other.g || b != other.b; } // stdcolor.h:164
	TRGB& operator+=(const TRGB&);
	TRGB& operator+=(float);
	TRGB& operator-=(const TRGB&);
	TRGB& operator-=(float);
	TRGB& operator*=(const TRGB&);
	TRGB& operator*=(float fMul); // stdcolor.h:173
	TRGB& operator/=(const TRGB&);
	TRGB& operator/=(float);
	TRGB operator+(const TRGB& rgbColor) const; // stdcolor.h:176
	TRGB operator+(float) const;
	TRGB operator-(const TRGB& rgbColor) const; // stdcolor.h:177
	TRGB operator-(float) const;
	TRGB operator*(const TRGB&) const;
	TRGB operator*(float fMul) const; // stdcolor.h:183
	TRGB operator/(const TRGB&) const;
	TRGB operator/(float fDiv) const { return TRGB(r / fDiv, g / fDiv, b / fDiv); } // FUNCTION: SHH 0x10366e80
	void SerializeShort(TArchive& aArchive); // stdcolor.cpp:21
	void SerializeLong(TArchive& aArchive); // stdcolor.cpp:28
	void Serialize3Byte(TArchive& aArchive); // stdcolor.cpp:35
}; // sizeof 0xC

struct TRGB;
struct TColor;
struct TRGBA {
	float a; /* +0x000 */
	float r; /* +0x004 */
	float g; /* +0x008 */
	float b; /* +0x00C */
	TRGBA(const TRGB& src) { r = src.r; g = src.g; b = src.b; a = 1.0f; } // stdcolor.h:213
	TRGBA(float pA, float pR, float pG, float pB) { r = pR; g = pG; b = pB; a = pA; } // stdcolor.h:212
	TRGBA(const TRGBA& pSrc); // stdcolor.h:211
	TRGBA(const TColor& pSrc); // stdcolor.h:210
	TRGBA(unsigned int);
	TRGBA() {} // stdcolor.h:208
	void Set(const TRGB&);
	void Set(float pA, float pR, float pG, float pB) { r = pR; g = pG; b = pB; a = pA; } // stdcolor.h:217
	void Set(const TRGBA& pSrc) { r = pSrc.r; g = pSrc.g; b = pSrc.b; a = pSrc.a; } // stdcolor.h:216
	void Set(const TColor& pSrc); // stdcolor.h:215
	void Set(unsigned int);
	void Cap();
	void Clamp(); // stdcolor.h:221
	unsigned int ToLong() const;
	bool operator==(const TRGBA& other) const { return a == other.a && r == other.r && g == other.g && b == other.b; } // stdcolor.h:231
	bool operator!=(const TRGBA& other) const { return a != other.a || r != other.r || g != other.g || b != other.b; } // stdcolor.h:232
	TRGBA& operator+=(float);
	TRGBA& operator+=(const TRGBA& rgbColor); // stdcolor.h:234
	TRGBA& operator-=(float);
	TRGBA& operator-=(const TRGBA&);
	TRGBA& operator*=(float fMul); // stdcolor.h:241
	TRGBA& operator*=(const TRGBA&);
	TRGBA& operator/=(float);
	TRGBA& operator/=(const TRGBA&);
	TRGBA operator+(float) const;
	TRGBA operator+(const TRGBA& rgbColor) const; // stdcolor.h:244
	TRGBA operator-(float) const;
	TRGBA operator-(const TRGBA& rgbColor) const; // stdcolor.h:245
	TRGBA operator*(float fMul) const; // stdcolor.h:251
	TRGBA operator*(const TRGBA&) const;
	TRGBA operator/(float fDiv) const; // stdcolor.h:252
	TRGBA operator/(const TRGBA&) const;
	static const TColor Black(); // stdcolor.h:257
	static const TColor White(); // stdcolor.h:258
	static void CapColorsAbove(int, TRGBA*);
	static void CapColors(int, TRGBA*);
}; // sizeof 0x10

// stdcolor.h:382, emitted out of line at 0x10eba7e0 (SHV_IPointSpline.obj)
inline TRGB::TRGB(const TColor& tcColor)
{
	Set(tcColor);
}

inline TRGB::TRGB(const TRGBA& source) // FUNCTION: SHH 0x10eba7e0
{
	r = source.r;
	g = source.g;
	b = source.b;
}

TArchive& operator<<(TArchive& aArchive, TRGB& rgb);

// StdColor.cpp
extern const TRGBA g_colorRed;
extern const TRGBA g_colorGreen;
extern const TRGBA g_colorBlue;
extern const TRGBA g_colorWhite;
extern const TRGBA g_colorBlack;
extern const TRGBA g_colorYellow;
extern const TRGBA g_colorCyan;
extern const TRGBA g_colorMagenta;


inline void TRGB::Set(float _r, float _g, float _b) // FUNCTION: SHH 0x10c944e0
{
	r = _r;
	g = _g;
	b = _b;
}

inline void TRGB::Set(unsigned short nColor) // FUNCTION: SHH 0x10c94510
{
	r = (nColor >> 11) / 31.0f;
	// NOTE: The original masks green with 0x2f.
	g = ((nColor >> 5) & 0x2f) / 63.0f;
	b = (nColor & 0x1f) / 31.0f;
}

inline void TRGB::Set(unsigned int nColor) // FUNCTION: SHH 0x10c94580
{
	r = (nColor >> 16) / 255.0f;
	g = ((nColor >> 8) & 0xff) / 255.0f;
	b = (nColor & 0xff) / 255.0f;
}

inline void TRGB::Set(const TColor& tcColor) // FUNCTION: SHH 0x102887f0
{
	const float scale = 1.0f / 255.0f;
	r = tcColor.r * scale;
	g = tcColor.g * scale;
	b = tcColor.b * scale;
}

inline TRGB TRGB::operator+(const TRGB& rgbColor) const
{
	return TRGB(r + rgbColor.r, g + rgbColor.g, b + rgbColor.b);
}

inline TRGB TRGB::operator-(const TRGB& rgbColor) const
{
	return TRGB(r - rgbColor.r, g - rgbColor.g, b - rgbColor.b);
}

inline TRGB TRGB::operator*(float fMul) const // FUNCTION: SHH 0x10297710
{
	return TRGB(r * fMul, g * fMul, b * fMul);
}

inline unsigned short TRGB::ConvertToShort() const // FUNCTION: SHH 0x10c945f0
{
	unsigned short nRed = static_cast<unsigned short>(r * 31.0f);
	unsigned short nGreen = static_cast<unsigned short>(g * 63.0f);
	unsigned short nBlue = static_cast<unsigned short>(b * 31.0f);
	return ((nRed * 64 + nGreen) * 32) + nBlue;
}

inline unsigned int TRGB::ConvertToLong() const // FUNCTION: SHH 0x10c94650
{
	return ((((0xff00 + static_cast<unsigned int>(r * 255.0f)) << 8)
		+ static_cast<unsigned int>(g * 255.0f)) << 8)
		+ static_cast<unsigned int>(b * 255.0f);
}

void cvtColorSource(TColor* dstColors, TRGBA* srcColors, int ColorCount);

inline const TColor TColor::Black()
{
	return TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f));
}

inline const TColor TColor::White()
{
	return TColor(255, 255, 255, 255);
}

inline unsigned int TColor::GetUlong() const
{
	return reinterpret_cast<const unsigned int&>(*this);
}

inline void TColor::Set(unsigned int col)
{
	reinterpret_cast<unsigned int&>(*this) = col;
}

inline TColor::TColor(unsigned int color)
{
	Set(color);
}

inline bool TColor::operator==(const TColor& pSrc) const
{
	return pSrc.GetUlong() == GetUlong();
}

inline bool TColor::operator!=(const TColor& pSrc) const
{
	return pSrc.GetUlong() != GetUlong();
}

inline TColor::TColor(const TRGB& pSrc)
{
	Set(pSrc);
}

inline void TColor::Set(const TRGB& pSrc) // FUNCTION: SHH 0x100beb70
{
	unsigned int conv;

	conv = (unsigned int)(pSrc.r * 255.0f);
	if (conv > 255) r = 255;
	else r = (unsigned char)conv;
	conv = (unsigned int)(pSrc.g * 255.0f);
	if (conv > 255) g = 255;
	else g = (unsigned char)conv;
	conv = (unsigned int)(pSrc.b * 255.0f);
	if (conv > 255) b = 255;
	else b = (unsigned char)conv;
	a = 255;
}

inline void TColor::Set(const TRGBA& pSrc) // FUNCTION: SHH 0x100bec90
{
	unsigned int conv;

	conv = (unsigned int)(pSrc.a * 255.0f);
	if (conv > 255) a = 255;
	else a = (unsigned char)conv;
	conv = (unsigned int)(pSrc.r * 255.0f);
	if (conv > 255) r = 255;
	else r = (unsigned char)conv;
	conv = (unsigned int)(pSrc.g * 255.0f);
	if (conv > 255) g = 255;
	else g = (unsigned char)conv;
	conv = (unsigned int)(pSrc.b * 255.0f);
	if (conv > 255) b = 255;
	else b = (unsigned char)conv;
}

inline TRGBA::TRGBA(const TColor& pSrc) // FUNCTION: SHH 0x100bee00
	: a(pSrc.a * (1.0f / 255.0f)), r(pSrc.r * (1.0f / 255.0f)),
	  g(pSrc.g * (1.0f / 255.0f)), b(pSrc.b * (1.0f / 255.0f))
{
}

inline void TRGBA::Set(const TColor& pSrc) // FUNCTION: SHH 0x100beec0
{
	a = pSrc.a * (1.0f / 255.0f);
	r = pSrc.r * (1.0f / 255.0f);
	g = pSrc.g * (1.0f / 255.0f);
	b = pSrc.b * (1.0f / 255.0f);
}

inline TArchive& operator<<(TArchive& aArchive, TColor& aColor) // FUNCTION: SHH 0x100bef80
{
	unsigned int tmp = aColor.GetUlong();

	aArchive.LabelBegin("TColor");
	aArchive << tmp;
	aArchive.LabelEnd();
	if (aArchive.IsReading())
		aColor.Set(tmp);
	return aArchive;
}

inline TRGBA::TRGBA(const TRGBA& pSrc)
{
	r = pSrc.r;
	g = pSrc.g;
	b = pSrc.b;
	a = pSrc.a;
}


inline void TRGB::Clamp() // FUNCTION: SHH 0x100f4c10
{
	if (r > 1.0)
		r = 1.0f;
	else if (r < 0.0)
		r = 0.0f;

	if (g > 1.0)
		g = 1.0f;
	else if (g < 0.0)
		g = 0.0f;

	if (b > 1.0)
		b = 1.0f;
	else if (b < 0.0)
		b = 0.0f;
}

inline TRGB& TRGB::operator*=(float fMul) // FUNCTION: SHH 0x10e5bd30
{
	r *= fMul;
	g *= fMul;
	b *= fMul;
	return *this;
}

inline void TRGBA::Clamp()
{
	if (a > 1.0)
		a = 1.0f;
	else if (a < 0.0)
		a = 0.0f;

	if (r > 1.0)
		r = 1.0f;
	else if (r < 0.0)
		r = 0.0f;

	if (g > 1.0)
		g = 1.0f;
	else if (g < 0.0)
		g = 0.0f;

	if (b > 1.0)
		b = 1.0f;
	else if (b < 0.0)
		b = 0.0f;
}

inline TRGBA& TRGBA::operator*=(float fMul)
{
	a *= fMul;
	r *= fMul;
	g *= fMul;
	b *= fMul;
	return *this;
}

inline TArchive& operator<<(TArchive& archive, TRGB& rgb) { archive << rgb.r << rgb.g << rgb.b; return archive; }
TArchive& operator<<(TArchive& aArchive, TRGBA& rgbaColor);

// TColor stores one packed pixel in the order b, g, r, a.
inline unsigned int& TColor::Data()
{
	return *reinterpret_cast<unsigned int*>(&b);
}

inline unsigned int TColor::Data() const
{
	return *reinterpret_cast<const unsigned int*>(&b);
}

inline TColor::TColor(const TColor& pSrc)
{
	Data() = pSrc.Data();
}

namespace opt
{
	template <> struct IsPOD<TColor> : public detail::IsPODTrue {};
	template <> struct IsPOD<TRGB> : public detail::IsPODTrue {};
}
inline TRGBA& TRGBA::operator+=(const TRGBA& rgbColor) // FUNCTION: SHH 0x1026c9a0
{
	a += rgbColor.a;
	r += rgbColor.r;
	g += rgbColor.g;
	b += rgbColor.b;
	return *this;
}

inline TRGBA TRGBA::operator-(const TRGBA& rgbColor) const // FUNCTION: SHH 0x1026ca50
{
	return TRGBA(a - rgbColor.a, r - rgbColor.r, g - rgbColor.g, b - rgbColor.b);
}

inline TRGBA TRGBA::operator+(const TRGBA& rgbColor) const // FUNCTION: SHH 0x1075af90
{
	return TRGBA(a + rgbColor.a, r + rgbColor.r, g + rgbColor.g, b + rgbColor.b);
}

inline TRGBA TRGBA::operator*(float fMul) const // FUNCTION: SHH 0x1026cb40
{
	return TRGBA(a * fMul, r * fMul, g * fMul, b * fMul);
}

inline TRGBA TRGBA::operator/(float fDiv) const // FUNCTION: SHH 0x10ced820
{
	return TRGBA(a / fDiv, r / fDiv, g / fDiv, b / fDiv);
}

struct TRGBAI
{
	float a;
	float r;
	float g;
	float b;
	float i;
};

inline TArchive& operator<<(TArchive& aArchive, TRGBA& rgbaColor) // FUNCTION: SHH 0x1077f200
{
	aArchive.LabelBegin("TRGBA");
	aArchive << rgbaColor.a << rgbaColor.r << rgbaColor.g << rgbaColor.b;
	aArchive.LabelEnd();
	return aArchive;
}
inline const TColor TRGBA::Black() { return TColor(TRGBA(0.0f, 0.0f, 0.0f, 0.0f)); }
#endif
