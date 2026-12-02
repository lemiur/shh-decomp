#include "SHV_SHELL_OnScreenText.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_GameScript.h"
#include "StdDynArray.hpp"












































































































































































































































































































































































































































































































































































































































































_UI::TUISilentHillScriptInterface* _UI::TResponseData::GetScriptInterface() // FUNCTION: SHH 0x10da08a0
{
	return m_pScriptInterface;
}

_UI::TUITextScreenItem* _UI::TResponseData::GetResponseText() // FUNCTION: SHH 0x10da08b0
{
	if (!m_pContainer)
		return 0;

	TArray<TUIScreenItem*> dChildren;
	m_pContainer->GetChildren(dChildren, false);

	if (dChildren.Length() < 2)
		return 0;

	return rtti_cast<TUITextScreenItem>(dChildren[1]);
}



namespace _UI { struct TSubtitleData; }
namespace _UI { struct TTextMessageData; }

// FUNCTION: SHH 0x10da8f90 ??0?$TArray@PAUTSubtitleData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9010 ??1?$TArray@PAUTSubtitleData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da9100 ?OnHeapSwitch@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9140 ?OnHeapReset@?$TArray@PAUTSubtitleData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9200 ?Add@?$TArray@PAUTSubtitleData@_UI@@@@QAEHABQAUTSubtitleData@_UI@@@Z
// FUNCTION: SHH 0x10da9360 ?Remove@?$TArray@PAUTSubtitleData@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10da93d0 ??0?$TArray@PAUTTextMessageData@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10da9450 ??1?$TArray@PAUTTextMessageData@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10da9540 ?OnHeapSwitch@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9580 ?OnHeapReset@?$TArray@PAUTTextMessageData@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10da9640 ?Add@?$TArray@PAUTTextMessageData@_UI@@@@QAEHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10da97a0 ?InsertAtIndex@?$TArray@PAUTTextMessageData@_UI@@@@QAEXHABQAUTTextMessageData@_UI@@@Z
// FUNCTION: SHH 0x10da98a0 ?Remove@?$TArray@PAUTTextMessageData@_UI@@@@QAE_NH@Z
// FUNCTION: SHH 0x10daa0a0 ?Clear@?$TArray@PAUTSubtitleData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa120 ?At@?$TArray@PAUTSubtitleData@_UI@@@@QAEAAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10daa210 ?Erase@?$TArray@PAUTSubtitleData@_UI@@@@QAEXPAPAUTSubtitleData@_UI@@0@Z
// FUNCTION: SHH 0x10daa2f0 ?Expand@?$TArray@PAUTSubtitleData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daa390 ?MoveToNewBuffer@?$TArray@PAUTSubtitleData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daa440 ?Clear@?$TArray@PAUTTextMessageData@_UI@@@@QAEXXZ
// FUNCTION: SHH 0x10daa4c0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QAEAAPAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa5b0 ?At@?$TArray@PAUTTextMessageData@_UI@@@@QBEABQAUTTextMessageData@_UI@@H@Z
// FUNCTION: SHH 0x10daa960 ?Erase@?$TArray@PAUTTextMessageData@_UI@@@@QAEXPAPAUTTextMessageData@_UI@@0@Z
// FUNCTION: SHH 0x10daaa40 ?Expand@?$TArray@PAUTTextMessageData@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10daaae0 ?MoveToNewBuffer@?$TArray@PAUTTextMessageData@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10daafe0 ?SetAllocLength@?$TArray@PAUTSubtitleData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab190 ?Allocate@?$TArray@PAUTSubtitleData@_UI@@@@CAPAPAUTSubtitleData@_UI@@H@Z
// FUNCTION: SHH 0x10dab1e0 ?SetAllocLength@?$TArray@PAUTTextMessageData@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dab390 ?Allocate@?$TArray@PAUTTextMessageData@_UI@@@@CAPAPAUTTextMessageData@_UI@@H@Z

template TArray<_UI::TSubtitleData*>::TArray();
template TArray<_UI::TSubtitleData*>::~TArray();
template void TArray<_UI::TSubtitleData*>::OnHeapSwitch();
template void TArray<_UI::TSubtitleData*>::OnHeapReset();
template int TArray<_UI::TSubtitleData*>::Add(_UI::TSubtitleData* const&);
template bool TArray<_UI::TSubtitleData*>::Remove(int);
template TArray<_UI::TTextMessageData*>::TArray();
template TArray<_UI::TTextMessageData*>::~TArray();
template void TArray<_UI::TTextMessageData*>::OnHeapSwitch();
template void TArray<_UI::TTextMessageData*>::OnHeapReset();
template int TArray<_UI::TTextMessageData*>::Add(_UI::TTextMessageData* const&);
template void TArray<_UI::TTextMessageData*>::InsertAtIndex(int, _UI::TTextMessageData* const&);
template bool TArray<_UI::TTextMessageData*>::Remove(int);
template void TArray<_UI::TSubtitleData*>::Clear();
template _UI::TSubtitleData*& TArray<_UI::TSubtitleData*>::At(int);
template void TArray<_UI::TSubtitleData*>::Erase(_UI::TSubtitleData**, _UI::TSubtitleData**);
template void TArray<_UI::TSubtitleData*>::Expand(int);
template void TArray<_UI::TSubtitleData*>::MoveToNewBuffer();
template void TArray<_UI::TTextMessageData*>::Clear();
template _UI::TTextMessageData*& TArray<_UI::TTextMessageData*>::At(int);
template _UI::TTextMessageData* const& TArray<_UI::TTextMessageData*>::At(int)const ;
template void TArray<_UI::TTextMessageData*>::Erase(_UI::TTextMessageData**, _UI::TTextMessageData**);
template void TArray<_UI::TTextMessageData*>::Expand(int);
template void TArray<_UI::TTextMessageData*>::MoveToNewBuffer();
template void TArray<_UI::TSubtitleData*>::SetAllocLength(int);
template _UI::TSubtitleData** TArray<_UI::TSubtitleData*>::Allocate(int);
template void TArray<_UI::TTextMessageData*>::SetAllocLength(int);
template _UI::TTextMessageData** TArray<_UI::TTextMessageData*>::Allocate(int);
// FUNCTION: SHH 0x10da9fe0 ??_E?$TArray@PAUTSubtitleData@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10daa020 ??_E?$TArray@PAUTTextMessageData@_UI@@@@UAEPAXI@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x10da9910 ??0?$TArray@UTResponseData@_UI@@@@QAE@XZ
template TArray<_UI::TResponseData>::TArray();
// FUNCTION: SHH 0x10da9990 ??1?$TArray@UTResponseData@_UI@@@@UAE@XZ
template TArray<_UI::TResponseData>::~TArray();
// FUNCTION: SHH 0x10da9aa0 ?OnHeapSwitch@?$TArray@UTResponseData@_UI@@@@UAEXXZ
template void TArray<_UI::TResponseData>::OnHeapSwitch();
// FUNCTION: SHH 0x10da9ae0 ?OnHeapReset@?$TArray@UTResponseData@_UI@@@@UAEXXZ
template void TArray<_UI::TResponseData>::OnHeapReset();
// FUNCTION: SHH 0x10da9bc0 ?Add@?$TArray@UTResponseData@_UI@@@@QAEHABUTResponseData@_UI@@@Z
template int TArray<_UI::TResponseData>::Add(_UI::TResponseData const&);
// FUNCTION: SHH 0x10da9d10 ??$ClearAndDelete@U?$TArray@PAUTSubtitleData@_UI@@@@@@YAXAAU?$TArray@PAUTSubtitleData@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TSubtitleData*> >(TArray<_UI::TSubtitleData*>&);
// FUNCTION: SHH 0x10da9e50 ??$ClearAndDelete@U?$TArray@PAUTTextMessageData@_UI@@@@@@YAXAAU?$TArray@PAUTTextMessageData@_UI@@@@@Z
template void ClearAndDelete<TArray<_UI::TTextMessageData*> >(TArray<_UI::TTextMessageData*>&);
// FUNCTION: SHH 0x10da9f70 ??$rtti_cast@UTUIControllerScreenItemModifier@_UI@@@@YAPAUTUIControllerScreenItemModifier@_UI@@PAUTRTTI@@@Z
template _UI::TUIControllerScreenItemModifier* rtti_cast<_UI::TUIControllerScreenItemModifier>(TRTTI*);
// FUNCTION: SHH 0x10daab90 ?At@?$TArray@UTResponseData@_UI@@@@QAEAAUTResponseData@_UI@@H@Z
template _UI::TResponseData& TArray<_UI::TResponseData>::At(int);
// FUNCTION: SHH 0x10daac80 ?Expand@?$TArray@UTResponseData@_UI@@@@AAEXH@Z
template void TArray<_UI::TResponseData>::Expand(int);
// FUNCTION: SHH 0x10daad20 ?MoveToNewBuffer@?$TArray@UTResponseData@_UI@@@@AAEXXZ
template void TArray<_UI::TResponseData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10daaef0 ?At@?$TArray@UTUIHelpButtonData@@@@QAEAAUTUIHelpButtonData@@H@Z
template TUIHelpButtonData& TArray<TUIHelpButtonData>::At(int);
// FUNCTION: SHH 0x10dab3e0 ?SetAllocLength@?$TArray@UTResponseData@_UI@@@@QAEXH@Z
template void TArray<_UI::TResponseData>::SetAllocLength(int);
// FUNCTION: SHH 0x10dab610 ?Allocate@?$TArray@UTResponseData@_UI@@@@CAPAUTResponseData@_UI@@H@Z
template _UI::TResponseData* TArray<_UI::TResponseData>::Allocate(int);
// FUNCTION: SHH 0x10dab660 ?Erase@?$TArray@UTResponseData@_UI@@@@QAEXPAUTResponseData@_UI@@0@Z
template void TArray<_UI::TResponseData>::Erase(_UI::TResponseData*, _UI::TResponseData*);
// FUNCTION: SHH 0x10daa060 ??_G?$TArray@UTResponseData@_UI@@@@UAEPAXI@Z
