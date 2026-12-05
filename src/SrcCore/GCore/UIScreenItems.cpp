#include "StdDynArray.hpp"
#include <StdGlobalResource.h>
namespace _UI { struct TUIControllerComponent; }
namespace _UI { struct TUITextLine; }
namespace _UI { struct TUILightScreenItem; }
#include "UIScreenItems.h"
#include "UIControllers.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "TOptionsList.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "StdMathInclude.h"
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/material/RndTexture.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
// include: c:\slayer\pc\slayer\stdglobal
#include "GO.h"
#include "TFontManager.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"

















_UI::TUIScreenItem::TUIScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fabf0
	: m_position(0.0f, 0.0f, 0.0f), m_alpha(1.0f), m_bVisible(true)
{
	m_pParent = pParent;
	m_pScreen = pScreen;
}




_UI::TUIScreenItem::~TUIScreenItem() // FUNCTION: SHH 0x107facc0
{
	ClearAndDelete(m_dChildren);
}

void _UI::TUIScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fad40
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("X", m_position.x);
	f.XML_Attr("Y", m_position.y);
	f.XML_Attr("Z", m_position.z);
	f.XML_Attr("Visible", m_bVisible);
	f.XML_Attr("Alpha", m_alpha);
	f.XML_ElementInstanceList(TUIScreenItemSerializer(this, m_pScreen, GetScreen()->GetScreenList()->GetManager()), m_dChildren, INT_MAX);
}

void _UI::TUIScreenItem::GetOptions(TOptionsList& aOptionsList) // STUB: SHH 0x107fae10
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

void _UI::TUIScreenItem::PreCache() // FUNCTION: SHH 0x107fb010
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->PreCache();
	}
}

void _UI::TUIScreenItem::Init() // FUNCTION: SHH 0x107fb070
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Init();
	}
}

void _UI::TUIScreenItem::InitInLevel() // FUNCTION: SHH 0x107fb0d0
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->InitInLevel();
	}
}

void _UI::TUIScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x107fb130
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Tick(elapsed);
	}
}

void _UI::TUIScreenItem::FreeLevelData() // STUB: SHH 0x107fb1a0
{
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement


}

void _UI::TUIScreenItem::Render() // FUNCTION: SHH 0x107fb250
{
}


void _UI::TUIScreenItem::RenderChildren() // FUNCTION: SHH 0x107fb260
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Render();
		m_dChildren[i]->RenderChildren();
	}
}






_UI::TUIElement* _UI::TUIScreenItem::Find(const TIDString& name) // FUNCTION: SHH 0x107fb2e0
{
	TUIElement* pElement = TUIElement::Find(name);
	if (pElement)
		return pElement;

	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		pElement = m_dChildren[i]->Find(name);
		if (pElement)
			return pElement;
	}

	return 0;
}

void _UI::TUIScreenItem::GetRenderPosition(TVector& renderPosition) const // FUNCTION: SHH 0x107fb370
{
	renderPosition = m_position;

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustPosition(renderPosition);
	}

	if (!m_pParent)
		return;

	TVector parentPosition;
	m_pParent->GetRenderPosition(parentPosition);
	renderPosition += parentPosition;
}

void _UI::TUIScreenItem::GetChildren(TArray<_UI::TUIScreenItem *>& dChildren, bool bIncludeRoot) // FUNCTION: SHH 0x107fb4a0
{
	int count = m_dChildren.Length();
	for (int i = 0; i < count; ++i)
		m_dChildren[i]->GetChildren(dChildren, true);

	if (bIncludeRoot)
		dChildren.Add(this);

}

_UI::TUIScreenItem* _UI::TUIScreenItem::GetChild(TIDString) const // STUB: SHH 0x107fb510
{
	// statement

	// statement
	// statement


	return 0;
}

void _UI::TUIScreenItem::SetVisible(bool bVisible) // FUNCTION: SHH 0x107fb660
{
	m_bVisible = bVisible;
}

void _UI::TUIScreenItem::SetBaseAlpha(float alpha) // FUNCTION: SHH 0x107fb680
{
	m_alpha = MathMin(MathMax(alpha, 0.0), 1.0);
}

bool _UI::TUIScreenItem::IsVisible() const // FUNCTION: SHH 0x107fb700
{
	if (m_pParent && !m_pParent->IsVisible())
		return false;

	return m_bVisible;
}

float _UI::TUIScreenItem::GetRenderAlpha() const // FUNCTION: SHH 0x107fb730
{
	float alpha = GetBaseAlpha();

	if (m_pParent)
		alpha *= m_pParent->GetRenderAlpha();

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustAlpha(alpha);
	}

	return alpha;
}

void _UI::TUIScreenItem::AddComponent(TUIControllerComponent* pController) // FUNCTION: SHH 0x107fb7d0
{
	if (m_dComponents.Contains(pController) == true)
		return;






	m_dComponents.Add(pController);
	pController->OnComponentAdded(this);
}
void _UI::TUIScreenItem::RemoveComponent(_UI::TUIControllerComponent* pController) // STUB: SHH 0x107fb820
{

	// statement





	// statement
	// statement
}
































































_UI::TUITextScreenItem::TUITextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fb8f0
	: TUIScreenItem(pParent, pScreen), m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left), m_pText(0), m_heightScale(1.0f), m_widthScale(1.0f), m_bRenderPost3D(false)
{
}

void _UI::TUITextScreenItem::SetText(TIDString) // STUB: SHH 0x107fb9d0
{
	// statement
	// statement
}

void _UI::TUITextScreenItem::ClearText() // FUNCTION: SHH 0x107fba90
{
	m_pText = 0;
}

void _UI::TUITextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x107fbab0
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

void _UI::TUITextScreenItem::GetOptions(TOptionsList& aOptionsList) // STUB: SHH 0x107fbba0
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

void _UI::TUITextScreenItem::Init() // STUB: SHH 0x107fbca0
{
	// statement


	// statement
	// statement

	// statement
}

TIDString _UI::TUITextScreenItem::GetFontName() const // FUNCTION: SHH 0x107fbd80
{
	return m_fontName;
}






void _UI::TUITextScreenItem::GetColor(TColor& color) const // FUNCTION: SHH 0x107fbdc0
{
	TUITextColor* pColor = GetScreen()->GetScreenList()->GetTextColor(GetColorName());

	if (pColor)
		pColor->GetColor(color);
	else
		color = TColor(255, 255, 255, 255);
	float alpha = GetRenderAlpha();
	color.a = static_cast<unsigned char>(color.a * alpha);
}


int _UI::TUITextScreenItem::GetWidth() const // FUNCTION: SHH 0x107fbea0
{
	return (int)TGO::GetFontManager()->GetStringWidth(GetFontName(), GetText());
}








float _UI::TUITextScreenItem::GetHeightScale() const // FUNCTION: SHH 0x107fbf40
{
	float heightScale = m_heightScale;
	float widthScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return heightScale;
}

float _UI::TUITextScreenItem::GetWidthScale() const // FUNCTION: SHH 0x107fbfd0
{
	float heightScale = 0.0f;
	float widthScale = m_widthScale;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return widthScale;
}







































void _UI::TUITextScreenItem::Clone(_UI::TUITextScreenItem* pScreenItem) // STUB: SHH 0x107fc5e0
{
	// statement



	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
}






































_UI::TUINonLocalizedTextScreenItem::TUINonLocalizedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fcd70
	: TUITextScreenItem(pParent, pScreen)
{
}

void _UI::TUINonLocalizedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fce20
{
	TUITextScreenItem::XML_Serialize(f);
	f.XML_Attr("Text", m_text);
}

void _UI::TUINonLocalizedTextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fce60
{
	TUITextScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("Text", m_text, 0);
}

void _UI::TUINonLocalizedTextScreenItem::SetNonLocalizedText(TString) // STUB: SHH 0x107fceb0
{
	// statement
	// statement
	// statement
}

void _UI::TUINonLocalizedTextScreenItem::Init() // FUNCTION: SHH 0x107fcf60
{
	TUITextScreenItem::Init();
	SetNonLocalizedText(m_text);
}

void _UI::TUINonLocalizedTextScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fcfa0
{
	TUIScreenItem::FreeLevelData();
	m_nonLocalizedText.OnHeapReset();
}


void _UI::TUIWordWrappedTextScreenItem::Init() // FUNCTION: SHH 0x107fd360
{
	TUITextScreenItem::Init();


	if (m_lineSpacing == 0)
	{
		TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());

		if (pFont)
			m_lineSpacing = (int)pFont->GetCellHeight();
	}
}


void _UI::TUIWordWrappedTextScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x107fd420
{
	TUITextScreenItem::SetText(textTag);

	SetText(IStandard->base.pIF->pStringTable->GetLocalText(textTag, 0));
}










void _UI::TUIWordWrappedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x107fd1e0
{
	// statement
	// statement
	// statement
	// statement
	// statement
}






_UI::TUITextLine::TUITextLine(const unsigned short* pSrc, unsigned short index, int count) // FUNCTION: SHH 0x107fcfd0
{
	ASSERTMSG(count < UI_TEXT_LINE_MAX_LENGTH, "More characters in one line of Word Wrapped Text than allowed");

	const unsigned short* pRead = pSrc + index;
	unsigned short* pDest = lineInfo;

	for (int i = 0; i < count; ++i)
	{
		*pDest = *pRead;
		++pDest;
		++pRead;
	}
	*pDest = 0;
}




_UI::TUIWordWrappedTextScreenItem::TUIWordWrappedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fd0d0
	: TUITextScreenItem(pParent, pScreen), m_maxWidth(2000), m_maxLines(100), m_lineSpacing(0), m_startingLine(0)
{
}

_UI::TUIWordWrappedTextScreenItem::~TUIWordWrappedTextScreenItem() // FUNCTION: SHH 0x107fd170
{
	ClearAndDelete(m_dTextLines);
}






















































































void _UI::TUIWordWrappedTextScreenItem::FreeLevelData() // STUB: SHH 0x107fda10
{
	// statement

	// statement

	// statement

	// statement
	// statement


}

bool _UI::TUIWordWrappedTextScreenItem::OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound) // STUB: SHH 0x107fdab0
{
	// statement

	// statement

	// statement







	// statement


	// statement


	// statement

	// statement
	// statement
	// statement







	// statement


	return false;
}






















int _UI::TUIWordWrappedTextScreenItem::GetLineWidth(int lineIndex) const // STUB: SHH 0x107fdcc0
{
	return 0;
}


















void _UI::TUIWordWrappedTextScreenItem::ClearText() // FUNCTION: SHH 0x107fdc20
{
	TUITextScreenItem::ClearText();
	ClearAndDelete(m_dTextLines);
}

int _UI::TUIWordWrappedTextScreenItem::GetWidth() const // FUNCTION: SHH 0x107fdc50
{
	int width = 0;
	for (int i = 0; i < m_dTextLines.Length(); ++i)
	{
		int lineWidth = GetLineWidth(i);

		if (lineWidth > width)
			width = lineWidth;
	}

	return width;
}



















































































































_UI::TUIStreamingScreenItem::TUIStreamingScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fe230
	: TUIScreenItem(pParent, pScreen), m_pStreamGroup(0)
{
}

_UI::TUIStreamingScreenItem::~TUIStreamingScreenItem() // FUNCTION: SHH 0x107fe2a0
{
	m_pStreamGroup = 0;
}

void _UI::TUIStreamingScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fe300
{
	TUIScreenItem::XML_Serialize(f);
	f.XML_Attr("StreamGroupName", m_streamingGroupName);
}

void _UI::TUIStreamingScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe340
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("StreamGroupName", m_streamingGroupName, 0);
}

void _UI::TUIStreamingScreenItem::SetupStreamGroup() // FUNCTION: SHH 0x107fe390
{
	m_pStreamGroup = rtti_cast<TUIControllerStreamGroup>(GetScreen()->GetController(m_streamingGroupName));

	if (m_pStreamGroup)
	{
		if (!m_pStreamGroup->IsRegistered())
			m_pStreamGroup->RegisterStreamGroup();

		m_pStreamGroup->AddStreamingScreenItem(this);
	}
}

void _UI::TUIStreamingScreenItem::PreCache() // FUNCTION: SHH 0x107fe400
{
	TUIScreenItem::PreCache();
	SetupStreamGroup();
}

void _UI::TUIStreamingScreenItem::Init() // FUNCTION: SHH 0x107fe420
{
	TUIScreenItem::Init();
	SetupStreamGroup();
}

bool _UI::TUIStreamingScreenItem::IsLoaded() const // FUNCTION: SHH 0x107fe440
{
	if (IsStreamed())
		return IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(GetStreamGroup()->GetStreamGroupIndex());
	return true;
}


_UI::TUIControllerStreamGroup* _UI::TUIStreamingScreenItem::GetStreamGroup() const // FUNCTION: SHH 0x107fe490
{
	return m_pStreamGroup;
}





_UI::TUITextureScreenItem::TUITextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107fe4b0
	: TUIStreamingScreenItem(pParent, pScreen), m_bHideIfUsingMouse(false), m_bHideIfNotUsingMouse(false)
{
}

_UI::TUITextureScreenItem::~TUITextureScreenItem() // FUNCTION: SHH 0x107fe580
{
	ClearTexture(false);
}








int _UI::TUITextureScreenItem::GetBaseWidth() const // FUNCTION: SHH 0x107fe620
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Width();

	return 0;
}

int _UI::TUITextureScreenItem::GetBaseHeight() const // FUNCTION: SHH 0x107fe690
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Height();

	return 0;
}






















void _UI::TUITextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe8b0
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_textureFileName, 0);
	aOptionsList.Opt_AddBool("HideIfUsingMouse", m_bHideIfUsingMouse, 0);
	aOptionsList.Opt_AddBool("HideIfNotUsingMouse", m_bHideIfNotUsingMouse, 0);
}



void _UI::TUITextureScreenItem::ClearTexture(bool bClearTextureName) // STUB: SHH 0x107fec50
{
	// statement
	// statement

	// statement

	// statement
	// statement
}

void _UI::TUITextureScreenItem::SetTextureFrame(unsigned int frameNumber) // FUNCTION: SHH 0x107fecf0
{
	if (m_pTexture.IsPtrValid())
		m_pTexture->SetFrame(frameNumber);
}

void _UI::TUITextureScreenItem::Init() // FUNCTION: SHH 0x107feae0
{
	TUIStreamingScreenItem::Init();
	SetTexture(m_textureFileName);
}



void _UI::TUITextureScreenItem::Render() // STUB: SHH 0x107fede0
{
	// statement


	// statement


	// statement



	// statement

	// statement
}

unsigned int _UI::TUITextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fefb0
{

	unsigned int unk1 = 0x0c;
	return unk1;
}













void _UI::TUITextureScreenItem::GetRenderParams(_UI::TUISimpleRenderParameters& params) const // STUB: SHH 0x107ff050
{

	// statement

	// statement
}



unsigned int _UI::TUITextureScreenItem::GetNumberOfTextureFrames() const // FUNCTION: SHH 0x107fed70
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture->NumFrames();

	return 0;
}


void _UI::TUITextureScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107ff100
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.width = (float)GetRenderWidth();
	bounds.height = (float)GetRenderHeight();
	bounds.x = renderPosition.x - bounds.width * 0.5f;
	bounds.y = renderPosition.y - bounds.height * 0.5f;
}


unsigned int _UI::TUITextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fefd0
{
	return RND_FINALBLEND_ALPHA;
}

TResource<TRndTexture> _UI::TUITextureScreenItem::GetTexture() const // FUNCTION: SHH 0x107fefe0
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture;

	return TResource<TRndTexture>();
}

void _UI::TUIHeavyTextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x107ff330
{
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}











_UI::TUIHeavyTextureScreenItem::TUIHeavyTextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107ff1b0
	: TUITextureScreenItem(pParent, pScreen), m_color(TColor::White()), m_pTextureOverride(0),
	  m_heightScale(1.0f), m_widthScale(1.0f), m_upperLeftU(0.0f), m_upperLeftV(0.0f),
	  m_upperRightU(1.0f), m_upperRightV(0.0f), m_lowerLeftU(0.0f), m_lowerLeftV(1.0f),
	  m_lowerRightU(1.0f), m_lowerRightV(1.0f), m_rotation(0), m_finalBlendType(RND_FINALBLEND_ALPHA),
	  m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left),
	  m_bAdditiveMode(false), m_bInvertVertically(false), m_bInvertHorizontally(false), m_bPost3D(false)
{
}















































TRndTexture* _UI::TUIHeavyTextureScreenItem::GetTextureOverride() const // FUNCTION: SHH 0x107ffb90
{
	if (m_pTextureOverride)
		return m_pTextureOverride;
	return 0;
}


























void _UI::TUIHeavyTextureScreenItem::GetColor(TColor& color) const // STUB: SHH 0x107fff40
{
	// statement

	// statement

	// statement


	// statement
}




















unsigned int _UI::TUIHeavyTextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fff00
{
	return m_finalBlendType;
}

unsigned int _UI::TUIHeavyTextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fff20
{
	unsigned int flags = TUITextureScreenItem::GetRenderFlags();
	return flags;
}

float _UI::TUIHeavyTextureScreenItem::GetHeightScale() const // FUNCTION: SHH 0x107fffe0
{
	float heightScale = m_heightScale;
	float widthScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return heightScale;
}

float _UI::TUIHeavyTextureScreenItem::GetWidthScale() const // FUNCTION: SHH 0x10800070
{
	float widthScale = m_widthScale;
	float heightScale = 0.0f;
	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustScale(widthScale, heightScale);
	}
	return widthScale;
}


















int _UI::TUIHeavyTextureScreenItem::GetRotation() const // FUNCTION: SHH 0x10800100
{
	int degrees = m_rotation;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustRotation(degrees);
	}
	return degrees;
}



int _UI::TUIHeavyTextureScreenItem::GetRenderWidth() const // STUB: SHH 0x10800170 // The texture width calculation still uses different conversion and this slots.
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Width();

	return static_cast<int>(GetBaseWidth() * GetWidthScale());
}

int _UI::TUIHeavyTextureScreenItem::GetRenderHeight() const // STUB: SHH 0x108001d0 // The texture height calculation still uses different conversion and this slots.
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Height();

	return static_cast<int>(GetBaseHeight() * GetHeightScale());
}

void _UI::TUIHeavyTextureScreenItem::SetUV(float minU, float maxU, float minV, float maxV) // FUNCTION: SHH 0x10800230
{
	m_upperLeftU = minU;
	m_lowerLeftU = minU;
	m_upperRightU = maxU;
	m_lowerRightU = maxU;
	m_upperLeftV = minV;
	m_upperRightV = minV;
	m_lowerLeftV = maxV;
	m_lowerRightV = maxV;
}

void _UI::ScaleForResolution(TVector& screenPositon) // FUNCTION: SHH 0x108002c0
{
	float scale = (float)IStandard->base.pIF->pDynamicParams->ScreenResWidth / 1280.0;

	screenPositon.x *= scale;
	screenPositon.y *= scale;
}









_UI::TUILightScreenItem::TUILightScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // STUB: SHH 0x10800330 // The allocation cleanup lands at a different unwind frame offset.
	: TUIScreenItem(pParent, pScreen), m_color(255, 255, 255, 255), m_pLight(0), m_range(100)
{
	m_pLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_pLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_pLight->SetInner(1.7453293f);
	m_pLight->SetOuter(3.1415927f);
}
_UI::TUILightScreenItem::~TUILightScreenItem() // FUNCTION: SHH 0x10800450
{
	if (m_pLight)
		m_pLight->MarkForDeletion();
	m_pLight = 0;
}


TRndLight* _UI::TUILightScreenItem::GetLight() const // FUNCTION: SHH 0x108004c0
{
	return m_pLight;
}

void _UI::TUILightScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108004e0
{
	TUIScreenItem::XML_Serialize(f);

	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Range", m_range);
}
void _UI::TUILightScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10800550
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("LightColor", m_color, 0);
	aOptionsList.Opt_AddInteger("Range", m_range, 0, INT_MAX, 0);
}


















void _UI::TUILightScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x10800690
{
	TUIScreenItem::Tick(elapsed);

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	ScaleForResolution(renderPosition);

	TVector2 meshScreen;
	meshScreen.x = renderPosition.x;
	meshScreen.y = renderPosition.y;
	TMatrix4 meshWorld;
	IUIManager::Instance()->GetCamera()->ProjectScreenToWorld(meshWorld.rl, meshScreen, false, renderPosition.z);
	m_pLight->SetPosition(meshWorld.rl);
}


_UI::TUIMeshScreenItem::TUIMeshScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10800740
	: TUIStreamingScreenItem(pParent, pScreen), m_glowMeshIdx(0xffff), m_pMesh(0), m_pWeapon(0), m_xRotation(0.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f), m_bRenderInWorldList(false)
{
}

_UI::TUIMeshScreenItem::~TUIMeshScreenItem() // FUNCTION: SHH 0x10800850
{
	ReleaseMeshAndWeapon();
}











void _UI::TUIMeshScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10800b70
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

void _UI::TUIMeshScreenItem::GetOptions(TOptionsList& aOptionsList) // STUB: SHH 0x10800c30
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}

TGMAttachment* _UI::TUIMeshScreenItem::GetAttachment(TIDString) const // STUB: SHH 0x10800e00
{
	// statement
	// statement

	// statement

	// statement
	// statement


	return 0;
}

void _UI::TUIMeshScreenItem::SetMesh(const TString& meshName) // STUB: SHH 0x10800f80
{

	// statement


	// statement


	// statement

	// statement
	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement


	// statement

	// statement


	// statement

	// statement



	// statement

	// statement

	// statement

	// statement




	// statement

	// statement
}

void _UI::TUIMeshScreenItem::SetWeapon(const IWeapon* pWeapon, TIDString& glowName) // STUB: SHH 0x10801340
{
	// statement


	// statement


	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement
	// statement


	// statement
}






void _UI::TUIMeshScreenItem::GetMeshCenter() // STUB: SHH 0x108014e0
{

	// statement


	// statement
	// statement

	// statement

}

void _UI::TUIMeshScreenItem::AddModelToLights() // STUB: SHH 0x108015a0
{

	// statement

	// statement

	// statement

	// statement



}











void _UI::TUIMeshScreenItem::Release() // FUNCTION: SHH 0x108014c0
{
	ReleaseMeshAndWeapon();
}









void _UI::TUIMeshScreenItem::CreateLightList() // STUB: SHH 0x108018e0
{
	// statement

	// statement


	// statement
	// statement
	// statement




}

void _UI::TUIMeshScreenItem::Init() // STUB: SHH 0x10801a10
{
	// statement

	// statement

	// statement

	// statement


	// statement


	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement


	// statement

	// statement
	// statement


	// statement

	// statement

	// statement

}

void _UI::TUIMeshScreenItem::FreeLevelData() // STUB: SHH 0x10801d80
{
	// statement

	// statement

	// statement
	// statement



	// statement


}















void _UI::TUIMeshScreenItem::Tick(float elapsed) // STUB: SHH 0x10801e50
{
	// statement
	// statement

	// statement



	// statement
}


















void _UI::TUIMeshScreenItem::OnStreamGroupLoaded() // FUNCTION: SHH 0x10801e10
{
	SetMesh(m_meshFileName);
}



void _UI::TUIMeshScreenItem::OnStreamGroupUnloaded() // FUNCTION: SHH 0x10801e30
{
	ReleaseMeshAndWeapon();
}



float _UI::TUIMeshScreenItem::GetLerpPercent() const // FUNCTION: SHH 0x10801ec0
{
	float lerpPercent = 0.0f;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustLerp(lerpPercent);
	}
	return lerpPercent;
}

_UI::TUIMouseCursorScreenItem::TUIMouseCursorScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x108026e0
	: TUIHeavyTextureScreenItem(pParent, pScreen)
{
}

_UI::TUIMouseCursorScreenItem::~TUIMouseCursorScreenItem() // FUNCTION: SHH 0x10802710
{
}

void _UI::TUIMouseCursorScreenItem::Init() // FUNCTION: SHH 0x10802730
{
	TUITextureScreenItem::Init();
	SetVisible(false);
}


// FUNCTION: SHH 0x10805a70 ??_GTUIMouseCursorScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805b60 ??0?$TArray@PAUTUIControllerComponent@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10805be0 ??1?$TArray@PAUTUIControllerComponent@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10805cd0 ?OnHeapSwitch@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10805d10 ?OnHeapReset@?$TArray@PAUTUIControllerComponent@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10805dd0 ?Add@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEHABQAUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH 0x10805f30 ?Contains@?$TArray@PAUTUIControllerComponent@_UI@@@@QBE_NABQAUTUIControllerComponent@_UI@@@Z
// FUNCTION: SHH 0x10805f90 ??0?$TArray@PAUTUITextLine@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10806010 ??1?$TArray@PAUTUITextLine@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10806100 ?OnHeapSwitch@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806140 ?OnHeapReset@?$TArray@PAUTUITextLine@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806200 ?Add@?$TArray@PAUTUITextLine@_UI@@@@QAEHABQAUTUITextLine@_UI@@@Z
// FUNCTION: SHH 0x10806360 ?Remove@?$TArray@PAUTUITextLine@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x108063d0 ??0?$TArray@PAUTUILightScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10806450 ??1?$TArray@PAUTUILightScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10806540 ?OnHeapSwitch@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806580 ?OnHeapReset@?$TArray@PAUTUILightScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10806640 ?Add@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEHABQAUTUILightScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10806b20 ?At@?$TArray@PAUTUIControllerComponent@_UI@@@@QBEABQAUTUIControllerComponent@_UI@@H@Z
// FUNCTION: SHH 0x10806c10 ?Erase@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXPAPAUTUIControllerComponent@_UI@@0@Z
// FUNCTION: SHH 0x10806cf0 ?Expand@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10806d90 ?MoveToNewBuffer@?$TArray@PAUTUIControllerComponent@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10806e40 ?Clear@?$TArray@PAUTUITextLine@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10806ec0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QAEAAPAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x10806fb0 ?At@?$TArray@PAUTUITextLine@_UI@@@@QBEABQAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x108070a0 ?Erase@?$TArray@PAUTUITextLine@_UI@@@@QAEXPAPAUTUITextLine@_UI@@0@Z
// FUNCTION: SHH 0x10807180 ?Expand@?$TArray@PAUTUITextLine@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10807220 ?MoveToNewBuffer@?$TArray@PAUTUITextLine@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x108072d0 ?At@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEAAPAUTUILightScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x108073c0 ?Expand@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10807460 ?MoveToNewBuffer@?$TArray@PAUTUILightScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10807800 ?SetAllocLength@?$TArray@PAUTUIControllerComponent@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x108079b0 ?Allocate@?$TArray@PAUTUIControllerComponent@_UI@@@@CAPAPAUTUIControllerComponent@_UI@@H@Z
// FUNCTION: SHH 0x10807a00 ?SetAllocLength@?$TArray@PAUTUITextLine@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10807bb0 ?Allocate@?$TArray@PAUTUITextLine@_UI@@@@CAPAPAUTUITextLine@_UI@@H@Z
// FUNCTION: SHH 0x10807c00 ?SetAllocLength@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10807db0 ?Allocate@?$TArray@PAUTUILightScreenItem@_UI@@@@CAPAPAUTUILightScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10807e00 ?Erase@?$TArray@PAUTUILightScreenItem@_UI@@@@QAEXPAPAUTUILightScreenItem@_UI@@0@Z

template TArray<_UI::TUIControllerComponent*>::TArray();
template TArray<_UI::TUIControllerComponent*>::~TArray();
template void TArray<_UI::TUIControllerComponent*>::OnHeapSwitch();
template void TArray<_UI::TUIControllerComponent*>::OnHeapReset();
template int TArray<_UI::TUIControllerComponent*>::Add(_UI::TUIControllerComponent* const&);
template bool TArray<_UI::TUIControllerComponent*>::Contains(_UI::TUIControllerComponent* const&)const ;
template TArray<_UI::TUITextLine*>::TArray();
template TArray<_UI::TUITextLine*>::~TArray();
template void TArray<_UI::TUITextLine*>::OnHeapSwitch();
template void TArray<_UI::TUITextLine*>::OnHeapReset();
template int TArray<_UI::TUITextLine*>::Add(_UI::TUITextLine* const&);
template bool TArray<_UI::TUITextLine*>::Remove(int);
template TArray<_UI::TUILightScreenItem*>::TArray();
template TArray<_UI::TUILightScreenItem*>::~TArray();
template void TArray<_UI::TUILightScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUILightScreenItem*>::OnHeapReset();
template int TArray<_UI::TUILightScreenItem*>::Add(_UI::TUILightScreenItem* const&);
template _UI::TUIControllerComponent* const& TArray<_UI::TUIControllerComponent*>::At(int)const ;
template void TArray<_UI::TUIControllerComponent*>::Erase(_UI::TUIControllerComponent**, _UI::TUIControllerComponent**);
template void TArray<_UI::TUIControllerComponent*>::Expand(int);
template void TArray<_UI::TUIControllerComponent*>::MoveToNewBuffer();
template void TArray<_UI::TUITextLine*>::Clear();
template _UI::TUITextLine*& TArray<_UI::TUITextLine*>::At(int);
template _UI::TUITextLine* const& TArray<_UI::TUITextLine*>::At(int)const ;
template void TArray<_UI::TUITextLine*>::Erase(_UI::TUITextLine**, _UI::TUITextLine**);
template void TArray<_UI::TUITextLine*>::Expand(int);
template void TArray<_UI::TUITextLine*>::MoveToNewBuffer();
template _UI::TUILightScreenItem*& TArray<_UI::TUILightScreenItem*>::At(int);
template void TArray<_UI::TUILightScreenItem*>::Expand(int);
template void TArray<_UI::TUILightScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUIControllerComponent*>::SetAllocLength(int);
template _UI::TUIControllerComponent** TArray<_UI::TUIControllerComponent*>::Allocate(int);
template void TArray<_UI::TUITextLine*>::SetAllocLength(int);
template _UI::TUITextLine** TArray<_UI::TUITextLine*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::SetAllocLength(int);
template _UI::TUILightScreenItem** TArray<_UI::TUILightScreenItem*>::Allocate(int);
template void TArray<_UI::TUILightScreenItem*>::Erase(_UI::TUILightScreenItem**, _UI::TUILightScreenItem**);
// FUNCTION: SHH 0x10806a60 ??_E?$TArray@PAUTUIControllerComponent@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10806aa0 ??_G?$TArray@PAUTUITextLine@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10806ae0 ??_G?$TArray@PAUTUILightScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x108048c0 ??_ETUIScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10804a40 ??_GTUITextScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10804d30 ??_GTUINonLocalizedTextScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10804f10 ??_ETUIWordWrappedTextScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805070 ??_ETUIStreamingScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805210 ??_GTUITextureScreenItem@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x108067a0 ??$ClearAndDelete@U?$TArray@PAUTUITextLine@_UI@@@@@@YAXAAU?$TArray@PAUTUITextLine@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUITextLine*> >(TArray<_UI::TUITextLine*>&);
// FUNCTION: SHH 0x10806840 ??$rtti_cast@UTUIControllerStreamGroup@_UI@@@@YAPAUTUIControllerStreamGroup@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerStreamGroup* rtti_cast<_UI::TUIControllerStreamGroup>(TRTTI*);
// FUNCTION: SHH 0x108069f0 ??$rtti_cast@UTUILightScreenItem@_UI@@@@YAPAUTUILightScreenItem@_UI@@PAUTRTTI@@@Z
template _UI::TUILightScreenItem* rtti_cast<_UI::TUILightScreenItem>(TRTTI*);

// FUNCTION: SHH 0x10804a80 ??1TUITextScreenItem@_UI@@UAE@XZ

// FUNCTION: SHH 0x108055b0 ??_ETUIHeavyTextureScreenItem@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x10805710 ??_GTUILightScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805900 ??_ETUIMeshScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805ab0 ??C?$TResource@UTRndTexture@@@@QBEPBUTRndTexture@@XZ
template const TRndTexture* TResource<TRndTexture>::operator->() const;

void _UI::TUIScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107fb440
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.x = renderPosition.x;
	bounds.y = renderPosition.y;
	bounds.width = 0.0f;
	bounds.height = 0.0f;
}

// Compiler-generated in this object:
// STUB: SHH 0x10804b60 ??1TFontRenderParams@@QAE@XZ
// FUNCTION: SHH 0x10804bd0 ??_ETTextModified@localization@@UAEPAXI@Z
// FUNCTION: SHH 0x108068b0 ??$XML_EnumAttr@I@TXMLPropertyFormatter@@QAE_NPBDAAIPBQBD@Z
#include "XMLDataLoader.hpp"
template bool TXMLPropertyFormatter::XML_EnumAttr<unsigned int>(char const*, unsigned int&, char const* const*);
// FUNCTION: SHH 0x10807510 ??$XML_EnumAttr@I@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z
template bool TXMLPropertyTextStreamReader::XML_EnumAttr<unsigned int>(TXMLPropertyFormatter&, char const*, unsigned int&, char const* const*);
// FUNCTION: SHH 0x108076a0 ??$XML_EnumAttr@I@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z
template bool TXMLPropertyTextStreamWriter::XML_EnumAttr<unsigned int>(TXMLPropertyFormatter&, char const*, unsigned int&, char const* const*);
