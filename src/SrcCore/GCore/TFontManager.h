#ifndef TFONTMANAGER_H
#define TFONTMANAGER_H

#include "StdIDString.hpp"
#include "StdDynArray.h"

struct TString;
struct TXMLPropertyFormatter;
struct TFontRenderParams;
struct TFontCharacter;
struct TRndTexture;
struct TFont {
	TFont(const TString& fontName); // tfontmanager.cpp:108
	~TFont(); // tfontmanager.cpp:122
	void XML_Serialize(TXMLPropertyFormatter& f); // tfontmanager.cpp:130
	TIDString GetFontName() const; // tfontmanager.h:111
	float GetKerning() const; // tfontmanager.h:113
	float GetSpaceWidth() const; // tfontmanager.h:114
	int GetTextureHeight() const; // tfontmanager.h:116
	int GetTextureWidth() const; // tfontmanager.h:117
	int GetStringLength(const unsigned short* pString, bool bIncludeSpaces, bool bIncludeSpecialFormatting) const; // tfontmanager.cpp:250
	void RenderString(TFontRenderParams& params) const; // tfontmanager.cpp:358
	float GetStringWidth(const unsigned short* pString, float widthScale) const; // tfontmanager.cpp:214
	float GetCellWidth() const;
	float GetCellHeight() const; // tfontmanager.h:125
	TFontCharacter* FindCharacter(unsigned short character) const; // tfontmanager.cpp:195
	unsigned int GetRenderFlags() const; // tfontmanager.cpp:244
	void IncrementLoadCount(); // tfontmanager.h:131
	void DecrementLoadCount(); // tfontmanager.h:132
	int GetLoadCount() const; // tfontmanager.h:133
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

#endif
