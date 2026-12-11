#ifndef RNDFONT_H
#define RNDFONT_H

#include "Rnd2DPrim.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathVector.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRGBA;
struct TRndTexture;
struct TRndCamera;
struct TRndMaterial;

struct TCharCoords
{
	TCharCoords();
	TCharCoords(int c0, int c1, int c2, int c3)
	{
		coords[0] = static_cast<unsigned short>(c0);
		coords[1] = static_cast<unsigned short>(c1);
		coords[2] = static_cast<unsigned short>(c2);
		coords[3] = static_cast<unsigned short>(c3);
	}
	int operator[](int i) const { return coords[i]; }
private:
	unsigned short coords[4];
};

struct TRndFont
{
	~TRndFont(); // rndfont.cpp:333
	TRndFont(TResource<TRndTexture>& pTexture, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine); // rndfont.cpp:395
	TRndFont(TResource<TRndTexture>& pTexture, const char* pFilename, float masterScale); // rndfont.cpp:403
private:
	TRndFont(const TRndFont&);
public:
	const TResource<TRndTexture>& Texture() const;
	float CharWidth() const;
	float CharHeight() const;
	float Kerning() const;
	int NumChars() const;
	int CharIndexByUnicode(unsigned short c) const;
	float ExactCharWidthByIndex(int charIndex) const;
	typedef float TUV[4];
	const float (&NormalizedUVsByIndex(int charIndex) const)[4];
	struct TUnicodeMap;
	static void DestroyDefault(); // rndfont.cpp:477
	static TRndFont* CreateDefault(TResource<TRndTexture>& pTexture); // rndfont.cpp:488
	static void LoadSelectDefault(); // rndfont.cpp:493
	static void PushFont(void* handle) { s_lastFont = s_currentFont; SetFont(handle); }
	static void PopFont() { SetFont(s_lastFont); }
	static bool SetFont(void* fontHandle); // rndfont.cpp:517
	static bool SetDefault(void* fontHandle); // rndfont.cpp:548
	static void SetRenderList(const int);
	static float GetDesiredScaleX(void* fontHandle, int desiredCharWidth); // rndfont.cpp:556
	static float GetDesiredScaleY(void* fontHandle, int desiredCharHeight); // rndfont.cpp:573
	static float GetHeight(void* fontHandle, float scaleY); // rndfont.cpp:589
	static float GetStringWidth(void* fontHandle, const unsigned short* string, float scaleX); // rndfont.cpp:604
	static float GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX); // rndfont.cpp:630
	static void Init(); // rndfont.cpp:365
	static void ShutDown(); // rndfont.cpp:379
	static bool DrawString(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList); // rndfont.cpp:761
	static bool DrawStringList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor, float, float, int, int); // rndfont.cpp:767
	static bool DrawASCIIString(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList); // rndfont.cpp:778
	static bool DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor, float, float, int, int); // rndfont.cpp:784
	static bool DrawStringAbsolute(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList); // rndfont.cpp:797
	static bool DrawStringAbsoluteList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor, float, float, int, int); // rndfont.cpp:803
	static bool DrawASCIIStringAbsolute(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList); // rndfont.cpp:814
	static bool DrawASCIIStringAbsoluteList(float x, float y, int yDelta, const char** string, int nString, TColor, float, float, int, int); // rndfont.cpp:820
	static void DebugText(float x, float y, const char* szStr, TColor color, float scale) { DrawASCIIStringAbsolute(x, y, szStr, color, scale, scale, -1, -1); }
	static void DebugText3D(TRndCamera* pCamera, int nMessages, const char** messages, const TVector& position, const TRGBA& color); // rndfont.cpp:833
	static void DebugText3D(TRndCamera* pCamera, const char* message, const TVector& position, const TRGBA& color) { DebugText3D(pCamera, 1, &message, position, color); } // rndfont.h:118
private:
	static const int m_asciiMapSize = 128;
	TRndFont& operator=(const TRndFont&);
	TResource<TRndTexture> m_pTexture;
	float m_Kerning;
	unsigned int m_id;
	float m_MasterScale;
	int m_charWidth;
	int m_charHeight;
	struct TNormalizedCharCoords
	{
		TNormalizedCharCoords(const TCharCoords& c, int imageWidth, int imageHeight); // rndfont.cpp:244
		float coords[4];
	};
	const TRndFont::TUnicodeMap* m_unicodeMap;
	unsigned char m_asciiMap[128];
	TArray<TRndFont::TNormalizedCharCoords> m_normalizedCharCoords;
	TArray<char> m_naturalCharWidths;
	void Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, int numCharsPerLine); // rndfont.cpp:266
	void Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, TCharCoords* characterUV, const unsigned short* characterMap); // rndfont.cpp:302
	void CreateFontMaterial(); // rndfont.cpp:343
	int UnicodeCharLookup(unsigned short c) const;
	template <class T>
	bool RenderString(const TVector2& position, const T* string, const TColor& color, float scaleX, float scaleY, int nChars, eRndCoordSystem coordSystem, int renderList);
	static TResource<TRndMaterial> s_pMaterial;
	static TRndFont* s_defaultFont;
	static TRndFont* s_currentFont;
	static TRndFont* s_lastFont;
	static TArray<TRndFont *> s_fonts;
	static int s_currentRenderList;
};

inline float TRndFont::CharWidth() const { return m_charWidth * m_MasterScale; }
inline float TRndFont::CharHeight() const { return m_charHeight * m_MasterScale; }
inline float TRndFont::Kerning() const { return m_Kerning * m_MasterScale; }
inline int TRndFont::CharIndexByUnicode(unsigned short c) const
{
	if (c < m_asciiMapSize)
		return m_asciiMap[c];
	else
		return UnicodeCharLookup(c);
}
inline const TRndFont::TUV& TRndFont::NormalizedUVsByIndex(int charIndex) const
{
	return m_normalizedCharCoords[charIndex].coords;
}
inline float TRndFont::ExactCharWidthByIndex(int charIndex) const
{
	return m_naturalCharWidths[charIndex] * m_MasterScale;
}

#endif
