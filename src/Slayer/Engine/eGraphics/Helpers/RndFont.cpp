#include "RndFont.h"
#include "StdAssert.h"
#include "../Geometry/RndIMM.h"
#include "../material/RndTexture.h"
#include "StdDynArray.hpp"
#include "../material/RndMaterial_IMM.h"
#include "StdAlg.h"
namespace
{
	struct TUnicodeMapRec
	{
		unsigned short unicode;
		unsigned short index;
		TUnicodeMapRec(unsigned short unicode, unsigned short index) : unicode(unicode), index(index) {}
		bool operator<(const TUnicodeMapRec& other) const { return unicode < other.unicode; }
	};
	struct TUnicodeMapFactory
	{
		~TUnicodeMapFactory();
		const TRndFont::TUnicodeMap* CreateUnicodeMap(int numChars);
		const TRndFont::TUnicodeMap* CreateUnicodeMap(const unsigned short* map, int numChars);
		void DestroyUnicodeMap(const TRndFont::TUnicodeMap* map);
	private:
		TArray<TRndFont::TUnicodeMap*> m_maps;
	};

	// GLOBAL: SHH 0x11dfc7dc
	TUnicodeMapFactory* gpUnicodeMapFactory;

	enum { DEFAULT_FONT_NUM_CHARS = 160, DEFAULT_FONT_CHAR_WIDTH = 15,
		DEFAULT_FONT_CHAR_HEIGHT = 24, DEFAULT_FONT_CHARS_PER_LINE = 16 };
	enum { FONT_PRIMITIVE = 0x41, FONT_VERTICES_PER_GLYPH = 4, FONT_VERTEX_COMPONENTS = 3 };
}
#include "StdTextReader.h"
#include "../VisualHints/RndVisualHint.h"
#include "../../../StdGlobal/EGInterface.h"
#include "../Scene/RndCamera.hpp"
struct TRndFont::TUnicodeMap
{
	bool InitASCIIMap(unsigned char (&asciiMap)[128]) const;
	int Lookup(unsigned short c) const;
	TArray<TUnicodeMapRec> m_map;
	int m_refCounter;
	TUnicodeMap(int numChars);
	TUnicodeMap(const unsigned short*, int);
private:
	void RemapLowerToUpperCase();
};
// GLOBAL: SHH 0x11dfc7d0
TRndFont* TRndFont::s_defaultFont;
// GLOBAL: SHH 0x11dfc7d4
TRndFont* TRndFont::s_currentFont;
// GLOBAL: SHH 0x11dfc7e0
TArray<TRndFont*> TRndFont::s_fonts;
// GLOBAL: SHH 0x11dfc800
TResource<TRndMaterial> TRndFont::s_pMaterial;
// GLOBAL: SHH 0x11900774
int TRndFont::s_currentRenderList = -1;

bool TRndFont::TUnicodeMap::InitASCIIMap(unsigned char (&asciiMap)[128]) const // FUNCTION: SHH 0x10fdee00
{
	std::fill(asciiMap, asciiMap + TRndFont::m_asciiMapSize, 0);
	int count = 0;
	for (int recIdx = 0, nChars = m_map.Length(); recIdx < nChars; ++recIdx)
	{
		const TUnicodeMapRec& rec = m_map.At(recIdx);
		if (rec.unicode < TRndFont::m_asciiMapSize)
		{
			unsigned short i = rec.index;
			ASSERT(i<TRndFont::m_asciiMapSize && i<256);
			asciiMap[rec.unicode] = static_cast<unsigned char>(i);
			++count;
		}
	}
	return count == m_map.Length();
}
inline int TRndFont::TUnicodeMap::Lookup(unsigned short c) const // FUNCTION: SHH 0x10fded20
{
	const TUnicodeMapRec* p = std::lower_bound(m_map.Begin(), m_map.End(), TUnicodeMapRec(c, 0));
	if (m_map.End() != p && p->unicode == c)
	{
		return p->index;
	}
	else return 0;
}







inline TRndFont::TUnicodeMap::TUnicodeMap(int numChars) // FUNCTION: SHH 0x10fdf110
{
	m_refCounter = 1;
	m_map.Reserve(numChars);
	for (int i = 0, c = ' '; i != numChars; ++i, ++c)
		m_map.Add(TUnicodeMapRec(static_cast<unsigned short>(c), static_cast<unsigned short>(i)));
	RemapLowerToUpperCase();
}










inline void TRndFont::TUnicodeMap::RemapLowerToUpperCase() // STUB: SHH 0x10fdf220 // Instructions agree; the frame is 0x178 against 0x148 (declined-inline reservation, likely the std::lower_bound depth inside Lookup).
{
	static const unsigned short s_pRemap[][2] =
	{
		{ L'a', L'A' }, { L'b', L'B' }, { L'c', L'C' }, { L'd', L'D' },
		{ L'e', L'E' }, { L'f', L'F' }, { L'g', L'G' }, { L'h', L'H' },
		{ L'i', L'I' }, { L'j', L'J' }, { L'k', L'K' }, { L'l', L'L' },
		{ L'm', L'M' }, { L'n', L'N' }, { L'o', L'O' }, { L'p', L'P' },
		{ L'q', L'Q' }, { L'r', L'R' }, { L's', L'S' }, { L't', L'T' },
		{ L'u', L'U' }, { L'v', L'V' }, { L'w', L'W' }, { L'x', L'X' },
		{ 0x0079, 0x0059 }, { 0x007a, 0x005a }, { 0x00e0, 0x00c0 }, { 0x00e1, 0x00c1 },
		{ 0x00e2, 0x00c2 }, { 0x00e3, 0x00c3 }, { 0x00e4, 0x00c4 }, { 0x00e8, 0x00c8 },
		{ 0x00e9, 0x00c9 }, { 0x00ea, 0x00ca }, { 0x00eb, 0x00cb }, { 0x00ec, 0x00cc },
		{ 0x00ed, 0x00cd }, { 0x00ee, 0x00ce }, { 0x00ef, 0x00cf }, { 0x00f2, 0x00d2 },
		{ 0x00f3, 0x00d3 }, { 0x00f4, 0x00d4 }, { 0x00f5, 0x00d5 }, { 0x00f6, 0x00d6 },
		{ 0x00f9, 0x00d9 }, { 0x00fa, 0x00da }, { 0x00fb, 0x00db }, { 0x00fc, 0x00dc },
		{ 0x00e7, 0x00c7 }, { 0x00f1, 0x00d1 }, { 0x0092, 0x0027 }, { 0x00b0, 0x00ba },
	};
	TArray<TUnicodeMapRec> lowercaseRemap;
	lowercaseRemap.Reserve(m_map.Length());
	for (int j = 0; j < static_cast<int>(sizeof(s_pRemap) / sizeof(s_pRemap[0])); ++j)
	{
		unsigned short lower = s_pRemap[j][0];
		if (!Lookup(lower))
		{
			unsigned short upper = s_pRemap[j][1];
			int upperIndex = Lookup(upper);
			if (upperIndex)
				lowercaseRemap.Add(TUnicodeMapRec(lower, static_cast<unsigned short>(upperIndex)));
		}
	}
	m_map.Reserve(m_map.Length() + lowercaseRemap.Length());
	Std::Copy(lowercaseRemap.Begin(), lowercaseRemap.End(), Std::Inserter(m_map, m_map.End()));

	Std::Sort(m_map.Begin(), m_map.End());
}




















inline const TRndFont::TUnicodeMap* TUnicodeMapFactory::CreateUnicodeMap(int numChars) // FUNCTION: SHH 0x10fdef60
{
	for (int i = 0, end = m_maps.Length(); i != end; ++i)
	{
		TRndFont::TUnicodeMap& map = *m_maps.At(i);
		const TArray<TUnicodeMapRec>& m = map.m_map;
		if (m.Length() != numChars)
			continue;

		int j;
		for (j = 0; j < numChars; ++j)
		{
			const TUnicodeMapRec& r = m[i]; // The original tests the map index in each iteration.
			if (r.unicode != j + ' ')
				break;
		}
		if (j != numChars)
			continue;
		++map.m_refCounter;
		return &map;
	}
	TRndFont::TUnicodeMap* newMap = new TRndFont::TUnicodeMap(numChars);
	m_maps.Add(newMap);
	return newMap;
}




inline void TUnicodeMapFactory::DestroyUnicodeMap(const TRndFont::TUnicodeMap* map) // FUNCTION: SHH 0x10fdf600
{
	for (TRndFont::TUnicodeMap** p = m_maps.Begin(), **end = m_maps.End(); p != end; ++p)
	{
		TRndFont::TUnicodeMap* pMap = *p;
		if (map == pMap)
		{
			if (--pMap->m_refCounter == 0)
			{
				delete pMap;
				m_maps.Erase(p, p + 1);
			}
			return;
		}
	}




















	ASSERT(0);
}

inline TUnicodeMapFactory::~TUnicodeMapFactory() // FUNCTION: SHH 0x10fdf740
{
	for (TRndFont::TUnicodeMap** p = m_maps.Begin(), **end = m_maps.End(); p != end; ++p)
		delete *p;
}




TRndFont::TNormalizedCharCoords::TNormalizedCharCoords(const TCharCoords& c, int imageWidth, int imageHeight) // FUNCTION: SHH 0x10fdc480
{
	coords[0] = (static_cast<float>(c[0]) + 0.5f) / static_cast<float>(imageWidth);
	coords[1] = (static_cast<float>(c[1]) + 0.5f) / static_cast<float>(imageHeight);
	coords[2] = (static_cast<float>(c[2]) + 1.5f) / static_cast<float>(imageWidth);
	coords[3] = (static_cast<float>(c[3]) + 1.5f) / static_cast<float>(imageHeight);
	ASSERT(coords[0]>=0.0f && coords[0]<1.004f);
	ASSERT(coords[1]>=0.0f && coords[1]<1.004f);
	ASSERT(coords[2]>=0.0f && coords[2]<1.004f);
	ASSERT(coords[3]>=0.0f && coords[3]<1.004f);
}


int TRndFont::UnicodeCharLookup(unsigned short c) const // FUNCTION: SHH 0x10fdc6b0
{
	if (m_unicodeMap)
		return m_unicodeMap->Lookup(c);
	return 0;
}



void TRndFont::Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, int numCharsPerLine) // STUB: SHH 0x10fdc6e0 // The fixed-grid UV temporaries and declined inline frame still differ.
{
	if (!pTexture.IsPtrValid())
		return;
	m_pTexture = pTexture;
	m_Kerning = kerning;
	m_MasterScale = masterScale;
	m_charWidth = charWidth;
	m_charHeight = charHeight;
	m_id = id;
	m_unicodeMap = gpUnicodeMapFactory->CreateUnicodeMap(numChars);
	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);
	int i = 0;
	unsigned short c = ' '; // Retail increments the character code while indexing the atlas by i.
	int height = pTexture->Height();
	int width = pTexture->Width();
	for (int h = 0; h < height; h += charHeight)
	{
		for (int w = 0, nc = 0; i != numChars && nc != numCharsPerLine; w += charWidth, ++nc, ++i, ++c)
		{
			m_normalizedCharCoords.Add(TNormalizedCharCoords(TCharCoords(w, h, w + charWidth - 1, h + charHeight - 1), width, height));

			m_naturalCharWidths.Add(static_cast<char>(charWidth));
		}
	}
	if (m_unicodeMap->InitASCIIMap(m_asciiMap))
	{
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
		m_unicodeMap = 0;
	}
	s_fonts.Add(this);
}



void TRndFont::Set(TResource<TRndTexture>& pTexture, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, TCharCoords* characterUV, const unsigned short* characterMap) // STUB: SHH 0x10fdc970 // The declined inline frame still differs.
{
	if (!m_pTexture.IsPtrValid()) // Retail tests the current texture before assigning the supplied one.
		return;
	m_pTexture = pTexture;
	m_Kerning = kerning;
	m_MasterScale = masterScale;
	m_charWidth = charWidth;
	m_charHeight = charHeight;
	m_id = id;
	m_unicodeMap = gpUnicodeMapFactory->CreateUnicodeMap(numChars);
	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);
	int i = 0;
	int c = ' '; // Retail increments the character code while indexing the imported coordinates by i.
	int width = pTexture->Width();
	int height = pTexture->Height();
	for (; i != numChars; ++i, ++c)
	{
		const TCharCoords& uv = characterUV[i];
		m_normalizedCharCoords.Add(TNormalizedCharCoords(uv, width, height));
		m_naturalCharWidths.Add(static_cast<char>(uv[2] - uv[0] + 1));
	}
	if (m_unicodeMap->InitASCIIMap(m_asciiMap))
	{
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
		m_unicodeMap = 0;
	}
	s_fonts.Add(this);
}

TRndFont::~TRndFont() // STUB: SHH 0x10fdcbb0 // Every instruction agrees; the declined DestroyUnicodeMap reserves 48 bytes here against retail's 24.
{
	if (m_unicodeMap)
		gpUnicodeMapFactory->DestroyUnicodeMap(m_unicodeMap);
	s_fonts.Erase(std::find(s_fonts.Begin(), s_fonts.End(), this));

}



inline void TRndFont::CreateFontMaterial() // FUNCTION: SHH 0x10fdf830
{
	if (!s_pMaterial.IsPtrValid())
	{
		s_pMaterial.Allocate(new TRndMaterial_IMM, RESOURCETYPE_MATERIAL);

		s_pMaterial->SetNumTextures(1);
		s_pMaterial->SetTexture(0, TRndTexture::CreateFromAsset("white"));
		s_pMaterial->m_alphaTestThreshold = 0.0f;
		s_pMaterial->m_alphaTestMode = RND_ALPHATEST_GREATER;
		s_pMaterial->m_zTest = false;
		s_pMaterial->m_zWrite = false;
		s_pMaterial->m_backfaceCull = false;
		s_pMaterial->m_finalBlendMode = RND_FINALBLEND_ALPHA;
	}
}






void TRndFont::Init() // FUNCTION: SHH 0x10fdccd0
{
	gpUnicodeMapFactory = new TUnicodeMapFactory;
	if (s_defaultFont)
		delete s_defaultFont;

	s_defaultFont = 0;
	s_currentFont = 0;

	s_fonts.SetAllocLength(0);
	SetFont(0);

}

void TRndFont::ShutDown() // FUNCTION: SHH 0x10fdcdc0
{
	s_pMaterial.Free(false);
	if (s_defaultFont)
		delete s_defaultFont;

	s_defaultFont = 0;
	s_currentFont = 0;

	s_fonts.SetAllocLengthAndClear(0);
	delete gpUnicodeMapFactory;
	gpUnicodeMapFactory = 0;

}


TRndFont::TRndFont(TResource<TRndTexture>& pTexture, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine) // FUNCTION: SHH 0x10fdce90 // Font construction needs the retail material helper and initializer frame.
{
	CreateFontMaterial();
	Set(pTexture, kerning, masterScale, s_fonts.Length(), numChars, charWidth, charHeight, numCharsPerLine);

}


TRndFont::TRndFont(TResource<TRndTexture>& pTexture, const char* pFilename, float masterScale) // STUB: SHH 0x10fdcf40 // The text parser's inlined resource accesses and locals still differ.
{

	TTextReaderParams textparams(" ", "", " ", "");
	textparams.bReturnDelimiters = textparams.bReturnSeparators = false;

	TResource<TTextReader> pReader;
	IStandard->base.pIF->Res()->PreCache(pReader, pFilename, RESOURCETYPE_STANDARDTEXT, 0);
	IStandard->base.pIF->Res()->Lock(pReader, &textparams);



	ASSERTMSG(pReader.IsPtrValid(), TString("Couldn't open font helper text file '%s'", pFilename));
	if (!pReader.IsPtrValid())
		return;

	unsigned int iString = 0;
	int imageWidth = AToI(pReader->GetString(iString++));
	int imageHeight = AToI(pReader->GetString(iString++));
	int charWidth = AToI(pReader->GetString(iString++));
	int charHeight = AToI(pReader->GetString(iString++));
	int spaceWidth = AToI(pReader->GetString(iString++)); // Retail consumes the atlas dimensions and space width without using them here.
	int kerning = AToI(pReader->GetString(iString++));

	TArray<unsigned short> characterMap;
	characterMap.Reserve(pReader->nLines);

	TArray<TCharCoords> characterUVs;
	characterUVs.Reserve(pReader->nLines);

	{
		const char* tok = pReader->GetString(iString);
		if (tok[0] != '0' || tok[1] != 'x')
		{
			characterMap.Add(' ');
			int uv0 = AToI(pReader->GetString(iString++));
			int uv1 = AToI(pReader->GetString(iString++));
			int uv2 = AToI(pReader->GetString(iString++));
			int uv3 = AToI(pReader->GetString(iString++));
			characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
		}
	}


	int iLine;
	for (iLine = 0; iLine < pReader->nLines; ++iLine)
		if (pReader->dLine[iLine].indexFirstString == iString)
			break;

	for (; iLine < pReader->nLines; ++iLine)
	{
		if (pReader->dLine[iLine].indexStringCount >= 4)
		{
			int iString = pReader->dLine[iLine].indexFirstString;
			int charIndex = characterMap.Length(); // Retail records the index before appending the character.
			const char* tok = pReader->GetString(iString++);
			if (tok[0] == '0' && tok[1] == 'x')
				characterMap.Add(static_cast<unsigned short>(strtol(tok, 0, 0)));
			else
				characterMap.Add(static_cast<unsigned char>(*tok));
			int uv0 = AToI(pReader->GetString(iString++));
			int uv1 = AToI(pReader->GetString(iString++));
			int uv2 = AToI(pReader->GetString(iString++));
			int uv3 = AToI(pReader->GetString(iString++));
			characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
		}
	}
	CreateFontMaterial();

	Set(pTexture, static_cast<float>(kerning), masterScale, s_fonts.Length(), characterUVs.Length(), charWidth, charHeight, &characterUVs[0], &characterMap[0]);

	IStandard->base.pIF->Res()->Unlock(pReader, false, false);
}

void TRndFont::DestroyDefault() // FUNCTION: SHH 0x10fdd9e0
{
	if (s_defaultFont)
	{
		delete s_defaultFont;
		s_defaultFont = 0;
		s_currentFont = 0;
	}
}


TRndFont* TRndFont::CreateDefault(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x10fdda50
{
	return new TRndFont(pTexture, 0.0f, 1.0f, DEFAULT_FONT_NUM_CHARS, DEFAULT_FONT_CHAR_WIDTH, DEFAULT_FONT_CHAR_HEIGHT, DEFAULT_FONT_CHARS_PER_LINE);
}

void TRndFont::LoadSelectDefault() // FUNCTION: SHH 0x10fddae0
{
	SetFont(0);
}




















bool TRndFont::SetFont(void* fontHandle) // FUNCTION: SHH 0x10fddaf0
{
	if (fontHandle)
	{
		s_currentFont = static_cast<TRndFont*>(fontHandle);
	}
	else
	{
		if (!s_defaultFont && TResourceManager::s_bUseResourceManager)
		{
			Mem_PushCategory("System font", MEMORYGROUP_FIXED_OVERHEAD);
			TString str("%s\\stdfont", "Interface");
			TResource<TRndTexture> resTexture;


			IStandard->base.pIF->Res()->PreCache(resTexture, str, RESOURCETYPE_TEXTURE, 0);

			IStandard->base.pIF->Res()->Lock(resTexture, 0);
			ASSERTMSG(resTexture.IsPtrValid(), TString("Failed to load font file '%s'", *str));
			SetDefault(CreateDefault(resTexture));
			Mem_PopCategory("System font");
		}
		s_currentFont = s_defaultFont;
	}
	return s_currentFont != 0;
}




bool TRndFont::SetDefault(void* fontHandle) // FUNCTION: SHH 0x10fddd40
{
	s_defaultFont = static_cast<TRndFont*>(fontHandle);
	return true;

}


float TRndFont::GetDesiredScaleX(void* fontHandle, int desiredCharWidth) // FUNCTION: SHH 0x10fddd50
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	float scale = static_cast<float>(desiredCharWidth) / pFont->CharWidth();
	return scale;




}

float TRndFont::GetDesiredScaleY(void* fontHandle, int desiredCharHeight) // FUNCTION: SHH 0x10fdddc0
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	float scale = static_cast<float>(desiredCharHeight) / pFont->CharHeight();
	return scale;


}


float TRndFont::GetHeight(void* fontHandle, float scaleY) // FUNCTION: SHH 0x10fdde30
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* pFont = static_cast<const TRndFont*>(fontHandle);
	return pFont->CharHeight() * scaleY;


}


float TRndFont::GetStringWidth(void* fontHandle, const unsigned short* string, float scaleX) // STUB: SHH 0x10fdde80 // The glyph width and kerning helper expansions still differ.
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* font = static_cast<const TRndFont*>(fontHandle);
	float width = 0.0f;
	for (; *string; ++string)
	{
		int charIndex = font->CharIndexByUnicode(*string);
		width += font->ExactCharWidthByIndex(charIndex) + font->Kerning();
	}
	return width * scaleX;








}

float TRndFont::GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX) // STUB: SHH 0x10fddfa0 // The ASCII glyph width and kerning helper expansions still differ.
{
	if (!fontHandle)
	{
		if (!s_defaultFont)
			SetFont(0);
		fontHandle = s_defaultFont;
	}
	const TRndFont* font = static_cast<const TRndFont*>(fontHandle);
	float width = 0.0f;
	for (; *string; ++string)
	{
		int charIndex = font->CharIndexByUnicode(*string);
		width += font->ExactCharWidthByIndex(charIndex) + font->Kerning();
	}
	return width * scaleX;








}















template <class T>
inline bool TRndFont::RenderString(const TVector2& position, const T* string, const TColor& color, float scaleX, float scaleY, int nChars, eRndCoordSystem coordSystem, int renderList) // STUB: SHH 0x10fe1300 // The Unicode immediate-mode glyph loop and inline stream accessors still differ. // STUB: SHH 0x10fe1b70 // The ASCII immediate-mode glyph loop and inline stream accessors still differ.
{
	// Static font drawing can dispatch through a null current font.
	if (!this)
		return false;
	ASSERT(string);
	if (!*string)
		return false;
	if (!nChars)
		return true;

	int numDrawnChars = 0;
	const T* pScan = string;
	for (int i = 0; i != nChars && *pScan; ++pScan, ++i)
	{
		if (*pScan != ' ')
		{
			++numDrawnChars;
		}
	}

	TRndImm::SetMaterial(s_pMaterial);
	if (renderList == -1)
		renderList = s_currentRenderList == -1 ? TRndScene::m_debug2DList : s_currentRenderList;

	if (numDrawnChars)
	{
		TRndImmStreamAPI* pStream = TRndImm::Begin(renderList, FONT_PRIMITIVE, numDrawnChars * FONT_VERTICES_PER_GLYPH, coordSystem, FONT_VERTEX_COMPONENTS);
		if (pStream)
		{
			TRndImm::SetTextureOverride(m_pTexture);
			float posX = position.x;
			float posY = position.y;
			float bottom = posY + CharHeight() * scaleY;
			float spacing = Kerning() * scaleX;
			int numDrawn = 0;
			for (const T* current = string; numDrawn < numDrawnChars; ++current)
			{
				unsigned short c = static_cast<unsigned short>(*current);




				ASSERT(c);
				int glyph = CharIndexByUnicode(c);
				float charWidth = ExactCharWidthByIndex(glyph) * scaleX;
				float right = posX + charWidth;
				if (c != ' ')
				{
					const TUV& uv = NormalizedUVsByIndex(glyph);
					float u0 = uv[0];
					float v0 = uv[1];
					float u1 = uv[2];
					float v1 = uv[3];
					pStream->SetColor(color);
					pStream->SetPosition(posX, posY, 0.0f);
					pStream->SetUV(u0, v0);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(posX, bottom, 0.0f);
					pStream->SetUV(u0, v1);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(right, posY, 0.0f);
					pStream->SetUV(u1, v0);
					pStream->Next();
					pStream->SetColor(color);
					pStream->SetPosition(right, bottom, 0.0f);
					pStream->SetUV(u1, v1);
					pStream->NextAndBreakStrip();
					++numDrawn;
				}
				posX = right + spacing;
			}
			TRndImm::End();
		}
	}
	return true;
}














bool TRndFont::DrawString(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde0c0
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_VIRTUAL, renderList);
}


bool TRndFont::DrawStringList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde110
{
	for (int i = 0; i < nString; ++i)
	{
		DrawString(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}


bool TRndFont::DrawASCIIString(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde190
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_VIRTUAL, renderList);
}


bool TRndFont::DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde1e0
{
	for (int i = 0; i < nString; ++i)
	{
		DrawASCIIString(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}




bool TRndFont::DrawStringAbsolute(float x, float y, const unsigned short* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde260
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_ABSOLUTE, renderList);
}


bool TRndFont::DrawStringAbsoluteList(float x, float y, int yDelta, const unsigned short** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde2b0
{
	for (int i = 0; i < nString; ++i)
	{
		DrawStringAbsolute(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}


bool TRndFont::DrawASCIIStringAbsolute(float x, float y, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde330
{
	return s_currentFont->RenderString(TVector2(x, y), string, color, scaleX, scaleY, nChars, RND2DCOORD_ABSOLUTE, renderList);
}


bool TRndFont::DrawASCIIStringAbsoluteList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars, int renderList) // FUNCTION: SHH 0x10fde380
{
	for (int i = 0; i < nString; ++i)
	{
		DrawASCIIStringAbsolute(x, y, string[i], color, scaleX, scaleY, nChars, renderList);
		y += yDelta;
	}
	return true;
}




void TRndFont::DebugText3D(TRndCamera* pCamera, int nMessages, const char** messages, const TVector& position, const TRGBA& color) // FUNCTION: SHH 0x10fde400
{
	TVector2 screenPos;
	if (pCamera->ProjectWorld2Screen(screenPos, position, false))
	{
		int x = static_cast<int>(screenPos.x);
		int y = static_cast<int>(screenPos.y) - (nMessages * 14) / 2;
		TColor drawColor;
		drawColor.Set(color);
		float scale = 12.0 / GetHeight(0, 1.0f);
		for (int i = 0; i < nMessages; ++i)
		{
			int halfW = static_cast<int>(GetASCIIStringWidth(0, messages[i], scale)) >> 1;
			DrawASCIIStringAbsolute(static_cast<float>(x - halfW), static_cast<float>(y), messages[i], drawColor, scale, scale, -1, -1);
			y += 14;
		}
	}
}












// FUNCTION: SHH 0x10fe07a0 (no PDB evidence: ??0?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAE@XZ)

// FUNCTION: SHH 0x10fe0820 ??1?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAE@XZ

// FUNCTION: SHH 0x10fe0930 (no PDB evidence: ?OnHeapSwitch@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEXXZ)

// FUNCTION: SHH 0x10fe0970 ?OnHeapReset@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEXXZ

// FUNCTION: SHH 0x10fe0a50 ?Add@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEHABUTUnicodeMapRec@?A0x504ec43a@@@Z

// FUNCTION: SHH 0x10fe2950 (no PDB evidence: ?At@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QBEABUTUnicodeMapRec@?A0x504ec43a@@H@Z)

// FUNCTION: SHH 0x10fe2a40 ?SetAllocLength@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEXH@Z

// FUNCTION: SHH 0x10fe2c60 (no PDB evidence: ?Expand@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@AAEXH@Z)

// FUNCTION: SHH 0x10fe2d00 (no PDB evidence: ?MoveToNewBuffer@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@AAEXXZ)

// FUNCTION: SHH 0x10fe36f0 (no PDB evidence: ?Erase@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@QAEXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe37f0 ?Allocate@?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@CAPAUTUnicodeMapRec@?A0x504ec43a@@H@Z

// FUNCTION: SHH 0x10fe3840 (no PDB evidence: ??$_Lower_bound@PBUTUnicodeMapRec@?A0x504ec43a@@U12@H@std@@YAPBUTUnicodeMapRec@?A0x504ec43a@@PBU12@0ABU12@PAH@Z)

// FUNCTION: SHH 0x10fe38f0 (no PDB evidence: ??$_Sort@PAUTUnicodeMapRec@?A0x504ec43a@@H@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0H@Z)

// FUNCTION: SHH 0x10fe3df0 ??4?$insert_iterator@U?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@@Std@@QAEAAV01@ABUTUnicodeMapRec@?A0x504ec43a@@@Z

// FUNCTION: SHH 0x10fe3e40

// FUNCTION: SHH 0x10fe4110 (no PDB evidence: ??$_Unguarded_partition@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YA?AU?$pair@PAUTUnicodeMapRec@?A0x504ec43a@@PAU12@@0@PAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe4510 (no PDB evidence: ??$make_heap@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe45a0 (no PDB evidence: ??$_Median@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@00@Z)

// FUNCTION: SHH 0x10fe4a40 (no PDB evidence: ??$_Insertion_sort1@PAUTUnicodeMapRec@?A0x504ec43a@@U12@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@00@Z)

// FUNCTION: SHH 0x10fe4b40 (no PDB evidence: ??$_Adjust_heap@PAUTUnicodeMapRec@?A0x504ec43a@@HU12@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@HHU12@@Z)

// FUNCTION: SHH 0x10fe4c90 (no PDB evidence: ??$pop_heap@PAUTUnicodeMapRec@?A0x504ec43a@@@std@@YAXPAUTUnicodeMapRec@?A0x504ec43a@@0@Z)

// FUNCTION: SHH 0x10fe4d00 (no PDB evidence: ??$unchecked_copy_backward@PAUTUnicodeMapRec@?A0x504ec43a@@PAU12@@stdext@@YAPAUTUnicodeMapRec@?A0x504ec43a@@PAU12@00@Z)


// Compiler-generated in this object:
// STUB: SHH 0x10fe19c0 // The base visual-hint vtable has conflicting retail access symbols. ??_ETRndVisualHint@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe2100 ??_G?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe2140 ??_G?$TArray@UTUnicodeMapRec@?A0x504ec43a@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe2180 ??_E?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe21c0 ??_E?$TArray@UTCharCoords@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe4f40 ??_E?$TArray@PAUTRndFont@@@@UAEPAXI@Z

// STUB: SHH 0x10fdf9e0 // The texture slot construction or slot initialization frame still differs. ?SetNumTextures@TRndMaterial@@QAEXG@Z
// FUNCTION: SHH 0x10fdfbc0
// FUNCTION: SHH 0x10fdfd00
// FUNCTION: SHH 0x10fdffa0 ??0?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAE@XZ
// FUNCTION: SHH 0x10fe0020 ??1?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAE@XZ
// FUNCTION: SHH 0x10fe0130 ?OnHeapSwitch@?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe0170 ?OnHeapReset@?$TArray@UTNormalizedCharCoords@TRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe0250 ?Add@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEHABUTNormalizedCharCoords@TRndFont@@@Z
// FUNCTION: SHH 0x10fe03d0 ?Add@?$TArray@PAUTRndFont@@@@QAEHABQAUTRndFont@@@Z
// FUNCTION: SHH 0x10fe0530 ?SetAllocLength@?$TArray@PAUTRndFont@@@@QAEXH@Z
// FUNCTION: SHH 0x10fe06e0 ?SetAllocLengthAndClear@?$TArray@PAUTRndFont@@@@QAEXH@Z
template void TArray<TRndFont*>::SetAllocLengthAndClear(int);
// FUNCTION: SHH 0x10fe0ba0 ??0?$TArray@PAUTUnicodeMap@TRndFont@@@@QAE@XZ
// FUNCTION: SHH 0x10fe0c20 ??1?$TArray@PAUTUnicodeMap@TRndFont@@@@UAE@XZ
// FUNCTION: SHH 0x10fe0d10 ?OnHeapSwitch@?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe0d50 ?OnHeapReset@?$TArray@PAUTUnicodeMap@TRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe0e10 ?Add@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEHABQAUTUnicodeMap@TRndFont@@@Z
// FUNCTION: SHH 0x10fe0f70 ??1?$TArray@UTCharCoords@@@@UAE@XZ
template TArray<TCharCoords>::~TArray();
// FUNCTION: SHH 0x10fe1080 ?OnHeapSwitch@?$TArray@UTCharCoords@@@@UAEXXZ
template void TArray<TCharCoords>::OnHeapSwitch();
// FUNCTION: SHH 0x10fe10c0 ?OnHeapReset@?$TArray@UTCharCoords@@@@UAEXXZ
template void TArray<TCharCoords>::OnHeapReset();
// FUNCTION: SHH 0x10fe11a0 ?Add@?$TArray@UTCharCoords@@@@QAEHABUTCharCoords@@@Z
template int TArray<TCharCoords>::Add(const TCharCoords&);
// STUB: SHH 0x10fe1880 ?SetTextureOverride@TRndImm@@SAXAAU?$TResource@UTRndTexture@@@@@Z // The assertion needs its canonical RndImm.hpp definition.
TRndVisualHint* TRndVisualHint::Duplicate() // FUNCTION: SHH 0x10fe19a0
{
	return this;
}
// STUB: SHH 0x10fe1a00 // The canonical immediate-mode texture override and visual-hint virtual declarations are required. ?Duplicate@TRndVisualHintP_Texture@@UAEPAUTRndVisualHint@@XZ
// STUB: SHH 0x10fe1ab0 // The canonical immediate-mode texture override and visual-hint virtual declarations are required. ?Duplicate@TRndVisualHintT_Texture@@UAEPAUTRndVisualHint@@XZ
// FUNCTION: SHH 0x10fe2200 ?At@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QBEABUTNormalizedCharCoords@TRndFont@@H@Z
// FUNCTION: SHH 0x10fe22f0 ?SetAllocLength@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEXH@Z
// FUNCTION: SHH 0x10fe2540 ?Expand@?$TArray@UTNormalizedCharCoords@TRndFont@@@@AAEXH@Z
// FUNCTION: SHH 0x10fe25e0 ?MoveToNewBuffer@?$TArray@UTNormalizedCharCoords@TRndFont@@@@AAEXXZ
// FUNCTION: SHH 0x10fe26d0 ?Erase@?$TArray@PAUTRndFont@@@@QAEXPAPAUTRndFont@@0@Z
// FUNCTION: SHH 0x10fe27b0 ?Expand@?$TArray@PAUTRndFont@@@@AAEXH@Z
// FUNCTION: SHH 0x10fe2850 ?Allocate@?$TArray@PAUTRndFont@@@@CAPAPAUTRndFont@@H@Z
// FUNCTION: SHH 0x10fe28a0 ?MoveToNewBuffer@?$TArray@PAUTRndFont@@@@AAEXXZ
// FUNCTION: SHH 0x10fe2dd0 ?At@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEAAPAUTUnicodeMap@TRndFont@@H@Z
// FUNCTION: SHH 0x10fe2ec0 ?Erase@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEXPAPAUTUnicodeMap@TRndFont@@0@Z
// FUNCTION: SHH 0x10fe2fa0 ?Expand@?$TArray@PAUTUnicodeMap@TRndFont@@@@AAEXH@Z
// FUNCTION: SHH 0x10fe3040 ?MoveToNewBuffer@?$TArray@PAUTUnicodeMap@TRndFont@@@@AAEXXZ
// FUNCTION: SHH 0x10fe30f0 ?At@?$TArray@UTCharCoords@@@@QAEAAUTCharCoords@@H@Z
template TCharCoords& TArray<TCharCoords>::At(int);
// FUNCTION: SHH 0x10fe31e0 ?SetAllocLength@?$TArray@UTCharCoords@@@@QAEXH@Z
template void TArray<TCharCoords>::SetAllocLength(int);
// FUNCTION: SHH 0x10fe3410 ?Expand@?$TArray@UTCharCoords@@@@AAEXH@Z
template void TArray<TCharCoords>::Expand(int);
// FUNCTION: SHH 0x10fe34b0 ?MoveToNewBuffer@?$TArray@UTCharCoords@@@@AAEXXZ
template void TArray<TCharCoords>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fe3590 ?Erase@?$TArray@UTNormalizedCharCoords@TRndFont@@@@QAEXPAUTNormalizedCharCoords@TRndFont@@0@Z
// FUNCTION: SHH 0x10fe36a0 ?Allocate@?$TArray@UTNormalizedCharCoords@TRndFont@@@@CAPAUTNormalizedCharCoords@TRndFont@@H@Z
// FUNCTION: SHH 0x10fe3aa0 ?SetAllocLength@?$TArray@PAUTUnicodeMap@TRndFont@@@@QAEXH@Z
// FUNCTION: SHH 0x10fe3c50 ?Allocate@?$TArray@PAUTUnicodeMap@TRndFont@@@@CAPAPAUTUnicodeMap@TRndFont@@H@Z
// FUNCTION: SHH 0x10fe3ca0 ?Erase@?$TArray@UTCharCoords@@@@QAEXPAUTCharCoords@@0@Z
template void TArray<TCharCoords>::Erase(TCharCoords*, TCharCoords*);
// FUNCTION: SHH 0x10fe3da0 ?Allocate@?$TArray@UTCharCoords@@@@CAPAUTCharCoords@@H@Z
template TCharCoords* TArray<TCharCoords>::Allocate(int);
// FUNCTION: SHH 0x10fe4dc0 ??0?$TArray@PAUTRndFont@@@@QAE@XZ
// FUNCTION: SHH 0x10fe4e40 ?OnHeapSwitch@?$TArray@PAUTRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe4e80 ?OnHeapReset@?$TArray@PAUTRndFont@@@@UAEXXZ
// FUNCTION: SHH 0x10fe4f80 ??1?$TArray@PAUTRndFont@@@@UAE@XZ
