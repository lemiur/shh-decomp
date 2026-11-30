#ifndef ICUSTOMTEXT_H
#define ICUSTOMTEXT_H

#include "StdString.h"
#include "StdDynArray.h"
#include "../IInstancePtr.hpp"
#include "StdMathMatrix.h"
#include "StdColor.h"

struct TXMLCharacter;
struct TXMLPropertyFormatter;
struct TXMLFontTexture {
	TString m_name; /* +0x000 */
	TArray<TXMLCharacter> m_characterList; /* +0x004 */
	void XML_Serialize(TXMLPropertyFormatter& f); // icustomtext.cpp:55
}; // sizeof 0x24

struct TXMLCharacter {
	TString m_ch; /* +0x000 */
	int m_uStart; /* +0x004 */
	int m_vStart; /* +0x008 */
	int m_width; /* +0x00C */
	int m_height; /* +0x010 */
	void XML_Serialize(TXMLPropertyFormatter& f); // icustomtext.cpp:40
}; // sizeof 0x14

struct TXMLFontTexture;
struct TXMLFontGroup {
	TString m_name; /* +0x000 */
	TArray<TXMLFontTexture> m_textureList; /* +0x004 */
	void XML_Serialize(TXMLPropertyFormatter& f); // icustomtext.cpp:67
}; // sizeof 0x24

struct IObject;
struct TFontData;
struct TGMAttachment;
struct TCharacterTextureData;
struct TScriptDef;
struct TCustomText {
	// vfptr /* +0x000 */, 1-slot vtable
	TString m_text; /* +0x010 */
	IInstancePtr<IObject> m_pObject; /* +0x014 */
	IInstancePtr<IObject> m_pCustomTextPoint; /* +0x018 */
	TMatrix4 m_world; /* +0x020 */ // check alignment
	float m_height; /* +0x060 */
	int m_fontNum; /* +0x064 */
	TString m_fontName; /* +0x068 */
	TFontData* m_fontData; /* +0x06C */
	TRGB m_color; /* +0x070 */
	TGMAttachment* m_pAttach; /* +0x07C */
	TString m_attName; /* +0x080 */
	bool m_bManaged; /* +0x084 */
	TArray<TCharacterTextureData> m_textureData; /* +0x088 */
	TCustomText(); // icustomtext.cpp:180
	void ConstructTexture(); // icustomtext.cpp:186
	void Render(const TMatrix4& tmLocalToWorld, bool bWireframe); // icustomtext.cpp:263
	void Render_Debug();
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, icustomtext.cpp:405
}; // sizeof 0xB0

struct TCharacterData;
struct TFontTextureData;
struct TFontData {
	TString m_fontName; /* +0x000 */
	int m_numChars; /* +0x004 */
	char m_invalidChar; /* +0x008 */
	bool m_used; /* +0x009 */
	TCharacterData* m_charData[128]; /* +0x00C */
	TArray<TFontTextureData> m_textures; /* +0x20C */
	TFontData(); // icustomtext.cpp:114
	bool LoadTextures(); // icustomtext.cpp:121
	void PreCacheTextures(); // icustomtext.cpp:140
	void CalculateUVs(); // icustomtext.cpp:151
}; // sizeof 0x22C

#endif
