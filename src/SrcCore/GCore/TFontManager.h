#ifndef TFONTMANAGER_H
#define TFONTMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathMatrix.h"

struct TString;
struct TXMLPropertyFormatter;
struct TFontRenderParams
{
	TFontRenderParams(const TVector& position);
	TFontRenderParams(const TMatrix4& position);

	TMatrix4 matrix;
	TVector vector;
	TColor startColor;
	TColor renderColor;
	const unsigned short* pUnicodeString;
	float heightScale;
	float widthScale;
	TIDString fontName;
	int renderList;
	int coordinateSystem;
	unsigned int renderFlags;

private:
	void Initialize();
};
struct TRndTexture;

struct TCharacterCords
{
	TCharacterCords()
	{
		leftCord = 0;
		topCord = 0;
		rightCord = 0;
		bottomCord = 0;
	}
	TCharacterCords(unsigned short, unsigned short, unsigned short, unsigned short);

	unsigned short leftCord;
	unsigned short rightCord;
	unsigned short topCord;
	unsigned short bottomCord;
};

struct TFontCharacter
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x107e4fb0
	static const char* XML_GetName() { return "TNextGenCharacter"; }

	TFontCharacter();
	void XML_Serialize(TXMLPropertyFormatter& f);
	void CreateUVs(float textureWidth, float textureHeight);

	unsigned short GetCharacter() const { return m_character; }
	unsigned short GetHashIndex() const { return m_hashIndex; }
	float GetWidth() const { return m_width; }
	float GetHeight() const { return m_height; }
	float GetMinU() const { return m_minU; }
	float GetMaxU() const { return m_maxU; }
	float GetMinV() const { return m_minV; }
	float GetMaxV() const { return m_maxV; }

private:
	TCharacterCords m_Cords;
	float m_minU;
	float m_maxU;
	float m_minV;
	float m_maxV;
	unsigned char m_width;
	unsigned char m_height;
	unsigned short m_character;
	unsigned short m_hashIndex;
};


struct TFont {
	TFont(const TString& fontName); // tfontmanager.cpp:108
	~TFont(); // tfontmanager.cpp:122
	void XML_Serialize(TXMLPropertyFormatter& f); // tfontmanager.cpp:130
	TIDString GetFontName() const { return m_fontName; } // FUNCTION: SHH 0x107e5030 // The original-unit byte and referent check is pending.
	float GetKerning() const { return m_kerning; } // tfontmanager.h:113
	float GetSpaceWidth() const { return m_spaceWidth; } // tfontmanager.h:114
	int GetTextureHeight() const { return m_textureHeight; } // tfontmanager.h:116
	int GetTextureWidth() const { return m_textureWidth; } // tfontmanager.h:117
	int GetStringLength(const unsigned short* pString, bool bIncludeSpaces, bool bIncludeSpecialFormatting) const; // tfontmanager.cpp:250
	void RenderString(TFontRenderParams& params) const; // tfontmanager.cpp:358
	float GetStringWidth(const unsigned short* pString, float widthScale) const; // tfontmanager.cpp:214
	float GetCellWidth() const;
	float GetCellHeight() const { return m_charCellHeight; } // tfontmanager.h:125
	TFontCharacter* FindCharacter(unsigned short character) const; // tfontmanager.cpp:195
	unsigned int GetRenderFlags() const; // tfontmanager.cpp:244
	void IncrementLoadCount() { ++m_loadCount; } // tfontmanager.h:131
	void DecrementLoadCount() { --m_loadCount; } // tfontmanager.h:132
	int GetLoadCount() const { return m_loadCount; } // tfontmanager.h:133
protected:
	void LoadTexture(const TString& textureFile); // tfontmanager.cpp:142
	void LoadResource(const TString& resourceFile); // tfontmanager.cpp:156
	void CreateHashTable(const TString& resourceFile); // tfontmanager.cpp:172
	bool ParseSpecialFormatting(TFontRenderParams& params, const unsigned short*& nextChar) const; // tfontmanager.cpp:290
	bool ClearSpecialFormatting(const unsigned short*& nextChar) const; // tfontmanager.cpp:269
private:
	TArray<TFontCharacter *> m_dCharacterListHashTable[256]; /* +0x000 */
	TArray<TFontCharacter *> m_dCharacterList; /* +0x2000 */
	TRndTexture* m_pFontTexture; /* +0x2020 */
	TIDString m_fontName; /* +0x2024 */
	float m_spaceWidth; /* +0x2030 */
	float m_kerning; /* +0x2034 */
	unsigned char m_charCellHeight; /* +0x2038 */
	unsigned char m_charCellWidth; /* +0x2039 */
	int m_textureHeight; /* +0x203C */
	int m_textureWidth; /* +0x2040 */
	int m_loadCount; /* +0x2044 */
}; // sizeof 0x2048

struct TFontManager
{
	TFontManager();
	~TFontManager();
	void RenderString(TFontRenderParams& params) const;
	float GetStringWidth(TIDString, const unsigned short*) const;
	float GetStringHeight(TIDString) const;
	void LoadFont(const char* fontName);
	void UnloadFont(TIDString);
	TFont* GetFontByName(TIDString) const;

private:
	void AddFont(TFont* pFont);
	void RemoveFont(TFont* pFont);

	TArray<TFont*> m_dFontList;
};

#endif
