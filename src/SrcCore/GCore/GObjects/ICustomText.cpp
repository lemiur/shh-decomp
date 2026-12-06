#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "ICustomText.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "../../../Slayer/StdGlobal/EGInterface.h"
// GLOBAL: SHH 0x11a92124
TArray<const char*> g_FontNameMessages;
#include "TInstRenderData.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
// include: c:\slayer\PC
#include "GO.h"
#include "../../GMesh/GMAttachment.h"
#include "StdTimer.h"
#include "XMLDataLoader.hpp"

INSTANCE_IMPLEMENT(ICustomTextManager, IEntity) // FUNCTION: SHH 0x10284970 // FUNCTION: SHH 0x10284980 // FUNCTION: SHH 0x10284990 // FUNCTION: SHH 0x102849a0 // FUNCTION: SHH 0x102849b0
#include "../../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"


INSTANCE_IMPLEMENT(ICustomTextPoint, IPoint) // FUNCTION: SHH 0x102849f0 // FUNCTION: SHH 0x10284a00 // FUNCTION: SHH 0x10284a10 // FUNCTION: SHH 0x10284a20 // FUNCTION: SHH 0x10284a30

#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"












void TXMLCharacter::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10291450
{
	f.XML_Attr("character", m_ch);
	f.XML_Attr("ustart", m_uStart);
	f.XML_Attr("vstart", m_vStart);
	f.XML_Attr("width", m_width);
	f.XML_Attr("height", m_height);
}








inline void TXMLFontTexture::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("filename", m_name);
	f.XML_ElementList("character", m_characterList, INT_MAX);
}







inline void TXMLFontGroup::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_Attr("name", m_name);
	f.XML_ElementList("texturegroup", m_textureList, INT_MAX);
}






inline void TXMLFont::XML_Serialize(TXMLPropertyFormatter& f)
{
	f.XML_ElementList("fontgroup", m_fontList, INT_MAX);
}





// static void SlayEd_GetFontNames() // static: not in the PC map // Body reconstruction pending.
























TFontData::TFontData() // FUNCTION: SHH 0x10284a70
	: m_numChars(0), m_invalidChar('?'), m_used(false)
{
	for (int i = 0; i < NUM_CHARACTERS; ++i)
		m_charData[i] = 0;
}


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





TCustomText::TCustomText() // FUNCTION: SHH 0x10284f30
	: m_pObject(0), m_fontNum(-1), m_fontData(0), m_color(1.0f, 1.0f, 1.0f), m_pAttach(0), m_bManaged(true)
{
	m_text.Empty();
	m_world.Identity();
}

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

















void TCustomText::Render(const TMatrix4& tmLocalToWorld, bool bWireframe) // STUB: SHH 0x10285680 // Body reconstructed (1018/1018B, 97.3%); frame is 0xa0 vs retail 0xa4 (4B in unreferenced temp region between -0x62 and -0x90).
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














































































void TCustomText::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10285a80
{
	pScriptDef->Prop_AddStr("Text", m_text, 6);
	pScriptDef->Prop_AddFlt("Character Height", m_height, 6, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInstPtr("Parent Object", m_pObject, 6);
	pScriptDef->Prop_AddStr("Attachment Point", m_attName, 6);
	pScriptDef->Prop_AddClr("Text Color", m_color, 6);
	pScriptDef->Prop_AddTfm("World", m_world, 6);
}









ICustomTextPoint::ICustomTextPoint() // FUNCTION: SHH 0x10285b50
{
	m_height = 6.0f;
	m_pObject = static_cast<IObject*>(0);
	m_color = TColor(255, 255, 255, 255);
	m_bManaged = true;
}

void ICustomTextPoint::PreCache() // FUNCTION: SHH 0x10285cc0
{

	ICustomTextManager::GetSingleton()->PreCache();

}



bool ICustomTextPoint::Init() // FUNCTION: SHH 0x10285cf0
{
	if (!Parent::Init())
		return false;

	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->LoadFontData();
	static_cast<ICustomTextManager*>(ICustomTextManager::GetSingleton())->SlayEd_BorrowData(this);

	return true;
}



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

static void LoadFontNameMessages();
void ICustomTextPoint::Prop_Serialize() // FUNCTION: SHH 0x10285ef0
{
	Parent::Prop_Serialize();
	TScriptDef* pScriptDef = GetClassScriptDef();
	if (TGO::RunningEditor())
	{
		if (g_FontNameMessages.IsEmpty())
			LoadFontNameMessages();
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

static void LoadFontNameMessages()
{
	TXMLFont xmlFont;
	TXMLDataLoader::XML_Deserialize("customtext", xmlFont, TFileName("GameInfo\\CustomText.xml"), false);
	for (int i = 0; i < xmlFont.m_fontList.Length(); ++i)
	{
		TString& name = xmlFont.m_fontList[i].m_name;
		char* pName = new char[name.Length() + 1];
		StrCpy(pName, name.GetBufPtr());
		pName[name.Length()] = 0;
		g_FontNameMessages.Add(pName);
	}
	if (g_FontNameMessages.IsEmpty())
		g_FontNameMessages.Add("none");
}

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













ICustomTextManager::ICustomTextManager() // FUNCTION: SHH 0x10286690
{

	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	m_customText.Clear();
	Sleep_Allow(false);



}

ICustomTextManager::~ICustomTextManager() // FUNCTION: SHH 0x10286730
{
	CleanupSingleton();
}






void ICustomTextManager::SlayEd_Init() // FUNCTION: SHH 0x102867b0
{


	Init();
	for (int i = 0; i < m_fonts.Length(); ++i)
		m_fonts[i].LoadTextures();
}


bool ICustomTextManager::SlayEd_BorrowData(IObject* pObject) // STUB: SHH 0x10286810 // Body reconstructed (752/750B); IInstancePtr::operator=(T*) in IInstancePtr.hpp spills rhs through an extra IInstance* local.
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

















void ICustomTextManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10286b00
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataSprite("Director", 32.0f));
}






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



void ICustomTextManager::Prop_Serialize() // STUB: SHH 0x10287400 // The inlined group registration wrapper leaves a smaller caller frame than retail.
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddGrpList_("MGR_CustomTextPoints", m_customText, 10000, 6, __FILE__, __LINE__);
}


void ICustomTextManager::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10287460
{
}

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
void ICustomTextManager::LoadFontData() // STUB: SHH 0x10287540 // Body reconstructed, but retail map extent merges a trailing static XML-name assert helper at 0x102879a0 (290B) into LoadFontData's 1411B range.
{
	if (!m_fonts.IsEmpty())
		return;
	TXMLFont aXMLData;
	TXMLDataLoader::XML_Deserialize("customtext", aXMLData, TFileName("GameInfo\\CustomText.xml"), true);
	for (int i = 0; i < aXMLData.m_fontList.Length(); ++i)
	{
		TXMLFontGroup& fontGroup = aXMLData.m_fontList[i];
		TFontData fontData;
		fontData.m_fontName = fontGroup.m_name;
		fontData.m_numChars = 0;
		fontData.m_invalidChar = 0;
		fontData.m_used = false;
		for (int j = 0; j < fontGroup.m_textureList.Length(); ++j)
		{
			TXMLFontTexture& fontTexture = fontGroup.m_textureList[j];
			TFontTextureData textureData;
			textureData.m_fontName = fontTexture.m_name.GetBufPtr();
			textureData.m_texture = TResource<TRndTexture>();
			for (int k = 0; k < fontTexture.m_characterList.Length(); ++k)
			{
				TXMLCharacter& xmlChar = fontTexture.m_characterList[k];
				char ch = xmlChar.m_ch.GetBufPtr()[0];
				int u0 = xmlChar.m_uStart;
				int v0 = xmlChar.m_vStart;
				int u1 = u0 + xmlChar.m_width - 1;
				int v1 = v0 + xmlChar.m_height - 1;
				if (ch < TFontData::NUM_CHARACTERS)
				{
					TCharacterData* pCharData = new TCharacterData;
					pCharData->m_char = ch;
					pCharData->m_isBlank = (ch == ' ');
					pCharData->m_textureNum = j;
					pCharData->u0 = (float)u0;
					pCharData->v0 = (float)v0;
					pCharData->u1 = (float)u1;
					pCharData->v1 = (float)v1;
					pCharData->m_width = (float)((double)(float)xmlChar.m_width / (double)(float)xmlChar.m_height);
					fontData.m_charData[ch] = pCharData;
					fontData.m_numChars++;
				}
			}
			fontData.m_textures.Add(textureData);
		}
		if (fontData.m_charData['?'] != NULL)
			fontData.m_invalidChar = '?';
		else
		{
			for (int c = 0; c < TFontData::NUM_CHARACTERS && !fontData.m_invalidChar; ++c)
			{
				if (fontData.m_charData[c] != NULL)
					fontData.m_invalidChar = (char)c;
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
template TArray<TFontTextureData>::TArray();
// FUNCTION: SHH 0x10288e70 ??1?$TArray@UTFontTextureData@@@@UAE@XZ
template TArray<TFontTextureData>::~TArray();
// FUNCTION: SHH 0x10288f70 ?OnHeapSwitch@?$TArray@UTFontTextureData@@@@UAEXXZ
template void TArray<TFontTextureData>::OnHeapSwitch();
// FUNCTION: SHH 0x10288fb0 ?OnHeapReset@?$TArray@UTFontTextureData@@@@UAEXXZ
template void TArray<TFontTextureData>::OnHeapReset();
// FUNCTION: SHH 0x10289080 ?Add@?$TArray@UTFontTextureData@@@@QAEHABUTFontTextureData@@@Z
template int TArray<TFontTextureData>::Add(TFontTextureData const&);
// FUNCTION: SHH 0x102892c0 ??0?$TArray@UTCharacterTextureData@@@@QAE@XZ
template TArray<TCharacterTextureData>::TArray();
// FUNCTION: SHH 0x10289340 ??1?$TArray@UTCharacterTextureData@@@@UAE@XZ
template TArray<TCharacterTextureData>::~TArray();
// FUNCTION: SHH 0x10289450 ?Clear@?$TArray@UTCharacterTextureData@@@@QAEXXZ
template void TArray<TCharacterTextureData>::Clear();
// FUNCTION: SHH 0x102894f0 ?OnHeapSwitch@?$TArray@UTCharacterTextureData@@@@UAEXXZ
template void TArray<TCharacterTextureData>::OnHeapSwitch();
// FUNCTION: SHH 0x10289530 ?OnHeapReset@?$TArray@UTCharacterTextureData@@@@UAEXXZ
template void TArray<TCharacterTextureData>::OnHeapReset();
// FUNCTION: SHH 0x10289610 ?Add@?$TArray@UTCharacterTextureData@@@@QAEHABUTCharacterTextureData@@@Z
template int TArray<TCharacterTextureData>::Add(TCharacterTextureData const&);
// FUNCTION: SHH 0x10289850 ??0?$TArray@UTCustomText@@@@QAE@XZ
template TArray<TCustomText>::TArray();
// FUNCTION: SHH 0x102898d0 ??1?$TArray@UTCustomText@@@@UAE@XZ
template TArray<TCustomText>::~TArray();
// FUNCTION: SHH 0x102899d0 ?Clear@?$TArray@UTCustomText@@@@QAEXXZ
template void TArray<TCustomText>::Clear();
// FUNCTION: SHH 0x10289a60 ?OnHeapSwitch@?$TArray@UTCustomText@@@@UAEXXZ
template void TArray<TCustomText>::OnHeapSwitch();
// FUNCTION: SHH 0x10289aa0 ?OnHeapReset@?$TArray@UTCustomText@@@@UAEXXZ
template void TArray<TCustomText>::OnHeapReset();
// FUNCTION: SHH 0x10289b70 ?Add@?$TArray@UTCustomText@@@@QAEHABUTCustomText@@@Z
template int TArray<TCustomText>::Add(TCustomText const&);
// FUNCTION: SHH 0x10289dd0 ??0?$TArray@UTFontData@@@@QAE@XZ
template TArray<TFontData>::TArray();
// FUNCTION: SHH 0x10289e50 ??1?$TArray@UTFontData@@@@UAE@XZ
template TArray<TFontData>::~TArray();
// FUNCTION: SHH 0x10289f50 ?OnHeapSwitch@?$TArray@UTFontData@@@@UAEXXZ
template void TArray<TFontData>::OnHeapSwitch();
// FUNCTION: SHH 0x10289f90 ?OnHeapReset@?$TArray@UTFontData@@@@UAEXXZ
template void TArray<TFontData>::OnHeapReset();
// FUNCTION: SHH 0x1028a060 ?Add@?$TArray@UTFontData@@@@QAEHABUTFontData@@@Z
template int TArray<TFontData>::Add(TFontData const&);
// FUNCTION: SHH 0x1028a2e0 ??1?$TArray@UTXMLFontGroup@@@@UAE@XZ
template TArray<TXMLFontGroup>::~TArray();
// FUNCTION: SHH 0x1028a3e0 ?OnHeapSwitch@?$TArray@UTXMLFontGroup@@@@UAEXXZ
template void TArray<TXMLFontGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x1028a420 ?OnHeapReset@?$TArray@UTXMLFontGroup@@@@UAEXXZ
template void TArray<TXMLFontGroup>::OnHeapReset();
// FUNCTION: SHH 0x1028b770 ??0?$TArray@UTFontTextureData@@@@QAE@ABU0@@Z
template TArray<TFontTextureData>::TArray(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x1028b840 ?At@?$TArray@UTFontTextureData@@@@QAEAAUTFontTextureData@@H@Z
template TFontTextureData& TArray<TFontTextureData>::At(int);
// FUNCTION: SHH 0x1028b930 ?Expand@?$TArray@UTFontTextureData@@@@AAEXH@Z
template void TArray<TFontTextureData>::Expand(int);
// FUNCTION: SHH 0x1028b9d0 ?MoveToNewBuffer@?$TArray@UTFontTextureData@@@@AAEXXZ
template void TArray<TFontTextureData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028ba90 ??$Destroy@PAUTFontTextureData@@@opt@@YAXPAUTFontTextureData@@0@Z
template void opt::Destroy<TFontTextureData*>(TFontTextureData*, TFontTextureData*);
// FUNCTION: SHH 0x1028baf0 ??0?$TArray@UTCharacterTextureData@@@@QAE@ABU0@@Z
template TArray<TCharacterTextureData>::TArray(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028bbc0 ?At@?$TArray@UTCharacterTextureData@@@@QAEAAUTCharacterTextureData@@H@Z
template TCharacterTextureData& TArray<TCharacterTextureData>::At(int);
// FUNCTION: SHH 0x1028bcb0 ?Expand@?$TArray@UTCharacterTextureData@@@@AAEXH@Z
template void TArray<TCharacterTextureData>::Expand(int);
// FUNCTION: SHH 0x1028bd50 ?MoveToNewBuffer@?$TArray@UTCharacterTextureData@@@@AAEXXZ
template void TArray<TCharacterTextureData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028bdd0 ?At@?$TArray@UTCustomText@@@@QAEAAUTCustomText@@H@Z
template TCustomText& TArray<TCustomText>::At(int);
// FUNCTION: SHH 0x1028bed0 ?Expand@?$TArray@UTCustomText@@@@AAEXH@Z
template void TArray<TCustomText>::Expand(int);
// FUNCTION: SHH 0x1028bf70 ?MoveToNewBuffer@?$TArray@UTCustomText@@@@AAEXXZ
template void TArray<TCustomText>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028bff0 ??$Destroy@PAUTCustomText@@@opt@@YAXPAUTCustomText@@0@Z
template void opt::Destroy<TCustomText*>(TCustomText*, TCustomText*);
// FUNCTION: SHH 0x1028c050 ?At@?$TArray@UTFontData@@@@QAEAAUTFontData@@H@Z
template TFontData& TArray<TFontData>::At(int);
// FUNCTION: SHH 0x1028c150 ?Expand@?$TArray@UTFontData@@@@AAEXH@Z
template void TArray<TFontData>::Expand(int);
// FUNCTION: SHH 0x1028c1f0 ?MoveToNewBuffer@?$TArray@UTFontData@@@@AAEXXZ
template void TArray<TFontData>::MoveToNewBuffer();
// FUNCTION: SHH 0x1028c270 ??$Destroy@PAUTFontData@@@opt@@YAXPAUTFontData@@0@Z
template void opt::Destroy<TFontData*>(TFontData*, TFontData*);
// FUNCTION: SHH 0x1028c320 ?At@?$TArray@UTXMLCharacter@@@@QAEAAUTXMLCharacter@@H@Z
template TXMLCharacter& TArray<TXMLCharacter>::At(int);
// FUNCTION: SHH 0x1028c410 ?At@?$TArray@UTXMLFontTexture@@@@QAEAAUTXMLFontTexture@@H@Z
template TXMLFontTexture& TArray<TXMLFontTexture>::At(int);
// FUNCTION: SHH 0x1028c500 ?At@?$TArray@UTXMLFontGroup@@@@QAEAAUTXMLFontGroup@@H@Z
template TXMLFontGroup& TArray<TXMLFontGroup>::At(int);
// FUNCTION: SHH 0x1028c5f0 ??$Destroy@PAUTXMLFontGroup@@@opt@@YAXPAUTXMLFontGroup@@0@Z
template void opt::Destroy<TXMLFontGroup*>(TXMLFontGroup*, TXMLFontGroup*);
// FUNCTION: SHH 0x1028c6a0 ??1?$TArray@UTXMLFontTexture@@@@UAE@XZ
template TArray<TXMLFontTexture>::~TArray();
// FUNCTION: SHH 0x1028c7a0 ?OnHeapSwitch@?$TArray@UTXMLFontTexture@@@@UAEXXZ
template void TArray<TXMLFontTexture>::OnHeapSwitch();
// FUNCTION: SHH 0x1028c7e0 ?OnHeapReset@?$TArray@UTXMLFontTexture@@@@UAEXXZ
template void TArray<TXMLFontTexture>::OnHeapReset();
// FUNCTION: SHH 0x1028c8f0 ??$Destroy@PAUTXMLFontTexture@@@opt@@YAXPAUTXMLFontTexture@@0@Z
template void opt::Destroy<TXMLFontTexture*>(TXMLFontTexture*, TXMLFontTexture*);
// FUNCTION: SHH 0x1028c9a0 ??1?$TArray@UTXMLCharacter@@@@UAE@XZ
template TArray<TXMLCharacter>::~TArray();
// FUNCTION: SHH 0x1028caa0 ?OnHeapSwitch@?$TArray@UTXMLCharacter@@@@UAEXXZ
template void TArray<TXMLCharacter>::OnHeapSwitch();
// FUNCTION: SHH 0x1028cae0 ?OnHeapReset@?$TArray@UTXMLCharacter@@@@UAEXXZ
template void TArray<TXMLCharacter>::OnHeapReset();
// FUNCTION: SHH 0x1028cbf0 ??$Destroy@PAUTXMLCharacter@@@opt@@YAXPAUTXMLCharacter@@0@Z
template void opt::Destroy<TXMLCharacter*>(TXMLCharacter*, TXMLCharacter*);
// FUNCTION: SHH 0x1028daa0 ?GetTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCustomText>::GetTypeInfo()const ;
// FUNCTION: SHH 0x1028dad0 ?IsTypeOf@?$TProperty_GroupList@UTCustomText@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TCustomText>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1028db50 ?GetParentTypeInfo@?$TProperty_GroupList@UTCustomText@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCustomText>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1028db80 ?GetTypeName@?$TProperty_GroupList@UTCustomText@@@@UAEPBDXZ
template char const* TProperty_GroupList<TCustomText>::GetTypeName();
// FUNCTION: SHH 0x1028dba0 ?NewProperty@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TCustomText>::NewProperty()const ;
// FUNCTION: SHH 0x1028dc80 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCustomText@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TCustomText>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1028dcb0 ?GetValue@?$TProperty_GroupList@UTCustomText@@@@UBEPAUTCustomText@@QAXF@Z
template TCustomText* TProperty_GroupList<TCustomText>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1028dd50 ?SetValue@?$TProperty_GroupList@UTCustomText@@@@UAEXPAXABQAUTCustomText@@F@Z
template void TProperty_GroupList<TCustomText>::SetValue(void*, TCustomText* const&, short);
// FUNCTION: SHH 0x1028de90 ?SerializeList@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TCustomText>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x1028e020 ?SerializeItem@?$TProperty_GroupList@UTCustomText@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TCustomText>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1028e080 ?ConstrainItem@?$TProperty_GroupList@UTCustomText@@@@MAEXPAXF@Z
template void TProperty_GroupList<TCustomText>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x1028e0c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::NewProperty()const ;
// FUNCTION: SHH 0x1028e170 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1028e270 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1028e2b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1028e2f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1028e350 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1028e3d0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::Constrain(void*, short);
// FUNCTION: SHH 0x1028e480 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCustomText@@@@QAX@Z
template TArray<TCustomText>& TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetList(void* const)const ;
// FUNCTION: SHH 0x1028e4e0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCustomText@@QAXF@Z
template TCustomText& TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1028e5a0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCustomText@@@@UTCustomText@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TCustomText>, TCustomText, TProperty_GroupInterface, TCustomText*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1028e7f0 ?Add@?$TArray@UTFontTextureData@@@@QAEXABU1@@Z
template void TArray<TFontTextureData>::Add(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x1028e880 ?SetAllocLength@?$TArray@UTFontTextureData@@@@QAEXH@Z
template void TArray<TFontTextureData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028ea20 ?Allocate@?$TArray@UTFontTextureData@@@@CAPAUTFontTextureData@@H@Z
template TFontTextureData* TArray<TFontTextureData>::Allocate(int);
// FUNCTION: SHH 0x1028ea70 ??4?$TArray@UTCharacterTextureData@@@@QAEAAU0@ABU0@@Z
template TArray<TCharacterTextureData>& TArray<TCharacterTextureData>::operator=(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028eb50 ?Add@?$TArray@UTCharacterTextureData@@@@QAEXABU1@@Z
template void TArray<TCharacterTextureData>::Add(TArray<TCharacterTextureData> const&);
// FUNCTION: SHH 0x1028ebe0 ?SetAllocLength@?$TArray@UTCharacterTextureData@@@@QAEXH@Z
template void TArray<TCharacterTextureData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028ed80 ?Allocate@?$TArray@UTCharacterTextureData@@@@CAPAUTCharacterTextureData@@H@Z
template TCharacterTextureData* TArray<TCharacterTextureData>::Allocate(int);
// FUNCTION: SHH 0x1028ee90 ?SetLength@?$TArray@UTCustomText@@@@QAEXHABUTCustomText@@@Z
template void TArray<TCustomText>::SetLength(int, TCustomText const&);
// FUNCTION: SHH 0x1028efe0 ?Remove@?$TArray@UTCustomText@@@@QAE_NH@Z
template bool TArray<TCustomText>::Remove(int);
// FUNCTION: SHH 0x1028f050 ?SetAllocLength@?$TArray@UTCustomText@@@@QAEXH@Z
template void TArray<TCustomText>::SetAllocLength(int);
// FUNCTION: SHH 0x1028f1d0 ?Allocate@?$TArray@UTCustomText@@@@CAPAUTCustomText@@H@Z
template TCustomText* TArray<TCustomText>::Allocate(int);
// FUNCTION: SHH 0x1028f2f0 ?SetAllocLength@?$TArray@UTFontData@@@@QAEXH@Z
template void TArray<TFontData>::SetAllocLength(int);
// FUNCTION: SHH 0x1028f470 ?Allocate@?$TArray@UTFontData@@@@CAPAUTFontData@@H@Z
template TFontData* TArray<TFontData>::Allocate(int);
// FUNCTION: SHH 0x1028fb10 ??$rtti_cast@U?$TProperty_GroupList@UTCustomText@@@@@@YAPAU?$TProperty_GroupList@UTCustomText@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TCustomText>* rtti_cast<TProperty_GroupList<TCustomText> >(TRTTI*);
// FUNCTION: SHH 0x1028fb80 ?Erase@?$TArray@UTFontTextureData@@@@QAEXPAUTFontTextureData@@0@Z
template void TArray<TFontTextureData>::Erase(TFontTextureData*, TFontTextureData*);
// FUNCTION: SHH 0x1028fc90 ??$Add@PBUTFontTextureData@@@?$TArray@UTFontTextureData@@@@QAEXPBUTFontTextureData@@0@Z
template void TArray<TFontTextureData>::Add<TFontTextureData const*>(TFontTextureData const*, TFontTextureData const*);
// FUNCTION: SHH 0x1028fd60 ?Reset@?$TArray@UTCharacterTextureData@@@@QAEXXZ
template void TArray<TCharacterTextureData>::Reset();
// FUNCTION: SHH 0x1028fe30 ?Erase@?$TArray@UTCharacterTextureData@@@@QAEXPAUTCharacterTextureData@@0@Z
template void TArray<TCharacterTextureData>::Erase(TCharacterTextureData*, TCharacterTextureData*);
// FUNCTION: SHH 0x1028ff40 ??$Add@PBUTCharacterTextureData@@@?$TArray@UTCharacterTextureData@@@@QAEXPBUTCharacterTextureData@@0@Z
template void TArray<TCharacterTextureData>::Add<TCharacterTextureData const*>(TCharacterTextureData const*, TCharacterTextureData const*);
// FUNCTION: SHH 0x10290040 ?Erase@?$TArray@UTCustomText@@@@QAEXPAUTCustomText@@0@Z
template void TArray<TCustomText>::Erase(TCustomText*, TCustomText*);
// FUNCTION: SHH 0x10290140 ?Erase@?$TArray@UTFontData@@@@QAEXPAUTFontData@@0@Z
template void TArray<TFontData>::Erase(TFontData*, TFontData*);
// FUNCTION: SHH 0x10290390 ?Add@?$TArray@UTXMLFontGroup@@@@QAEHABUTXMLFontGroup@@@Z
template int TArray<TXMLFontGroup>::Add(TXMLFontGroup const&);
// FUNCTION: SHH 0x10290630 ??0?$TArray@UTXMLFontTexture@@@@QAE@ABU0@@Z
template TArray<TXMLFontTexture>::TArray(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10290700 ?Erase@?$TArray@UTXMLFontGroup@@@@QAEXPAUTXMLFontGroup@@0@Z
template void TArray<TXMLFontGroup>::Erase(TXMLFontGroup*, TXMLFontGroup*);
// FUNCTION: SHH 0x10290800 ?SetAllocLength@?$TArray@UTXMLFontGroup@@@@QAEXH@Z
template void TArray<TXMLFontGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10290970 ?Expand@?$TArray@UTXMLFontGroup@@@@AAEXH@Z
template void TArray<TXMLFontGroup>::Expand(int);
// FUNCTION: SHH 0x10290ce0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291050 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// STUB: SHH 0x102914e0 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // The XML stream template still differs in its inlined delegate and loop code.
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// STUB: SHH 0x10291670 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // The XML stream template still differs in its inlined delegate and loop code.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// STUB: SHH 0x10291790 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLCharacter@@@@H@Z // The XML stream template still differs in its inlined delegate and loop code.
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLCharacter>(TXMLPropertyFormatter&, char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10291960 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291af0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291d10 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontTexture@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLFontTexture>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291de0 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10291f70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10292190 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLFontGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x102922e0 ??0?$TArray@UTXMLCharacter@@@@QAE@XZ
template TArray<TXMLCharacter>::TArray();
// FUNCTION: SHH 0x10292360 ?SetLength@?$TArray@UTXMLCharacter@@@@QAEXHABUTXMLCharacter@@@Z
template void TArray<TXMLCharacter>::SetLength(int, TXMLCharacter const&);
// FUNCTION: SHH 0x102924a0 ??0?$TArray@UTXMLFontTexture@@@@QAE@XZ
template TArray<TXMLFontTexture>::TArray();
// FUNCTION: SHH 0x10292520 ?SetLength@?$TArray@UTXMLFontTexture@@@@QAEXHABUTXMLFontTexture@@@Z
template void TArray<TXMLFontTexture>::SetLength(int, TXMLFontTexture const&);
// FUNCTION: SHH 0x10292690 ?SetLength@?$TArray@UTXMLFontGroup@@@@QAEXHABUTXMLFontGroup@@@Z
template void TArray<TXMLFontGroup>::SetLength(int, TXMLFontGroup const&);
// FUNCTION: SHH 0x10292860 ??0?$TArray@UTXMLCharacter@@@@QAE@ABU0@@Z
template TArray<TXMLCharacter>::TArray(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x10292930 ?Add@?$TArray@UTXMLCharacter@@@@QAEHABUTXMLCharacter@@@Z
template int TArray<TXMLCharacter>::Add(TXMLCharacter const&);
// FUNCTION: SHH 0x10292af0 ?Erase@?$TArray@UTXMLCharacter@@@@QAEXPAUTXMLCharacter@@0@Z
template void TArray<TXMLCharacter>::Erase(TXMLCharacter*, TXMLCharacter*);
// FUNCTION: SHH 0x10292be0 ?SetAllocLength@?$TArray@UTXMLCharacter@@@@QAEXH@Z
template void TArray<TXMLCharacter>::SetAllocLength(int);
// FUNCTION: SHH 0x10292d50 ?Expand@?$TArray@UTXMLCharacter@@@@AAEXH@Z
template void TArray<TXMLCharacter>::Expand(int);
// FUNCTION: SHH 0x10292df0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEHABUTXMLFontTexture@@@Z
template int TArray<TXMLFontTexture>::Add(TXMLFontTexture const&);
// FUNCTION: SHH 0x10293030 ?Erase@?$TArray@UTXMLFontTexture@@@@QAEXPAUTXMLFontTexture@@0@Z
template void TArray<TXMLFontTexture>::Erase(TXMLFontTexture*, TXMLFontTexture*);
// FUNCTION: SHH 0x10293130 ?SetAllocLength@?$TArray@UTXMLFontTexture@@@@QAEXH@Z
template void TArray<TXMLFontTexture>::SetAllocLength(int);
// FUNCTION: SHH 0x102932a0 ?Expand@?$TArray@UTXMLFontTexture@@@@AAEXH@Z
template void TArray<TXMLFontTexture>::Expand(int);
// FUNCTION: SHH 0x10293540 ??4?$TArray@UTFontTextureData@@@@QAEAAU0@ABU0@@Z
template TArray<TFontTextureData>& TArray<TFontTextureData>::operator=(TArray<TFontTextureData> const&);
// FUNCTION: SHH 0x10293910 ??4?$TArray@UTXMLCharacter@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLCharacter>& TArray<TXMLCharacter>::operator=(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x102939f0 ?Add@?$TArray@UTXMLCharacter@@@@QAEXABU1@@Z
template void TArray<TXMLCharacter>::Add(TArray<TXMLCharacter> const&);
// FUNCTION: SHH 0x10293a80 ?Allocate@?$TArray@UTXMLCharacter@@@@CAPAUTXMLCharacter@@H@Z
template TXMLCharacter* TArray<TXMLCharacter>::Allocate(int);
// FUNCTION: SHH 0x10293ad0 ?MoveToNewBuffer@?$TArray@UTXMLCharacter@@@@AAEXXZ
template void TArray<TXMLCharacter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10293c10 ??4?$TArray@UTXMLFontTexture@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLFontTexture>& TArray<TXMLFontTexture>::operator=(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10293cf0 ?Add@?$TArray@UTXMLFontTexture@@@@QAEXABU1@@Z
template void TArray<TXMLFontTexture>::Add(TArray<TXMLFontTexture> const&);
// FUNCTION: SHH 0x10293d80 ?Allocate@?$TArray@UTXMLFontTexture@@@@CAPAUTXMLFontTexture@@H@Z
template TXMLFontTexture* TArray<TXMLFontTexture>::Allocate(int);
// FUNCTION: SHH 0x10293dd0 ?MoveToNewBuffer@?$TArray@UTXMLFontTexture@@@@AAEXXZ
template void TArray<TXMLFontTexture>::MoveToNewBuffer();
// FUNCTION: SHH 0x10293f30 ?Allocate@?$TArray@UTXMLFontGroup@@@@CAPAUTXMLFontGroup@@H@Z
template TXMLFontGroup* TArray<TXMLFontGroup>::Allocate(int);
// FUNCTION: SHH 0x10293f80 ?MoveToNewBuffer@?$TArray@UTXMLFontGroup@@@@AAEXXZ
template void TArray<TXMLFontGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10294480 ?Reset@?$TArray@UTFontTextureData@@@@QAEXXZ
template void TArray<TFontTextureData>::Reset();
// FUNCTION: SHH 0x10294540 ?Reset@?$TArray@UTXMLCharacter@@@@QAEXXZ
template void TArray<TXMLCharacter>::Reset();
// FUNCTION: SHH 0x10294600 ??$Add@PBUTXMLCharacter@@@?$TArray@UTXMLCharacter@@@@QAEXPBUTXMLCharacter@@0@Z
template void TArray<TXMLCharacter>::Add<TXMLCharacter const*>(TXMLCharacter const*, TXMLCharacter const*);
// FUNCTION: SHH 0x10294700 ?Reset@?$TArray@UTXMLFontTexture@@@@QAEXXZ
template void TArray<TXMLFontTexture>::Reset();
// FUNCTION: SHH 0x102947c0 ??$Add@PBUTXMLFontTexture@@@?$TArray@UTXMLFontTexture@@@@QAEXPBUTXMLFontTexture@@0@Z
template void TArray<TXMLFontTexture>::Add<TXMLFontTexture const*>(TXMLFontTexture const*, TXMLFontTexture const*);
template TArray<TXMLFontGroup>& TArray<TXMLFontGroup>::operator=(TArray<TXMLFontGroup> const&);
template void TArray<TXMLFontGroup>::Reset();
template void TArray<TXMLFontGroup>::Add(TArray<TXMLFontGroup> const&);
template void TArray<TXMLFontGroup>::Add<TXMLFontGroup const*>(TXMLFontGroup const*, TXMLFontGroup const*);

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

// STUB: SHH 0x10294120 ??$Serialize@UTXMLFont@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXMLFont@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TXMLFont>(TXMLPropertyFormatter&, char const*, TXMLFont&, TArchive&);
// FUNCTION: SHH 0x1028cc50 ??$Res_DeserializeBinary@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TXMLFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1028d170 ??$Res_DeserializeText@UTXMLFont@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TXMLFont>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1028f670 ??$XML_DeserializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TXMLFont>(TXMLFont&, TArchive&);
// FUNCTION: SHH 0x1028f8d0 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLFont>(char const*, TXMLFont&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1028fa00 ??$XML_SerializeBinary@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXMLFont@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TXMLFont>(TXMLFont&, TArchive&);
// FUNCTION: SHH 0x10290a10 ??$Serialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TXMLFont>(char const*, TXMLFont&, TArchive&);
// FUNCTION: SHH 0x10290b70 ??$XML_ElementList@UTXMLFontGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontGroup@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLFontGroup>(char const*, TArray<TXMLFontGroup>&, int);
// FUNCTION: SHH 0x10290ee0 ??$XML_ElementList@UTXMLFontTexture@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLFontTexture@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLFontTexture>(char const*, TArray<TXMLFontTexture>&, int);
// FUNCTION: SHH 0x10291250 ??$XML_ElementList@UTXMLCharacter@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLCharacter@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TXMLCharacter>(char const*, TArray<TXMLCharacter>&, int);
// FUNCTION: SHH 0x10293340 ??$XML_DeserializeText@UTXMLFont@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXMLFont@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TXMLFont>(char const*, TXMLFont&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x102942a0 ??$Deserialize@UTXMLFont@@@TXMLPropertyFormatter@@AAEXPBDAAUTXMLFont@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TXMLFont>(char const*, TXMLFont&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1028a4f0 ??$XML_Deserialize@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TXMLFont>(const char*, TXMLFont&, const TFileName&, bool);
// FUNCTION: SHH 0x1028cdf0 ??$XML_DeserializeDelegate@UTXMLFont@@@TXMLDataLoader@@SA_NPBDAAUTXMLFont@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TXMLFont>(const char*, TXMLFont&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x1028d330 ??$XML_SerializeBinaryOnlyIfNeeded@UTXMLFont@@@TXMLDataLoader@@SAXAAUTXMLFont@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TXMLFont>(TXMLFont&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x1028f220 ??$UninitializedCopy@PAUTCustomText@@PAU1@@opt@@YAXPAUTCustomText@@00@Z
template void opt::UninitializedCopy<TCustomText*, TCustomText*>(TCustomText*, TCustomText*, TCustomText*);
// FUNCTION: SHH 0x10293750 ??$MoveOpt@PAUTCustomText@@PAU1@@detail@opt@@YAXPAUTCustomText@@00U?$IsPODTag@$0A@@01@@Z // Frame is 0x10 smaller than retail (TCustomText copy ctor declined inline).
template void opt::detail::MoveOpt<TCustomText*, TCustomText*>(TCustomText*, TCustomText*, TCustomText*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x10288790 ?BreakStrip@TRndImmStreamAPI@@QAEXXZ
