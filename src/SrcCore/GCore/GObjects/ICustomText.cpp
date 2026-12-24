#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include <Slayer\standard\TPropertySystem.h>
#include "ICustomText.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "../../../Slayer/StdGlobal/EGInterface.h"


#include "TInstRenderData.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
#include "StdTimer.h"
#include "XMLDataLoader.hpp"
INSTANCE_IMPLEMENT(ICustomTextManager, IEntity) // FUNCTION: SHH 0x10284970 // FUNCTION: SHH 0x10284980 // FUNCTION: SHH 0x10284990 // FUNCTION: SHH 0x102849a0 // FUNCTION: SHH 0x102849b0


INSTANCE_IMPLEMENT(ICustomTextPoint, IPoint) // FUNCTION: SHH 0x102849f0 // FUNCTION: SHH 0x10284a00 // FUNCTION: SHH 0x10284a10 // FUNCTION: SHH 0x10284a20 // FUNCTION: SHH 0x10284a30
TArray<const char*> g_FontNameMessages; // GLOBAL: SHH 0x11a92124
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"











// Reads one glyph of a font texture: its character and its rectangle in pixels.
inline void TXMLCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10291450
{
	f.XML_Attr("character", m_ch);
	f.XML_Attr("ustart", m_uStart);
	f.XML_Attr("vstart", m_vStart);
	f.XML_Attr("width", m_width);
	f.XML_Attr("height", m_height);
}







// Reads the file name of one font texture and the glyphs on it.
inline void TXMLFontTexture::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("filename", m_name);
	f.XML_ElementList("character", m_characterList, INT_MAX);
}






// Reads the name of one font and the textures that hold its glyphs.
inline void TXMLFontGroup::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("name", m_name);
	f.XML_ElementList("texturegroup", m_textureList, INT_MAX);
}





// Reads the list of fonts from the custom text file.
inline void TXMLFont::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList("fontgroup", m_fontList, INT_MAX);
}



// Collects the font names from CustomText.xml for the editor's font drop-down list. Adds "none" if the file has
// no fonts. The copied names are never freed.
static void SlayEd_GetFontNames() // FUNCTION: SHH 0x102860b0 static SlayEd_GetFontNames
{
	TXMLFont aXMLData;
	TXMLDataLoader::XML_Deserialize("customtext", aXMLData, "GameInfo\\CustomText.xml", false);


	for (int i = 0; i < aXMLData.m_fontList.Length(); ++i)
	{
		TXMLFontGroup* fontGroup = &aXMLData.m_fontList[i];


		char* pString = new char[fontGroup->m_name.Length() + 1];
		StrCpy(pString, fontGroup->m_name.GetBufPtr());
		pString[fontGroup->m_name.Length()] = 0;

		g_FontNameMessages.Add(pString);
	}

	if (g_FontNameMessages.IsEmpty())
		g_FontNameMessages.Add("none");
}



// Starts with no glyphs and with '?' as the stand-in for characters that the font does not have.
TFontData::TFontData() // FUNCTION: SHH 0x10284a70
	: m_numChars(0), m_invalidChar('?'), m_used(false)
{
	for (int i = 0; i < NUM_CHARACTERS; ++i)
		m_charData[i] = 0;
}

// Loads the font's textures and stores their sizes. Always returns true, even if a texture is missing.
bool TFontData::LoadTextures() // FUNCTION: SHH 0x10284b10
{


	int i;
	bool failed = false; // original quirk: initialized false so &= below always leaves it false

	for (i = 0; i < m_textures.Length(); ++i)
	{
		TString name = m_textures[i].m_fontName;
		TString strTexture("Interfc\\fonts\\");
		strTexture += m_textures[i].m_fontName;

		m_textures[i].m_texture = TParticleSynthInterface::GetInterface()->Texture_Precache(*strTexture, false);
		TParticleSynthInterface::GetInterface()->Texture_GetSize(m_textures[i].m_texture, m_textures[i].m_width, m_textures[i].m_height);
		failed &= m_textures[i].m_texture.IsPtrValid();
	}
	return !failed;
}
void TFontData::PreCacheTextures() // FUNCTION: SHH 0x10284d00
{
	for (int i = 0; i < m_textures.Length(); ++i)
	{
		TString name = m_textures[i].m_fontName;
		TString strTexture("Interfc\\fonts\\");
		strTexture += m_textures[i].m_fontName;
		StdGetInterface()->base.pIF->pRes->PreCache(static_cast<const TFileName&>(strTexture), RESOURCETYPE_TEXTURE, 0);
	}
}
// Converts the glyph rectangles from pixels to texture coordinates. Must run only once for each font.
void TFontData::CalculateUVs() // FUNCTION: SHH 0x10284e00
{


	for (int i = 0; i < NUM_CHARACTERS; ++i)
	{
		TCharacterData* pCharacter = m_charData[i];
		if (pCharacter)
		{
			int textureIndex = pCharacter->m_textureNum;
			if (textureIndex < m_textures.Length())
			{
				float textureWidth = static_cast<float>(m_textures[textureIndex].m_width);
				float textureHeight = static_cast<float>(m_textures[textureIndex].m_height);
				pCharacter->u0 /= textureWidth;
				pCharacter->u1 /= textureWidth;
				pCharacter->v0 /= textureHeight;
				pCharacter->v1 /= textureHeight;
			}
		}
	}

}




// Starts as white, managed text with no font and no parent object.
TCustomText::TCustomText() // FUNCTION: SHH 0x10284f30
	: m_pObject(0), m_fontNum(-1), m_fontData(0), m_color(1.0f, 1.0f, 1.0f), m_pAttach(0), m_bManaged(true)
{
	m_text.Empty();
	m_world.Identity();
}
// Builds one textured quad for each visible character, laid out left to right from the text's origin.
void TCustomText::ConstructTexture() // FUNCTION: SHH 0x10285060
{
	TMatrix4 mtx(true);
	TVector startPos(mtx.rl);
	TVector currPos(startPos);
	TVector rightVec(mtx.rx);
	TVector upVec(mtx.ry);
	m_textureData.Clear();
	float zOffset = 0.05f;

	for (int t = 0; t < m_fontData->m_textures.Length(); ++t)
	{
		TFontTextureData& fontTex = m_fontData->m_textures[t]; // original quirk: unused ref retained by /Od
		TResource<TRndTexture> tex = m_fontData->m_textures[t].m_texture;
		if (!tex.IsPtrValid())
			continue;

		currPos = startPos;
		for (int i = 0; i < m_text.Length(); ++i)
		{
			char ch = m_text[i];
			TCharacterData* pChar = m_fontData->m_charData[ch];
			if (!pChar)
				pChar = m_fontData->m_charData[m_fontData->m_invalidChar];
			if (!pChar)
				continue;

			TVector step = rightVec * (pChar->m_width * m_height);
			if (pChar->m_textureNum == t && !pChar->m_isBlank)
			{
				TCharacterTextureData ctd;
				TVector upScaled = upVec * m_height;

				ctd.pos[0] = currPos + upScaled;
				ctd.u[0] = pChar->u0;
				ctd.v[0] = pChar->v0;

				ctd.pos[1] = currPos;
				ctd.u[1] = pChar->u0;
				ctd.v[1] = pChar->v1;

				ctd.pos[2] = currPos + upScaled + step;
				ctd.u[2] = pChar->u1;
				ctd.v[2] = pChar->v0;

				ctd.pos[3] = currPos + step;
				ctd.u[3] = pChar->u1;
				ctd.v[3] = pChar->v1;

				ctd.texture = tex;

				for (int j = 0; j < 4; ++j)
					ctd.pos[j].z -= zOffset;

				m_textureData.Add(ctd);
			}
			currPos += step;
		}
	}
}














// Draws the text with its glyph quads. A font with one texture is drawn in one batch, any other font one
// character at a time. Unmanaged text is not drawn while its text point is ghosted. The wireframe option is
// ignored.
void TCustomText::Render(const TMatrix4& tmLocalToWorld, bool bWireframe) // FUNCTION: SHH 0x10285680
{
	if (!m_bManaged && m_pCustomTextPoint && m_pCustomTextPoint->Ghosted())
		return;
	if (m_fontData)
	{
		unsigned int flags = 6;
		int numChars = m_textureData.Length();
		if (m_fontData->m_textures.Length() == 1)
		{
			for (int i = 0, max = m_fontData->m_textures.Length(); i < max; ++i)
			{
				TResource<TRndTexture> tex = m_fontData->m_textures[i].m_texture;
				if (!tex.IsPtrValid())
					continue;

				TRndImm::SetMaterial(tex, flags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
				TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 0x41, numChars * 4, (eRndCoordSystem)0, 3);
				if (pVtx)
				{
					TRndImm::SetWorldMtx(&tmLocalToWorld);
					for (int j = 0; j < numChars; ++j)
					{
						TCharacterTextureData& charData = m_textureData[j];
						for (int k = 0; k < 4; ++k)
						{
							pVtx->SetColor(TColor(m_color));
							pVtx->SetUV(charData.u[k], charData.v[k]);
							pVtx->SetPosition(charData.pos[k]);
							pVtx->Next();
						}
						pVtx->BreakStrip();
					}
					TRndImm::End();
				}
			}
		}
		else
		{
			TResource<TRndTexture> prevTex;
			for (int Index = 0; Index < numChars; ++Index)
			{
				TCharacterTextureData& charData = m_textureData[Index];
				TResource<TRndTexture> pTex = charData.texture;
				if (pTex != prevTex)
					TRndImm::SetMaterial(pTex, flags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

				TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::GetDefaultWorldListID(), 1, 4, (eRndCoordSystem)0, 3);
				if (pVtx)
				{
					TRndImm::SetWorldMtx(&tmLocalToWorld);
					for (int k = 0; k < 4; ++k)
					{
						pVtx->SetColor(TColor(m_color));
						pVtx->SetUV(charData.u[k], charData.v[k]);
						pVtx->SetPosition(charData.pos[k]);
						pVtx->Next();
					}
					TRndImm::End();
				}
			}
		}
	}
}













































































// Stores the text, its height and colour, its parent object and attachment point, and its world transform.
void TCustomText::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10285a80
{
	pScriptDef->Prop_AddStr("Text", m_text, 6);
	pScriptDef->Prop_AddFlt("Character Height", m_height, 6, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInstPtr("Parent Object", m_pObject, 6);
	pScriptDef->Prop_AddStr("Attachment Point", m_attName, 6);
	pScriptDef->Prop_AddClr("Text Color", m_color, 6);
	pScriptDef->Prop_AddTfm("World", m_world, 6);
}








// Starts as white, managed text with characters 6 units high and no parent object.
ICustomTextPoint::ICustomTextPoint() // FUNCTION: SHH 0x10285b50
{
	m_height = 6.0f;
	m_pObject = static_cast<IObject*>(0);
	m_color = TColor(255, 255, 255, 255);
	m_bManaged = true;
}
// Asks the text manager to precache the fonts.
void ICustomTextPoint::PreCache() // FUNCTION: SHH 0x10285cc0
{

	ICustomTextManager::GetSingleton()->PreCache();

}


// Loads the fonts if needed and hands a copy of this text to the manager, which draws it from then on.
bool ICustomTextPoint::Init() // FUNCTION: SHH 0x10285cf0
{
	if (!Parent::Init())
		return false;

	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->LoadFontData();
	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->SlayEd_BorrowData(this);

	return true;
}

// Estimates the text's size by treating every character as a square. The exact measurement from glyph widths
// never runs, because the font is never looked up.
void ICustomTextPoint::CalculateSize(float& width, float& height) // FUNCTION: SHH 0x10285d40
{
	width = 0.0f;
	height = 0.0f;
	TFontData* pFont = 0; // The retail code leaves the font unset.
	if (pFont)
	{
		for (int i = 0; i < m_text.Length(); ++i)
		{
			char character = (*m_text)[i];
			TCharacterData* pCharacter = pFont->m_charData[character];
			if (!pCharacter)
				pCharacter = pFont->m_charData[pFont->m_invalidChar];
			if (!pCharacter)
				continue;

			width += pCharacter->m_width;
		}

		width *= m_height;
		height = m_height;
	}
	else
	{







		width = m_height * m_text.Length();
		height = m_height;
	}
}

// Meant to check that the font has every character of the text. Always returns false: no font is looked up.
bool ICustomTextPoint::ValidString() // FUNCTION: SHH 0x10285e80
{
	int i;
	TFontData* pFont = 0; // The retail code leaves the font unset.



	if (!pFont)
		return false;

	for (i = 0; i < m_text.Length(); ++i)
		if (!pFont->m_charData[(*m_text)[i]])
			return false;
	return true;
}

// Exposes the font, text, height, colour, parent object, attachment point and managed option.
void ICustomTextPoint::Prop_Serialize() // FUNCTION: SHH 0x10285ef0
{
	Parent::Prop_Serialize();
	TScriptDef* pScriptDef = GetClassScriptDef();
	if (TGO::RunningEditor())
	{
		if (g_FontNameMessages.IsEmpty())
			SlayEd_GetFontNames();
		pScriptDef->Prop_AddDrpStr("FontName", m_fontName, 0, g_FontNameMessages);
	}
	else
	{
		pScriptDef->Prop_AddStr("FontName", m_fontName, 0);
	}
	pScriptDef->Prop_AddStr("Text", m_text, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Managed", m_bManaged, 0);
	TProperty* pProp = pScriptDef->Prop_AddFlt("Character Height", m_height, 0, -1e38f, 1e38f);
	pProp->SetHelpText("Height of an average character.");
	pProp->nSlayEdPropType = 2;
	pProp = pScriptDef->Prop_AddInstPtr("Parent Object", m_pObject, 0);
	pProp->SetHelpText("Moving parent for the object.");
	pProp->nSlayEdPropType = 2;
	pScriptDef->Prop_AddStr("Attachment Point", m_attName, 0)->SetHelpText("The name of the attachment point.");
	pProp = pScriptDef->Prop_AddClr("Text Color", m_color, 0);
	pProp->SetHelpText("Color of the text");
	pProp->nSlayEdPropType = 2;
}















// Shows an arrow for the direction the text faces, a box for its estimated size and a blue link to its parent
// object.
void ICustomTextPoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10286230
{
	Parent::SlayEd_QueryDrawInfo(dList);
	bool bValid = ValidString(); // Original quirk (R36): result stored and unused.
	float width, height;
	CalculateSize(width, height);
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_zNeg));
	TVector vSize(width, height, 1.0f);
	if (width > 0.0 && height > 0.0)
	{
		dList.Add(new TInstRenderDataBox(vSize, false, TVector(0.0f, 0.0f, 0.0f)));
	}
	if (m_pObject)
	{
		dList.Add(new TInstRenderDataLink(this, m_pObject, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}












// Registers as the single text manager, with no texts yet. It never sleeps.
ICustomTextManager::ICustomTextManager() // FUNCTION: SHH 0x10286690
{

	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_customText.Clear();
	Sleep_Allow(false);



}
// Frees the font glyphs.
ICustomTextManager::~ICustomTextManager() // FUNCTION: SHH 0x10286730
{
	CleanupSingleton();
}





// Loads the font textures for the editor.
void ICustomTextManager::SlayEd_Init() // FUNCTION: SHH 0x102867b0
{


	Init();
	for (int i = 0; i < m_fonts.Length(); ++i)
		m_fonts[i].LoadTextures();
}

// Copies a text point's settings into the manager's list. Returns true only if the point is managed.
bool ICustomTextManager::SlayEd_BorrowData(IObject* pObject) // FUNCTION: SHH 0x10286810
{
	if (pObject->IsTypeOf(ICustomTextPoint::GetRTTI()))
	{
		ICustomTextPoint* pPoint = static_cast<ICustomTextPoint*>(pObject);
		TCustomText cText;
		cText.m_fontName = pPoint->m_fontName;
		cText.m_text = pPoint->m_text;
		cText.m_height = pPoint->m_height;
		cText.m_pObject = pPoint->m_pObject;
		cText.m_world = pPoint->Mtx_GetWorld();
		cText.m_color = pPoint->m_color;
		cText.m_attName = pPoint->m_attName;
		cText.m_bManaged = pPoint->m_bManaged;
		if (!cText.m_bManaged)
			cText.m_pCustomTextPoint = pPoint;
		for (int i = 0, max = m_fonts.Length(); i < max; ++i)
		{
			TFontData& font = m_fonts[i];
			if (font.m_fontName == cText.m_fontName)
			{
				cText.m_fontNum = i;
				font.LoadTextures();
			}
		}
		m_customText.Add(cText);
		if (cText.m_bManaged == true)
			return true;
		else
			return false;
	}
	return false;
}
















// Marks the manager in the editor with the "Director" icon.
void ICustomTextManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10286b00
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataSprite("Director", 32.0f));
}




// Precaches the custom text file, as binary if enabled and found, then loads the fonts and precaches their
// textures.
void ICustomTextManager::PreCache() // FUNCTION: SHH 0x10286c20
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(static_cast<const TFileName&>("customtext"), RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>("customtext"), RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(static_cast<const TFileName&>("customtext"), RESOURCETYPE_XML, 0);

	LoadFontData();
	for (int i = 0, count = m_fonts.Length(); i < count; ++i)
	{
		TFontData& font = m_fonts[i];
		font.PreCacheTextures();
	}
}


// Stops ticking if the level has no custom text so far.
bool ICustomTextManager::Init() // FUNCTION: SHH 0x10286de0
{


	if (!Parent::Init())
		return false;
	if (m_customText.IsEmpty())
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
		return true;
	}
	return true;























}

// Gives every text its font (the first one if the name is unknown), its attachment and its quads.
void ICustomTextManager::InitInLevel() // FUNCTION: SHH 0x10286e40
{
	for (int i = 0; i < m_fonts.Length(); ++i)
	{
		TFontData& font = m_fonts[i];
		font.CalculateUVs();
	}
	for (int i = 0; i < m_customText.Length(); ++i)
	{
		TCustomText& cText = m_customText[i];
		for (int j = 0, max = m_fonts.Length(); j < max; ++j)
		{
			if (m_fonts[j].m_fontName == cText.m_fontName)
				cText.m_fontNum = j;
		}
		if (cText.m_fontNum == -1)
			cText.m_fontNum = 0;
		cText.m_fontData = &m_fonts[cText.m_fontNum];
		if (cText.m_pObject)
		{
			TMatrix4 Inverse;
			Matrix4Inverse(&Inverse, &cText.m_pObject->Mtx_GetWorld());
			Matrix4Mul(&cText.m_world, &cText.m_world, &Inverse);
			if (cText.m_attName.Length() > 0)
				cText.m_pAttach = cText.m_pObject->Attachment_Get(TIDString(cText.m_attName), false);
		}
	}
	for (int i = 0; i < m_customText.Length(); ++i)
	{
		if (m_customText[i].m_textureData.Length() == 0)
			m_customText[i].ConstructTexture();
	}
}


















// Draws every text at its attachment point, relative to its parent object, or at its own fixed position.
void ICustomTextManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10287210
{
	TScopeTimer st_ICustomTextManager(__FILE__, __LINE__, "ICustomTextManager");

	Parent::Tick(params);



	const TMatrix4& mCamera = TGO::GetCamera()->Mtx_GetWorld();





	for (int i = 0; i < m_customText.Length(); ++i)
	{
		TCustomText& text = m_customText[i];
		TMatrix4 mat;
		if (text.m_pAttach)
		{
			mat = text.m_pAttach->GetWorld();
		}
		else if (text.m_pObject)
		{
			mat = text.m_pObject->Mtx_GetWorld();
			Matrix4Mul(&mat, &text.m_world, &mat);
		}
		else
		{
			mat = text.m_world;
		}



		text.Render(mat, false);
	}


}


// Stores the list of custom texts, up to 10,000 of them.
void ICustomTextManager::Prop_Serialize() // FUNCTION: SHH 0x10287400
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("MGR_CustomTextPoints", m_customText, 10000, 6, __FILE__, __LINE__);
}

// Ignores trigger messages.
void ICustomTextManager::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10287460
{
}
// Frees every font's glyphs and clears the editor's list of font names.
void ICustomTextManager::CleanupSingleton() // FUNCTION: SHH 0x10287470
{
	for (int i = 0; i < m_fonts.Length(); ++i)
	{
		for (int j = 0; j < TFontData::NUM_CHARACTERS; ++j)
		{
			if (m_fonts[i].m_charData[j])
			{
				delete m_fonts[i].m_charData[j];
				m_fonts[i].m_charData[j] = 0;
			}
		}
	}
	g_FontNameMessages.Clear();
}
void ICustomTextManager::LoadFontData() // FUNCTION: SHH 0x10287540
{
	if (!m_fonts.IsEmpty())
		return;
	int i, j, k, n;
	TXMLFont aXMLData;
	TXMLDataLoader::XML_Deserialize("customtext", aXMLData, TFileName("GameInfo\\CustomText.xml"), true);



	for (i = 0; i < aXMLData.m_fontList.Length(); i++)
	{
		TXMLFontGroup* fontGroup = &aXMLData.m_fontList[i];
		TFontData fontData;

		fontData.m_fontName = fontGroup->m_name;
		fontData.m_numChars = 0;
		fontData.m_invalidChar = 0;
		fontData.m_used = false;

		for (j = 0; j < fontGroup->m_textureList.Length(); j++)
		{
			TXMLFontTexture* fontTexture = &fontGroup->m_textureList[j];
			TFontTextureData textureData;

			textureData.m_fontName = fontTexture->m_name.GetBufPtr();
			textureData.m_texture = TResource<TRndTexture>();

			for (n = 0; n < fontTexture->m_characterList.Length(); n++)
			{
				TXMLCharacter* fontCharacter = &fontTexture->m_characterList.At(n);




				signed char ch = fontCharacter->m_ch.GetBufPtr()[0];
				int u0 = fontCharacter->m_uStart;
				int v0 = fontCharacter->m_vStart;
				int u1 = u0 + fontCharacter->m_width - 1;
				int v1 = v0 + fontCharacter->m_height - 1;

				if (ch < TFontData::NUM_CHARACTERS)
				{
					TCharacterData* cd = new TCharacterData;
					cd->m_char = ch;
					cd->m_isBlank = (ch == ' ');
					cd->m_textureNum = j;
					cd->u0 = (float)u0;
					cd->v0 = (float)v0;
					cd->u1 = (float)u1;
					cd->v1 = (float)v1;
					cd->m_width = (float)fontCharacter->m_width / (float)fontCharacter->m_height;


					fontData.m_charData[ch] = cd;
					fontData.m_numChars++;
				}
			}


			fontData.m_textures.Add(textureData);
		}




		if (fontData.m_charData['?'] != NULL)
			fontData.m_invalidChar = '?';
		else
		{
			for (k = 0; k < TFontData::NUM_CHARACTERS && !fontData.m_invalidChar; k++)
			{
				if (fontData.m_charData[k] != NULL)
					fontData.m_invalidChar = (char)k;
			}
		}


		m_fonts.Add(fontData);
	}
}

// FUNCTION: SHH 0x1028f590 (no PDB evidence: ??4?$TArray@UTXMLFontGroup@@@@QAEAAU0@ABU0@@Z)

// FUNCTION: SHH 0x10290240 (no PDB evidence: ?Reset@?$TArray@UTXMLFontGroup@@@@QAEXXZ)

// FUNCTION: SHH 0x10290300 (no PDB evidence: ?Add@?$TArray@UTXMLFontGroup@@@@QAEXABU1@@Z)




// Compiler-generated in this object:
// FUNCTION: SHH 0x10288a60 ??_GICustomTextPoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10288aa0 ??1ICustomTextPoint@@UAE@XZ
// FUNCTION: SHH 0x10288b40 ??1TXMLFont@@QAE@XZ
// FUNCTION: SHH 0x10288c80 ??_EICustomTextManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10288cc0 ??1TCustomText@@QAE@XZ
// FUNCTION: SHH 0x10288d60 ??1TFontData@@QAE@XZ
// FUNCTION: SHH 0x10288dd0 ??1TFontTextureData@@QAE@XZ
// FUNCTION: SHH 0x1028b2b0 ??_G?$TArray@UTFontTextureData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028b2f0 ??_G?$TArray@UTCharacterTextureData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028b330 ??0TCharacterTextureData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1028b420 ??_E?$TArray@UTCustomText@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028b460 ??0TCustomText@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1028b620 ??_E?$TArray@UTFontData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028b660 ??0TFontData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1028b730 ??_G?$TArray@UTXMLFontGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028c8b0 ??_G?$TArray@UTXMLFontTexture@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028cbb0 ??_G?$TArray@UTXMLCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028da80 ??1?$TProperty_GroupList@UTCustomText@@@@UAE@XZ
// FUNCTION: SHH 0x1028e620 ??_E?$TProperty_GroupList@UTCustomText@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1028e660 ??4TCustomText@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1028e7b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x102905d0 ??1TXMLFontGroup@@QAE@XZ
// FUNCTION: SHH 0x10292260 ??1TXMLCharacter@@QAE@XZ
// FUNCTION: SHH 0x10292280 ??1TXMLFontTexture@@QAE@XZ
// FUNCTION: SHH 0x10292800 ??0TXMLCharacter@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10293430 ??4TFontData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x102934e0 ??4TXMLCharacter@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10294d70 ??_E?$TScriptDefTemplate@UICustomTextManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10295110 ??_G?$TScriptDefTemplate@UICustomTextPoint@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10288df0 ??0?$TArray@UTFontTextureData@@@@QAE@XZ

// FUNCTION: SHH 0x10288e70 ??1?$TArray@UTFontTextureData@@@@UAE@XZ

// FUNCTION: SHH 0x10288f70 ?OnHeapSwitch@?$TArray@UTFontTextureData@@@@UAEXXZ

// FUNCTION: SHH 0x10288fb0 ?OnHeapReset@?$TArray@UTFontTextureData@@@@UAEXXZ

// FUNCTION: SHH 0x10289080 ?Add@?$TArray@UTFontTextureData@@@@QAEHABUTFontTextureData@@@Z

// FUNCTION: SHH 0x102892c0 ??0?$TArray@UTCharacterTextureData@@@@QAE@XZ

// FUNCTION: SHH 0x10289340 ??1?$TArray@UTCharacterTextureData@@@@UAE@XZ

// FUNCTION: SHH 0x10289450 ?Clear@?$TArray@UTCharacterTextureData@@@@QAEXXZ

// FUNCTION: SHH 0x102894f0 ?OnHeapSwitch@?$TArray@UTCharacterTextureData@@@@UAEXXZ

// FUNCTION: SHH 0x10289530 ?OnHeapReset@?$TArray@UTCharacterTextureData@@@@UAEXXZ

// FUNCTION: SHH 0x10289610 ?Add@?$TArray@UTCharacterTextureData@@@@QAEHABUTCharacterTextureData@@@Z

// FUNCTION: SHH 0x10289850 ??0?$TArray@UTCustomText@@@@QAE@XZ

// FUNCTION: SHH 0x102898d0 ??1?$TArray@UTCustomText@@@@UAE@XZ

// FUNCTION: SHH 0x102899d0 ?Clear@?$TArray@UTCustomText@@@@QAEXXZ

// FUNCTION: SHH 0x10289a60 ?OnHeapSwitch@?$TArray@UTCustomText@@@@UAEXXZ

// FUNCTION: SHH 0x10289aa0 ?OnHeapReset@?$TArray@UTCustomText@@@@UAEXXZ

// FUNCTION: SHH 0x10289b70 ?Add@?$TArray@UTCustomText@@@@QAEHABUTCustomText@@@Z

// FUNCTION: SHH 0x10289dd0 ??0?$TArray@UTFontData@@@@QAE@XZ

// FUNCTION: SHH 0x10289e50 ??1?$TArray@UTFontData@@@@UAE@XZ

// FUNCTION: SHH 0x10289f50 ?OnHeapSwitch@?$TArray@UTFontData@@@@UAEXXZ

// FUNCTION: SHH 0x10289f90 ?OnHeapReset@?$TArray@UTFontData@@@@UAEXXZ

// FUNCTION: SHH 0x1028a060 ?Add@?$TArray@UTFontData@@@@QAEHABUTFontData@@@Z

// FUNCTION: SHH 0x1028a2e0 ??1?$TArray@UTXMLFontGroup@@@@UAE@XZ

// FUNCTION: SHH 0x1028a3e0 ?OnHeapSwitch@?$TArray@UTXMLFontGroup@@@@UAEXXZ

// FUNCTION: SHH 0x1028a420 ?OnHeapReset@?$TArray@UTXMLFontGroup@@@@UAEXXZ

// FUNCTION: SHH 0x1028b770 ??0?$TArray@UTFontTextureData@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x1028b840 ?At@?$TArray@UTFontTextureData@@@@QAEAAUTFontTextureData@@H@Z

// FUNCTION: SHH 0x1028b930 ?Expand@?$TArray@UTFontTextureData@@@@AAEXH@Z

// FUNCTION: SHH 0x1028b9d0 ?MoveToNewBuffer@?$TArray@UTFontTextureData@@@@AAEXXZ

// FUNCTION: SHH 0x1028ba90 ??$Destroy@PAUTFontTextureData@@@opt@@YAXPAUTFontTextureData@@0@Z

// FUNCTION: SHH 0x1028baf0 ??0?$TArray@UTCharacterTextureData@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x1028bbc0 ?At@?$TArray@UTCharacterTextureData@@@@QAEAAUTCharacterTextureData@@H@Z

// FUNCTION: SHH 0x1028bcb0 ?Expand@?$TArray@UTCharacterTextureData@@@@AAEXH@Z

// FUNCTION: SHH 0x1028bd50 ?MoveToNewBuffer@?$TArray@UTCharacterTextureData@@@@AAEXXZ

// FUNCTION: SHH 0x1028bdd0 ?At@?$TArray@UTCustomText@@@@QAEAAUTCustomText@@H@Z

// FUNCTION: SHH 0x1028bed0 ?Expand@?$TArray@UTCustomText@@@@AAEXH@Z

// FUNCTION: SHH 0x1028bf70 ?MoveToNewBuffer@?$TArray@UTCustomText@@@@AAEXXZ

// FUNCTION: SHH 0x1028bff0 ??$Destroy@PAUTCustomText@@@opt@@YAXPAUTCustomText@@0@Z

// FUNCTION: SHH 0x1028c050 ?At@?$TArray@UTFontData@@@@QAEAAUTFontData@@H@Z

// FUNCTION: SHH 0x1028c150 ?Expand@?$TArray@UTFontData@@@@AAEXH@Z

// FUNCTION: SHH 0x1028c1f0 ?MoveToNewBuffer@?$TArray@UTFontData@@@@AAEXXZ

// FUNCTION: SHH 0x1028c270 ??$Destroy@PAUTFontData@@@opt@@YAXPAUTFontData@@0@Z

// FUNCTION: SHH 0x1028c320 ?At@?$TArray@UTXMLCharacter@@@@QAEAAUTXMLCharacter@@H@Z

// FUNCTION: SHH 0x1028c410 ?At@?$TArray@UTXMLFontTexture@@@@QAEAAUTXMLFontTexture@@H@Z

// FUNCTION: SHH 0x1028c500 ?At@?$TArray@UTXMLFontGroup@@@@QAEAAUTXMLFontGroup@@H@Z

// FUNCTION: SHH 0x1028c5f0 ??$Destroy@PAUTXMLFontGroup@@@opt@@YAXPAUTXMLFontGroup@@0@Z

// FUNCTION: SHH 0x1028c6a0 ??1?$TArray@UTXMLFontTexture@@@@UAE@XZ

// FUNCTION: SHH 0x1028c7a0 ?OnHeapSwitch@?$TArray@UTXMLFontTexture@@@@UAEXXZ

// FUNCTION: SHH 0x1028c7e0 ?OnHeapReset@?$TArray@UTXMLFontTexture@@@@UAEXXZ

// FUNCTION: SHH 0x1028c8f0 ??$Destroy@PAUTXMLFontTexture@@@opt@@YAXPAUTXMLFontTexture@@0@Z

// FUNCTION: SHH 0x1028c9a0 ??1?$TArray@UTXMLCharacter@@@@UAE@XZ

// FUNCTION: SHH 0x1028caa0 ?OnHeapSwitch@?$TArray@UTXMLCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x1028cae0 ?OnHeapReset@?$TArray@UTXMLCharacter@@@@UAEXXZ

// FUNCTION: SHH 0x1028cbf0 ??$Destroy@PAUTXMLCharacter@@@opt@@YAXPAUTXMLCharacter@@0@Z

// FUNCTION: SHH 0x1028daa0 ?GetTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1028dad0 ?IsTypeOf@?$TProperty_GroupList@UTCustomText@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x1028db50 ?GetParentTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1028db80 ?GetTypeName@?$TProperty_GroupList@UTCustomText@@@@UAEPBDXZ

// FUNCTION: SHH 0x1028dba0 ?NewProperty@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1028dc80 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCustomText@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x1028dcb0 ?GetValue@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTCustomText@@QAXF@Z

// FUNCTION: SHH 0x1028dd50 ?SetValue@?$TProperty_GroupList@UTCustomText@@@@UAEXPAXABQAUTCustomText@@F@Z

// FUNCTION: SHH 0x1028de90 ?SerializeList@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x1028e020 ?SerializeItem@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1028e080 ?ConstrainItem@?$TProperty_GroupList@UTCustomText@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x1028e0c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1028e170 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x1028e270 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x1028e2b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x1028e2f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x1028e350 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x1028e3d0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x1028e480 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCustomText@@@@QAX@Z

// FUNCTION: SHH 0x1028e4e0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCustomText@@QAXF@Z

// FUNCTION: SHH 0x1028e5a0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x1028e7f0 ?Add@?$TArray@UTFontTextureData@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1028e880 ?SetAllocLength@?$TArray@UTFontTextureData@@@@QAEXH@Z

// FUNCTION: SHH 0x1028ea20 ?Allocate@?$TArray@UTFontTextureData@@@@CAPAUTFontTextureData@@H@Z

// FUNCTION: SHH 0x1028ea70 ??4?$TArray@UTCharacterTextureData@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x1028eb50 ?Add@?$TArray@UTCharacterTextureData@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x1028ebe0 ?SetAllocLength@?$TArray@UTCharacterTextureData@@@@QAEXH@Z

// FUNCTION: SHH 0x1028ed80 ?Allocate@?$TArray@UTCharacterTextureData@@@@CAPAUTCharacterTextureData@@H@Z

// FUNCTION: SHH 0x1028ee90 ?SetLength@?$TArray@UTCustomText@@@@QAEXHABUTCustomText@@@Z

// FUNCTION: SHH 0x1028efe0 ?Remove@?$TArray@UTCustomText@@@@QAE_NH@Z

// FUNCTION: SHH 0x1028f050 ?SetAllocLength@?$TArray@UTCustomText@@@@QAEXH@Z

// FUNCTION: SHH 0x1028f1d0 ?Allocate@?$TArray@UTCustomText@@@@CAPAUTCustomText@@H@Z

// FUNCTION: SHH 0x1028f2f0 ?SetAllocLength@?$TArray@UTFontData@@@@QAEXH@Z

// FUNCTION: SHH 0x1028f470 ?Allocate@?$TArray@UTFontData@@@@CAPAUTFontData@@H@Z

// FUNCTION: SHH 0x1028fb10 ??$rtti_cast@U?$TProperty_GroupList@UTCustomText@@@@@@YAPAU?$TProperty_GroupList@UTCustomText@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1028fb80 ?Erase@?$TArray@UTFontTextureData@@@@QAEXPAUTFontTextureData@@0@Z

// FUNCTION: SHH 0x1028fc90 ??$Add@PBUTFontTextureData@@@?$TArray@UTFontTextureData@@@@QAEXPBUTFontTextureData@@0@Z

// FUNCTION: SHH 0x1028fd60 ?Reset@?$TArray@UTCharacterTextureData@@@@QAEXXZ

// FUNCTION: SHH 0x1028fe30 ?Erase@?$TArray@UTCharacterTextureData@@@@QAEXPAUTCharacterTextureData@@0@Z

// FUNCTION: SHH 0x1028ff40 ??$Add@PBUTCharacterTextureData@@@?$TArray@UTCharacterTextureData@@@@QAEXPBUTCharacterTextureData@@0@Z

// FUNCTION: SHH 0x10290040 ?Erase@?$TArray@UTCustomText@@@@QAEXPAUTCustomText@@0@Z

// FUNCTION: SHH 0x10290140 ?Erase@?$TArray@UTFontData@@@@QAEXPAUTFontData@@0@Z

// FUNCTION: SHH 0x10290390 ?Add@?$TArray@UTXMLFontGroup@@@@QAEHABUTXMLFontGroup@@@Z

// FUNCTION: SHH 0x10290630 ??0?$TArray@UTXMLFontTexture@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10290700 ?Erase@?$TArray@UTXMLFontGroup@@@@QAEXPAUTXMLFontGroup@@0@Z

// FUNCTION: SHH 0x10290800 ?SetAllocLength@?$TArray@UTXMLFontGroup@@@@QAEXH@Z

// FUNCTION: SHH 0x10290970 ?Expand@?$TArray@UTXMLFontGroup@@@@AAEXH@Z

// FUNCTION: SHH 0x10290ce0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291050 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z

// FUNCTION: SHH 0x102914e0 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z

// FUNCTION: SHH 0x10291670 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z

// FUNCTION: SHH 0x10291790 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z

// FUNCTION: SHH 0x10291960 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z

// FUNCTION: SHH 0x10291af0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z

// FUNCTION: SHH 0x10291d10 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z

// FUNCTION: SHH 0x10291de0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291f70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10292190 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z

// FUNCTION: SHH 0x102922e0 ??0?$TArray@UTXMLCharacter@@@@QAE@XZ

// FUNCTION: SHH 0x10292360 ?SetLength@?$TArray@UTXMLCharacter@@@@QAEXHABUTXMLCharacter@@@Z

// FUNCTION: SHH 0x102924a0 ??0?$TArray@UTXMLFontTexture@@@@QAE@XZ

// FUNCTION: SHH 0x10292520 ?SetLength@?$TArray@UTXMLFontTexture@@@@QAEXHABUTXMLFontTexture@@@Z

// FUNCTION: SHH 0x10292690 ?SetLength@?$TArray@UTXMLFontGroup@@@@QAEXHABUTXMLFontGroup@@@Z

// FUNCTION: SHH 0x10292860 ??0?$TArray@UTXMLCharacter@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10292930 ?Add@?$TArray@UTXMLCharacter@@@@QAEHABUTXMLCharacter@@@Z

// FUNCTION: SHH 0x10292af0 ?Erase@?$TArray@UTXMLCharacter@@@@QAEXPAUTXMLCharacter@@0@Z

// FUNCTION: SHH 0x10292be0 ?SetAllocLength@?$TArray@UTXMLCharacter@@@@QAEXH@Z

// FUNCTION: SHH 0x10292d50 ?Expand@?$TArray@UTXMLCharacter@@@@AAEXH@Z

// FUNCTION: SHH 0x10292df0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEHABUTXMLFontTexture@@@Z

// FUNCTION: SHH 0x10293030 ?Erase@?$TArray@UTXMLFontTexture@@@@QAEXPAUTXMLFontTexture@@0@Z

// FUNCTION: SHH 0x10293130 ?SetAllocLength@?$TArray@UTXMLFontTexture@@@@QAEXH@Z

// FUNCTION: SHH 0x102932a0 ?Expand@?$TArray@UTXMLFontTexture@@@@AAEXH@Z

// FUNCTION: SHH 0x10293540 ??4?$TArray@UTFontTextureData@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10293910 ??4?$TArray@UTXMLCharacter@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x102939f0 ?Add@?$TArray@UTXMLCharacter@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10293a80 ?Allocate@?$TArray@UTXMLCharacter@@@@CAPAUTXMLCharacter@@H@Z

// FUNCTION: SHH 0x10293ad0 ?MoveToNewBuffer@?$TArray@UTXMLCharacter@@@@AAEXXZ

// FUNCTION: SHH 0x10293c10 ??4?$TArray@UTXMLFontTexture@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10293cf0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10293d80 ?Allocate@?$TArray@UTXMLFontTexture@@@@CAPAUTXMLFontTexture@@H@Z

// FUNCTION: SHH 0x10293dd0 ?MoveToNewBuffer@?$TArray@UTXMLFontTexture@@@@AAEXXZ

// FUNCTION: SHH 0x10293f30 ?Allocate@?$TArray@UTXMLFontGroup@@@@CAPAUTXMLFontGroup@@H@Z

// FUNCTION: SHH 0x10293f80 ?MoveToNewBuffer@?$TArray@UTXMLFontGroup@@@@AAEXXZ

// FUNCTION: SHH 0x10294480 ?Reset@?$TArray@UTFontTextureData@@@@QAEXXZ

// FUNCTION: SHH 0x10294540 ?Reset@?$TArray@UTXMLCharacter@@@@QAEXXZ

// FUNCTION: SHH 0x10294600 ??$Add@PBUTXMLCharacter@@@?$TArray@UTXMLCharacter@@@@QAEXPBUTXMLCharacter@@0@Z

// FUNCTION: SHH 0x10294700 ?Reset@?$TArray@UTXMLFontTexture@@@@QAEXXZ

// FUNCTION: SHH 0x102947c0 ??$Add@PBUTXMLFontTexture@@@?$TArray@UTXMLFontTexture@@@@QAEXPBUTXMLFontTexture@@0@Z






// FUNCTION: SHH 0x10294a20 ?CreateInstance@?$TScriptDefTemplate@UICustomTextManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10294ba0 ?GetTypeInfo@?$TScriptDefTemplate@UICustomTextManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10294bd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICustomTextManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10294dc0 ?CreateInstance@?$TScriptDefTemplate@UICustomTextPoint@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10294f40 ?GetTypeInfo@?$TScriptDefTemplate@UICustomTextPoint@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10294f70 ?CreateDefaultInstance@?$TScriptDefTemplate@UICustomTextPoint@@@@MAEPAUIInstance@@XZ

// Compiler-generated functions
// FUNCTION: SHH 0x10288970 ?IsTypeOf@IPoint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1028edd0 ??$UninitializedCopy@PAUTCharacterTextureData@@PAU1@@opt@@YAXPAUTCharacterTextureData@@00@Z
// FUNCTION: SHH 0x1028f4c0 ??$UninitializedCopy@PAUTFontData@@PAU1@@opt@@YAXPAUTFontData@@00@Z
// FUNCTION: SHH 0x1028fcd0 ??$Move@PAUTFontTextureData@@PAU1@@opt@@YAXPAUTFontTextureData@@00@Z
// FUNCTION: SHH 0x1028ff80 ??$Move@PAUTCharacterTextureData@@PAU1@@opt@@YAXPAUTCharacterTextureData@@00@Z
// FUNCTION: SHH 0x10293620 ??$placement_new@UTFontTextureData@@U1@@@YAPAUTFontTextureData@@PAXABU0@@Z
// FUNCTION: SHH 0x102936d0 ??$placement_new@UTCharacterTextureData@@U1@@@YAPAUTCharacterTextureData@@PAXABU0@@Z
// FUNCTION: SHH 0x10293820 ??$MoveOpt@PAUTFontData@@PAU1@@detail@opt@@YAXPAUTFontData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10293b50 ??$UninitializedCopy@PAUTXMLCharacter@@PAU1@@opt@@YAXPAUTXMLCharacter@@00@Z
// FUNCTION: SHH 0x10293e50 ??$UninitializedCopy@PAUTXMLFontTexture@@PAU1@@opt@@YAXPAUTXMLFontTexture@@00@Z
// FUNCTION: SHH 0x10294000 ??$Add@PBUTXMLFontGroup@@@?$TArray@UTXMLFontGroup@@@@QAEXPBUTXMLFontGroup@@0@Z
// FUNCTION: SHH 0x10294040 ??$UninitializedCopy@PAUTXMLFontGroup@@PAU1@@opt@@YAXPAUTXMLFontGroup@@00@Z
// FUNCTION: SHH 0x10294640 ??$MoveOpt@PAUTXMLCharacter@@PAU1@@detail@opt@@YAXPAUTXMLCharacter@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10294800 ??$MoveOpt@PAUTXMLFontTexture@@PAU1@@detail@opt@@YAXPAUTXMLFontTexture@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10294910 ??$MoveOpt@PAUTXMLFontGroup@@PAU1@@detail@opt@@YAXPAUTXMLFontGroup@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x1028d6a0 ??$Prop_AddGrpList__@UTCustomText@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCustomText@@@@FG0H@Z

// FUNCTION: SHH 0x10294120 ??$Serialize@UTXMLFont@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1028cc50 ??$Res_DeserializeBinary@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x1028d170 ??$Res_DeserializeText@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x1028f670 ??$XML_DeserializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z

// FUNCTION: SHH 0x1028f8d0 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1028fa00 ??$XML_SerializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10290a10 ??$Serialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@AAUTArchive@@@Z

// FUNCTION: SHH 0x10290b70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontGroup@@@@H@Z

// FUNCTION: SHH 0x10290ee0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontTexture@@@@H@Z

// FUNCTION: SHH 0x10291250 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLCharacter@@@@H@Z

// FUNCTION: SHH 0x10293340 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x102942a0 ??$Deserialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1028a4f0 ??$XML_Deserialize@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@_N@Z

// FUNCTION: SHH 0x1028cdf0 ??$XML_DeserializeDelegate@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z

// FUNCTION: SHH 0x1028d330 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLFont@@@TXMLDataLoader@@SAXAAUTXMLFont@@ABUTFileName@@I@Z

// FUNCTION: SHH 0x1028f220 ??$UninitializedCopy@PAUTCustomText@@PAU1@@opt@@YAXPAUTCustomText@@00@Z

// FUNCTION: SHH 0x10293750 ??$MoveOpt@PAUTCustomText@@PAU1@@detail@opt@@YAXPAUTCustomText@@00U?$IsPODTag@$0A@@01@@Z // Frame is 0x10 smaller than retail (TCustomText copy ctor declined inline).

// FUNCTION: SHH 0x10288790 ?BreakStrip@TRndImmStreamAPI@@QAEXXZ

// FUNCTION: SHH 0x102879a0 static ValidateName
