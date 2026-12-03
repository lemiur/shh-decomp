#include "StdDynArray.hpp"

namespace _UI { struct TUIControllerComponent; }
namespace _UI { struct TUITextLine; }
namespace _UI { struct TUILightScreenItem; }
#include "UIScreenItems.h"
#include "UIControllers.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include "TOptionsList.h"
#include "../../Slayer/Engine/eGraphics/material/RndMaterial.h"





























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





























































void _UI::TUIScreenItem::SetVisible(bool bVisible) // FUNCTION: SHH 0x107fb660
{
	m_bVisible = bVisible;
}

void _UI::TUIScreenItem::SetBaseAlpha(float alpha) // STUB: SHH 0x107fb680 // The min and max helpers allocate different temporary slots.
{
	m_alpha = MMin(MMax(alpha, 0.0f), 1.0f);
}

bool _UI::TUIScreenItem::IsVisible() const // FUNCTION: SHH 0x107fb700
{
	if (m_pParent && !m_pParent->IsVisible())
		return false;

	return m_bVisible;
}









































































































_UI::TUITextScreenItem::TUITextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fb8f0
	: TUIScreenItem(pParent, pScreen), m_eHorizontalJustification(Justify_Left), m_eVerticalJustification(Justify_Left), m_pText(0), m_heightScale(1.0f), m_widthScale(1.0f), m_bRenderPost3D(false)
{
}







void _UI::TUITextScreenItem::ClearText() // FUNCTION: SHH 0x107fba90
{
	m_pText = 0;
}




































TIDString _UI::TUITextScreenItem::GetFontName() const // FUNCTION: SHH 0x107fbd80
{
	return m_fontName;
}



















































































































































_UI::TUINonLocalizedTextScreenItem::TUINonLocalizedTextScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fcd70
	: TUITextScreenItem(pParent, pScreen)
{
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



























































































































































































































































































































_UI::TUIStreamingScreenItem::TUIStreamingScreenItem(_UI::TUIScreenItem* pParent, _UI::TUIScreen* pScreen) // FUNCTION: SHH 0x107fe230
	: TUIScreenItem(pParent, pScreen), m_pStreamGroup(0)
{
}

_UI::TUIStreamingScreenItem::~TUIStreamingScreenItem() // FUNCTION: SHH 0x107fe2a0
{
	m_pStreamGroup = 0;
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

















































void _UI::TUITextureScreenItem::GetOptions(TOptionsList& aOptionsList) // FUNCTION: SHH 0x107fe8b0
{
	TUIStreamingScreenItem::GetOptions(aOptionsList);
	aOptionsList.Opt_AddString("FileName", m_textureFileName, 0);
	aOptionsList.Opt_AddBool("HideIfUsingMouse", m_bHideIfUsingMouse, 0);
	aOptionsList.Opt_AddBool("HideIfNotUsingMouse", m_bHideIfNotUsingMouse, 0);
}




















void _UI::TUITextureScreenItem::Init() // FUNCTION: SHH 0x107feae0
{
	TUIStreamingScreenItem::Init();
	SetTexture(m_textureFileName);
}





































































unsigned int _UI::TUITextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fefd0
{
	return RND_FINALBLEND_ALPHA;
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

























































unsigned int _UI::TUIHeavyTextureScreenItem::GetFinalBlendType() const // FUNCTION: SHH 0x107fff00
{
	return m_finalBlendType;
}

unsigned int _UI::TUIHeavyTextureScreenItem::GetRenderFlags() const // FUNCTION: SHH 0x107fff20
{
	unsigned int flags = TUITextureScreenItem::GetRenderFlags();
	return flags;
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
















































































































































































































































































































void _UI::TUIMeshScreenItem::Release() // FUNCTION: SHH 0x108014c0
{
	ReleaseMeshAndWeapon();
}




































































































































void _UI::TUIMeshScreenItem::OnStreamGroupUnloaded() // FUNCTION: SHH 0x10801e30
{
	ReleaseMeshAndWeapon();
}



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
