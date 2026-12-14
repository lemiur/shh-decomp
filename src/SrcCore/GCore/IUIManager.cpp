#include "StdDynArray.hpp"
#include "IUIManager.h"
#include "StdRTTI.h"
#include "InstanceManager.h"
#include "UIControllers.h"
#include "UIScreenItems.h"
namespace _UI { struct TUIInputTrigger; }
namespace _UI { struct TUIControllerInputListener; }
struct TRTTI;
#include "TXMLPropertyFormatter.hpp"
namespace _UI { struct TUIController; }
namespace _UI { struct TUIScreenItem; }
namespace _UI { struct TUIScreen; }
namespace _UI { struct TUITextColor; }
namespace _UI { struct TUIFont; }
#include "TOptionsList.h"
#include "UIScript.h"
#include <algorithm>
#include <limits.h>
#include "../../Slayer/StdOS/PC/StdThreading_PCXbox.h"
// include: c:\slayer\pc\slayer\engine\egraphics
#include "Scene/RndScene.h"
#include "MouseCursor.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "GO.h"
#include "TFontManager.h"
#include "../../Slayer/Engine/eGraphics/system/RndDisplayManager.h"
#include "XMLDataLoader.h"
#include "../../SrcSilentHill/GGame_SilentHill/SHV_Main.h"

namespace _UI
{
const char* UI_HORIZONTAL_TEXT_JUSTIFICATION[] = { "Left", "Right", "Center", "CenterLeftAligned", NULL };
const char* UI_VERTICAL_TEXT_JUSTIFICATION[] = { "Top", "Bottom", "Center", NULL };
const char* UI_INTERPOLATION_TYPES[] = { "Linear", "SineWave", "Exponential", "Logarithmic", NULL };
const char* UI_LANGUAGES[] = { "English", "French", "Italian", "German", "Spanish", "Japanese", NULL };
}




































float _UI::TUISimpleRenderParameters::GetLeftMostPoint() // FUNCTION: SHH 0x107cb790
{
	float fLeft = static_cast<float>(INT_MAX);

	for (int i = 0; i < 4; ++i)
	{
		if (VertexList[i].position.x < fLeft)
			fLeft = VertexList[i].position.x;
	}

	return fLeft;
}

float _UI::TUISimpleRenderParameters::GetRightMostPoint() // FUNCTION: SHH 0x107cb800
{
	float fRight = 0.0f;

	for (int i = 0; i < 4; ++i)
	{
		if (VertexList[i].position.x > fRight)
			fRight = VertexList[i].position.x;
	}

	return fRight;
}

float _UI::TUISimpleRenderParameters::GetTopMostPoint() // FUNCTION: SHH 0x107cb870
{
	float fTop = static_cast<float>(INT_MAX);

	for (int i = 0; i < 4; ++i)
	{
		if (VertexList[i].position.y < fTop)
			fTop = VertexList[i].position.y;
	}

	return fTop;
}

float _UI::TUISimpleRenderParameters::GetBottomMostPoint() // FUNCTION: SHH 0x107cb8e0
{
	float fBottom = 0.0f;

	for (int i = 0; i < 4; ++i)
	{
		if (VertexList[i].position.y > fBottom)
			fBottom = VertexList[i].position.y;
	}

	return fBottom;
}

float _UI::TUISimpleRenderParameters::GetWidth() // FUNCTION: SHH 0x107cb950
{
	return MAbs(GetLeftMostPoint() - GetRightMostPoint());
}
float _UI::TUISimpleRenderParameters::GetHeight() // FUNCTION: SHH 0x107cb9b0
{
	return MAbs(GetTopMostPoint() - GetBottomMostPoint());
}
float _UI::TUISimpleRenderParameters::GetCenterX() // FUNCTION: SHH 0x107cba10
{
	return (GetLeftMostPoint() + GetRightMostPoint()) / 2.0f;
}

float _UI::TUISimpleRenderParameters::GetCenterY() // FUNCTION: SHH 0x107cba40
{
	return (GetTopMostPoint() + GetBottomMostPoint()) / 2.0f;
}




void _UI::TUISimpleRenderParameters::JustifyHorizontally(UIJustification eJustification) // FUNCTION: SHH 0x107cba70
{
	float x;
	switch (eJustification)
	{
	case Justify_Left:
		x = GetLeftMostPoint();
		break;
	case Justify_Right:
		x = GetRightMostPoint();
		break;
	case Justify_Center:
		x = GetCenterX();
		break;
	default:
		x = 0.0f;
		break;
	}

	for (int i = 0; i < 4; ++i)
	{
		VertexList[i].position.x -= x;
	}
}

void _UI::TUISimpleRenderParameters::JustifyVertically(UIJustification eJustification) // FUNCTION: SHH 0x107cbb20
{
	float y;
	switch (eJustification)
	{
	case Justify_Left:
		y = GetTopMostPoint();
		break;
	case Justify_Right:
		y = GetBottomMostPoint();
		break;
	case Justify_Center:
		y = GetCenterY();
		break;
	default:
		y = 0.0f;
		break;
	}

	for (int i = 0; i < 4; ++i)
	{
		VertexList[i].position.y -= y;
	}
}


void _UI::TUISimpleRenderParameters::Rotate(int degrees) // FUNCTION: SHH 0x107cbbd0
{
	if (degrees == 0)
		return;
	float width = GetWidth();
	float height = GetHeight();
	float centerX = GetCenterX();
	float centerY = GetCenterY();
	float half_w = width / 2.0f;
	float half_h = height / 2.0f;
	TVector rx(MCos(degrees * 0.017453292f), MSin(degrees * 0.017453292f), 0.0f);
	TVector ry(MSin(degrees * 0.017453292f), -MCos(degrees * 0.017453292f), 0.0f);
	TVector center(centerX, centerY, 0.0f);
	VertexList[0].position = center + rx * -half_w + ry * half_h;
	VertexList[1].position = center + rx * -half_w + ry * -half_h;
	VertexList[2].position = center + rx * half_w + ry * half_h;
	VertexList[3].position = center + rx * half_w + ry * -half_h;



}








void _UI::TUISimpleRenderParameters::InvertHorizontally() // FUNCTION: SHH 0x107cc010
{
	std::swap(VertexList[0].position.x, VertexList[2].position.x);
	std::swap(VertexList[1].position.x, VertexList[3].position.x);
}

void _UI::TUISimpleRenderParameters::InvertVertically() // FUNCTION: SHH 0x107cc090
{
	std::swap(VertexList[0].position.y, VertexList[1].position.y);
	std::swap(VertexList[2].position.y, VertexList[3].position.y);
}

void _UI::TUISimpleRenderParameters::AdjustRenderPosition(const TVector& renderPosition) // FUNCTION: SHH 0x107cc110
{
	for (int i = 0; i < 4; ++i)
	{
		VertexList[i].position.x += renderPosition.x;
		VertexList[i].position.y += renderPosition.y;
	}
}




_UI::TUITextColorSerializer::TUITextColorSerializer(IUIManager* pManager) // FUNCTION: SHH 0x107cc1a0
	: m_pManager(pManager)
{
}

_UI::TUITextColor* _UI::TUITextColorSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc1c0
{
	TUIElement* pElement = m_pManager->ConstructCustomElements(f, name, true, 0);
	TUITextColor* pTextColor = rtti_cast<TUITextColor>(pElement);
	if (pTextColor)
	{
		return pTextColor;
	}
	else
	{
		delete pElement;
	}
	return 0;
}

_UI::TUIFontSerializer::TUIFontSerializer(IUIManager* pManager) // FUNCTION: SHH 0x107cc240
	: m_pManager(pManager)
{
}

_UI::TUIFont* _UI::TUIFontSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc260
{
	TUIElement* pElement = m_pManager->ConstructCustomElements(f, name, true, 0);
	TUIFont* pFont = rtti_cast<TUIFont>(pElement);
	if (pFont)
	{
		return pFont;
	}
	else
	{
		delete pElement;
	}
	return 0;
}

_UI::TUIControllerSerializer::TUIControllerSerializer(TUIController* pParent, TUIScreen* pScreen, IUIManager* pManager) // FUNCTION: SHH 0x107cc2e0
	: m_pParent(pParent), m_pScreen(pScreen), m_pManager(pManager)
{
}





_UI::TUIController* _UI::TUIControllerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc310
{
	return m_pManager->ConstructCustomControllers(f, name, m_pParent, m_pScreen, true);
}




_UI::TUIScreenItemSerializer::TUIScreenItemSerializer(TUIScreenItem* pParent, TUIScreen* pScreen, IUIManager* pManager) // FUNCTION: SHH 0x107cc350
	: m_pParent(pParent), m_pScreen(pScreen), m_pManager(pManager)
{
}





_UI::TUIScreenItem* _UI::TUIScreenItemSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc380
{
	return m_pManager->ConstructCustomScreenItems(f, name, m_pParent, m_pScreen, true);
}




_UI::TUIScreenSerializer::TUIScreenSerializer(TUIScreenList* pScreenList, IUIManager* pManager) // FUNCTION: SHH 0x107cc3c0
	: m_pScreenList(pScreenList), m_pManager(pManager)
{
}


_UI::TUIScreen* _UI::TUIScreenSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc3f0
{
	return m_pManager->ConstructCustomScreens(f, name, m_pScreenList, true);
}




_UI::TUIInputTriggerSerializer::TUIInputTriggerSerializer(TUIScreen* pScreen, IUIManager* pManager) // FUNCTION: SHH 0x107cc430
	: m_pScreen(pScreen), m_pManager(pManager)
{
}


_UI::TUIInputTrigger* _UI::TUIInputTriggerSerializer::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x107cc460
{
	TUIElement* pElement = m_pManager->ConstructCustomElements(f, name, true, m_pScreen);
	TUIInputTrigger* pInputTrigger = rtti_cast<TUIInputTrigger>(pElement);
	if (pInputTrigger)
	{
		return pInputTrigger;
	}
	else
	{
		delete pElement;
	}
	return 0;
}

_UI::TUIElement::TUIElement() // FUNCTION: SHH 0x107cc4f0
{
}


_UI::TUIElement::~TUIElement() // FUNCTION: SHH 0x107cc550
{
}


_UI::TUIElement* _UI::TUIElement::Find(const TIDString& name) // FUNCTION: SHH 0x107cc5b0
{
	if (name == GetName())
		return this;
	return 0;
}




void _UI::TUIElement::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107cc660 // The formatter call agrees but its inline expansion reserves a different stack frame.
{
	f.XML_Attr("Name", m_name);
}

void _UI::TUIElement::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107cc690
{
	aOptionsList.Opt_AddIDString("Name", m_name, 0);
}




_UI::TUITextColor::TUITextColor() // FUNCTION: SHH 0x107cc6d0
{
	m_color = TColor::White();
}

_UI::TUITextColor::~TUITextColor() // FUNCTION: SHH 0x107cc710
{
}

void _UI::TUITextColor::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107cc730 // The formatter calls agree but their inline expansion reserves different stack slots.
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("Red", m_color.r);
	f.XML_Attr("Blue", m_color.b);
	f.XML_Attr("Green", m_color.g);
	f.XML_Attr("Alpha", m_color.a);
}

void _UI::TUITextColor::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107cc7a0
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddColor("TextColor", m_color, 0);
}




_UI::TUIFont::TUIFont() // FUNCTION: SHH 0x107cc7f0
{
}


void _UI::TUIFont::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107cc850 // The formatter call agrees but its inline expansion reserves a different stack frame.
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("FileName", m_fontName);
}

void _UI::TUIFont::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107cc890
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FontName", m_fontName, 0);
}




_UI::TUIScreen::TUIScreen(TUIScreenList* pScreenList) // FUNCTION: SHH 0x107cc8e0
	: m_pScreenList(pScreenList)
{
}

_UI::TUIScreen::~TUIScreen() // FUNCTION: SHH 0x107cc970
{
	ClearAndDelete(m_dControllers);
	ClearAndDelete(m_dScreenItems);
}

void _UI::TUIScreen::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107cca20
{
	TUIElement::XML_Serialize(f);
	f.XML_Attr("FirstFocus", m_currentFocus);
	f.XML_Attr("TriggerOnGainFocus", m_triggerOnGainFocus);
	f.XML_ElementInstanceList(TUIScreenItemSerializer(0, this, GetManager()), m_dScreenItems, INT_MAX);
	f.XML_ElementInstanceList(TUIControllerSerializer(0, this, GetManager()), m_dControllers, INT_MAX);
}

void _UI::TUIScreen::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107ccae0
{
	TUIElement::GetOptions(aOptionsList);
	aOptionsList.Opt_AddIDString("FirstFocus", m_currentFocus, 0);
	aOptionsList.Opt_AddIDString("TriggerOnGainFocus", m_triggerOnGainFocus, 0);
}

void _UI::TUIScreen::PreCache() // FUNCTION: SHH 0x107ccb50
{
	for (int i = 0, nControllers = m_dControllers.Length(); i < nControllers; ++i)
	{
		m_dControllers[i]->PreCache();
	}

	for (int i = 0, nItems = m_dScreenItems.Length(); i < nItems; ++i)
	{
		m_dScreenItems[i]->PreCache();
	}
}

void _UI::TUIScreen::FreeLevelData() // FUNCTION: SHH 0x107ccc00
{
	for (int i = m_dControllers.Length() - 1; i >= 0; i--)
	{
		if (!Mem_DataIsInGlobalHeap(m_dControllers[i]))
		{
			delete m_dControllers[i];
			m_dControllers.Remove(i);
		}
		else
		{
			m_dControllers[i]->FreeLevelData();
		}
	}

	for (int i = m_dScreenItems.Length() - 1; i >= 0; i--)
	{
		if (!Mem_DataIsInGlobalHeap(m_dScreenItems[i]))
		{
			delete m_dScreenItems[i];
			m_dScreenItems.Remove(i);
		}
		else
		{
			m_dScreenItems[i]->FreeLevelData();
		}
	}
}

void _UI::TUIScreen::Init() // FUNCTION: SHH 0x107ccda0
{
	for (int i = 0, nControllers = m_dControllers.Length(); i < nControllers; ++i)
	{
		m_dControllers[i]->Init();
	}

	for (int i = 0, nItems = m_dScreenItems.Length(); i < nItems; ++i)
	{
		m_dScreenItems[i]->Init();
	}
}

void _UI::TUIScreen::InitInLevel() // FUNCTION: SHH 0x107cce50
{
	for (int i = 0, nControllers = m_dControllers.Length(); i < nControllers; ++i)
	{
		m_dControllers[i]->InitInLevel();
	}

	for (int i = 0, nItems = m_dScreenItems.Length(); i < nItems; ++i)
	{
		m_dScreenItems[i]->InitInLevel();
	}
}

void _UI::TUIScreen::Tick(float elapsed) // FUNCTION: SHH 0x107ccf00
{
	for (int i = 0, nControllers = m_dControllers.Length(); i < nControllers; ++i)
	{
		m_dControllers[i]->Tick(elapsed);
	}

	for (int i = 0, nItems = m_dScreenItems.Length(); i < nItems; ++i)
	{
		m_dScreenItems[i]->Tick(elapsed);
	}
}

void _UI::TUIScreen::Render() // FUNCTION: SHH 0x107ccfc0
{
	for (int i = 0, nItems = m_dScreenItems.Length(); i < nItems; ++i)
	{
		m_dScreenItems[i]->Render();
		m_dScreenItems[i]->RenderChildren();
	}
}

_UI::TUIElement* _UI::TUIScreen::GetElement(const TIDString& name) const // FUNCTION: SHH 0x107cd040
{
	if (name.IsEmpty())
		return 0;

	for (int i = 0, num = m_dScreenItems.Length(); i < num; ++i)
	{
		TUIElement* pElement = m_dScreenItems[i]->Find(name);
		if (pElement)
			return pElement;
	}


	for (int i = 0, num = m_dControllers.Length(); i < num; ++i)
	{
		TUIElement* pElement = m_dControllers[i]->Find(name);
		if (pElement)
			return pElement;
	}


	return 0;
}

_UI::TUIController* _UI::TUIScreen::GetController(const TIDString& name) const // FUNCTION: SHH 0x107cd140
{
	return rtti_cast<TUIController>(GetElement(name));
}

_UI::TUIController* _UI::TUIScreen::GetController(const char* name) const // FUNCTION: SHH 0x107cd170
{
	return GetController(TIDStringLiteral(name));
}

_UI::TUIScreenItem* _UI::TUIScreen::GetScreenItem(const TIDString& name) const // FUNCTION: SHH 0x107cd1e0
{
	return rtti_cast<TUIScreenItem>(GetElement(name));
}

_UI::TUIScreenItem* _UI::TUIScreen::GetScreenItem(const char* name) const // FUNCTION: SHH 0x107cd210
{
	return GetScreenItem(TIDStringLiteral(name));
}

_UI::IUIManager* _UI::TUIScreen::GetManager() const // FUNCTION: SHH 0x107cd280
{
	return m_pScreenList->GetManager();
}

void _UI::TUIScreen::SetInputFocus(TIDString newFocusName) // FUNCTION: SHH 0x107cd2a0
{
	TUIControllerInputListener* pNewFocus = rtti_cast<TUIControllerInputListener>(GetController(newFocusName));
	if (pNewFocus)
		m_currentFocus = pNewFocus->GetName();
}

void _UI::TUIScreen::ChangeInputFocus(TIDString newFocusName, bool bForceRefresh) // FUNCTION: SHH 0x107cd340
{
	ChangeInputFocus(rtti_cast<TUIControllerInputListener>(GetController(newFocusName)), bForceRefresh);
}

void _UI::TUIScreen::ChangeInputFocus(_UI::TUIControllerInputListener* pNewFocus, bool bForceRefresh) // FUNCTION: SHH 0x107cd3b0
{
	if (pNewFocus && pNewFocus->GetName() == GetCurrentInputFocus())
	{
		if (bForceRefresh)
			pNewFocus->OnGainedInputFocus();
		return;
	}
	TUIControllerInputListener* pOldFocus = rtti_cast<TUIControllerInputListener>(GetController(GetCurrentInputFocus()));
	if (pOldFocus)
		pOldFocus->OnLostInputFocus();
	if (pNewFocus)
	{
		m_currentFocus = pNewFocus->GetName();
		pNewFocus->OnGainedInputFocus();
	}
	else
	{
		m_currentFocus = TIDStringLiteral("");
	}






}


void _UI::TUIScreen::OnEnterScreen() // FUNCTION: SHH 0x107cd620
{
	TUIController* pController = GetController(GetTriggerOnGainFocus());
	if (pController)
	{
		pController->Trigger(0);
	}

	TUIControllerInputListener* pInputListener = rtti_cast<TUIControllerInputListener>(GetController(GetCurrentInputFocus()));
	if (pInputListener)
	{
		pInputListener->OnGainedInputFocus();
	}
}

void _UI::TUIScreen::OnLeaveScreen() // FUNCTION: SHH 0x107cd6f0
{
	TUIControllerInputListener* pInputListener = rtti_cast<TUIControllerInputListener>(GetController(GetCurrentInputFocus()));

	if (pInputListener)
	{
		pInputListener->OnLostInputFocus();
	}
}































































































_UI::TUIScreenList::TUIScreenList(IUIManager* pManager) // FUNCTION: SHH 0x107cd770
	: m_pManager(0), m_pCurrentScreen(0), m_pForegroundScreen(0), m_pBackgroundScreen(0), m_bForegroundScreenEnabled(true), m_bBackgroundScreenEnabled(true)
{
	m_pManager = pManager;
}
_UI::TUIScreenList::~TUIScreenList() // FUNCTION: SHH 0x107cd880
{
	ClearAndDelete(m_dScreenList);
	ClearAndDelete(m_dTextColors);
	ClearAndDelete(m_dFonts);
}

void _UI::TUIScreenList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x107cd960
{
	f.XML_ElementInstanceList(TUITextColorSerializer(GetManager()), m_dTextColors, INT_MAX);
	f.XML_ElementInstanceList(TUIFontSerializer(GetManager()), m_dFonts, INT_MAX);
	f.XML_ChildValueList("ScreenFileName", m_dScreenXMLFileList);
	f.XML_Attr("FirstScreen", m_firstScreen);
	f.XML_Attr("ForegroundScreen", m_foregroundScreen);
	f.XML_Attr("BackgroundScreen", m_backgroundScreen);
}

void _UI::TUIScreenList::InitializeFonts() // FUNCTION: SHH 0x107cda30
{
	for (int i = 0; i < m_dFonts.Length(); ++i)
	{
		TGO::GetFontManager()->LoadFont(m_dFonts[i]->GetFontName());
	}
}

void _UI::TUIScreenList::LoadScreens() // FUNCTION: SHH 0x107cda90
{
	if (m_dScreenList.IsEmpty())
	{
		for (int i = 0, maxLength = m_dScreenXMLFileList.Length(); i < maxLength; ++i)
		{
			TUIScreen* pNewScreen = new TUIScreen(this);
			TString fileName = m_dScreenXMLFileList[i];
			bool bSuccess = false;
			TFileName xmlFileName(fileName, LOWERCASE);
			TFileName fullPath;

			IStandard->base.pIF->pRes->QueryPath(xmlFileName.GetFile(REMOVE_EXT), RESOURCETYPE_XML, fullPath);

			if (TXMLDataLoader::XML_Deserialize("Screen", *pNewScreen, fullPath, true))
				m_dScreenList.Add(pNewScreen);
			else
			{
				delete pNewScreen;
				pNewScreen = 0;
			}
		}
	}


}

void _UI::TUIScreenList::PreCache() // FUNCTION: SHH 0x107cdcc0
{
	for (int i = 0, maxLength = m_dScreenXMLFileList.Length(); i < maxLength; ++i)
	{
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(m_dScreenXMLFileList[i], RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(m_dScreenXMLFileList[i], RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(m_dScreenXMLFileList[i], RESOURCETYPE_XML, 0);
		}
	}
	LoadScreens();
	for (int i = 0; i < m_dScreenList.Length(); ++i)
		m_dScreenList[i]->PreCache();
}

void _UI::TUIScreenList::FreeLevelData() // FUNCTION: SHH 0x107cdf00
{
	for (int i = m_dScreenList.Length() - 1; i >= 0; i--)
	{
		if (!Mem_DataIsInGlobalHeap(m_dScreenList[i]))
		{
			delete m_dScreenList[i];
			m_dScreenList.Remove(i);
		}
		else
		{
			m_dScreenList[i]->FreeLevelData();
		}
	}
}

void _UI::TUIScreenList::Init() // FUNCTION: SHH 0x107cdfd0
{
	InitializeFonts();

	LoadScreens();

	for (int i = 0; i < m_dScreenList.Length(); ++i)
	{
		m_dScreenList[i]->Init();
	}

	m_pForegroundScreen = GetScreen(m_foregroundScreen);
	m_pBackgroundScreen = GetScreen(m_backgroundScreen);
}

void _UI::TUIScreenList::InitInLevel() // FUNCTION: SHH 0x107ce070
{
	int nScreens = m_dScreenList.Length();

	for (int i = 0; i < nScreens; ++i)
	{
		m_dScreenList[i]->InitInLevel();
	}

	ChangeCurrentScreen(GetScreen(m_firstScreen));
}

void _UI::TUIScreenList::Reset() // FUNCTION: SHH 0x107ce0e0
{
	if (m_pCurrentScreen) {
		m_pCurrentScreen->OnLeaveScreen();
		m_pCurrentScreen = 0;
	}
}





void _UI::TUIScreenList::Tick(float elapsed) // FUNCTION: SHH 0x107ce120
{
	if (m_bBackgroundScreenEnabled && m_pBackgroundScreen)
		m_pBackgroundScreen->Tick(elapsed);

	if (m_pCurrentScreen)
		m_pCurrentScreen->Tick(elapsed);

	if (m_bForegroundScreenEnabled && m_pForegroundScreen)
		m_pForegroundScreen->Tick(elapsed);
}

void _UI::TUIScreenList::Render() // FUNCTION: SHH 0x107ce1b0
{
	if (m_bBackgroundScreenEnabled && m_pBackgroundScreen)
		m_pBackgroundScreen->Render();

	m_pCurrentScreen->Render();

	if (m_bForegroundScreenEnabled && m_pForegroundScreen)
		m_pForegroundScreen->Render();
}

void _UI::TUIScreenList::ChangeCurrentScreen(TIDString screenName) // FUNCTION: SHH 0x107ce220
{
	TUIScreen* pScreen = GetScreen(screenName);
	ChangeCurrentScreen(pScreen);
}

void _UI::TUIScreenList::ChangeCurrentScreen(_UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107ce280
{
	if (!pScreen)
	{
		Log(TString("UIError: Attempted to Switch to a Screen that does not exist"));

		return;
	}

	if (m_pCurrentScreen == pScreen)
		return;

	if (m_pCurrentScreen)
		m_pCurrentScreen->OnLeaveScreen();

	m_pCurrentScreen = pScreen;

	if (m_pCurrentScreen)
		m_pCurrentScreen->OnEnterScreen();

	m_pManager->HandleEvent(UIEvent_ChangeScreen);
}

_UI::TUIScreen* _UI::TUIScreenList::GetScreen(const TIDString& name) const // FUNCTION: SHH 0x107ce3a0
{


	int count = m_dScreenList.Length();

	for (int i = 0; i < count; ++i)
		if (m_dScreenList[i]->GetName() == name)
			return m_dScreenList[i];

	return 0;
}

_UI::TUITextColor* _UI::TUIScreenList::GetTextColor(const TIDString& name) const // FUNCTION: SHH 0x107ce4a0
{


	int count = m_dTextColors.Length();

	for (int i = 0; i < count; ++i)
		if (m_dTextColors[i]->GetName() == name)
			return m_dTextColors[i];

	return 0;
}


_UI::TUIScreenItem* _UI::TUIScreenList::GetScreenItem(const TIDString& name) const // FUNCTION: SHH 0x107ce5a0
{
	TUIScreenItem* pItem = 0;

	if (m_pCurrentScreen)
		pItem = m_pCurrentScreen->GetScreenItem(name);
	if (pItem)
		return pItem;

	if (m_pForegroundScreen)
		pItem = m_pForegroundScreen->GetScreenItem(name);
	if (pItem)
		return pItem;

	if (m_pBackgroundScreen)
		pItem = m_pBackgroundScreen->GetScreenItem(name);
	if (pItem)
		return pItem;

	return pItem;
}




_UI::TUIController* _UI::TUIScreenList::GetController(const TIDString& name) const // FUNCTION: SHH 0x107ce640
{
	TUIController* pController = m_pCurrentScreen->GetController(name);
	if (pController)
		return pController;

	if (m_pForegroundScreen)
		pController = m_pForegroundScreen->GetController(name);
	if (pController)
		return pController;

	if (m_pBackgroundScreen)
		pController = m_pBackgroundScreen->GetController(name);

	return pController;
}


void _UI::TUIScreenList::TriggerController(const TIDString& name, _UI::TUIController* pCaller) // FUNCTION: SHH 0x107ce6c0
{
	if (name.IsEmpty())
		return;


	TUIController* pController = GetController(name);
	if (pController)
	{
		pController->Trigger(pCaller);
		return;
	}
	else
	{
		Log(TString("UIError: Attempting to Trigger Controller that does not exist"));
	}




}

void _UI::TUIScreenList::UntriggerController(const TIDString& name, _UI::TUIController* pCaller) // FUNCTION: SHH 0x107ce7c0
{
	if (name.IsEmpty())
		return;



	TUIController* pController = GetController(name);
	if (pController)
	{
		pController->Untrigger();
		return;
	}
	else
		Log(TString("UIError: Attempting to Untrigger Controller that does not exist"));
}






















































































_UI::TUICamera::TUICamera() // FUNCTION: SHH 0x107ce8c0
{
	float width, height;
	TRndDeviceManager::GetCanvasResolution(width, height, 0);
	TMatrix4 camMtx;
	camMtx.Identity();
	camMtx.rl = TVector(0.0f, 0.0f, 0.0f);
	m_pCamera = new TRndCamera(0);
	m_pCamera->SetMatrix(camMtx);
	m_pCamera->SetViewport(0, 0, (int)width, (int)height);
	m_pCamera->SetClearFunction(0x50, TColor(0), 1.0f, 0);




}

_UI::TUICamera::~TUICamera() // FUNCTION: SHH 0x107cea90
{
	m_pCamera->MarkForDeletion();
	m_pCamera = 0;
}

void _UI::TUICamera::Tick(float elapsed) // FUNCTION: SHH 0x107ceac0
{
	m_pCamera->AddToRenderList(TRndScene::GetDefaultUI3DListID());
}

void _UI::TUICamera::ProjectScreenToWorld(TVector& outPoint, const TVector2& inPoint, bool clipNearDepth, float depth) // FUNCTION: SHH 0x107ceae0
{
	m_pCamera->ProjectScreen2World(outPoint, inPoint, clipNearDepth, depth);
}

bool _UI::TUICamera::ProjectWorldToScreen(TVector2& outPoint, const TVector& inPoint) // FUNCTION: SHH 0x107ceb10
{
	return m_pCamera->ProjectWorld2Screen(outPoint, inPoint, false);
}



namespace _UI
{

INSTANCE_IMPLEMENT(IUIManager, IEntity) // FUNCTION: SHH 0x107ceb40 // FUNCTION: SHH 0x107ceb50 // FUNCTION: SHH 0x107ceb60 // FUNCTION: SHH 0x107ceb70 // FUNCTION: SHH 0x107ceb80
IUIManager* IUIManager::m_spInstance = 0;
}



_UI::IUIManager::IUIManager() // FUNCTION: SHH 0x107cebc0
	: m_pScreenList(0), m_pScriptInterface(0), m_pUICamera(0), m_bManagerEnabled(true), m_bXmlFileDirty(false), m_bFirstInit(true)
{
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 23;
}










_UI::IUIManager::~IUIManager() // FUNCTION: SHH 0x107ceca0
{
	delete m_pScreenList;
	delete m_pScriptInterface;
	delete m_pUICamera;

	m_pScreenList = 0;
	m_pScriptInterface = 0;
	m_pUICamera = 0;
}
void _UI::IUIManager::SetXMLFileName(const TString& fileName) // FUNCTION: SHH 0x107cede0
{
	if (StrICmp(fileName.GetBufPtr(), m_xmlFileName.GetBufPtr()) != 0)
	{
		m_bXmlFileDirty = true;
		m_xmlFileName = fileName;
	}
}

void _UI::IUIManager::CleanupSingleton() // FUNCTION: SHH 0x107cee40
{
	m_streamingGroupName = TIDString();
	m_streamingBucketName = TIDString();




	m_streamingGroupIndex = -1;

	m_streamingBucketIndex = -1;

	if (m_pScreenList)
	{
		if (!Mem_DataIsInGlobalHeap(m_pScreenList))
		{
			delete m_pScreenList;
			m_pScreenList = 0;
		}
		else
			m_pScreenList->FreeLevelData();
	}
	if (m_pUICamera && !Mem_DataIsInGlobalHeap(m_pUICamera))
	{
		delete m_pUICamera;
		m_pUICamera = 0;
	}
}



int _UI::IUIManager::GetUIStreamingBucketSize() const // FUNCTION: SHH 0x107cefd0
{
	return 2;
}

void _UI::IUIManager::CreateUIStreamingBucket() // FUNCTION: SHH 0x107cefe0
{
	if (!m_streamingBucketName.IsEmpty())
		return;
	m_streamingBucketName = TIDStringLiteral("UIBucket");
	m_streamingBucketIndex = IStandard->base.pIF->pStreamMgr == 0 ? -1 : IStandard->base.pIF->pStreamMgr->RegisterStreamBucket(m_streamingBucketName, GetUIStreamingBucketSize(), MEMORYGROUP_FX_UI);
}
void _UI::IUIManager::CreateUIDefaultStreamGroup() // FUNCTION: SHH 0x107cf100
{
	m_streamingGroupName = TIDStringLiteral("UIDefaultStreamGroup");
	m_streamingGroupIndex = IStandard->base.pIF->pStreamMgr == 0 ? -1 : IStandard->base.pIF->pStreamMgr->RegisterStreamGroup(m_streamingGroupName, m_streamingBucketName, 4);
}

void _UI::IUIManager::CreateUICamera() // FUNCTION: SHH 0x107cf1f0
{
	if (!m_pUICamera)
	{
		delete m_pUICamera; // NOTE: the original deletes the camera inside its own null check, so this never runs
		m_pUICamera = new TUICamera;
	}
}



void _UI::IUIManager::SetInputEnabled(bool bEnabled) // FUNCTION: SHH 0x107cf2b0
{
	TUIControllerInputListener::DisableInput(!bEnabled);
}
bool _UI::IUIManager::IsInputEnabled() const // FUNCTION: SHH 0x107cf2d0
{
	return !TUIControllerInputListener::IsInputDisabled();
}
void _UI::IUIManager::PreCache() // FUNCTION: SHH 0x107cf300
{
	CreateUIStreamingBucket();

	PreCacheXMLFile();

	ParseXMLFile();

	if (m_pScreenList)
		m_pScreenList->PreCache();

	HandleEvent(UIEvent_Precache);
}

bool _UI::IUIManager::Init() // FUNCTION: SHH 0x107cf350
{
	if (!IObject::Init())
		return false;

	m_spInstance = this;

	CreateUIStreamingBucket();

	CreateUICamera();

	ParseXMLFile();

	m_pScreenList->Init();

	HandleEvent(UIEvent_Init);

	return true;
}

void _UI::IUIManager::InitInLevel() // FUNCTION: SHH 0x107cf3c0
{
	IObject::InitInLevel();

	m_pScreenList->InitInLevel();

	HandleEvent(UIEvent_InitInLevel);

	DisableCursor();
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->ResetPosition();
}

void _UI::IUIManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107cf410
{
	IEntity::Tick(params);


	if (IStandard->base.pIF->pDynamicParams->drawHUD == 0.0)
		return;

	if (!IsManagerEnabled())
		return;


	if (params.elapsed == 0.0)
		return;

	m_pUICamera->Tick(params.elapsed);

















































	m_pScreenList->Tick(params.elapsed);

	HandleEvent(UIEvent_Tick);
}

void _UI::IUIManager::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x107cf4c0
{


	if (!TGO::IsHUDEnabled())
		return;

	if (IStandard->base.pIF->pDynamicParams->drawHUD == 0.0)
		return;


	if (params.elapsed == 0.0)
		return;

	if (!IsManagerEnabled())
		return;

	m_pScreenList->Render();

	HandleEvent(UIEvent_Render);
}



void _UI::IUIManager::HandleEvent(UIEventType eEventType) // FUNCTION: SHH 0x107cf550
{
	if (m_pScriptInterface)
		m_pScriptInterface->ReceiveEvent(eEventType);
}
bool _UI::IUIManager::TriggerScript(TIDString scriptName, TIDString scriptMessage) // FUNCTION: SHH 0x107cf590
{
	if (m_pScriptInterface)
		return m_pScriptInterface->CallScript(scriptName, scriptMessage);

	return false;
}
bool _UI::IUIManager::TriggerUIController(TIDString name) // FUNCTION: SHH 0x107cf660
{


	TUIController* pController = GetController(name);
	if (pController)
	{
		pController->Trigger(0);
		return true;
	}

	return false;
}

bool _UI::IUIManager::UnTriggerUIController(TIDString name) // FUNCTION: SHH 0x107cf710
{
	TUIController* pController = GetController(name);
	if (pController)
	{
		pController->Untrigger();
		return true;
	}
	return false;
}

_UI::TUIScreenItem* _UI::IUIManager::GetScreenItem(const char* name) const // FUNCTION: SHH 0x107cf7b0
{
	return GetScreenItem(TIDStringLiteral(name));
}

_UI::TUIScreenItem* _UI::IUIManager::GetScreenItem(TIDString name) const // FUNCTION: SHH 0x107cf840
{
	return m_pScreenList->GetScreenItem(name);
}

_UI::TUIController* _UI::IUIManager::GetController(const char* name) const // FUNCTION: SHH 0x107cf8a0
{
	return GetController(TIDStringLiteral(name));
}

_UI::TUIController* _UI::IUIManager::GetController(TIDString name) const // FUNCTION: SHH 0x107cf930
{
	return m_pScreenList->GetController(name);
}

void _UI::IUIManager::PreCacheXMLFile() // FUNCTION: SHH 0x107cf990
{
	TFileName xmlFilename(m_xmlFileName, LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(xmlFilename, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFilename, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFilename, RESOURCETYPE_XML, 0);
}

bool _UI::IUIManager::ParseXMLFile() // FUNCTION: SHH 0x107cfa60
{

	bool bSuccess = true;

	if (m_bXmlFileDirty || !m_pScreenList || (m_pScreenList && !Mem_DataIsInGlobalHeap(m_pScreenList)))
	{

		delete m_pScreenList;
		m_pScreenList = new TUIScreenList(this);

		TFileName xmlFilename(m_xmlFileName, LOWERCASE);

		bSuccess = TXMLDataLoader::XML_Deserialize("ScreenList", *m_pScreenList, xmlFilename, true);
	}

	m_bXmlFileDirty = !bSuccess;

	return bSuccess;







}

void _UI::IUIManager::SetScriptInterface(TUIScriptInterface* pScript) // FUNCTION: SHH 0x107cfbc0
{
	if (m_pScriptInterface)
	{
		delete m_pScriptInterface;
		m_pScriptInterface = 0;
	}

	m_pScriptInterface = pScript;
}


_UI::UILanguage _UI::IUIManager::GetUILanguage() const // FUNCTION: SHH 0x107cfc30
{




	if (StrICmp(IStandard->base.pIF->pLanguageString, "_FRA") == 0)
		return UILanguage_French;
	else if (StrICmp(IStandard->base.pIF->pLanguageString, "_ITA") == 0)
		return UILanguage_Italian;
	else if (StrICmp(IStandard->base.pIF->pLanguageString, "_GER") == 0)
		return UILanguage_German;
	else if (StrICmp(IStandard->base.pIF->pLanguageString, "_SPA") == 0)
		return UILanguage_Spanish;
	else if (StrICmp(IStandard->base.pIF->pLanguageString, "_JPN") == 0)
		return UILanguage_Japanese;

	return UILanguage_English;
}


_UI::UIPlatform _UI::IUIManager::GetUIPlatform() const // FUNCTION: SHH 0x107cfd10
{
	if (StrICmp(IStandard->base.pIF->pStaticParams->createPakMode.GetBufPtr(), "x360") == 0)
		return UIPlatform_Xbox_360;
	else if (StrICmp(IStandard->base.pIF->pStaticParams->createPakMode.GetBufPtr(), "ps3") == 0)
		return UIPlatform_Playstation_3;
	return UIPlatform_PC;
}











_UI::UIAspectRatio _UI::IUIManager::GetUIAspectRatio() const // FUNCTION: SHH 0x107cfd90
{
	return UIAspectRatio_16_9;
}



_UI::TUIElement* _UI::IUIManager::ConstructCustomElements(TXMLPropertyFormatter& f, const char* name, bool bSerialize, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107cfda0
{
	if (StrICmp(name, "TextColor") == 0) { TUITextColor* p = new TUITextColor(); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Font") == 0) { TUIFont* p = new TUIFont(); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "InputTrigger") == 0) { TUIInputTrigger* p = new TUIInputTrigger(pScreen); if (bSerialize) p->XML_Serialize(f); return p; }

	return 0;
}

_UI::TUIController* _UI::IUIManager::ConstructCustomControllers(TXMLPropertyFormatter& f, const char* name, _UI::TUIController* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x107cff60
{
	if (StrICmp(name, "Controller") == 0) { TUIController* p = new TUIController(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ScriptTrigger") == 0) { TUIControllerScriptTrigger* p = new TUIControllerScriptTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ConditionalTrigger") == 0) { TUIControllerConditionalTrigger* p = new TUIControllerConditionalTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "InputListener") == 0) { TUIControllerInputListener* p = new TUIControllerInputListener(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "InputFocusChanger") == 0) { TUIControllerInputFocusChanger* p = new TUIControllerInputFocusChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "InputDisable") == 0) { TUIControllerInputDisable* p = new TUIControllerInputDisable(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Sound") == 0) { TUIControllerSound* p = new TUIControllerSound(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Dialogue") == 0) { TUIControllerDialogue* p = new TUIControllerDialogue(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "OnOffSwitch") == 0) { TUIControllerOnOffSwitch* p = new TUIControllerOnOffSwitch(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AlphaChanger") == 0) { TUIControllerAlphaChanger* p = new TUIControllerAlphaChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ScaleChanger") == 0) { TUIControllerScaleChanger* p = new TUIControllerScaleChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "PositionChanger") == 0) { TUIControllerPositionChanger* p = new TUIControllerPositionChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TextSwitcher") == 0) { TUIControllerTextSwitcher* p = new TUIControllerTextSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TextColorSwitcher") == 0) { TUIControllerTextColorSwitcher* p = new TUIControllerTextColorSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TextureSwitcher") == 0) { TUIControllerTextureSwitcher* p = new TUIControllerTextureSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "MeshSwitcher") == 0) { TUIControllerMeshSwitcher* p = new TUIControllerMeshSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TextureColorSwitcher") == 0) { TUIControllerTextureColorSwitcher* p = new TUIControllerTextureColorSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Timer") == 0) { TUIControllerTimer* p = new TUIControllerTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "RandomTimer") == 0) { TUIControllerRandomTimer* p = new TUIControllerRandomTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "MovementTimer") == 0) { TUIControllerMovementTimer* p = new TUIControllerMovementTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AlphaTimer") == 0) { TUIControllerAlphaTimer* p = new TUIControllerAlphaTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ScaleTimer") == 0) { TUIControllerScaleTimer* p = new TUIControllerScaleTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "RotationTimer") == 0) { TUIControllerRotationTimer* p = new TUIControllerRotationTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "LerpTimer") == 0) { TUIControllerLerpTimer* p = new TUIControllerLerpTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ColorTimer") == 0) { TUIControllerColorTimer* p = new TUIControllerColorTimer(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ScreenChanger") == 0) { TUIControllerScreenChanger* p = new TUIControllerScreenChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "ForegroundScreenTrigger") == 0) { TUIControllerForegroundScreenTrigger* p = new TUIControllerForegroundScreenTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "BackgroundScreenTrigger") == 0) { TUIControllerBackgroundScreenTrigger* p = new TUIControllerBackgroundScreenTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "GameFreezeTrigger") == 0) { TUIControllerGameFreezeTrigger* p = new TUIControllerGameFreezeTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "GameOverrideFreezeTrigger") == 0) { TUIControllerGameOverrideFreezeTrigger* p = new TUIControllerGameOverrideFreezeTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "GameResumeFreezeTrigger") == 0) { TUIControllerGameResumeFreezeTrigger* p = new TUIControllerGameResumeFreezeTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "MapLaunchTrigger") == 0) { TUIControllerMapLaunchTrigger* p = new TUIControllerMapLaunchTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AnimatedTextureController") == 0) { TUIControllerAnimatedTexture* p = new TUIControllerAnimatedTexture(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TriggerRandom") == 0) { TUIControllerTriggerRandom* p = new TUIControllerTriggerRandom(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Untrigger") == 0) { TUIControllerUntrigger* p = new TUIControllerUntrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Movie") == 0) { TUIControllerMovie* p = new TUIControllerMovie(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "VisualEffectTrigger") == 0) { TUIControllerVisualEffectTrigger* p = new TUIControllerVisualEffectTrigger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AdjustForLanguage") == 0) { TUIControllerAdjustForLanguage* p = new TUIControllerAdjustForLanguage(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "AdjustForAspectRatio") == 0) { TUIControllerAdjustForAspectRatio* p = new TUIControllerAdjustForAspectRatio(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "StartingLineChanger") == 0) { TUIControllerStartingLineChanger* p = new TUIControllerStartingLineChanger(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "TextFontSwitcher") == 0) { TUIControllerTextFontSwitcher* p = new TUIControllerTextFontSwitcher(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "StreamGroup") == 0) { TUIControllerStreamGroup* p = new TUIControllerStreamGroup(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CursorController") == 0) { TUICursorController* p = new TUICursorController(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "CursorHoverController") == 0) { TUICursorHoverController* p = new TUICursorHoverController(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }

	return 0;
}

_UI::TUIScreen* _UI::IUIManager::ConstructCustomScreens(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenList* pScreenList, bool bSerialize) // FUNCTION: SHH 0x107d1cb0
{
	if (StrICmp(name, "Screen") == 0) { TUIScreen* pScreen = new TUIScreen(pScreenList); if (bSerialize) pScreen->XML_Serialize(f); return pScreen; }

	return 0;
}

_UI::TUIScreenItem* _UI::IUIManager::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, _UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen, bool bSerialize) // FUNCTION: SHH 0x107d1d70
{
	if (StrICmp(name, "ScreenItem") == 0) { TUIScreenItem* p = new TUIScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Text") == 0) { TUITextScreenItem* p = new TUITextScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "NonLocalizedText") == 0) { TUINonLocalizedTextScreenItem* p = new TUINonLocalizedTextScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Texture") == 0) { TUITextureScreenItem* p = new TUITextureScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "HeavyTexture") == 0) { TUIHeavyTextureScreenItem* p = new TUIHeavyTextureScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Mesh") == 0) { TUIMeshScreenItem* p = new TUIMeshScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "Light") == 0) { TUILightScreenItem* p = new TUILightScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "WordWrappedText") == 0) { TUIWordWrappedTextScreenItem* p = new TUIWordWrappedTextScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }
	if (StrICmp(name, "MouseCursor") == 0) { TUIMouseCursorScreenItem* p = new TUIMouseCursorScreenItem(pParent, pScreen); if (bSerialize) p->XML_Serialize(f); return p; }

	return 0;
}


int _UI::IUIManager::Get2DRenderList(bool bPost3D) // FUNCTION: SHH 0x107d22d0
{
	if (bPost3D)
		return TRndScene::GetDefaultUI2DPost3DListID();
	else
		return TRndScene::GetDefaultUI2DListID();
}

int _UI::IUIManager::Get3DRenderList() // FUNCTION: SHH 0x107d2300
{
	return TRndScene::GetDefaultUI3DListID();
}


void _UI::IUIManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x107d2320
{
	switch (eEvent)
	{
	case MAPEVENT_PreStart:
		Init();
		break;
	}
}

#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
void _UI::IUIManager::RenderTexture(_UI::TUISimpleRenderParameters& params) // FUNCTION: SHH 0x107d2350
{
	if (params.TextureOverride)
	{
		TRndImm::SetMaterial(params.TextureOverride, params.RenderFlags, (TRndFinalBlendType)params.FinalBlendType, RND_ALPHATEST_GREATER, 2.0f);
	}
	else if (params.Texture.IsPtrValid())
	{
		TRndImm::SetMaterial(params.Texture, params.RenderFlags, (TRndFinalBlendType)params.FinalBlendType, RND_ALPHATEST_GREATER, 2.0f);
	}
	else
	{
		return;
	}

	TRndImmStreamAPI* pVtx = TRndImm::Begin(Get2DRenderList(params.Post3D), 1, 4, RND2DCOORD_VIRTUAL, 3);
	if (pVtx)
	{
		pVtx->SetPosition(params.VertexList[0].position.x, params.VertexList[0].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[0].color);
		pVtx->SetUV(params.VertexList[0].U, params.VertexList[0].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[1].position.x, params.VertexList[1].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[1].color);
		pVtx->SetUV(params.VertexList[1].U, params.VertexList[1].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[2].position.x, params.VertexList[2].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[2].color);
		pVtx->SetUV(params.VertexList[2].U, params.VertexList[2].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[3].position.x, params.VertexList[3].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[3].color);
		pVtx->SetUV(params.VertexList[3].U, params.VertexList[3].V);
		pVtx->Next();

		TRndImm::End();
	}
}

void _UI::IUIManager::RenderTexture(_UI::TUIAdvancedRenderParameters& params) // FUNCTION: SHH 0x107d25c0
{
	if (!params.Texture)
		return;

	TRndImm::SetMaterial(params.Texture, params.RenderFlags, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);
	TRndImmStreamAPI* pVtx = TRndImm::Begin(params.RenderList, 1, 4, (eRndCoordSystem)params.CoordinateSystem, 3);
	if (pVtx)
	{
		switch (params.CoordinateSystem)
		{
		case RND3DCOORD:
			TRndImm::SetWorldMtx(&params.Matrix);
			break;
		}

		pVtx->SetPosition(params.VertexList[0].position.x, params.VertexList[0].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[0].color);
		pVtx->SetUV(params.VertexList[0].U, params.VertexList[0].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[1].position.x, params.VertexList[1].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[1].color);
		pVtx->SetUV(params.VertexList[1].U, params.VertexList[1].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[2].position.x, params.VertexList[2].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[2].color);
		pVtx->SetUV(params.VertexList[2].U, params.VertexList[2].V);
		pVtx->Next();

		pVtx->SetPosition(params.VertexList[3].position.x, params.VertexList[3].position.y, 0.0f);
		pVtx->SetColor(params.VertexList[3].color);
		pVtx->SetUV(params.VertexList[3].U, params.VertexList[3].V);
		pVtx->Next();

		TRndImm::End();
	}
}
void _UI::IUIManager::EnableCursor() // FUNCTION: SHH 0x107d27d0
{
	bool bShowCursor = (IStandard->base.pIF->pDynamicParams->inputstream == 0) ||
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled() ||
		(TManager_SilentHill::GameMode() == GAMEMODE_Shell) ||
		(GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("ControllerControlsScreen"));
	if (bShowCursor)
	{
		GetController(TIDStringLiteral("ShowCursor"))->Trigger(0);
		static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(true);
	}
}


void _UI::IUIManager::DisableCursor() // FUNCTION: SHH 0x107d29f0
{
	GetController(TIDStringLiteral("HideCursor"))->Trigger(0);
	static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->EnableCursor(false);
}












































































































































































































































































#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint.h"
#include "TGCoreInterface.h"

namespace _UI
{
unsigned long LoadingScreenThread(void* pParam) // FUNCTION: SHH 0x107d2aa0
{
	g_loadingThreadID = Threading_GetCurrentThreadId();
	ILoadingScreenManager* pManager = static_cast<ILoadingScreenManager*>(pParam);
	ILoadingScreenManager::s_pLoadingThreadSignal->WaitDone();
	ILoadingScreenManager::s_pLoadingThreadSignal->Reset();

	float fTick = 1.0f / 30.0f;
	unsigned int sleepTime = (unsigned int)(fTick * 1000.0f);
	while (!ILoadingScreenManager::LoadingScreen_ShutdownRequested())
	{
		ILoadingScreenManager::m_bLoadingScreenActive = true;
		TRndDeviceManager::SetOwnerThread();
		TRndScene::SetThreadOwnership(TRndScene::GetLoadingScreenListID());
		TRndDeviceManager::EnableMovieSynchronization(false);
		while (ILoadingScreenManager::LoadingScreen_IsGameLoading())
		{
			TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection((STD_CRITSEC_CATEGORY)0x22));
			TRndVisualHintManager::BeginFrame();
			pManager->LoadingScreen_Tick(fTick);
			pManager->LoadingScreen_Render();
			TRndVisualHintManager::EndFrame();
			Threading_Sleep((float)sleepTime, true);
		}
		TRndDeviceManager::EnableMovieSynchronization(true);
		TRndScene::GetSceneList(TRndScene::GetLoadingScreenListID())->Clear();
		TRndDisplayManager::Present();
		ILoadingScreenManager::m_bLoadingScreenActive = false;
		ILoadingScreenManager::s_pLoadingThreadSync->Set();
		ILoadingScreenManager::s_pLoadingThreadSignal->WaitDone();
		ILoadingScreenManager::s_pLoadingThreadSignal->Reset();
	}
	return 1;
}

INSTANCE_IMPLEMENT(ILoadingScreenManager, IUIManager) // FUNCTION: SHH 0x107d2c50 // FUNCTION: SHH 0x107d2c60 // FUNCTION: SHH 0x107d2c70 // FUNCTION: SHH 0x107d2c80 // FUNCTION: SHH 0x107d2c90
}
volatile bool _UI::ILoadingScreenManager::m_bGameIsLoading = false; // volatile: X360 PDB
volatile bool _UI::ILoadingScreenManager::m_bShutdownThread = false; // volatile: X360 PDB
volatile bool _UI::ILoadingScreenManager::m_bLoadingScreenActive = false; // volatile: X360 PDB
volatile bool _UI::ILoadingScreenManager::m_bWtf = false; // volatile: X360 PDB
_UI::ILoadingScreenManager* _UI::ILoadingScreenManager::m_spInstance = 0;
TSynchronizationEvent* _UI::ILoadingScreenManager::s_pLoadingThreadSignal = 0;
TSynchronizationEvent* _UI::ILoadingScreenManager::s_pLoadingThreadSync = 0;


_UI::ILoadingScreenManager::ILoadingScreenManager() // FUNCTION: SHH 0x107d2cd0
	: m_pThread(0), m_bInitialized(false)
{
	m_timerGroup = 23;
}
_UI::ILoadingScreenManager::~ILoadingScreenManager() // FUNCTION: SHH 0x107d2d10
{
	delete s_pLoadingThreadSignal;
	s_pLoadingThreadSignal = 0;
	delete s_pLoadingThreadSync;
	s_pLoadingThreadSync = 0;
}

void _UI::ILoadingScreenManager::LoadingScreen_Start() // FUNCTION: SHH 0x107d2e00
{
	if (!m_spInstance)
	{
		s_pLoadingThreadSignal = new TSynchronizationEvent(false, false);
		s_pLoadingThreadSync = new TSynchronizationEvent(false, false);
		if (TGCoreInterface::GetGCoreInterface())
			m_spInstance = TGCoreInterface::GetGCoreInterface()->CreateLoadingScreen();
		else
			m_spInstance = new ILoadingScreenManager;
	}
	m_spInstance->LoadingScreen_Init();
}

void _UI::ILoadingScreenManager::LoadingScreen_Stop() // FUNCTION: SHH 0x107d2f70
{
	if (m_spInstance)
		m_spInstance->LoadingScreen_Disable();
}



void _UI::ILoadingScreenManager::LoadingScreen_Shutdown() // FUNCTION: SHH 0x107d2fa0
{
	if (m_spInstance)
		m_spInstance->LoadingScreen_Destroy();
}

bool _UI::ILoadingScreenManager::LoadingScreen_Init() // FUNCTION: SHH 0x107d2fd0
{
	CreateUIStreamingBucket();
	if (!m_bInitialized)
	{
		SetXMLFileName(IStandard->base.pIF->pStaticParams->strLoadingScreenXmlName);
		TFileName xmlFileName(m_xmlFileName, LOWERCASE);
		if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
			IStandard->base.pIF->pRes->QueryResourceExists(xmlFileName, RESOURCETYPE_BINARY_XML))
		{
			IStandard->base.pIF->pRes->PreCache(xmlFileName, RESOURCETYPE_BINARY_XML, 0);
		}
		else
		{
			IStandard->base.pIF->pRes->PreCache(xmlFileName, RESOURCETYPE_XML, 0);
		}
		ParseXMLFile();
		if (m_pScreenList)
		{
			m_pScreenList->PreCache();
			HandleEvent(UIEvent_Precache);
			m_pScreenList->Init();
			HandleEvent(UIEvent_Init);
		}
		m_bInitialized = true;
	}
	TGO::EnableHUD(true);
	if (m_pScreenList)
	{
		m_pScreenList->Reset();
		m_pScreenList->InitInLevel();
		HandleEvent(UIEvent_InitInLevel);
	}
	m_bGameIsLoading = true;
	if (!m_pThread)
	{
		m_pThread = new TThread(LoadingScreenThread, this, "LoadingScreenThread", TThread::PRIORITY_NORMAL, 1, 0x40000, 0);
		m_pThread->Resume();
	}
	else if (m_bLoadingScreenActive)
	{
		s_pLoadingThreadSync->WaitDone();
		s_pLoadingThreadSync->Reset();
	}
	s_pLoadingThreadSignal->Set();
	m_bWtf = true;
	return true;
}



void _UI::ILoadingScreenManager::LoadingScreen_Tick(float elapsed) // FUNCTION: SHH 0x107d3230
{
	if (!LoadingScreen_IsGameLoading())
		return;

	m_pScreenList->Tick(elapsed);
	HandleEvent(UIEvent_Tick);
}
void _UI::ILoadingScreenManager::LoadingScreen_Render() // FUNCTION: SHH 0x107d3280
{





	if (!m_bGameIsLoading)
		return;

	m_pScreenList->Render();

	HandleEvent(UIEvent_Render);


	TRndDisplayManager::GetDefault2DCamera()->AddToRenderList(Get2DRenderList(false));

	TRndDisplayManager::Present();
}



void _UI::ILoadingScreenManager::LoadingScreen_Disable() // FUNCTION: SHH 0x107d32e0
{
	if (!m_bGameIsLoading)
		return;

	m_bGameIsLoading = false;
	if (m_bLoadingScreenActive)
	{
		s_pLoadingThreadSync->WaitDone();
		s_pLoadingThreadSync->Reset();
	}
	TRndDeviceManager::SetOwnerThread();
	CleanupSingleton();
}

void _UI::ILoadingScreenManager::CleanupSingleton() // FUNCTION: SHH 0x107d3340
{
	IUIManager::CleanupSingleton();
	if (m_pScreenList && m_pScreenList->GetScreen(TIDStringLiteral("LoadingScreen")))
	{
		TriggerScript(TIDStringLiteral("LoadingScreenScript"), TIDStringLiteral("CleanupTips"));
	}
}

void _UI::ILoadingScreenManager::LoadingScreen_Destroy() // FUNCTION: SHH 0x107d34a0
{

	m_bShutdownThread = true;
	m_bGameIsLoading = false;


	if (m_spInstance->m_pThread)
	{
		if (m_bLoadingScreenActive)
		{
			s_pLoadingThreadSync->WaitDone();
			s_pLoadingThreadSync->Reset();
		}
		s_pLoadingThreadSignal->Set();
		m_bWtf = true;

		m_pThread->WaitForThread(INFINITE);

		delete m_pThread;
		m_pThread = 0;
	}
	delete m_spInstance;
	m_spInstance = 0;
}

int _UI::ILoadingScreenManager::Get2DRenderList(bool bPost3D) // FUNCTION: SHH 0x107d35a0
{
	return TRndScene::GetLoadingScreenListID();
}


























































































template TArray<_UI::TUIController*>::TArray();
template TArray<_UI::TUIController*>::~TArray();
template void TArray<_UI::TUIController*>::OnHeapSwitch();
template void TArray<_UI::TUIController*>::OnHeapReset();
template bool TArray<_UI::TUIController*>::Remove(int);
template TArray<_UI::TUIScreenItem*>::TArray();
template TArray<_UI::TUIScreenItem*>::~TArray();
template void TArray<_UI::TUIScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIScreenItem*>::OnHeapReset();
template bool TArray<_UI::TUIScreenItem*>::Remove(int);
template TArray<_UI::TUIScreen*>::TArray();
template TArray<_UI::TUIScreen*>::~TArray();
template void TArray<_UI::TUIScreen*>::OnHeapSwitch();
template void TArray<_UI::TUIScreen*>::OnHeapReset();
template int TArray<_UI::TUIScreen*>::Add(_UI::TUIScreen* const&);
template bool TArray<_UI::TUIScreen*>::Remove(int);
template TArray<_UI::TUITextColor*>::TArray();
template TArray<_UI::TUITextColor*>::~TArray();
template void TArray<_UI::TUITextColor*>::OnHeapSwitch();
template void TArray<_UI::TUITextColor*>::OnHeapReset();
template TArray<_UI::TUIFont*>::TArray();
template TArray<_UI::TUIFont*>::~TArray();
template void TArray<_UI::TUIFont*>::OnHeapSwitch();
template void TArray<_UI::TUIFont*>::OnHeapReset();
template void TArray<_UI::TUIController*>::Clear();
template _UI::TUIController*& TArray<_UI::TUIController*>::At(int);
template _UI::TUIController* const& TArray<_UI::TUIController*>::At(int)const ;
template void TArray<_UI::TUIController*>::Erase(_UI::TUIController**, _UI::TUIController**);
template void TArray<_UI::TUIScreenItem*>::Clear();
template _UI::TUIScreenItem*& TArray<_UI::TUIScreenItem*>::At(int);
template _UI::TUIScreenItem* const& TArray<_UI::TUIScreenItem*>::At(int)const ;
template void TArray<_UI::TUIScreenItem*>::Erase(_UI::TUIScreenItem**, _UI::TUIScreenItem**);
template void TArray<_UI::TUIScreen*>::Clear();
template _UI::TUIScreen*& TArray<_UI::TUIScreen*>::At(int);
template _UI::TUIScreen* const& TArray<_UI::TUIScreen*>::At(int)const ;
template void TArray<_UI::TUIScreen*>::Erase(_UI::TUIScreen**, _UI::TUIScreen**);
template void TArray<_UI::TUIScreen*>::Expand(int);
template void TArray<_UI::TUIScreen*>::MoveToNewBuffer();
template void TArray<_UI::TUITextColor*>::Clear();
template _UI::TUITextColor* const& TArray<_UI::TUITextColor*>::At(int)const ;
template void TArray<_UI::TUIFont*>::Clear();
template _UI::TUIFont*& TArray<_UI::TUIFont*>::At(int);
template int TArray<_UI::TUIController*>::Add(_UI::TUIController* const&);
template int TArray<_UI::TUIScreenItem*>::Add(_UI::TUIScreenItem* const&);
template void TArray<_UI::TUIScreen*>::SetAllocLength(int);
template _UI::TUIScreen** TArray<_UI::TUIScreen*>::Allocate(int);
template _UI::TUITextColor*& TArray<_UI::TUITextColor*>::At(int);
template int TArray<_UI::TUITextColor*>::Add(_UI::TUITextColor* const&);
template int TArray<_UI::TUIFont*>::Add(_UI::TUIFont* const&);
template void TArray<_UI::TUIController*>::Reset();
template void TArray<_UI::TUIController*>::Expand(int);
template void TArray<_UI::TUIController*>::MoveToNewBuffer();
template void TArray<_UI::TUIScreenItem*>::Reset();
template void TArray<_UI::TUIScreenItem*>::Expand(int);
template void TArray<_UI::TUIScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUIScreen*>::Reset();
template void TArray<_UI::TUITextColor*>::Reset();
template void TArray<_UI::TUITextColor*>::Erase(_UI::TUITextColor**, _UI::TUITextColor**);
template void TArray<_UI::TUITextColor*>::Expand(int);
template void TArray<_UI::TUITextColor*>::MoveToNewBuffer();
template void TArray<_UI::TUIFont*>::Reset();
template void TArray<_UI::TUIFont*>::Erase(_UI::TUIFont**, _UI::TUIFont**);
template void TArray<_UI::TUIFont*>::Expand(int);
template void TArray<_UI::TUIFont*>::MoveToNewBuffer();
template void TArray<_UI::TUIController*>::SetAllocLength(int);
template _UI::TUIController** TArray<_UI::TUIController*>::Allocate(int);
template void TArray<_UI::TUIController*>::Add<_UI::TUIController* const*>(_UI::TUIController* const*, _UI::TUIController* const*);
template void TArray<_UI::TUIScreenItem*>::SetAllocLength(int);
template _UI::TUIScreenItem** TArray<_UI::TUIScreenItem*>::Allocate(int);
template void TArray<_UI::TUIScreenItem*>::Add<_UI::TUIScreenItem* const*>(_UI::TUIScreenItem* const*, _UI::TUIScreenItem* const*);
template void TArray<_UI::TUIScreen*>::Add<_UI::TUIScreen* const*>(_UI::TUIScreen* const*, _UI::TUIScreen* const*);
template void TArray<_UI::TUITextColor*>::SetAllocLength(int);
template _UI::TUITextColor** TArray<_UI::TUITextColor*>::Allocate(int);
template void TArray<_UI::TUITextColor*>::Add<_UI::TUITextColor* const*>(_UI::TUITextColor* const*, _UI::TUITextColor* const*);
template void TArray<_UI::TUIFont*>::SetAllocLength(int);
template _UI::TUIFont** TArray<_UI::TUIFont*>::Allocate(int);
template void TArray<_UI::TUIFont*>::Add<_UI::TUIFont* const*>(_UI::TUIFont* const*, _UI::TUIFont* const*);
// FUNCTION: SHH 0x107e0a30 ?CreateInstance@?$TScriptDefTemplate@UIUIManager@_UI@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::IUIManager>::CreateInstance();
// FUNCTION: SHH 0x107e0bb0 ?GetTypeInfo@?$TScriptDefTemplate@UIUIManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::IUIManager>::GetTypeInfo();
// FUNCTION: SHH 0x107e0be0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIUIManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::IUIManager>::CreateDefaultInstance();

// FUNCTION: SHH 0x107d5800 ??_ETUIElement@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107d5960 ??_GTUITextColor@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107d5ac0 ??_ETUIFont@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x107d7150 ??$rtti_cast@UTUITextColor@_UI@@@@YAPAUTUITextColor@_UI@@PAUTRTTI@@@Z
template _UI::TUITextColor* rtti_cast<_UI::TUITextColor>(TRTTI*);
// FUNCTION: SHH 0x107d71c0 ??$rtti_cast@UTUIFont@_UI@@@@YAPAUTUIFont@_UI@@PAUTRTTI@@@Z
template _UI::TUIFont* rtti_cast<_UI::TUIFont>(TRTTI*);
// FUNCTION: SHH 0x107d78f0 ??$ClearAndDelete@U?$TArray@PAUTUITextColor@_UI@@@@@@YAXAAU?$TArray@PAUTUITextColor@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUITextColor*> >(TArray<_UI::TUITextColor*>&);
// FUNCTION: SHH 0x107d79b0 ??$ClearAndDelete@U?$TArray@PAUTUIFont@_UI@@@@@@YAXAAU?$TArray@PAUTUIFont@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIFont*> >(TArray<_UI::TUIFont*>&);

// FUNCTION: SHH 0x107d5c60 ??_ETUIScreen@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107d5d10 ??_GTUIScreenList@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107d5f60 ??_GIUIManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107e0d80 ??_G?$TScriptDefTemplate@UIUIManager@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x107d6230 ??_EILoadingScreenManager@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x107e1120 ??_G?$TScriptDefTemplate@UILoadingScreenManager@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107e0dd0 ?CreateInstance@?$TScriptDefTemplate@UILoadingScreenManager@_UI@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ILoadingScreenManager>::CreateInstance();
// FUNCTION: SHH 0x107e0f50 ?GetTypeInfo@?$TScriptDefTemplate@UILoadingScreenManager@_UI@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<_UI::ILoadingScreenManager>::GetTypeInfo();
// FUNCTION: SHH 0x107e0f80 ?CreateDefaultInstance@?$TScriptDefTemplate@UILoadingScreenManager@_UI@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<_UI::ILoadingScreenManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x107e03b0 ??$Serialize@UTUIScreen@_UI@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTUIScreen@_UI@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<_UI::TUIScreen>(TXMLPropertyFormatter&, char const*, _UI::TUIScreen&, TArchive&);
// FUNCTION: SHH 0x107e06f0 ??$Serialize@UTUIScreenList@_UI@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTUIScreenList@_UI@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<_UI::TUIScreenList>(TXMLPropertyFormatter&, char const*, _UI::TUIScreenList&, TArchive&);

// FUNCTION: SHH 0x107d6270 ??0?$TArray@PAUTUIController@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d62f0 ??1?$TArray@PAUTUIController@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d63e0 ?OnHeapSwitch@?$TArray@PAUTUIController@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6420 ?OnHeapReset@?$TArray@PAUTUIController@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d64e0 ?Remove@?$TArray@PAUTUIController@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6550 ??0?$TArray@PAUTUIScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d65d0 ??1?$TArray@PAUTUIScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d66c0 ?OnHeapSwitch@?$TArray@PAUTUIScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6700 ?OnHeapReset@?$TArray@PAUTUIScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d67c0 ?Remove@?$TArray@PAUTUIScreenItem@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6830 ??0?$TArray@PAUTUIScreen@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d68b0 ??1?$TArray@PAUTUIScreen@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d69a0 ?OnHeapSwitch@?$TArray@PAUTUIScreen@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d69e0 ?OnHeapReset@?$TArray@PAUTUIScreen@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6aa0 ?Add@?$TArray@PAUTUIScreen@_UI@@@@QAEHABQAUTUIScreen@_UI@@@Z
// FUNCTION: SHH 0x107d6c00 ?Remove@?$TArray@PAUTUIScreen@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x107d6c70 ??0?$TArray@PAUTUITextColor@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d6cf0 ??1?$TArray@PAUTUITextColor@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d6de0 ?OnHeapSwitch@?$TArray@PAUTUITextColor@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6e20 ?OnHeapReset@?$TArray@PAUTUITextColor@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d6ee0 ??0?$TArray@PAUTUIFont@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x107d6f60 ??1?$TArray@PAUTUIFont@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x107d7050 ?OnHeapSwitch@?$TArray@PAUTUIFont@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d7090 ?OnHeapReset@?$TArray@PAUTUIFont@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x107d7230 ??$rtti_cast@UTUIInputTrigger@_UI@@@@YAPAUTUIInputTrigger@_UI@@PAUTRTTI@@@Z
template _UI::TUIInputTrigger* rtti_cast<_UI::TUIInputTrigger>(TRTTI*);
// FUNCTION: SHH 0x107d72a0 ??$ClearAndDelete@U?$TArray@PAUTUIController@_UI@@@@@@YAXAAU?$TArray@PAUTUIController@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIController*> >(TArray<_UI::TUIController*>&);
// FUNCTION: SHH 0x107d7360 ??$ClearAndDelete@U?$TArray@PAUTUIScreenItem@_UI@@@@@@YAXAAU?$TArray@PAUTUIScreenItem@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIScreenItem*> >(TArray<_UI::TUIScreenItem*>&);
// FUNCTION: SHH 0x107d76e0 ??$rtti_cast@UTUIController@_UI@@@@YAPAUTUIController@_UI@@PAUTRTTI@@@Z
template _UI::TUIController* rtti_cast<_UI::TUIController>(TRTTI*);
// FUNCTION: SHH 0x107d7750 ??$rtti_cast@UTUIScreenItem@_UI@@@@YAPAUTUIScreenItem@_UI@@PAUTRTTI@@@Z
template _UI::TUIScreenItem* rtti_cast<_UI::TUIScreenItem>(TRTTI*);
// FUNCTION: SHH 0x107d77c0 ??$rtti_cast@UTUIControllerInputListener@_UI@@@@YAPAUTUIControllerInputListener@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerInputListener* rtti_cast<_UI::TUIControllerInputListener>(TRTTI*);
// FUNCTION: SHH 0x107d7830 ??$ClearAndDelete@U?$TArray@PAUTUIScreen@_UI@@@@@@YAXAAU?$TArray@PAUTUIScreen@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TUIScreen*> >(TArray<_UI::TUIScreen*>&);
// FUNCTION: SHH 0x107d98b0 ??_G?$TArray@PAUTUIController@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d98f0 ??_E?$TArray@PAUTUIScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d9930 ??_G?$TArray@PAUTUIScreen@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d9970 ??_G?$TArray@PAUTUITextColor@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d99b0 ??_G?$TArray@PAUTUIFont@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107d99f0 ?Clear@?$TArray@PAUTUIController@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107d9a70 ?At@?$TArray@PAUTUIController@_UI@@@@QAEAAPAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107d9b60 ?At@?$TArray@PAUTUIController@_UI@@@@QBEABQAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107d9c50 ?Erase@?$TArray@PAUTUIController@_UI@@@@QAEXPAPAUTUIController@_UI@@0@Z
// FUNCTION: SHH 0x107d9d30 ?Clear@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107d9db0 ?At@?$TArray@PAUTUIScreenItem@_UI@@@@QAEAAPAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107d9ea0 ?At@?$TArray@PAUTUIScreenItem@_UI@@@@QBEABQAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107d9f90 ?Erase@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXPAPAUTUIScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107da070 ?Clear@?$TArray@PAUTUIScreen@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da0f0 ?At@?$TArray@PAUTUIScreen@_UI@@@@QAEAAPAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107da1e0 ?At@?$TArray@PAUTUIScreen@_UI@@@@QBEABQAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107da2d0 ?Erase@?$TArray@PAUTUIScreen@_UI@@@@QAEXPAPAUTUIScreen@_UI@@0@Z
// FUNCTION: SHH 0x107da3b0 ?Expand@?$TArray@PAUTUIScreen@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107da450 ?MoveToNewBuffer@?$TArray@PAUTUIScreen@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107da500 ?Clear@?$TArray@PAUTUITextColor@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da580 ?At@?$TArray@PAUTUITextColor@_UI@@@@QBEABQAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107da670 ?Clear@?$TArray@PAUTUIFont@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107da6f0 ?At@?$TArray@PAUTUIFont@_UI@@@@QAEAAPAUTUIFont@_UI@@H@Z
// FUNCTION: SHH 0x107dd350 ??4?$TArray@PAUTUIController@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIController*>& TArray<_UI::TUIController*>::operator=(TArray<_UI::TUIController*> const&);
// FUNCTION: SHH 0x107dd430 ?Add@?$TArray@PAUTUIController@_UI@@@@QAEHABQAUTUIController@_UI@@@Z
// FUNCTION: SHH 0x107dd590 ??4?$TArray@PAUTUIScreenItem@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIScreenItem*>& TArray<_UI::TUIScreenItem*>::operator=(TArray<_UI::TUIScreenItem*> const&);
// FUNCTION: SHH 0x107dd670 ?Add@?$TArray@PAUTUIScreenItem@_UI@@@@QAEHABQAUTUIScreenItem@_UI@@@Z
// FUNCTION: SHH 0x107dd7d0 ??4?$TArray@PAUTUIScreen@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIScreen*>& TArray<_UI::TUIScreen*>::operator=(TArray<_UI::TUIScreen*> const&);
// FUNCTION: SHH 0x107dd8b0 ?SetAllocLength@?$TArray@PAUTUIScreen@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dda60 ?Allocate@?$TArray@PAUTUIScreen@_UI@@@@CAPAPAUTUIScreen@_UI@@H@Z
// FUNCTION: SHH 0x107ddab0 ??4?$TArray@PAUTUITextColor@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUITextColor*>& TArray<_UI::TUITextColor*>::operator=(TArray<_UI::TUITextColor*> const&);
// FUNCTION: SHH 0x107ddb90 ?At@?$TArray@PAUTUITextColor@_UI@@@@QAEAAPAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107ddc80 ?Add@?$TArray@PAUTUITextColor@_UI@@@@QAEHABQAUTUITextColor@_UI@@@Z
// FUNCTION: SHH 0x107ddde0 ??4?$TArray@PAUTUIFont@_UI@@@@QAEAAU0@ABU0@@Z
template TArray<_UI::TUIFont*>& TArray<_UI::TUIFont*>::operator=(TArray<_UI::TUIFont*> const&);
// FUNCTION: SHH 0x107ddec0 ?Add@?$TArray@PAUTUIFont@_UI@@@@QAEHABQAUTUIFont@_UI@@@Z
// FUNCTION: SHH 0x107de920 ?Reset@?$TArray@PAUTUIController@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107de9d0 ?Add@?$TArray@PAUTUIController@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIController*>::Add(TArray<_UI::TUIController*> const&);
// FUNCTION: SHH 0x107dea60 ?Expand@?$TArray@PAUTUIController@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107deb00 ?MoveToNewBuffer@?$TArray@PAUTUIController@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107debb0 ?Reset@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107dec60 ?Add@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIScreenItem*>::Add(TArray<_UI::TUIScreenItem*> const&);
// FUNCTION: SHH 0x107decf0 ?Expand@?$TArray@PAUTUIScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107ded90 ?MoveToNewBuffer@?$TArray@PAUTUIScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107dee40 ?Reset@?$TArray@PAUTUIScreen@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107deef0 ?Add@?$TArray@PAUTUIScreen@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIScreen*>::Add(TArray<_UI::TUIScreen*> const&);
// FUNCTION: SHH 0x107def80 ?Reset@?$TArray@PAUTUITextColor@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107df030 ?Add@?$TArray@PAUTUITextColor@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUITextColor*>::Add(TArray<_UI::TUITextColor*> const&);
// FUNCTION: SHH 0x107df0c0 ?Erase@?$TArray@PAUTUITextColor@_UI@@@@QAEXPAPAUTUITextColor@_UI@@0@Z
// FUNCTION: SHH 0x107df1a0 ?Expand@?$TArray@PAUTUITextColor@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107df240 ?MoveToNewBuffer@?$TArray@PAUTUITextColor@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107df2f0 ?Reset@?$TArray@PAUTUIFont@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x107df3a0 ?Add@?$TArray@PAUTUIFont@_UI@@@@QAEXABU1@@Z
template void TArray<_UI::TUIFont*>::Add(TArray<_UI::TUIFont*> const&);
// FUNCTION: SHH 0x107df430 ?Erase@?$TArray@PAUTUIFont@_UI@@@@QAEXPAPAUTUIFont@_UI@@0@Z
// FUNCTION: SHH 0x107df510 ?Expand@?$TArray@PAUTUIFont@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x107df5b0 ?MoveToNewBuffer@?$TArray@PAUTUIFont@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x107dfa70 ?SetAllocLength@?$TArray@PAUTUIController@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dfc20 ?Allocate@?$TArray@PAUTUIController@_UI@@@@CAPAPAUTUIController@_UI@@H@Z
// FUNCTION: SHH 0x107dfc70 ??$Add@PBQAUTUIController@_UI@@@?$TArray@PAUTUIController@_UI@@@@QAEXPBQAUTUIController@_UI@@0@Z
// FUNCTION: SHH 0x107dfcb0 ?SetAllocLength@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107dfe60 ?Allocate@?$TArray@PAUTUIScreenItem@_UI@@@@CAPAPAUTUIScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x107dfeb0 ??$Add@PBQAUTUIScreenItem@_UI@@@?$TArray@PAUTUIScreenItem@_UI@@@@QAEXPBQAUTUIScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x107dfef0 ??$Add@PBQAUTUIScreen@_UI@@@?$TArray@PAUTUIScreen@_UI@@@@QAEXPBQAUTUIScreen@_UI@@0@Z
// FUNCTION: SHH 0x107dff30 ?SetAllocLength@?$TArray@PAUTUITextColor@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107e00e0 ?Allocate@?$TArray@PAUTUITextColor@_UI@@@@CAPAPAUTUITextColor@_UI@@H@Z
// FUNCTION: SHH 0x107e0130 ??$Add@PBQAUTUITextColor@_UI@@@?$TArray@PAUTUITextColor@_UI@@@@QAEXPBQAUTUITextColor@_UI@@0@Z
// FUNCTION: SHH 0x107e0170 ?SetAllocLength@?$TArray@PAUTUIFont@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x107e0320 ?Allocate@?$TArray@PAUTUIFont@_UI@@@@CAPAPAUTUIFont@_UI@@H@Z
// FUNCTION: SHH 0x107e0370 ??$Add@PBQAUTUIFont@_UI@@@?$TArray@PAUTUIFont@_UI@@@@QAEXPBQAUTUIFont@_UI@@0@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x107d5d50 ??_GTUICamera@_UI@@UAEPAXI@Z

// Template instances emitted by this object:
// FUNCTION: SHH 0x107da7e0 ??$XML_ElementInstanceList@UTUIScreenItem@_UI@@UTUIScreenItemSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIScreenItemSerializer@_UI@@AAU?$TArray@PAUTUIScreenItem@_UI@@@@H@Z
// FUNCTION: SHH 0x107da8d0 ??$XML_ElementInstanceList@UTUIScreenItem@_UI@@UTUIScreenItemSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIScreenItemSerializer@_UI@@AAU?$TArray@PAUTUIScreenItem@_UI@@@@H@Z
// FUNCTION: SHH 0x107dad20 ??$XML_ElementInstanceList@UTUIController@_UI@@UTUIControllerSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIControllerSerializer@_UI@@AAU?$TArray@PAUTUIController@_UI@@@@H@Z
// FUNCTION: SHH 0x107dae10 ??$XML_ElementInstanceList@UTUIController@_UI@@UTUIControllerSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIControllerSerializer@_UI@@AAU?$TArray@PAUTUIController@_UI@@@@H@Z
// FUNCTION: SHH 0x107db260 ??$XML_ElementInstanceList@UTUITextColor@_UI@@UTUITextColorSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUITextColorSerializer@_UI@@AAU?$TArray@PAUTUITextColor@_UI@@@@H@Z
// FUNCTION: SHH 0x107db350 ??$XML_ElementInstanceList@UTUITextColor@_UI@@UTUITextColorSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUITextColorSerializer@_UI@@AAU?$TArray@PAUTUITextColor@_UI@@@@H@Z
// FUNCTION: SHH 0x107db7a0 ??$XML_ElementInstanceList@UTUIFont@_UI@@UTUIFontSerializer@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIFontSerializer@_UI@@AAU?$TArray@PAUTUIFont@_UI@@@@H@Z
// FUNCTION: SHH 0x107db890 ??$XML_ElementInstanceList@UTUIFont@_UI@@UTUIFontSerializer@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTUIFontSerializer@_UI@@AAU?$TArray@PAUTUIFont@_UI@@@@H@Z
// FUNCTION: SHH 0x107d7420 ??$XML_ElementInstanceList@UTUIScreenItem@_UI@@UTUIScreenItemSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUIScreenItemSerializer@_UI@@AAU?$TArray@PAUTUIScreenItem@_UI@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementInstanceList<_UI::TUIScreenItem, _UI::TUIScreenItemSerializer>(_UI::TUIScreenItemSerializer const&, TArray<_UI::TUIScreenItem*>&, int);
// FUNCTION: SHH 0x107d7580 ??$XML_ElementInstanceList@UTUIController@_UI@@UTUIControllerSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUIControllerSerializer@_UI@@AAU?$TArray@PAUTUIController@_UI@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementInstanceList<_UI::TUIController, _UI::TUIControllerSerializer>(_UI::TUIControllerSerializer const&, TArray<_UI::TUIController*>&, int);
// FUNCTION: SHH 0x107d7a70 ??$XML_ElementInstanceList@UTUITextColor@_UI@@UTUITextColorSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUITextColorSerializer@_UI@@AAU?$TArray@PAUTUITextColor@_UI@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementInstanceList<_UI::TUITextColor, _UI::TUITextColorSerializer>(_UI::TUITextColorSerializer const&, TArray<_UI::TUITextColor*>&, int);
// FUNCTION: SHH 0x107d7bd0 ??$XML_ElementInstanceList@UTUIFont@_UI@@UTUIFontSerializer@2@@TXMLPropertyFormatter@@QAEXABUTUIFontSerializer@_UI@@AAU?$TArray@PAUTUIFont@_UI@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementInstanceList<_UI::TUIFont, _UI::TUIFontSerializer>(_UI::TUIFontSerializer const&, TArray<_UI::TUIFont*>&, int);
// FUNCTION: SHH 0x107da9f0 ??$XML_ElementInstanceList@UTUIScreenItem@_UI@@UTUIScreenItemSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIScreenItemSerializer@_UI@@AAU?$TArray@PAUTUIScreenItem@_UI@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<_UI::TUIScreenItem, _UI::TUIScreenItemSerializer>(TXMLPropertyFormatter&, _UI::TUIScreenItemSerializer const&, TArray<_UI::TUIScreenItem*>&, int);
// FUNCTION: SHH 0x107dabf0 ??$XML_ElementInstanceList@UTUIScreenItem@_UI@@UTUIScreenItemSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIScreenItemSerializer@_UI@@AAU?$TArray@PAUTUIScreenItem@_UI@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<_UI::TUIScreenItem, _UI::TUIScreenItemSerializer>(TXMLPropertyFormatter&, _UI::TUIScreenItemSerializer const&, TArray<_UI::TUIScreenItem*>&, int);
// FUNCTION: SHH 0x107daf30 ??$XML_ElementInstanceList@UTUIController@_UI@@UTUIControllerSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIControllerSerializer@_UI@@AAU?$TArray@PAUTUIController@_UI@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<_UI::TUIController, _UI::TUIControllerSerializer>(TXMLPropertyFormatter&, _UI::TUIControllerSerializer const&, TArray<_UI::TUIController*>&, int);
// FUNCTION: SHH 0x107db130 ??$XML_ElementInstanceList@UTUIController@_UI@@UTUIControllerSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIControllerSerializer@_UI@@AAU?$TArray@PAUTUIController@_UI@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<_UI::TUIController, _UI::TUIControllerSerializer>(TXMLPropertyFormatter&, _UI::TUIControllerSerializer const&, TArray<_UI::TUIController*>&, int);
// FUNCTION: SHH 0x107db470 ??$XML_ElementInstanceList@UTUITextColor@_UI@@UTUITextColorSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUITextColorSerializer@_UI@@AAU?$TArray@PAUTUITextColor@_UI@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<_UI::TUITextColor, _UI::TUITextColorSerializer>(TXMLPropertyFormatter&, _UI::TUITextColorSerializer const&, TArray<_UI::TUITextColor*>&, int);
// FUNCTION: SHH 0x107db670 ??$XML_ElementInstanceList@UTUITextColor@_UI@@UTUITextColorSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUITextColorSerializer@_UI@@AAU?$TArray@PAUTUITextColor@_UI@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<_UI::TUITextColor, _UI::TUITextColorSerializer>(TXMLPropertyFormatter&, _UI::TUITextColorSerializer const&, TArray<_UI::TUITextColor*>&, int);
// FUNCTION: SHH 0x107db9b0 ??$XML_ElementInstanceList@UTUIFont@_UI@@UTUIFontSerializer@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIFontSerializer@_UI@@AAU?$TArray@PAUTUIFont@_UI@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementInstanceList<_UI::TUIFont, _UI::TUIFontSerializer>(TXMLPropertyFormatter&, _UI::TUIFontSerializer const&, TArray<_UI::TUIFont*>&, int);
// FUNCTION: SHH 0x107dbbb0 ??$XML_ElementInstanceList@UTUIFont@_UI@@UTUIFontSerializer@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTUIFontSerializer@_UI@@AAU?$TArray@PAUTUIFont@_UI@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementInstanceList<_UI::TUIFont, _UI::TUIFontSerializer>(TXMLPropertyFormatter&, _UI::TUIFontSerializer const&, TArray<_UI::TUIFont*>&, int);
// FUNCTION: SHH 0x107dbce0 ??$Res_DeserializeBinary@UTUIScreen@_UI@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<_UI::TUIScreen>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107dc1f0 ??$Res_DeserializeText@UTUIScreen@_UI@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<_UI::TUIScreen>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107dc720 ??$Res_DeserializeBinary@UTUIScreenList@_UI@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<_UI::TUIScreenList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107dcc30 ??$Res_DeserializeText@UTUIScreenList@_UI@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<_UI::TUIScreenList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x107de020 ??$XML_DeserializeBinary@UTUIScreen@_UI@@@TXMLPropertyArchiveHandler@@QAE_NAAUTUIScreen@_UI@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<_UI::TUIScreen>(_UI::TUIScreen&, TArchive&);
// FUNCTION: SHH 0x107de270 ??$XML_DeserializeText@UTUIScreen@_UI@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTUIScreen@_UI@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<_UI::TUIScreen>(char const*, _UI::TUIScreen&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x107de3a0 ??$XML_SerializeBinary@UTUIScreen@_UI@@@TXMLPropertyArchiveHandler@@QAE_NAAUTUIScreen@_UI@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<_UI::TUIScreen>(_UI::TUIScreen&, TArchive&);
// FUNCTION: SHH 0x107de4a0 ??$XML_DeserializeBinary@UTUIScreenList@_UI@@@TXMLPropertyArchiveHandler@@QAE_NAAUTUIScreenList@_UI@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<_UI::TUIScreenList>(_UI::TUIScreenList&, TArchive&);
// FUNCTION: SHH 0x107de6f0 ??$XML_DeserializeText@UTUIScreenList@_UI@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTUIScreenList@_UI@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<_UI::TUIScreenList>(char const*, _UI::TUIScreenList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x107de820 ??$XML_SerializeBinary@UTUIScreenList@_UI@@@TXMLPropertyArchiveHandler@@QAE_NAAUTUIScreenList@_UI@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<_UI::TUIScreenList>(_UI::TUIScreenList&, TArchive&);
// FUNCTION: SHH 0x107df660 ??$Serialize@UTUIScreen@_UI@@@TXMLPropertyFormatter@@AAEXPBDAAUTUIScreen@_UI@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<_UI::TUIScreen>(char const*, _UI::TUIScreen&, TArchive&);
// FUNCTION: SHH 0x107df780 ??$XML_DeserializeText@UTUIScreen@_UI@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTUIScreen@_UI@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<_UI::TUIScreen>(char const*, _UI::TUIScreen&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x107df870 ??$Serialize@UTUIScreenList@_UI@@@TXMLPropertyFormatter@@AAEXPBDAAUTUIScreenList@_UI@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<_UI::TUIScreenList>(char const*, _UI::TUIScreenList&, TArchive&);
// FUNCTION: SHH 0x107df980 ??$XML_DeserializeText@UTUIScreenList@_UI@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTUIScreenList@_UI@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<_UI::TUIScreenList>(char const*, _UI::TUIScreenList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x107e0510 ??$Deserialize@UTUIScreen@_UI@@@TXMLPropertyFormatter@@AAEXPBDAAUTUIScreen@_UI@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<_UI::TUIScreen>(char const*, _UI::TUIScreen&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x107e0850 ??$Deserialize@UTUIScreenList@_UI@@@TXMLPropertyFormatter@@AAEXPBDAAUTUIScreenList@_UI@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<_UI::TUIScreenList>(char const*, _UI::TUIScreenList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x107d7d30 ??$XML_Deserialize@UTUIScreen@_UI@@@TXMLDataLoader@@SA_NPBDAAUTUIScreen@_UI@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x107d8af0 ??$XML_Deserialize@UTUIScreenList@_UI@@@TXMLDataLoader@@SA_NPBDAAUTUIScreenList@_UI@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x107dbe80 ??$XML_DeserializeDelegate@UTUIScreen@_UI@@@TXMLDataLoader@@SA_NPBDAAUTUIScreen@_UI@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x107dc3b0 ??$XML_SerializeBinaryOnlyIfNeeded@UTUIScreen@_UI@@@TXMLDataLoader@@SAXAAUTUIScreen@_UI@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x107dc8c0 ??$XML_DeserializeDelegate@UTUIScreenList@_UI@@@TXMLDataLoader@@SA_NPBDAAUTUIScreenList@_UI@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x107dcdf0 ??$XML_SerializeBinaryOnlyIfNeeded@UTUIScreenList@_UI@@@TXMLDataLoader@@SAXAAUTUIScreenList@_UI@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x107dd160 ??4TUIScreen@_UI@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x107dd200 ??4TUIScreenList@_UI@@QAEAAU01@ABU01@@Z
