#include "RenderAPI.h"
#include "StdDynArray.hpp"
namespace _UI { struct TUIControllerComponent; }
namespace _UI { struct TUITextLine; }
namespace _UI { struct TUILightScreenItem; }
#include "UIScreenItems.h"
#include "UIControllers.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "TOptionsList.h"
#include "Material/RndMaterial.h"
#include "TXMLPropertyFormatter.hpp"
#include "Scene/RndLight.hpp"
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
#include "MouseCursor.h"
#include "GObjects/IWeapon.h"
#include "../GMesh/GMMesh.h"
#include "../GMesh/GMAttachment.h"
#include "RndModel.hpp"
#include <algorithm>
#include "../GMesh/GMMeshSpec.h"
#include "../GMesh/GMAnimMesh.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Lerp.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "VariableOperationNames.h"
// flags: /D RND_EXTERNAL
namespace _UI
{
const char* FINALBLEND_TYPES[] = { "RND_FINALBLEND_REPLACE", "RND_FINALBLEND_ALPHA", "RND_FINALBLEND_MULTIPLY", "RND_FINALBLEND_ADD", "RND_FINALBLEND_SUBTRACT", "RND_FINALBLEND_ADD_ALPHA", "RND_FINALBLEND_MULTIPLY_ADD", NULL };
}
// Starts visible and opaque at the origin of its parent. The parent is null for an item at the top level.
_UI::TUIScreenItem::TUIScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fabf0
	: m_position(0.0f, 0.0f, 0.0f), m_alpha(1.0f), m_bVisible(true)
{
	m_pParent = pParent;
	m_pScreen = pScreen;
}
// Deletes the child items.
_UI::TUIScreenItem::~TUIScreenItem() // FUNCTION: SHH 0x107facc0
{
	ClearAndDelete(m_dChildren);
}
// Reads or writes the position, visibility, alpha and child items.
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
// Offers the position, visibility and alpha for editing.
void _UI::TUIScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fae10
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("X", m_position.x, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Y", m_position.y, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("Z", m_position.z, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("Visible", m_bVisible, 0);
	aOptionsList.Opt_AddFloat("Alpha", m_alpha, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Lets the child items precache their resources.
void _UI::TUIScreenItem::PreCache() // FUNCTION: SHH 0x107fb010
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->PreCache();
	}
}
// Initializes the child items.
void _UI::TUIScreenItem::Init() // FUNCTION: SHH 0x107fb070
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Init();
	}
}
// Tells the child items that the level has started.
void _UI::TUIScreenItem::InitInLevel() // FUNCTION: SHH 0x107fb0d0
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->InitInLevel();
	}
}
// Updates the child items.
void _UI::TUIScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x107fb130
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Tick(elapsed);
	}
}
// Deletes the child items that were allocated for the level. The others only free their own level data.
void _UI::TUIScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fb1a0
{
	for (int i = m_dChildren.Length() - 1; i >= 0; --i)
	{
		TUIScreenItem* pChild = m_dChildren.At(i);
		if (pChild && !Mem_DataIsInGlobalHeap(pChild))
		{
			delete pChild;
			m_dChildren.Remove(i);
		}
		else
		{
			pChild->FreeLevelData();
		}
	}
}
// Draws nothing. A plain screen item only groups its children.
void _UI::TUIScreenItem::Render() // FUNCTION: SHH 0x107fb250
{
}
// Draws all items below this one, each parent before its children. Does not draw the item itself.
void _UI::TUIScreenItem::RenderChildren() // FUNCTION: SHH 0x107fb260
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		m_dChildren[i]->Render();
		m_dChildren[i]->RenderChildren();
	}
}
// Returns this item or the first descendant with the given name, or null.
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
// Gives the position on the screen, with the offsets from controllers and from all parents added.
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
// Gives an empty rectangle at the item's position, because a plain screen item has no size.
void _UI::TUIScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107fb440
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.x = renderPosition.x;
	bounds.y = renderPosition.y;
	bounds.width = 0.0f;
	bounds.height = 0.0f;
}
// Adds all descendants to the array, children before their parent, and this item last if asked.
void _UI::TUIScreenItem::GetChildren(TArray<_UI::TUIScreenItem *>& dChildren, bool bIncludeRoot) // FUNCTION: SHH 0x107fb4a0
{
	int count = m_dChildren.Length();
	for (int i = 0; i < count; ++i)
		m_dChildren[i]->GetChildren(dChildren, true);

	if (bIncludeRoot)
		dChildren.Add(this);

}
// Returns the direct child with the given name, or null. Does not look further down.
_UI::TUIScreenItem* _UI::TUIScreenItem::GetChild(TIDString name) const // FUNCTION: SHH 0x107fb510
{
	for (int i = 0, nChildren = m_dChildren.Length(); i < nChildren; ++i)
	{
		if (m_dChildren[i]->GetName() == name)
			return m_dChildren[i];
	}

	return 0;
}
// Shows or hides the item. Its children are hidden along with it.
void _UI::TUIScreenItem::SetVisible(bool bVisible) // FUNCTION: SHH 0x107fb660
{
	m_bVisible = bVisible;
}
// Sets the item's own alpha, limited to 0 to 1, before parents and controllers are applied.
void _UI::TUIScreenItem::SetBaseAlpha(float alpha) // FUNCTION: SHH 0x107fb680
{
	m_alpha = MMin(MMax(alpha, 0.0), 1.0);
}
// Returns whether the item and all its parents are visible.
bool _UI::TUIScreenItem::IsVisible() const // FUNCTION: SHH 0x107fb700
{
	if (m_pParent && !m_pParent->IsVisible())
		return false;

	return m_bVisible;
}
// Returns the alpha to draw with: the item's own, multiplied by its parents' and adjusted by controllers.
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
// Attaches a controller that adjusts how the item is drawn. Does nothing if it is attached already.
void _UI::TUIScreenItem::AddComponent(TUIControllerComponent* pController) // FUNCTION: SHH 0x107fb7d0
{
	if (m_dComponents.Contains(pController) == true)
		return;






	m_dComponents.Add(pController);
	pController->OnComponentAdded(this);
}
// Detaches a controller. Does nothing if it was not attached.
void _UI::TUIScreenItem::RemoveComponent(_UI::TUIControllerComponent* pController) // FUNCTION: SHH 0x107fb820
{

	if (!m_dComponents.Contains(pController))
		return;




	m_dComponents.Erase(std::find(m_dComponents.Begin(), m_dComponents.End(), pController));
	pController->OnComponentRemoved(this);
}
// Starts without text, aligned to the left and the top, at normal size.
_UI::TUITextScreenItem::TUITextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fb8f0
	: TUIScreenItem(pParent, pScreen), m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left), m_pText(0), m_heightScale(1.0f), m_widthScale(1.0f), m_bRenderPost3D(false)
{
}
// Shows the text with the given tag in the current language.
void _UI::TUITextScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x107fb9d0
{
	m_textTag = textTag;
	m_pText = IStandard->base.pIF->pStringTable->GetLocalText(textTag, 0).UnicodeString();
}
// Removes the text, so that nothing is drawn. The tag is kept.
void _UI::TUITextScreenItem::ClearText() // FUNCTION: SHH 0x107fba90
{
	m_pText = 0;
}
// Reads or writes the text tag, font, color, alignment, scale and whether to draw after the 3D items.
void _UI::TUITextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fbab0
{
	TUIScreenItem::XML_Serialize(f);
	f.XML_Attr("TextTag", m_textTag);
	f.XML_Attr("FontName", m_fontName);
	f.XML_Attr("ColorName", m_colorName);
	f.XML_Attr("RenderPost3D", m_bRenderPost3D);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
	f.XML_EnumAttr("Justification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), _UI::UI_VERTICAL_TEXT_JUSTIFICATION);
}
// Offers the text tag, font, color, horizontal alignment and draw order for editing.
void _UI::TUITextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fbba0
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("TextTag", m_textTag, 0);
	aOptionsList.Opt_AddIDString("FontName", m_fontName, 0);
	aOptionsList.Opt_AddIDString("ColorName", m_colorName, 0);
	aOptionsList.Opt_AddBool("RenderPost3D", m_bRenderPost3D, 0);
	aOptionsList.Opt_AddIntDropList("Justification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION, 0);
}
// Looks up the text for the tag. In Japanese the item gets the Japanese font, whatever font the settings name.
void _UI::TUITextScreenItem::Init() // FUNCTION: SHH 0x107fbca0
{
	TUIScreenItem::Init();


	if (GetScreen()->GetManager()->GetUILanguage() == UILanguage_Japanese)
		SetFontName(TIDStringLiteral("shv_font_japanese"));

	SetText(m_textTag);
}
// Returns the name of the font.
TIDString _UI::TUITextScreenItem::GetFontName() const // FUNCTION: SHH 0x107fbd80
{
	return m_fontName;
}
// Gives the named text color, or white if there is none, with the item's alpha applied.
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
// Returns the width of the text in its font, without the item's scale.
int _UI::TUITextScreenItem::GetWidth() const // FUNCTION: SHH 0x107fbea0
{
	return (int)TGO::GetFontManager()->GetStringWidth(GetFontName(), GetText());
}
// Returns the height scale after the attached controllers have changed it.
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
// Returns the width scale after the attached controllers have changed it.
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
// Draws the text, aligned around its position. Skips it when hidden, empty or fully transparent.
void _UI::TUITextScreenItem::Render() // FUNCTION: SHH 0x107fc060
{
	if (!IsVisible())
		return;
	if (!m_pText)
		return;
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	TColor color;
	GetColor(color);
	if (color.a == 0)
		return;
	switch (GetHorizontalJustification())
	{
	case Justify_Left: renderPosition.x = renderPosition.x; break;
	case Justify_Center: renderPosition.x -= (TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) / 2.0) * GetWidthScale(); break;
	case Justify_Right: renderPosition.x -= TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale(); break;
	default: renderPosition.x = renderPosition.x; break;
	}
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
	case Justify_Center: renderPosition.y -= (TGO::GetFontManager()->GetStringHeight(GetFontName()) / 2.0) * GetHeightScale(); break;
	case Justify_Right: renderPosition.y -= TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	TFontRenderParams params(renderPosition);
	params.pUnicodeString = m_pText;
	params.fontName = GetFontName();
	params.startColor = color;
	params.renderColor = color;
	params.renderList = GetScreen()->GetManager()->Get2DRenderList(RenderPost3D());
	params.heightScale = GetHeightScale();
	params.widthScale = GetWidthScale();
	TGO::GetFontManager()->RenderString(params);
}
// Copies position, alpha, text, font, color, alignment and scale from another text item, but no children.
void _UI::TUITextScreenItem::Clone(_UI::TUITextScreenItem* pScreenItem) // FUNCTION: SHH 0x107fc5e0
{
	if (!pScreenItem)
		return;
	TVector basePos;
	pScreenItem->GetBasePosition(basePos);
	SetBasePosition(basePos);
	SetBaseAlpha(pScreenItem->GetBaseAlpha());

	SetText(pScreenItem->GetTextTag());
	SetTextColorName(pScreenItem->GetColorName());
	SetFontName(pScreenItem->GetFontName());
	SetVerticalJustification(pScreenItem->GetVerticalJustification());
	SetHorizontalJustification(pScreenItem->GetHorizontalJustification());

	SetHeightScale(pScreenItem->GetHeightScale());
	SetWidthScale(pScreenItem->GetWidthScale());
}
// Gives the rectangle that the text covers, with alignment and scale included. A text must be set.
void _UI::TUITextScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107fc870
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	switch (GetHorizontalJustification())
	{
	case Justify_Left: renderPosition.x = renderPosition.x; break;
	case Justify_Center: renderPosition.x -= (TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) / 2.0) * GetWidthScale(); break;
	case Justify_Right: renderPosition.x -= TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale(); break;
	default: renderPosition.x = renderPosition.x; break;
	}
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
	case Justify_Center: renderPosition.y -= (TGO::GetFontManager()->GetStringHeight(GetFontName()) / 2.0) * GetHeightScale(); break;
	case Justify_Right: renderPosition.y -= TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	bounds.x = renderPosition.x;
	bounds.y = renderPosition.y;
	bounds.width = TGO::GetFontManager()->GetStringWidth(GetFontName(), m_pText) * GetWidthScale();
	bounds.height = TGO::GetFontManager()->GetStringHeight(GetFontName()) * GetHeightScale();
}
// A text item that shows a plain string instead of a translated text.
_UI::TUINonLocalizedTextScreenItem::TUINonLocalizedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fcd70
	: TUITextScreenItem(pParent, pScreen)
{
}
// Reads or writes the string to show.
void _UI::TUINonLocalizedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fce20
{
	TUITextScreenItem::XML_Serialize(f);
	f.XML_Attr("Text", m_text);
}
// Offers the string for editing.
void _UI::TUINonLocalizedTextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fce60
{
	TUITextScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("Text", m_text, 0);
}
// Shows the given string as it is, without a translation. The item keeps its own copy.
void _UI::TUINonLocalizedTextScreenItem::SetNonLocalizedText(TString text) // FUNCTION: SHH 0x107fceb0
{
	m_nonLocalizedText.Clear();
	m_nonLocalizedText.AppendText(*text);
	SetText(m_nonLocalizedText.UnicodeString());
}
// Shows the string from the settings in place of the text for the tag.
void _UI::TUINonLocalizedTextScreenItem::Init() // FUNCTION: SHH 0x107fcf60
{
	TUITextScreenItem::Init();
	SetNonLocalizedText(m_text);
}
// Frees the children's level data, and the copy of the string if that was allocated for the level.
void _UI::TUINonLocalizedTextScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fcfa0
{
	TUIScreenItem::FreeLevelData();
	m_nonLocalizedText.OnHeapReset();
}




































































































































// Copies a piece of a longer text into one line of its own. The caller must keep the piece shorter than the
// line buffer.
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
// Has no text at first. Lines may be 2000 units wide, and at most 100 of them are shown.
_UI::TUIWordWrappedTextScreenItem::TUIWordWrappedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fd0d0
	: TUITextScreenItem(pParent, pScreen), m_maxWidth(2000), m_maxLines(100), m_lineSpacing(0), m_startingLine(0)
{
}
// Deletes the lines.
_UI::TUIWordWrappedTextScreenItem::~TUIWordWrappedTextScreenItem() // FUNCTION: SHH 0x107fd170
{
	ClearAndDelete(m_dTextLines);
}
// Reads or writes the maximum width, number of lines, line spacing and first line to show.
void _UI::TUIWordWrappedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fd1e0
{
	TUITextScreenItem::XML_Serialize(f);
	f.XML_Attr("MaxWidth", m_maxWidth);
	f.XML_Attr("MaxLines", m_maxLines);
	f.XML_Attr("LineSpacing", m_lineSpacing);
	f.XML_Attr("StartingLine", m_startingLine);
}
// Offers the wrap width, line count, line spacing and first line for editing.
void _UI::TUIWordWrappedTextScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fd260
{
	TUITextScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddInteger("MaxWidth", m_maxWidth, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("MaxLines", m_maxLines, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("LineSpacing", m_lineSpacing, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddInteger("StartingLine", m_startingLine, -2147483646, 2147483647, 0);
}
// Takes the line spacing from the height of the font if none is set.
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
// Looks up the text with the given tag and splits it into lines.
void _UI::TUIWordWrappedTextScreenItem::SetText(TIDString textTag) // FUNCTION: SHH 0x107fd420
{
	TUITextScreenItem::SetText(textTag);

	SetText(IStandard->base.pIF->pStringTable->GetLocalText(textTag, 0));
}




// Splits the text into lines no wider than the maximum width, breaking at the last space. Characters that the
// font does not have count as spaces. A word that is too wide for a line loses its beginning, up to the
// character that no longer fits, and leaves an empty line behind. An empty text gives one empty line.
void _UI::TUIWordWrappedTextScreenItem::SetText(localization::TText text) // FUNCTION: SHH 0x107fd4c0
{
	TUITextScreenItem::SetText(text.UnicodeString());
	if (!GetText())
		return;
	const unsigned short* pOrignalText = text.UnicodeString();
	int length = text.Length() + 1;
	ASSERTMSG(length < UI_WORD_WRAPPED_TEXT_MAX_LENGTH, "More characters in a Word Wrapped Text than Allowed");
	unsigned short pText[UI_WORD_WRAPPED_TEXT_MAX_LENGTH];
	MemCpy(pText, pOrignalText, length * sizeof(unsigned short));
	if (!pText)
		return;
	ClearAndDelete(m_dTextLines);
	TFont* pFont = TGO::GetFontManager()->GetFontByName(GetFontName());
	if (!pFont)
		return;
	int lineWidth = 0;
	int lastSpaceIndex = 0;
	int currentIndex = 0;
	int charWidth = 0;
	int kerning = (int)pFont->GetKerning();
	int spaceWidth = (int)pFont->GetSpaceWidth();
	int lineStartIndex = 0;
	int currentLine = 0;
	bool bSpaceFound = false;
	while (unsigned short pChar = pText[currentIndex])
	{
		TFontCharacter* pCharacter = pFont->FindCharacter(pChar);
		if (OnCharacterEvent(pText, pChar, currentIndex, lineWidth, lastSpaceIndex, length, currentLine, lineStartIndex, bSpaceFound))
			continue;
		if (!pCharacter)
		{
			lineWidth += spaceWidth;
			lastSpaceIndex = currentIndex;
			++currentIndex;
			bSpaceFound = true;
			continue;
		}
		charWidth = (int)pCharacter->GetWidth();
		if (lineWidth + charWidth > m_maxWidth)
		{
			TUITextLine* pLine = new TUITextLine(pText, lineStartIndex, lastSpaceIndex - lineStartIndex);
			m_dTextLines.Add(pLine);
			++currentLine;
			if (bSpaceFound == true)
			{
				currentIndex = lastSpaceIndex + 1;
				bSpaceFound = false;
			}
			else
			{
				++currentIndex;
			}
			lineStartIndex = currentIndex;
			lineWidth = 0;
		}
		else
		{
			lineWidth += charWidth;
			lineWidth += kerning;
			++currentIndex;
		}
	}
	TUITextLine* pLine = new TUITextLine(pText, lineStartIndex, currentIndex - lineStartIndex);
	m_dTextLines.Add(pLine);
}
// Frees the children's level data and deletes the lines that were allocated for the level.
void _UI::TUIWordWrappedTextScreenItem::FreeLevelData() // FUNCTION: SHH 0x107fda10
{
	TUIScreenItem::FreeLevelData();

	for (int i = m_dTextLines.Length() - 1; i >= 0; --i)
	{
		if (!Mem_DataIsInGlobalHeap(m_dTextLines[i]))
		{
			delete m_dTextLines[i];
			m_dTextLines.Remove(i);
		}
	}
}
// Skips a tag in angle brackets, or ends the line at a backslash with an n. Returns whether it found either.
bool _UI::TUIWordWrappedTextScreenItem::OnCharacterEvent(unsigned short* pText, unsigned short pCharacter, int& currentIndex, int& lineWidth, int& lastSpaceIndex, int& totalStringLength, int& currentLine, int& lineStartIndex, bool& bSpaceFound) // FUNCTION: SHH 0x107fdab0
{
	if (pCharacter == L'<')
	{
		++currentIndex;

		while ((pCharacter = pText[currentIndex]) != 0)
		{
			if (pCharacter == L'>')
			{
				++currentIndex;
				break;
			}
			++currentIndex;
		}
		return true;
	}
	if (pCharacter == L'\\' && pText[currentIndex + 1] == L'n')
	{
		m_dTextLines.Add(new TUITextLine(pText, lineStartIndex, currentIndex - lineStartIndex));
		++currentLine;
		++currentIndex;
		++currentIndex;
		lastSpaceIndex = currentIndex;
		lineStartIndex = currentIndex;
		lineWidth = 0;
		return true;
	}
	return false;
}
// Removes the text and all its lines.
void _UI::TUIWordWrappedTextScreenItem::ClearText() // FUNCTION: SHH 0x107fdc20
{
	TUITextScreenItem::ClearText();
	ClearAndDelete(m_dTextLines);
}
// Returns the width of the widest line, without the item's scale.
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
// Returns the width of one line, without the item's scale. The index is not checked.
int _UI::TUIWordWrappedTextScreenItem::GetLineWidth(int lineIndex) const // FUNCTION: SHH 0x107fdcc0
{
	return (int)TGO::GetFontManager()->GetStringWidth(GetFontName(), m_dTextLines[lineIndex]->lineInfo);
}
// Draws the lines from the starting line on, up to the maximum. The item's scale does not change the letters.
void _UI::TUIWordWrappedTextScreenItem::Render() // FUNCTION: SHH 0x107fdd70
{
	if (!IsVisible())
		return;
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	TColor color;
	GetColor(color);
	if (color.a == 0)
		return;
	switch (GetVerticalJustification())
	{
	case Justify_Left: renderPosition.y = renderPosition.y; break;
	case Justify_Center: renderPosition.y -= (m_lineSpacing * GetHeightScale() * m_dTextLines.Length()) / 2.0; break;
	case Justify_Right: renderPosition.y -= m_lineSpacing * GetHeightScale() * m_dTextLines.Length(); break;
	default: renderPosition.y = renderPosition.y; break;
	}
	float renderXCoordinate = renderPosition.x;
	TFontRenderParams params(renderPosition);
	params.fontName = GetFontName();
	params.startColor = color;
	params.renderColor = color;
	params.renderList = GetScreen()->GetManager()->Get2DRenderList(RenderPost3D());
	for (int i = m_startingLine, totalLines = m_dTextLines.Length(); i < totalLines; ++i)
	{
		if (i < m_startingLine + m_maxLines)
		{
			switch (GetHorizontalJustification())
			{
			case Justify_Left: renderPosition.x = renderXCoordinate; break;
			case Justify_Center: renderPosition.x = renderXCoordinate - ((float)GetLineWidth(i) / 2.0f); break;
			case Justify_Right: renderPosition.x = renderXCoordinate - (float)GetLineWidth(i); break;
			case Justify_Center_Left_Aligned: renderPosition.x = renderXCoordinate - ((float)GetWidth() / 2.0f); break;
			default: renderPosition.x = renderXCoordinate; break;
			}
			params.vector = renderPosition;
			params.pUnicodeString = m_dTextLines[i]->lineInfo;
			TGO::GetFontManager()->RenderString(params);
		}
		renderPosition.y += m_lineSpacing;
	}
}
// Belongs to no stream group until the group is looked up by name.
_UI::TUIStreamingScreenItem::TUIStreamingScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fe230
	: TUIScreenItem(pParent, pScreen), m_pStreamGroup(0)
{
}
// Only forgets the stream group, which belongs to its screen.
_UI::TUIStreamingScreenItem::~TUIStreamingScreenItem() // FUNCTION: SHH 0x107fe2a0
{
	m_pStreamGroup = 0;
}
// Reads or writes the name of the stream group that loads the item's resources.
void _UI::TUIStreamingScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fe300
{
	TUIScreenItem::XML_Serialize(f);
	f.XML_Attr("StreamGroupName", m_streamingGroupName);
}
// Offers the name of the stream group for editing.
void _UI::TUIStreamingScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe340
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("StreamGroupName", m_streamingGroupName, 0);
}
// Finds the stream group by name, registers it if needed, and joins it. Without one, nothing is streamed.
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
// Precaches the children and joins the stream group.
void _UI::TUIStreamingScreenItem::PreCache() // FUNCTION: SHH 0x107fe400
{
	TUIScreenItem::PreCache();
	SetupStreamGroup();
}
// Initializes the children and joins the stream group.
void _UI::TUIStreamingScreenItem::Init() // FUNCTION: SHH 0x107fe420
{
	TUIScreenItem::Init();
	SetupStreamGroup();
}
// Returns whether the item's stream group is loaded. Always true for an item that is not streamed.
bool _UI::TUIStreamingScreenItem::IsLoaded() const // FUNCTION: SHH 0x107fe440
{
	if (IsStreamed())
		return IStandard->base.pIF->pStreamMgr->IsStreamGroupLoaded(GetStreamGroup()->GetStreamGroupIndex());
	return true;
}
// Returns the stream group, or null if the item is not streamed.
_UI::TUIControllerStreamGroup* _UI::TUIStreamingScreenItem::GetStreamGroup() const // FUNCTION: SHH 0x107fe490
{
	return m_pStreamGroup;
}
// Has no texture yet, and is shown with and without a mouse.
_UI::TUITextureScreenItem::TUITextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107fe4b0
	: TUIStreamingScreenItem(pParent, pScreen), m_bHideIfUsingMouse(false), m_bHideIfNotUsingMouse(false)
{
}
// Releases the texture.
_UI::TUITextureScreenItem::~TUITextureScreenItem() // FUNCTION: SHH 0x107fe580
{
	ClearTexture(false);
}
// Returns the width of the texture in pixels, or 0 without a texture.
int _UI::TUITextureScreenItem::GetBaseWidth() const // FUNCTION: SHH 0x107fe620
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Width();

	return 0;
}
// Returns the height of the texture in pixels, or 0 without a texture.
int _UI::TUITextureScreenItem::GetBaseHeight() const // FUNCTION: SHH 0x107fe690
{
	TResource<TRndTexture> pTexture = GetTexture();

	if (pTexture.IsPtrValid())
		return pTexture->Height();

	return 0;
}
// Reads or writes the texture names and mouse options. A name for this platform replaces the general one.
void _UI::TUITextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107fe700
{
	TUIStreamingScreenItem::XML_Serialize(f);
	f.XML_Attr("FileName", m_textureFileName);
	f.XML_Attr("PCFileName", m_pcTextureFileName);
	f.XML_Attr("XboxFileName", m_xboxTextureFileName);
	f.XML_Attr("PS3FileName", m_ps3TextureFileName);
	TString platformSpecificFileName;
	if (f.XML_IsReading() == true)
	{
		switch (GetScreen()->GetScreenList()->GetManager()->GetUIPlatform())
		{
		case UIPlatform_PC:
			platformSpecificFileName = m_pcTextureFileName;
			break;
		case UIPlatform_Xbox_360:
			platformSpecificFileName = m_xboxTextureFileName;
			break;
		case UIPlatform_Playstation_3:
			platformSpecificFileName = m_ps3TextureFileName;
			break;
		}
		if (platformSpecificFileName.Length() > 0)
			m_textureFileName = platformSpecificFileName;
	}
	f.XML_Attr("HideIfUsingMouse", m_bHideIfUsingMouse);
	f.XML_Attr("HideIfNotUsingMouse", m_bHideIfNotUsingMouse);
}
// Offers the general texture name and the mouse options for editing.
void _UI::TUITextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe8b0
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_textureFileName, 0);
	aOptionsList.Opt_AddBool("HideIfUsingMouse", m_bHideIfUsingMouse, 0);
	aOptionsList.Opt_AddBool("HideIfNotUsingMouse", m_bHideIfNotUsingMouse, 0);
}
// Precaches the texture in the item's stream group. The game's logo also brings in its Japanese version.
void _UI::TUITextureScreenItem::PreCache() // FUNCTION: SHH 0x107fe950
{
	TUIStreamingScreenItem::PreCache();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	TResource_Base* pTexture = IStandard->base.pIF->pRes->PreCache(m_textureFileName, RESOURCETYPE_TEXTURE, 0);
	if (pTexture)
		pTexture->m_flags |= 0x2000;
	if (StrICmp(*m_textureFileName, "shv_logoshh01") == 0)
	{
		TResource_Base* pJPTexture = IStandard->base.pIF->pRes->PreCache("shh_shhlogojapanese01", RESOURCETYPE_TEXTURE, 0);
		if (pJPTexture)
			pJPTexture->m_flags |= 0x2000;
	}
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}
// Loads the texture that is named in the settings.
void _UI::TUITextureScreenItem::Init() // FUNCTION: SHH 0x107feae0
{
	TUIStreamingScreenItem::Init();
	SetTexture(m_textureFileName);
}
// Replaces the texture with another one, and keeps that one locked in memory.
void _UI::TUITextureScreenItem::SetTexture(const TString& textureName) // FUNCTION: SHH 0x107feb10
{
	ClearTexture(false);
	m_textureFileName = textureName;
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	IStandard->base.pIF->pRes->GetResource(m_pTexture, textureName, RESOURCETYPE_TEXTURE);
	IStandard->base.pIF->Res()->Lock(m_pTexture.m_pResBase, 0);
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}
// Unlocks and drops the texture. Can also forget its name.
void _UI::TUITextureScreenItem::ClearTexture(bool bClearTextureName) // FUNCTION: SHH 0x107fec50
{
	if (IsValid())
		IStandard->base.pIF->Res()->Unlock(m_pTexture.m_pResBase, false, false);

	m_pTexture = TResource<TRndTexture>();

	if (bClearTextureName)
		m_textureFileName = "";
}
// Selects the frame of an animated texture. Does nothing without a texture.
void _UI::TUITextureScreenItem::SetTextureFrame(unsigned int frameNumber) // FUNCTION: SHH 0x107fecf0
{
	if (m_pTexture.IsPtrValid())
		m_pTexture->SetFrame(frameNumber);
}
// Returns the number of frames in the texture, or 0 without one.
unsigned int _UI::TUITextureScreenItem::GetNumberOfTextureFrames() const // FUNCTION: SHH 0x107fed70
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture->NumFrames();

	return 0;
}
// Draws the texture once it is loaded, unless the item is hidden or the mouse options rule it out.
void _UI::TUITextureScreenItem::Render() // FUNCTION: SHH 0x107fede0
{
	if (!IsVisible())
		return;
	if (!(GetTexture() != 0))
		return;
	if (!IsLoaded())
		return;
	if (m_bHideIfUsingMouse && (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
		return;
	if (m_bHideIfNotUsingMouse && static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) &&
		!static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		return;

	TUISimpleRenderParameters params;
	GetRenderParams(params);
	GetScreen()->GetScreenList()->GetManager()->RenderTexture(params);
}
// Returns the fixed render flags that all UI textures use.
unsigned int _UI::TUITextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fefb0
{

	unsigned int unk1 = 0x0c;
	return unk1;
}
// Returns normal alpha blending.
unsigned int _UI::TUITextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fefd0
{
	return RND_FINALBLEND_ALPHA;
}
// Returns the texture, or an empty reference if none is loaded.
TResource<TRndTexture> _UI::TUITextureScreenItem::GetTexture() const // FUNCTION: SHH 0x107fefe0
{
	if (m_pTexture.IsPtrValid())
		return m_pTexture;

	return TResource<TRndTexture>();
}
// Fills in what is needed to draw the texture: position, size, alpha and blending.
void _UI::TUITextureScreenItem::GetRenderParams(_UI::TUISimpleRenderParameters& params) const // FUNCTION: SHH 0x107ff050
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);

	params.Create(GetTexture(), GetRenderFlags(), GetFinalBlendType(), renderPosition, (float)GetRenderWidth(), (float)GetRenderHeight(), GetRenderAlpha(), false);
}
// Gives the rectangle centered on the item's position, though a plain item is drawn right of and below it.
void _UI::TUITextureScreenItem::GetRenderBounds(TRectangle& bounds) const // FUNCTION: SHH 0x107ff100
{
	TVector renderPosition;
	GetRenderPosition(renderPosition);
	bounds.width = (float)GetRenderWidth();
	bounds.height = (float)GetRenderHeight();
	bounds.x = renderPosition.x - bounds.width * 0.5f;
	bounds.y = renderPosition.y - bounds.height * 0.5f;
}
// Shows the whole texture untinted, unscaled and unrotated, with alpha blending, unless set otherwise.
_UI::TUIHeavyTextureScreenItem::TUIHeavyTextureScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x107ff1b0
	: TUITextureScreenItem(pParent, pScreen), m_color(TColor::White()), m_pTextureOverride(0),
	  m_heightScale(1.0f), m_widthScale(1.0f), m_upperLeftU(0.0f), m_upperLeftV(0.0f),
	  m_upperRightU(1.0f), m_upperRightV(0.0f), m_lowerLeftU(0.0f), m_lowerLeftV(1.0f),
	  m_lowerRightU(1.0f), m_lowerRightV(1.0f), m_rotation(0), m_finalBlendType(RND_FINALBLEND_ALPHA),
	  m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left),
	  m_bAdditiveMode(false), m_bInvertVertically(false), m_bInvertHorizontally(false), m_bPost3D(false)
{
}
// Reads or writes the UV corners, mirroring, rotation, scale, blending, alignment and color.
void _UI::TUIHeavyTextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107ff330
{
	TUITextureScreenItem::XML_Serialize(f);

	f.XML_Attr("UpperLeftU", m_upperLeftU);
	f.XML_Attr("UpperLeftV", m_upperLeftV);
	f.XML_Attr("UpperRightU", m_upperRightU);
	f.XML_Attr("UpperRightV", m_upperRightV);
	f.XML_Attr("LowerLeftU", m_lowerLeftU);
	f.XML_Attr("LowerLeftV", m_lowerLeftV);
	f.XML_Attr("LowerRightU", m_lowerRightU);
	f.XML_Attr("LowerRightV", m_lowerRightV);

	f.XML_Attr("RenderPost3D", m_bPost3D);
	f.XML_Attr("Additive", m_bAdditiveMode);
	f.XML_Attr("InvertVertically", m_bInvertVertically);
	f.XML_Attr("InvertHorizontally", m_bInvertHorizontally);
	f.XML_Attr("Rotation", m_rotation);
	f.XML_Attr("HeightScale", m_heightScale);
	f.XML_Attr("WidthScale", m_widthScale);
	f.XML_EnumAttr("FinalBlendType", m_finalBlendType, _UI::FINALBLEND_TYPES);
	f.XML_EnumAttr("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), _UI::UI_HORIZONTAL_TEXT_JUSTIFICATION);
	f.XML_EnumAttr("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), _UI::UI_VERTICAL_TEXT_JUSTIFICATION);
	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
}
// Offers the UV corners, mirroring, rotation, scale, blending, alignment and color for editing.
void _UI::TUIHeavyTextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ff540
{
	TUITextureScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddFloat("UpperLeftU", m_upperLeftU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperLeftV", m_upperLeftV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperRightU", m_upperRightU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("UpperRightV", m_upperRightV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerLeftU", m_lowerLeftU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerLeftV", m_lowerLeftV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerRightU", m_lowerRightU, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("LowerRightV", m_lowerRightV, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddBool("Additive", m_bAdditiveMode, 0);
	aOptionsList.Opt_AddBool("InvertVertically", m_bInvertVertically, 0);
	aOptionsList.Opt_AddBool("InvertHorizontally", m_bInvertHorizontally, 0);
	aOptionsList.Opt_AddInteger("Rotation", m_rotation, -2147483646, 2147483647, 0);
	aOptionsList.Opt_AddFloat("HeightScale", m_heightScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("WidthScale", m_widthScale, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIntDropList("FinalBlendType", reinterpret_cast<int&>(m_finalBlendType), FINALBLEND_TYPES, 0);
	aOptionsList.Opt_AddIntDropList("HorizontalJustification", reinterpret_cast<int&>(m_eHorizontalJustification), UI_HORIZONTAL_TEXT_JUSTIFICATION, 0);
	aOptionsList.Opt_AddIntDropList("VerticalJustification", reinterpret_cast<int&>(m_eVerticalJustification), UI_VERTICAL_TEXT_JUSTIFICATION, 0);
	aOptionsList.Opt_AddColor("Color", m_color, 0);
}
// Returns the texture shown in place of the item's own, such as a movie frame, or null.
TRndTexture* _UI::TUIHeavyTextureScreenItem::GetTextureOverride() const // FUNCTION: SHH 0x107ffb90
{
	if (m_pTextureOverride)
		return m_pTextureOverride;
	return 0;
}
// Builds the four corners from the UVs, mirrors, rotates and aligns them, and moves them into place.
void _UI::TUIHeavyTextureScreenItem::GetRenderParams(TUISimpleRenderParameters& params) const // FUNCTION: SHH 0x107ffbc0
{
	TColor color;
	GetColor(color);
	float width = (float)GetRenderWidth();
	float height = (float)GetRenderHeight();

	params.Texture = GetTexture();
	params.TextureOverride = GetTextureOverride();
	params.RenderFlags = GetRenderFlags();
	params.FinalBlendType = GetFinalBlendType();
	params.Post3D = m_bPost3D;

	params.VertexList[0].U = m_upperLeftU;
	params.VertexList[0].V = m_upperLeftV;
	params.VertexList[0].color = color;
	params.VertexList[0].position.x = m_upperLeftU * width;
	params.VertexList[0].position.y = m_upperLeftV * height;

	params.VertexList[2].U = m_upperRightU;
	params.VertexList[2].V = m_upperRightV;
	params.VertexList[2].color = color;
	params.VertexList[2].position.x = m_upperRightU * width;
	params.VertexList[2].position.y = m_upperRightV * height;

	params.VertexList[1].U = m_lowerLeftU;
	params.VertexList[1].V = m_lowerLeftV;
	params.VertexList[1].color = color;
	params.VertexList[1].position.x = m_lowerLeftU * width;
	params.VertexList[1].position.y = m_lowerLeftV * height;

	params.VertexList[3].U = m_lowerRightU;
	params.VertexList[3].V = m_lowerRightV;
	params.VertexList[3].color = color;
	params.VertexList[3].position.x = m_lowerRightU * width;
	params.VertexList[3].position.y = m_lowerRightV * height;

	if (IsVerticallyInverted())
		params.InvertVertically();
	if (IsHorizontallyInverted())
		params.InvertHorizontally();

	params.Rotate(GetRotation());
	params.JustifyHorizontally(GetHorizontalJustification());
	params.JustifyVertically(GetVerticalJustification());

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	params.AdjustRenderPosition(renderPosition);
}
// Returns the blend type from the settings. The additive option has no influence on it.
unsigned int _UI::TUIHeavyTextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fff00
{
	return m_finalBlendType;
}
// Returns the same render flags as a plain texture item.
unsigned int _UI::TUIHeavyTextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fff20
{
	unsigned int flags = TUITextureScreenItem::GetRenderFlags();
	return flags;
}
// Gives the item's color as changed by controllers. The alpha comes only from the item's render alpha.
void _UI::TUIHeavyTextureScreenItem::GetColor(TColor& color) const // FUNCTION: SHH 0x107fff40
{
	color = m_color;

	for (int i = 0, nComponents = m_dComponents.Length(); i < nComponents; ++i)
	{
		m_dComponents[i]->AdjustColor(color);
	}

	color.a = (unsigned char)(GetRenderAlpha() * 255.0);
}
// Returns the texture's height scale, including the effect of attached controllers.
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
// Returns the texture's width scale, including the effect of attached controllers.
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
// Returns the rotation in degrees, including the effect of attached controllers.
int _UI::TUIHeavyTextureScreenItem::GetRotation() const // FUNCTION: SHH 0x10800100
{
	int degrees = m_rotation;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustRotation(degrees);
	}
	return degrees;
}
// Returns the width to draw. An override texture is drawn in its own width, without scaling.
int _UI::TUIHeavyTextureScreenItem::GetRenderWidth() const // FUNCTION: SHH 0x10800170
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Width();


	return static_cast<int>(TUITextureScreenItem::GetRenderWidth() * GetWidthScale());
}
// Returns the height to draw. An override texture is drawn in its own height, without scaling.
int _UI::TUIHeavyTextureScreenItem::GetRenderHeight() const // FUNCTION: SHH 0x108001d0
{
	if (m_pTextureOverride)
		return m_pTextureOverride->Height();


	return static_cast<int>(TUITextureScreenItem::GetRenderHeight() * GetHeightScale());
}
// Selects the part of the texture to show. The drawn size changes along with it.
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
// Converts a position on the 1280 unit wide UI screen to pixels. Uses the width's factor for y as well.
void _UI::ScaleForResolution(TVector& screenPositon) // FUNCTION: SHH 0x108002c0
{
	float scale = (float)IStandard->base.pIF->pDynamicParams->ScreenResWidth / 1280.0;

	screenPositon.x *= scale;
	screenPositon.y *= scale;
}
// Creates a white light that shines in all directions, with a range of 100.
_UI::TUILightScreenItem::TUILightScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10800330 // The allocation cleanup lands at a different unwind frame offset.
	: TUIScreenItem(pParent, pScreen), m_color(255, 255, 255, 255), m_pLight(0), m_range(100)
{
	m_pLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_pLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_pLight->SetInner(1.7453293f);
	m_pLight->SetOuter(3.1415927f);
}
// Deletes the light.
_UI::TUILightScreenItem::~TUILightScreenItem() // FUNCTION: SHH 0x10800450
{
	if (m_pLight)
		m_pLight->MarkForDeletion();
	m_pLight = 0;
}
// Returns the renderer's light. It stays owned by this item.
TRndLight* _UI::TUILightScreenItem::GetLight() const // FUNCTION: SHH 0x108004c0
{
	return m_pLight;
}
// Reads or writes the light's color and range.
void _UI::TUILightScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108004e0
{
	TUIScreenItem::XML_Serialize(f);

	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Range", m_range);
}
// Offers the light's color and range for editing.
void _UI::TUILightScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10800550
{
	TUIScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("LightColor", m_color, 0);
	aOptionsList.Opt_AddInteger("Range", m_range, 0, INT_MAX, 0);
}
// Gives the light the color and range from the settings.
void _UI::TUILightScreenItem::Init() // FUNCTION: SHH 0x108005d0
{
	TUIScreenItem::Init();
	m_pLight->SetColor(TRGB(m_color));
	m_pLight->SetRange(static_cast<float>(m_range));
}
// Places the light in the UI camera's world so that it lies at the item's position on the screen.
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
// Has no mesh or weapon yet. Drawn in the UI's 3D list by default.
_UI::TUIMeshScreenItem::TUIMeshScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x10800740
	: TUIStreamingScreenItem(pParent, pScreen), m_glowMeshIdx(0xffff), m_pMesh(0), m_pWeapon(0), m_xRotation(0.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f), m_bRenderInWorldList(false)
{
}
// Deletes the mesh, or gives a borrowed weapon back.
_UI::TUIMeshScreenItem::~TUIMeshScreenItem() // FUNCTION: SHH 0x10800850
{
	ReleaseMeshAndWeapon();
}
// Drops the mesh and unlinks its lights. A weapon is not deleted; if not held, it returns to its old place.
void _UI::TUIMeshScreenItem::ReleaseMeshAndWeapon() // FUNCTION: SHH 0x108008e0
{
	if (m_pMesh)
	{
		if (m_pMesh->m_pModel.IsResourceValid())
		{
			for (int i = 0, listLength = m_dLightList.Length(); i < listLength; ++i)
			{
				if (m_dLightList[i]->GetLight())
					m_dLightList[i]->GetLight()->RemoveFromRenderable(m_pMesh->m_pModel.GetPtr());
			}
		}

		if (!m_pWeapon)
		{
			delete m_pMesh;
		}
		else
		{
			if (!m_pWeapon->IsHeld())
			{
				if (m_glowMeshIdx != 0xffff)
				{
					if (m_pMesh->m_pModel.IsResourceValid())
					{
						TRndMeshStatic* pGlow = m_pMesh->m_pModel->GetMesh(m_glowMeshIdx);
						if (pGlow)
							pGlow->ClearGhostingStateFlag();
					}
					m_glowMeshIdx = 0xffff;
				}
				m_pWeapon->EndAction(WEAPON_ACTION_INSPECT);
				m_pWeapon->Mtx_SetWorld(m_SaveMtx, true);
			}
			else
			{
				m_pWeapon->EndAction(WEAPON_ACTION_INSPECT);
				m_pWeapon->EndAction(WEAPON_ACTION_GLOW_OFF);
			}
		}

		m_pWeapon = 0;
		m_pMesh = 0;
	}
}
// Reads or writes the model, rotation, scale, linked lights and which render list to use.
void _UI::TUIMeshScreenItem::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10800b70
{
	TUIStreamingScreenItem::XML_Serialize(f);
	f.XML_Attr("FileName", m_meshFileName);
	f.XML_Attr("XRotation", m_xRotation);
	f.XML_Attr("YRotation", m_yRotation);
	f.XML_Attr("ZRotation", m_zRotation);
	f.XML_Attr("Scale", m_scale);
	f.XML_Attr("RenderInWorldList", m_bRenderInWorldList);
	f.XML_ChildValueList("LightLink", m_dLightLinkList);
}
// Offers the model, rotation and linked lights for editing, but not the scale.
void _UI::TUIMeshScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x10800c30
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_meshFileName, 0);
	aOptionsList.Opt_AddFloat("XRotation", m_xRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("YRotation", m_yRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddFloat("ZRotation", m_zRotation, -1.0e38f, 1.0e38f, "%0.2f", 0);
	aOptionsList.Opt_AddIDStringArray("LinkedLights", m_dLightLinkList, 0);
}
// Returns the mesh attachment with the given name, or null.
TGMAttachment* _UI::TUIMeshScreenItem::GetAttachment(TIDString name) const // FUNCTION: SHH 0x10800e00
{
	if (!m_pMesh)
		return 0;

	int i = 0;
	for (int nAttachments = m_pMesh->m_dAttachment.Length(); i < nAttachments; ++i)
	{
		if (m_pMesh->m_dAttachment[i]->GetName() == name)
			return m_pMesh->m_dAttachment[i];
	}

	return 0;
}
// Loads and lights a new model, with its "Glow" part hidden. A mesh that outlives the level is never replaced.
void _UI::TUIMeshScreenItem::SetMesh(const TString& meshName) // FUNCTION: SHH 0x10800f80
{
	if (m_pMesh && Mem_DataIsInGlobalHeap(m_pMesh))
		return;
	if (meshName.IsEmpty())
		return;
	ReleaseMeshAndWeapon();

	TGMMeshSpec meshSpec;
	meshSpec.m_file.Set(meshName);
	m_pMesh = new TGMMesh();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
	if (!m_pMesh->Load(meshSpec))
	{
		delete m_pMesh;
		m_pMesh = 0;
		return;
	}
	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
	if (IsStreamed() && !m_pMesh->m_pModel.IsResourceValid())
	{
		m_pMesh->m_pModel.GetResourceBase()->m_flags |= (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;
	}
	unsigned short meshIDX;
	if (m_pMesh->m_pModel->GetMesh(TIDStringLiteral("Glow"), meshIDX))
	{
		TRndRenderable* pRenderable = m_pMesh->m_pModel->GetMesh(meshIDX);
		if (pRenderable)
			pRenderable->SetGhostingStateFlag();
	}
	GetMeshCenter();
	AddModelToLights();
}
// Shows a weapon from the game for inspection, or its upgrade if it is upgraded, with the glow part hidden.
void _UI::TUIMeshScreenItem::SetWeapon(const IWeapon* pWeapon, TIDString& glowName) // FUNCTION: SHH 0x10801340
{
	if (!pWeapon)
		return;

	ReleaseMeshAndWeapon();

	m_pWeapon = const_cast<IWeapon*>(pWeapon);
	m_SaveMtx = m_pWeapon->Mtx_GetWorld();

	if (m_pWeapon->m_bIsUpgraded)
		m_pMesh = m_pWeapon->m_pUpgrade->Mesh();
	else
		m_pMesh = m_pWeapon->Mesh();

	GetMeshCenter();
	AddModelToLights();

	m_glowMeshIdx = 0xffff;
	m_pMesh->m_pModel->GetMesh(glowName, m_glowMeshIdx);

	if (m_glowMeshIdx != 0xffff)
	{
		TRndMeshStatic* pGlowMesh = m_pMesh->m_pModel->GetMesh(m_glowMeshIdx);
		if (pGlowMesh)
			pGlowMesh->SetGhostingStateFlag();
	}

	m_pWeapon->BeginAction(WEAPON_ACTION_INSPECT, 0);
}
// Lets go of the mesh or weapon.
void _UI::TUIMeshScreenItem::Release() // FUNCTION: SHH 0x108014c0
{
	ReleaseMeshAndWeapon();
}
// Stores the center of the model, around which it is turned, and puts the mesh in place. Returns nothing.
void _UI::TUIMeshScreenItem::GetMeshCenter() // FUNCTION: SHH 0x108014e0
{
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		TBoundBox bb;
		m_pMesh->GetLocalBounds(0, bb);
		m_center = bb.GetCenter() * m_scale;
		UpdateMesh(0.0f);
	}
}
// Lets all linked lights shine on the model.
void _UI::TUIMeshScreenItem::AddModelToLights() // FUNCTION: SHH 0x108015a0
{
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		int i = 0;
		for (int nLights = m_dLightList.Length(); i < nLights; ++i)
		{
			if (m_dLightList[i]->GetLight())
				m_dLightList[i]->GetLight()->AddToRenderable(m_pMesh->m_pModel.GetPtr());
		}
	}
}
// Precaches the model in the item's stream group, with its attachment and material files if they exist.
void _UI::TUIMeshScreenItem::PreCache() // FUNCTION: SHH 0x108016a0
{
	TUIStreamingScreenItem::PreCache();
	if (IsStreamed())
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());

	IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MODEL, 0);

	TFileName meshFileName(m_meshFileName, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_BINARY_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(meshFileName, RESOURCETYPE_BINARY_GAT, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(meshFileName, RESOURCETYPE_GAT, 0);
	}

	if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshFileName, RESOURCETYPE_MATERIAL))
		IStandard->base.pIF->pRes->PreCache(m_meshFileName, RESOURCETYPE_MATERIAL, 0);

	if (IsStreamed())
		IStandard->base.pIF->pRes->EndStreamGroup();
}
// Finds the linked lights by name on this screen. Logs an error for each name that is not a light.
void _UI::TUIMeshScreenItem::CreateLightList() // FUNCTION: SHH 0x108018e0
{
	for (int i = 0, nLinks = m_dLightLinkList.Length(); i < nLinks; ++i)
	{
		TUILightScreenItem* pLight = rtti_cast<TUILightScreenItem>(GetScreen()->GetScreenItem(m_dLightLinkList[i]));
		if (pLight)
			m_dLightList.Add(pLight);
		else
			Log(TString("UIERROR: Invalid Light Link"));
	}
}
// Links the lights and loads the model. For a streamed one, only locks the files that go with the model.
void _UI::TUIMeshScreenItem::Init() // FUNCTION: SHH 0x10801a10
{
	TUIStreamingScreenItem::Init();
	CreateLightList();
	if (IsStreamed())
	{
		if (!Mem_IsInLevelHeap())
			return;
		IStandard->base.pIF->pRes->BeginStreamGroup(GetStreamGroup()->GetStreamGroupIndex());
		TFileName meshFileName(m_meshFileName, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_BINARY_GAT))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(meshFileName, RESOURCETYPE_BINARY_GAT);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		else if (IStandard->base.pIF->pRes->QueryResourceExists(meshFileName, RESOURCETYPE_GAT))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(meshFileName, RESOURCETYPE_GAT);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		if (IStandard->base.pIF->pRes->QueryResourceExists(m_meshFileName, RESOURCETYPE_MATERIAL))
		{
			TResource_Base* pRes = IStandard->base.pIF->pRes->GetResource(m_meshFileName, RESOURCETYPE_MATERIAL);
			IStandard->base.pIF->pRes->Lock(pRes, 0);
		}
		IStandard->base.pIF->pRes->EndStreamGroup();
	}
	else
	{
		SetMesh(m_meshFileName);
	}
}
// Deletes the mesh if it was allocated for the level. The child items are not told.
void _UI::TUIMeshScreenItem::FreeLevelData() // FUNCTION: SHH 0x10801d80
{
	if (m_pMesh)
	{
		if (!Mem_DataIsInGlobalHeap(m_pMesh))
		{
			delete m_pMesh;
			m_pMesh = 0;
		}
		else
		{
			m_pMesh->FreeLevelData();
		}
	}
}
// Loads the model now that its stream group is in memory.
void _UI::TUIMeshScreenItem::OnStreamGroupLoaded() // FUNCTION: SHH 0x10801e10
{
	SetMesh(m_meshFileName);
}
// Drops the mesh or weapon when its stream group stops being the current one.
void _UI::TUIMeshScreenItem::OnStreamGroupUnloaded() // FUNCTION: SHH 0x10801e30
{
	ReleaseMeshAndWeapon();
}
// Keeps the mesh in place on the screen, unless it is a weapon that the player is inspecting.
void _UI::TUIMeshScreenItem::Tick(float elapsed) // FUNCTION: SHH 0x10801e50
{
	TUIScreenItem::Tick(elapsed);
	if (m_pWeapon)
	{
		if (!m_pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_BEING_INSPECTED, 0))
			UpdateMesh(elapsed);
	}
	else
	{
		UpdateMesh(elapsed);
	}
}
// Returns the lerp value that a lerp controller has set, or 0 without one.
float _UI::TUIMeshScreenItem::GetLerpPercent() const // FUNCTION: SHH 0x10801ec0
{
	float lerpPercent = 0.0f;
	for (int i = 0; i < m_dComponents.Length(); ++i)
	{
		m_dComponents[i]->AdjustLerp(lerpPercent);
	}
	return lerpPercent;
}
// Draws the mesh once it is loaded, with the lerp value and the item's alpha applied.
void _UI::TUIMeshScreenItem::Render() // FUNCTION: SHH 0x10801f30
{
	if (!IsVisible())
		return;
	if (!IsValid())
		return;
	if (!IsLoaded())
		return;
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		float lerpPercent = GetLerpPercent();
		if (lerpPercent != 0.0f)
			m_pMesh->m_pModel->VisualHint_Lerp(lerpPercent, TResource<TRndMaterial>::Null);
		if (GetRenderAlpha() < 1.0f)
			m_pMesh->m_pModel->VisualHint_Tint(GetRenderAlpha(), TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
		if (m_bRenderInWorldList)
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultScreenFXListID(), 1);
		else
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultUI3DListID(), 1);
	}
}
// Places the mesh at its screen position, turned around its center and scaled with the resolution.
void _UI::TUIMeshScreenItem::UpdateMesh(float elapsed) // FUNCTION: SHH 0x108020d0
{
	if (!IsValid())
		return;

	TMatrix4 meshWorld;
	meshWorld.Identity();

	TVector renderPosition;
	GetRenderPosition(renderPosition);
	ScaleForResolution(renderPosition);

	TVector2 meshScreen;
	meshScreen.x = renderPosition.x;
	meshScreen.y = renderPosition.y;

	TVector centerOffset;

	if (m_bRenderInWorldList)
	{
		TRndDisplayManager::GetDefaultScreenFXCamera()->ProjectScreen2World(centerOffset, meshScreen, false, renderPosition.z);
		meshWorld.rl.Set(m_center);
		ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * 0.017453292f);
		meshWorld.rl = centerOffset - meshWorld.rl;
	}
	else
	{
		IUIManager::Instance()->GetCamera()->ProjectScreenToWorld(centerOffset, meshScreen, false, renderPosition.z);
		meshWorld.rl.Set(m_center);
		ApplyRotationToMatrix(meshWorld, TVector(1.0f, 0.0f, 0.0f), m_xRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 1.0f, 0.0f), m_yRotation * 0.017453292f);
		ApplyRotationToMatrix(meshWorld, TVector(0.0f, 0.0f, 1.0f), m_zRotation * 0.017453292f);
		meshWorld.rl = centerOffset - meshWorld.rl;
	}

	if (m_pWeapon)
	{
		TGMAnimMesh* panimmesh = rtti_cast<TGMAnimMesh>(m_pMesh);
		if (panimmesh)
			panimmesh->SetDirty();
	}

	m_pMesh->Update_Base(meshWorld, elapsed, m_scale * ((float)IStandard->base.pIF->pDynamicParams->ScreenResWidth * (1.0f / 1280.0f)), TVector::ZERO);
}
// Adds a light that shines on the mesh, unless it is linked already. The mesh must be loaded.
void _UI::TUIMeshScreenItem::AddLight(_UI::TUILightScreenItem* pLight) // FUNCTION: SHH 0x10802610
{
	for (int i = 0, listLength = m_dLightList.Length(); i < listLength; ++i)
	{
		if (pLight == m_dLightList[i])
			return;
	}
	m_dLightList.Add(pLight);
	pLight->GetLight()->AddToRenderable(m_pMesh->m_pModel.GetPtr());
}
// A texture item for the mouse cursor, with nothing set up yet.
_UI::TUIMouseCursorScreenItem::TUIMouseCursorScreenItem(TUIScreenItem* pParent, TUIScreen* pScreen) // FUNCTION: SHH 0x108026e0
	: TUIHeavyTextureScreenItem(pParent, pScreen)
{
}
// Nothing to release beyond the texture.
_UI::TUIMouseCursorScreenItem::~TUIMouseCursorScreenItem() // FUNCTION: SHH 0x10802710
{
}
// Loads the cursor texture and starts hidden.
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

// FUNCTION: SHH 0x10806840 ??$rtti_cast@UTUIControllerStreamGroup@_UI@@@@YAPAUTUIControllerStreamGroup@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x108069f0 ??$rtti_cast@UTUILightScreenItem@_UI@@@@YAPAUTUILightScreenItem@_UI@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10804a80 ??1TUITextScreenItem@_UI@@UAE@XZ

// FUNCTION: SHH 0x108055b0 ??_ETUIHeavyTextureScreenItem@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x10805710 ??_GTUILightScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805900 ??_ETUIMeshScreenItem@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10805ab0 ??C?$TResource@UTRndTexture@@@@QBEPBUTRndTexture@@XZ












// Compiler-generated in this object:
// FUNCTION: SHH 0x10804b60 ??1TFontRenderParams@@QAE@XZ
// FUNCTION: SHH 0x10804bd0 ??_ETTextModified@localization@@UAEPAXI@Z
// FUNCTION: SHH 0x108068b0 ??$XML_EnumAttr@I@TXMLPropertyFormatter@@QAE_NPBDAAIPBQBD@Z
#include "XMLDataLoader.hpp"

// FUNCTION: SHH 0x10807510 ??$XML_EnumAttr@I@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z

// FUNCTION: SHH 0x108076a0 ??$XML_EnumAttr@I@TXMLPropertyTextStreamWriter@@QAE_NAAUTXMLPropertyFormatter@@PBDAAIPBQBD@Z

