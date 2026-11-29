#ifndef STDCOLOR_H
#define STDCOLOR_H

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
	void Set(unsigned char pR, unsigned char pG, unsigned char pB); // stdcolor.h:44
	void Set(unsigned char pA, unsigned char pR, unsigned char pG, unsigned char pB); // stdcolor.h:43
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
	float b; /* +0x008 */
	TRGB(const TColor& tcColor); // stdcolor.h:143
	TRGB(unsigned int);
	TRGB(unsigned short);
	TRGB(float _r, float _g, float _b) { r = _r; g = _g; b = _b; } // stdcolor.h:140
	TRGB(const TRGBAI&);
	TRGB(const TRGBA& source); // stdcolor.h:382
	TRGB(const TRGB& source); // stdcolor.h:137
	TRGB(); // stdcolor.h:136
	void Set(const TColor& tcColor); // stdcolor.h:150
	void Set(unsigned int nColor); // stdcolor.h:148
	void Set(unsigned short nColor); // stdcolor.h:147
	void Set(float _r, float _g, float _b); // stdcolor.h:146
	void Set(const TRGB&);
	void Cap();
	void Clamp(); // stdcolor.h:158
	unsigned short ConvertToShort() const; // stdcolor.h:160
	unsigned int ConvertToLong() const; // stdcolor.h:161
	bool operator==(const TRGB& other) const; // stdcolor.h:163
	bool operator!=(const TRGB& other) const; // stdcolor.h:164
	TRGB& operator+=(float);
	TRGB& operator+=(const TRGB&);
	TRGB& operator-=(float);
	TRGB& operator-=(const TRGB&);
	TRGB& operator*=(float fMul); // stdcolor.h:173
	TRGB& operator*=(const TRGB&);
	TRGB& operator/=(float);
	TRGB& operator/=(const TRGB&);
	TRGB operator+(float) const;
	TRGB operator+(const TRGB& rgbColor) const; // stdcolor.h:176
	TRGB operator-(float) const;
	TRGB operator-(const TRGB& rgbColor) const; // stdcolor.h:177
	TRGB operator*(float fMul) const; // stdcolor.h:183
	TRGB operator*(const TRGB&) const;
	TRGB operator/(float fDiv) const; // stdcolor.h:184
	TRGB operator/(const TRGB&) const;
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
	TRGBA(const TRGB& src); // stdcolor.h:213
	TRGBA(float pA, float pR, float pG, float pB) { r = pR; g = pG; b = pB; a = pA; } // stdcolor.h:212
	TRGBA(const TRGBA& pSrc); // stdcolor.h:211
	TRGBA(const TColor& pSrc); // stdcolor.h:210
	TRGBA(unsigned int);
	TRGBA() {} // stdcolor.h:208
	void Set(const TRGB&);
	void Set(float pA, float pR, float pG, float pB) { r = pR; g = pG; b = pB; a = pA; } // stdcolor.h:217
	void Set(const TRGBA& pSrc); // stdcolor.h:216
	void Set(const TColor& pSrc); // stdcolor.h:215
	void Set(unsigned int);
	void Cap();
	void Clamp(); // stdcolor.h:221
	unsigned int ToLong() const;
	bool operator==(const TRGBA& other) const; // stdcolor.h:231
	bool operator!=(const TRGBA& other) const; // stdcolor.h:232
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
inline TRGB::TRGB(const TRGBA& source)
{
	r = source.r;
	g = source.g;
	b = source.b;
}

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

inline unsigned short TRGB::ConvertToShort() const // STUB: SHH 0x10c945f0 // Optimised RGB565 scaling uses different floating-point scheduling and integer conversions.
{
	int nRed = static_cast<int>(r * 31.0f);
	int nGreen = static_cast<int>(g * 63.0f);
	int nBlue = static_cast<int>(b * 31.0f);
	return ((nRed * 64 + nGreen) * 32) + nBlue;
}

inline unsigned int TRGB::ConvertToLong() const // FUNCTION: SHH 0x10c94650
{
	return ((((0xff00 + static_cast<unsigned int>(r * 255.0f)) << 8)
		+ static_cast<unsigned int>(g * 255.0f)) << 8)
		+ static_cast<unsigned int>(b * 255.0f);
}

void cvtColorSource(TColor* dstColors, TRGBA* srcColors, int ColorCount);

#endif
