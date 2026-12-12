#include "StdDynArray.hpp"
#include "TFontManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdMem_Track.h"
#include "StdString.h"
#include "XMLDataLoader.h"
struct TFontCharacterSerializer
{
	TFontCharacterSerializer();
	TFontCharacter* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
void TFontRenderParams::Initialize() // FUNCTION: SHH 0x107e2190
{
	startColor = TColor(255, 255, 255, 255);
	renderColor = TColor(255, 255, 255, 255);
	heightScale = 1.0f;
	widthScale = 1.0f;
	pUnicodeString = 0;
	renderFlags = 0x0e;

	fontName = TIDStringLiteral("stdfont.xml");
}



TFontRenderParams::TFontRenderParams(const TVector& position) // FUNCTION: SHH 0x107e2270
{
	Initialize();

	vector = position;
	renderList = TRndScene::GetDefaultUI2DListID();
	coordinateSystem = RND2DCOORD_VIRTUAL;
}

TFontRenderParams::TFontRenderParams(const TMatrix4& position) // FUNCTION: SHH 0x107e2300
{
	Initialize();

	matrix = position;
	renderList = TRndScene::GetDefaultWorldListID();
	coordinateSystem = RND3DCOORD;
}




TFontCharacter::TFontCharacter() // FUNCTION: SHH 0x107e2380
{
	m_character = 0;
}

void TFontCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e23d0 // The XML attribute calls need the retail formatter's inline expansion.
{
	f.XML_Attr("Character", m_character);
	f.XML_Attr("LeftCord", m_Cords.leftCord);
	f.XML_Attr("RightCord", m_Cords.rightCord);
	f.XML_Attr("BottomCord", m_Cords.bottomCord);
	f.XML_Attr("TopCord", m_Cords.topCord);
}

void TFontCharacter::CreateUVs(float textureWidth, float textureHeight) // FUNCTION: SHH 0x107e2450
{




	m_hashIndex = m_character % 256;

	m_width = m_Cords.rightCord - m_Cords.leftCord;
	m_height = m_Cords.bottomCord - m_Cords.topCord;
	m_minU = static_cast<float>(m_Cords.leftCord) / textureWidth;
	m_maxU = static_cast<float>(m_Cords.rightCord) / textureWidth;
	m_minV = static_cast<float>(m_Cords.topCord) / textureHeight;
	m_maxV = static_cast<float>(m_Cords.bottomCord) / textureHeight;
}


TFontCharacterSerializer::TFontCharacterSerializer() // FUNCTION: SHH 0x107e2540
{
}

TFontCharacter* TFontCharacterSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107e2550
{
	if (StrICmp(name, TFontCharacter::XML_GetName()) == 0)
	{
		TFontCharacter* pCharacter = new TFontCharacter;
		pCharacter->XML_Serialize(f);
		return pCharacter;
	}
	return 0;
}









TFont::TFont(const TString& fontName) : m_pFontTexture(0), m_textureHeight(0), m_textureWidth(0), m_loadCount(0) // FUNCTION: SHH 0x107e25f0
{
	TFileName path(TString("interface\\fonts\\%s", *fontName));
	path.SetExt("xml");
	TString tempFontName(fontName);
	tempFontName.Path_StripPath();
	m_fontName = TIDString(tempFontName);

	LoadTexture(path.GetFullFilePath());
	LoadResource(path.GetFullFilePath());

	CreateHashTable(path.GetFullFilePath());
}


TFont::~TFont() // FUNCTION: SHH 0x107e27e0 // Verify resource unlock and the destructor's exception cleanup.
{
	if (m_pFontTexture)
		IStandard->base.pIF->pRes->Unlock(m_pFontTexture);

	ClearAndDelete(m_dCharacterList);
}
void TFont::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107e2890 // Verify the formatter calls and the factory temporary.
{
	f.XML_Attr("CellHeight", m_charCellHeight);
	f.XML_Attr("CellWidth", m_charCellWidth);
	f.XML_Attr("ImageHeight", m_textureHeight);
	f.XML_Attr("ImageWidth", m_textureWidth);
	f.XML_Attr("Kerning", m_kerning);
	f.XML_Attr("SpaceWidth", m_spaceWidth);

	f.XML_ElementInstanceList(TFontCharacterSerializer(), m_dCharacterList, INT_MAX);
}

void TFont::LoadTexture(const TString& textureFile) // FUNCTION: SHH 0x107e2950
{
	m_pFontTexture = static_cast<TRndTexture*>(IStandard->base.pIF->pRes->Lock(textureFile, RESOURCETYPE_TEXTURE, 0));

	if (!m_pFontTexture)
	{
		Warning(WARNING_Design, TString("Font %s texture does not exist", *textureFile));
		return;
	}

		m_textureWidth = m_pFontTexture->Width();
		m_textureHeight = m_pFontTexture->Height();
}

void TFont::LoadResource(const TString& resourceFile) // FUNCTION: SHH 0x107e2ab0
{

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(resourceFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(resourceFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(resourceFile, RESOURCETYPE_XML, 0);

	TXMLDataLoader::XML_Deserialize("TNextGenFont", *this, resourceFile, true);

	for (int i = 0, maxLength = m_dCharacterList.Length(); i < maxLength; ++i)

		m_dCharacterList[i]->CreateUVs((float)GetTextureWidth(), (float)GetTextureHeight());

}

void TFont::CreateHashTable(const TString& resourceFile) // FUNCTION: SHH 0x107e2ce0
{
	int length = m_dCharacterList.Length();

	if (length < 1)
	{
		Warning(WARNING_Design, TString("Font %s resource file does not exist", *resourceFile));
		return;
	}

	for (int i = 0; i < length; ++i)
	{

		if (m_dCharacterList[i]->GetCharacter() == ' ')
			continue;

		int hashIndex = m_dCharacterList[i]->GetHashIndex();
		m_dCharacterListHashTable[hashIndex].Add(m_dCharacterList.At(i));
	}

	m_dCharacterList.Clear();
}


TFontCharacter* TFont::FindCharacter(unsigned short character) const // FUNCTION: SHH 0x107e2e70 // Verify bucket lookup and uppercase fallback codegen.
{
	int hashIndex = character % static_cast<int>(sizeof(m_dCharacterListHashTable) / sizeof(m_dCharacterListHashTable[0]));

	for (int i = 0, n = m_dCharacterListHashTable[hashIndex].Length(); i < n; ++i)
	{
		if (character == m_dCharacterListHashTable[hashIndex][i]->GetCharacter())
			return m_dCharacterListHashTable[hashIndex][i];
	}

	if (character >= 'a' && character <= 'z')
	{
		return FindCharacter(character - ('a' - 'A'));
	}

	return 0;
}

float TFont::GetStringWidth(const unsigned short* pString, float widthScale) const // FUNCTION: SHH 0x107e2f30
{
	float totalWidth = 0.0f;
	float kerning = GetKerning() * widthScale;
	float spaceWidth = GetSpaceWidth() * widthScale;
	float charWidth;

	for (const unsigned short* nextchar = pString; *nextchar; ++nextchar)
	{
		TFontCharacter* pCharacter = FindCharacter(*nextchar);

		if (!pCharacter)
		{
			totalWidth += spaceWidth;
			continue;
		}


		if (ClearSpecialFormatting(nextchar))
			continue;

		charWidth = pCharacter->GetWidth() * widthScale;

		totalWidth += charWidth;
		totalWidth += kerning;
	}

	return totalWidth;
}
#include "StdTimer.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
unsigned int TFont::GetRenderFlags() const // FUNCTION: SHH 0x107e3060 // The original-unit byte and referent check is pending.
{
	unsigned int renderFlags = 0x0f;
	return renderFlags;
}

int TFont::GetStringLength(const unsigned short* pString, bool bIncludeSpaces, bool bIncludeSpecialFormatting) const // FUNCTION: SHH 0x107e3080 // Verify the character count loop's branch layout.
{
	int length = 0;
	for (const unsigned short* nextchar = pString; *nextchar; ++nextchar)
	{
		if (!bIncludeSpaces && !FindCharacter(*nextchar))
		{
			continue;
		}

		if (!bIncludeSpecialFormatting && ClearSpecialFormatting(nextchar))
			continue;

		++length;
	}

	return length;
}

bool TFont::ClearSpecialFormatting(const unsigned short*& nextChar) const // FUNCTION: SHH 0x107e3100 // Verify the formatting scan and inline character accessor.
{
	if (*nextChar != '<')
		return false;

	for (; *nextChar; ++nextChar)
	{
		TFontCharacter* pCharacter = FindCharacter(*nextChar);
		if (!pCharacter)
			continue;



		if (pCharacter->GetCharacter() == '>')
			break;
	}

	return true;
}

bool TFont::ParseSpecialFormatting(TFontRenderParams& params, const unsigned short*& nextChar) const // FUNCTION: SHH 0x107e3180
{
	if (*nextChar != '<')
		return false;

	++nextChar;

	long commandIndex = 0;
	unsigned short command[64];
	bool bError = true;
	TFontCharacter* pCharacter;

	for (; *nextChar; ++nextChar)
	{
		pCharacter = FindCharacter(*nextChar);

		if (!pCharacter)
		{
			continue;
		}

		if (pCharacter->GetCharacter() == '>')
		{
			bError = false;
			command[commandIndex] = 0;
			break;
		}

		command[commandIndex] = pCharacter->GetCharacter();
		++commandIndex;
	}

	TString commandString(command);

	if (commandString.FindNext("COLOR", 0, true) == 0)
	{
		TArray<TString> dColors;
		commandString.GetDelimited(dColors, ',', false);

		if (dColors.Length() == 4)
		{
			params.renderColor.r = dColors[1].ToInt();
			params.renderColor.g = dColors[2].ToInt();
			params.renderColor.b = dColors[3].ToInt();
		}
		else
		{
			bError = true;
		}
	}
	// statement
	else if (commandString.FindNext("CLEARCOLOR", 0, true) == 0)
	{
		params.renderColor = params.startColor;
	}
	else
	{
		bError = true;
	}

	if (bError)
	{
		Warning(WARNING_LevelDesign, TString("Invalid formatting code in strings file: %s.", *commandString));
	}

	return true;
}

void TFont::RenderString(TFontRenderParams& params) const // STUB: SHH 0x107e3520 // R17 limit (owner ruling 2026-12-11): matched only with three code-free statements (line 366) at X360 _d line 366; parked, since R17 allows one code-free statement per X360 code-less line // /Ob1 probe: frame 0xa4 vs retail 0x9c; retail frame with a 16-store inline call first in the body (+16 IL charged before the first site) or 4 more caller statements first in the body (+4 caller IL)
{
	TScopeTimer st_TFontRenderString(__FILE__, __LINE__, "TFontRenderString");
	enum { TEXTURED_TRIANGLE_STRIP = 0x41, POSITION_COLOR_UV = 3 };
	float kerning = GetKerning() * params.widthScale;
	float spaceWidth = GetSpaceWidth() * params.widthScale;
	float xPosition, yPosition, charWidth, charHeight;
	int totalVerts = GetStringLength(params.pUnicodeString, false, false) * 4;
	TFontCharacter* pCharacter = 0;

	if (totalVerts <= 0)
		return;

	TRndImm::SetMaterial(m_pFontTexture, params.renderFlags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

	TRndImmStreamAPI* pVtx = TRndImm::Begin(params.renderList, TEXTURED_TRIANGLE_STRIP, totalVerts, (eRndCoordSystem)params.coordinateSystem, POSITION_COLOR_UV);

	if (pVtx)
	{
		switch (params.coordinateSystem)
		{
		case RND3DCOORD:
			TRndImm::SetWorldMtx(&params.matrix);
			xPosition = 0.0f;
			yPosition = 0.0f;
			break;
		case RND2DCOORD_VIRTUAL:
			xPosition = params.vector.x;
			yPosition = params.vector.y;
			break;
		}

		for (const unsigned short* nextchar = params.pUnicodeString; *nextchar; ++nextchar)
		{
			pCharacter = FindCharacter(*nextchar);

			if (!pCharacter)
			{
				xPosition += spaceWidth;
				continue;
			}

			if (ParseSpecialFormatting(params, nextchar))
				continue;

			charWidth = pCharacter->GetWidth() * params.widthScale;
			charHeight = pCharacter->GetHeight() * params.heightScale;

			if (params.coordinateSystem == RND3DCOORD)
			{
				charHeight = -charHeight;
			}

			pVtx->SetPosition(xPosition, yPosition, 0.0f);
			pVtx->SetColor(params.renderColor);
			pVtx->SetUV(pCharacter->GetMinU(), pCharacter->GetMinV());
			pVtx->Next();

			pVtx->SetPosition(xPosition, yPosition + charHeight, 0.0f);
			pVtx->SetColor(params.renderColor);
			pVtx->SetUV(pCharacter->GetMinU(), pCharacter->GetMaxV());
			pVtx->Next();

			pVtx->SetPosition(xPosition + charWidth, yPosition, 0.0f);
			pVtx->SetColor(params.renderColor);
			pVtx->SetUV(pCharacter->GetMaxU(), pCharacter->GetMinV());
			pVtx->Next();

			pVtx->SetPosition(xPosition + charWidth, yPosition + charHeight, 0.0f);
			pVtx->SetColor(params.renderColor);
			pVtx->SetUV(pCharacter->GetMaxU(), pCharacter->GetMaxV());
			pVtx->NextAndBreakStrip();

			xPosition += charWidth;
			xPosition += kerning;
		}

		TRndImm::End();
	}
}




TFontManager::TFontManager() // FUNCTION: SHH 0x107e39f0
{
	LoadFont("stdfont.xml");
}



TFontManager::~TFontManager() // FUNCTION: SHH 0x107e3a40
{
	ClearAndDelete(m_dFontList);
}

void TFontManager::RenderString(TFontRenderParams& params) const // FUNCTION: SHH 0x107e3a90 // Verify the warning temporary's unwind.
{
	TFont* pFont = GetFontByName(params.fontName);

	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
	}
	else
	{
		pFont->RenderString(params);
	}
}
float TFontManager::GetStringWidth(TIDString fontName, const unsigned short* pString) const // FUNCTION: SHH 0x107e3b90 // Verify the warning temporaries and the font-name parameter cleanup.
{
	TFont* pFont = GetFontByName(fontName);

	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
		return 0.0f;
	}

	return pFont->GetStringWidth(pString, 1.0f);
}

float TFontManager::GetStringHeight(TIDString fontName) const // FUNCTION: SHH 0x107e3cc0 // Verify the warning temporaries and the font-name parameter cleanup.
{
	TFont* pFont = GetFontByName(fontName);

	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
		return 0.0f;
	}

	return pFont->GetCellHeight();
}

void TFontManager::AddFont(TFont* pFont) // FUNCTION: SHH 0x107e3df0 // Verify the warning temporary's unwind.
{
	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
	}
	else
	{
		pFont->IncrementLoadCount();

		m_dFontList.Add(pFont);
	}
}
void TFontManager::RemoveFont(TFont* pFont) // FUNCTION: SHH 0x107e3ee0
{
	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
		return;
	}

	if (!m_dFontList.Contains(pFont))
	{
		Warning(WARNING_Design, TString("Font not in font list."));
		return;
	}

	pFont->DecrementLoadCount();

	if (pFont->GetLoadCount() <= 0)
		m_dFontList.Remove(m_dFontList.Idx(pFont));
}

void TFontManager::LoadFont(const char* fontName) // FUNCTION: SHH 0x107e40a0
{
	TFont* pFont = GetFontByName(TIDString(fontName));

	if (pFont)
	{
		pFont->IncrementLoadCount();
		return;
	}

	pFont = new TFont(fontName);

	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
	}
	else

		AddFont(pFont);
}

void TFontManager::UnloadFont(TIDString fontName) // FUNCTION: SHH 0x107e4270
{
	TFont* pFont = GetFontByName(fontName);

	if (!pFont)
	{
		Warning(WARNING_Design, TString("Font does not exist"));
		return;
	}

	RemoveFont(pFont);

	if (pFont->GetLoadCount() <= 0)
		delete pFont;
}

TFont* TFontManager::GetFontByName(TIDString fontName) const // FUNCTION: SHH 0x107e43e0
{
	int length = m_dFontList.Length();
	TString searchName;

	for (int i = 0; i < length; ++i)
	{
		TIDString searchName = m_dFontList[i]->GetFontName();

		if (fontName == searchName)
			return m_dFontList.At(i);
	}

	return 0;
}







// FUNCTION: SHH 0x107e5080 ??0?$TArray@PAUTFontCharacter@@@@QAE@XZ
// FUNCTION: SHH 0x107e5100 ??1?$TArray@PAUTFontCharacter@@@@UAE@XZ
// FUNCTION: SHH 0x107e51f0 ?Clear@?$TArray@PAUTFontCharacter@@@@QAEXXZ
// FUNCTION: SHH 0x107e5270 ?OnHeapSwitch@?$TArray@PAUTFontCharacter@@@@UAEXXZ
// FUNCTION: SHH 0x107e52b0 ?OnHeapReset@?$TArray@PAUTFontCharacter@@@@UAEXXZ
// FUNCTION: SHH 0x107e5370 ?Add@?$TArray@PAUTFontCharacter@@@@QAEHABQAUTFontCharacter@@@Z
// FUNCTION: SHH 0x107e54d0 ??0?$TArray@PAUTFont@@@@QAE@XZ
// FUNCTION: SHH 0x107e5550 ??1?$TArray@PAUTFont@@@@UAE@XZ
// FUNCTION: SHH 0x107e5640 ?OnHeapSwitch@?$TArray@PAUTFont@@@@UAEXXZ
// FUNCTION: SHH 0x107e5680 ?OnHeapReset@?$TArray@PAUTFont@@@@UAEXXZ
// FUNCTION: SHH 0x107e5740 ?Add@?$TArray@PAUTFont@@@@QAEHABQAUTFont@@@Z
// FUNCTION: SHH 0x107e58a0 ?Contains@?$TArray@PAUTFont@@@@QBE_NABQAUTFont@@@Z
// FUNCTION: SHH 0x107e69a0 ??_E?$TArray@PAUTFontCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107e69e0 ??_G?$TArray@PAUTFont@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107e6a20 ?At@?$TArray@PAUTFontCharacter@@@@QAEAAPAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e6b10 ?At@?$TArray@PAUTFontCharacter@@@@QBEABQAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e6c00 ?Expand@?$TArray@PAUTFontCharacter@@@@AAEXH@Z
// FUNCTION: SHH 0x107e6ca0 ?MoveToNewBuffer@?$TArray@PAUTFontCharacter@@@@AAEXXZ
// FUNCTION: SHH 0x107e6d50 ?Clear@?$TArray@PAUTFont@@@@QAEXXZ
// FUNCTION: SHH 0x107e6dd0 ?At@?$TArray@PAUTFont@@@@QBEABQAUTFont@@H@Z
// FUNCTION: SHH 0x107e6ec0 ?Remove@?$TArray@PAUTFont@@@@QAE_NH@Z
// FUNCTION: SHH 0x107e6f30 ?Idx@?$TArray@PAUTFont@@@@QBEHABQAUTFont@@@Z
// FUNCTION: SHH 0x107e6f90 ?Expand@?$TArray@PAUTFont@@@@AAEXH@Z
// FUNCTION: SHH 0x107e7030 ?MoveToNewBuffer@?$TArray@PAUTFont@@@@AAEXXZ
// FUNCTION: SHH 0x107e8270 ?SetAllocLength@?$TArray@PAUTFontCharacter@@@@QAEXH@Z
// FUNCTION: SHH 0x107e8420 ?Allocate@?$TArray@PAUTFontCharacter@@@@CAPAPAUTFontCharacter@@H@Z
// FUNCTION: SHH 0x107e8470 ?At@?$TArray@PAUTFont@@@@QAEAAPAUTFont@@H@Z
// FUNCTION: SHH 0x107e8560 ?Erase@?$TArray@PAUTFont@@@@QAEXPAPAUTFont@@0@Z
// FUNCTION: SHH 0x107e8640 ?SetAllocLength@?$TArray@PAUTFont@@@@QAEXH@Z
// FUNCTION: SHH 0x107e87f0 ?Allocate@?$TArray@PAUTFont@@@@CAPAPAUTFont@@H@Z
// FUNCTION: SHH 0x107e8cc0 ?Reset@?$TArray@PAUTFontCharacter@@@@QAEXXZ
// FUNCTION: SHH 0x107e8e00 ?Erase@?$TArray@PAUTFontCharacter@@@@QAEXPAPAUTFontCharacter@@0@Z
// FUNCTION: SHH 0x107e90e0 ??$Add@PBQAUTFontCharacter@@@?$TArray@PAUTFontCharacter@@@@QAEXPBQAUTFontCharacter@@0@Z

template TArray<TFontCharacter*>::TArray();
template TArray<TFontCharacter*>::~TArray();
template void TArray<TFontCharacter*>::Clear();
template void TArray<TFontCharacter*>::OnHeapSwitch();
template void TArray<TFontCharacter*>::OnHeapReset();
template int TArray<TFontCharacter*>::Add(TFontCharacter* const&);
template TArray<TFont*>::TArray();
template TArray<TFont*>::~TArray();
template void TArray<TFont*>::OnHeapSwitch();
template void TArray<TFont*>::OnHeapReset();
template int TArray<TFont*>::Add(TFont* const&);
template bool TArray<TFont*>::Contains(TFont* const&)const ;
template TFontCharacter*& TArray<TFontCharacter*>::At(int);
template TFontCharacter* const& TArray<TFontCharacter*>::At(int)const ;
template void TArray<TFontCharacter*>::Expand(int);
template void TArray<TFontCharacter*>::MoveToNewBuffer();
template void TArray<TFont*>::Clear();
template TFont* const& TArray<TFont*>::At(int)const ;
template bool TArray<TFont*>::Remove(int);
template int TArray<TFont*>::Idx(TFont* const&)const ;
template void TArray<TFont*>::Expand(int);
template void TArray<TFont*>::MoveToNewBuffer();
template void TArray<TFontCharacter*>::SetAllocLength(int);
template TFontCharacter** TArray<TFontCharacter*>::Allocate(int);
template TFont*& TArray<TFont*>::At(int);
template void TArray<TFont*>::Erase(TFont**, TFont**);
template void TArray<TFont*>::SetAllocLength(int);
template TFont** TArray<TFont*>::Allocate(int);
template void TArray<TFontCharacter*>::Reset();
template void TArray<TFontCharacter*>::Erase(TFontCharacter**, TFontCharacter**);
template void TArray<TFontCharacter*>::Add<TFontCharacter* const*>(TFontCharacter* const*, TFontCharacter* const*);
// FUNCTION: SHH 0x107e68c0 ??$ClearAndDelete@U?$TArray@PAUTFont@@@@@@YAXAAU?$TArray@PAUTFont@@@@@Z
template void ClearAndDelete<TArray<TFont*> >(TArray<TFont*>&);
// FUNCTION: SHH 0x107e8d70 ?Add@?$TArray@PAUTFontCharacter@@@@QAEXABU1@@Z
template void TArray<TFontCharacter*>::Add(TArray<TFontCharacter*> const&);
// FUNCTION: SHH 0x107e8190 ??4?$TArray@PAUTFontCharacter@@@@QAEAAU0@ABU0@@Z
template TArray<TFontCharacter*>& TArray<TFontCharacter*>::operator=(TArray<TFontCharacter*> const&);

// FUNCTION: SHH 0x107e5900 ??$ClearAndDelete@U?$TArray@PAUTFontCharacter@@@@@@YAXAAU?$TArray@PAUTFontCharacter@@@@@Z
template void ClearAndDelete<TArray<TFontCharacter*> >(TArray<TFontCharacter*>&);

// FUNCTION: SHH 0x107e9120 ??$Serialize@UTFont@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTFont@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TFont>(TXMLPropertyFormatter&, char const*, TFont&, TArchive&);

// Template instances and helpers emitted by this object:
// FUNCTION: SHH 0x107e70e0 ??$XML_ElementInstanceList@UTFontCharacter@@UTFontCharacterSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTFontCharacterSerializer@@AAU?$TArray@PAUTFontCharacter@@@@H@Z
// FUNCTION: SHH 0x107e71d0 ??$XML_ElementInstanceList@UTFontCharacter@@UTFontCharacterSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTFontCharacterSerializer@@AAU?$TArray@PAUTFontCharacter@@@@H@Z
// FUNCTION: SHH 0x107e59a0 ??$XML_ElementInstanceList@UTFontCharacter@@UTFontCharacterSerializer@@@TXMLPropertyFormatter@@QAEXABUTFontCharacterSerializer@@AAU?$TArray@PAUTFontCharacter@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementInstanceList<TFontCharacter, TFontCharacterSerializer>(TFontCharacterSerializer const&, TArray<TFontCharacter*>&, int);
// FUNCTION: SHH 0x107e72f0 ??$XML_ElementInstanceList@UTFontCharacter@@UTFontCharacterSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTFontCharacterSerializer@@AAU?$TArray@PAUTFontCharacter@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<TFontCharacter, TFontCharacterSerializer>(TXMLPropertyFormatter&, TFontCharacterSerializer const&, TArray<TFontCharacter*>&, int);
// FUNCTION: SHH 0x107e74e0 ??$XML_ElementInstanceList@UTFontCharacter@@UTFontCharacterSerializer@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTFontCharacterSerializer@@AAU?$TArray@PAUTFontCharacter@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<TFontCharacter, TFontCharacterSerializer>(TXMLPropertyFormatter&, TFontCharacterSerializer const&, TArray<TFontCharacter*>&, int);
// FUNCTION: SHH 0x107e7600 ??$Res_DeserializeBinary@UTFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107e7b10 ??$Res_DeserializeText@UTFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107e8840 ??$XML_DeserializeBinary@UTFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTFont@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TFont>(TFont&, TArchive&);
// FUNCTION: SHH 0x107e8a90 ??$XML_DeserializeText@UTFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTFont@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TFont>(char const*, TFont&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x107e8bc0 ??$XML_SerializeBinary@UTFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTFont@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TFont>(TFont&, TArchive&);
// FUNCTION: SHH 0x107e8ee0 ??$Serialize@UTFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTFont@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TFont>(char const*, TFont&, TArchive&);
// FUNCTION: SHH 0x107e8ff0 ??$XML_DeserializeText@UTFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTFont@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TFont>(char const*, TFont&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x107e9280 ??$Deserialize@UTFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTFont@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TFont>(char const*, TFont&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x107e5b00 ??$XML_Deserialize@UTFont@@@TXMLDataLoader@@SA_NPBDAAUTFont@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x107e77a0 ??$XML_DeserializeDelegate@UTFont@@@TXMLDataLoader@@SA_NPBDAAUTFont@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x107e7cd0 ??$XML_SerializeBinaryOnlyIfNeeded@UTFont@@@TXMLDataLoader@@SAXAAUTFont@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x107e8040 ??4TFont@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x107e4fd0 ?NextAndBreakStrip@TRndImmStreamAPI@@QAEXXZ
