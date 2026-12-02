#ifndef ICUSTOMTEXT_H
#define ICUSTOMTEXT_H

#include "IPoint.h"
#include "StdString.h"
#include "StdDynArray.h"
#include "../IInstancePtr.hpp"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndTexture;

struct TCharacterData
{
	signed char m_char; /* +0x000 */
	bool m_isBlank; /* +0x001 */
	int m_textureNum; /* +0x004 */
	float u0; /* +0x008 */
	float u1; /* +0x00C */
	float v0; /* +0x010 */
	float v1; /* +0x014 */
	float m_width; /* +0x018 */
}; // sizeof 0x1C

struct TCharacterTextureData
{
	float u[4]; /* +0x000 */
	float v[4]; /* +0x010 */
	TVector pos[4]; /* +0x020 */ // check alignment
	TResource<TRndTexture> texture; /* +0x060 */
}; // sizeof 0x70

struct TFontTextureData
{
	TString m_fontName; /* +0x000 */
	int m_width; /* +0x004 */
	int m_height; /* +0x008 */
	TResource<TRndTexture> m_texture; /* +0x00C */
}; // sizeof 0x10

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

struct TXMLFontGroup {
	TString m_name; /* +0x000 */
	TArray<TXMLFontTexture> m_textureList; /* +0x004 */
	void XML_Serialize(TXMLPropertyFormatter& f); // icustomtext.cpp:67
}; // sizeof 0x24

struct TXMLFont
{
	TArray<TXMLFontGroup> m_fontList; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // icustomtext.cpp:78
}; // sizeof 0x20

struct IObject;
struct TFontData;
struct TGMAttachment;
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

struct TFontData {
	enum { NUM_CHARACTERS = 128 };
	TString m_fontName; /* +0x000 */
	int m_numChars; /* +0x004 */
	char m_invalidChar; /* +0x008 */
	bool m_used; /* +0x009 */
	TCharacterData* m_charData[NUM_CHARACTERS]; /* +0x00C */
	TArray<TFontTextureData> m_textures; /* +0x20C */
	TFontData(); // icustomtext.cpp:114
	bool LoadTextures(); // icustomtext.cpp:121
	void PreCacheTextures(); // icustomtext.cpp:140
	void CalculateUVs(); // icustomtext.cpp:151
}; // sizeof 0x22C

struct ICustomTextPoint : public IPoint
{
	INSTANCE_DECLARE(ICustomTextPoint, IPoint, true) // FUNCTION: SHH 0x102888a0 // FUNCTION: SHH 0x102888d0 // FUNCTION: SHH 0x10288a00 // FUNCTION: SHH 0x10288a30 // FUNCTION: SHH 0x10288a50
	TString m_text;
	TString m_fontName;
	float m_height;
	IInstancePtr<IObject> m_pObject;
	TRGB m_color;
	TString m_attName;
	bool m_bManaged;
	ICustomTextPoint(); // icustomtext.cpp:423
	virtual void PreCache(); // override, icustomtext.cpp:431
	virtual bool Init(); // override, icustomtext.cpp:440
	void CalculateSize(float& width, float& height); // icustomtext.cpp:453
	bool ValidString(); // icustomtext.cpp:490
	virtual void Prop_Serialize(); // override, icustomtext.cpp:506
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // icustomtext.cpp:542
};

struct ICustomTextManager : public IEntity
{
	INSTANCE_DECLARE(ICustomTextManager, IEntity, false) // FUNCTION: SHH 0x10288b60 // FUNCTION: SHH 0x10288b90 // FUNCTION: SHH 0x10288c20 // FUNCTION: SHH 0x10288c50 // FUNCTION: SHH 0x10288c70
	TArray<TCustomText> m_customText;
	TArray<TFontData> m_fonts;
	ICustomTextManager(); // icustomtext.cpp:581
	virtual ~ICustomTextManager(); // override, icustomtext.cpp:592
	virtual void PreCache(); // override, icustomtext.cpp:673
	virtual bool Init(); // override, icustomtext.cpp:691
	virtual void InitInLevel(); // override, icustomtext.cpp:729
	virtual void SlayEd_Init(); // icustomtext.cpp:602
	virtual bool SlayEd_BorrowData(IObject* pObject); // icustomtext.cpp:612
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // icustomtext.cpp:662
	virtual void Tick(const TGTickParams& params); // override, icustomtext.cpp:781
	virtual void Prop_Serialize(); // override, icustomtext.cpp:823
	virtual void CleanupSingleton(); // override, icustomtext.cpp:834
	virtual void ReceiveMessage(TTriggerMessage* pMessage); // override, icustomtext.cpp:830
	void LoadFontData(); // icustomtext.cpp:849
};

extern TArray<const char*> g_FontNameMessages;

#endif
