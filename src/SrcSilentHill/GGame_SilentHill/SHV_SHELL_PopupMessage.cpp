#include "SHV_SHELL_PopupMessage.h"
#include "StdDynArray.hpp"

struct TPopupMessageData;

// FUNCTION: SHH 0x10db87f0 ??0?$TArray@PAUTPopupMessageData@@@@QAE@XZ
// FUNCTION: SHH 0x10db8870 ??1?$TArray@PAUTPopupMessageData@@@@UAE@XZ
// FUNCTION: SHH 0x10db8960 ?OnHeapSwitch@?$TArray@PAUTPopupMessageData@@@@UAEXXZ
// FUNCTION: SHH 0x10db89a0 ?OnHeapReset@?$TArray@PAUTPopupMessageData@@@@UAEXXZ
// FUNCTION: SHH 0x10db8a60 ?Add@?$TArray@PAUTPopupMessageData@@@@QAEHABQAUTPopupMessageData@@@Z
// FUNCTION: SHH 0x10db8bc0 ?InsertAtIndex@?$TArray@PAUTPopupMessageData@@@@QAEXHABQAUTPopupMessageData@@@Z
// FUNCTION: SHH 0x10db8cc0 ?Remove@?$TArray@PAUTPopupMessageData@@@@QAE_NH@Z
// FUNCTION: SHH 0x10db8e10 ??_G?$TArray@PAUTPopupMessageData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10db8e50 ?Clear@?$TArray@PAUTPopupMessageData@@@@QAEXXZ
// FUNCTION: SHH 0x10db8ed0 ?At@?$TArray@PAUTPopupMessageData@@@@QAEAAPAUTPopupMessageData@@H@Z
// FUNCTION: SHH 0x10db8fc0 ?At@?$TArray@PAUTPopupMessageData@@@@QBEABQAUTPopupMessageData@@H@Z
// FUNCTION: SHH 0x10db9370 ?Erase@?$TArray@PAUTPopupMessageData@@@@QAEXPAPAUTPopupMessageData@@0@Z
// FUNCTION: SHH 0x10db9450 ?Expand@?$TArray@PAUTPopupMessageData@@@@AAEXH@Z
// FUNCTION: SHH 0x10db94f0 ?MoveToNewBuffer@?$TArray@PAUTPopupMessageData@@@@AAEXXZ
// FUNCTION: SHH 0x10db95a0 ?SetAllocLength@?$TArray@PAUTPopupMessageData@@@@QAEXH@Z
// FUNCTION: SHH 0x10db9750 ?Allocate@?$TArray@PAUTPopupMessageData@@@@CAPAPAUTPopupMessageData@@H@Z

template TArray<TPopupMessageData*>::TArray();
template TArray<TPopupMessageData*>::~TArray();
template void TArray<TPopupMessageData*>::OnHeapSwitch();
template void TArray<TPopupMessageData*>::OnHeapReset();
template int TArray<TPopupMessageData*>::Add(TPopupMessageData* const&);
template void TArray<TPopupMessageData*>::InsertAtIndex(int, TPopupMessageData* const&);
template bool TArray<TPopupMessageData*>::Remove(int);
template void TArray<TPopupMessageData*>::Clear();
template TPopupMessageData*& TArray<TPopupMessageData*>::At(int);
template TPopupMessageData* const& TArray<TPopupMessageData*>::At(int)const ;
template void TArray<TPopupMessageData*>::Erase(TPopupMessageData**, TPopupMessageData**);
template void TArray<TPopupMessageData*>::Expand(int);
template void TArray<TPopupMessageData*>::MoveToNewBuffer();
template void TArray<TPopupMessageData*>::SetAllocLength(int);
template TPopupMessageData** TArray<TPopupMessageData*>::Allocate(int);

_UI::TUIPopupMessageScript::TUIPopupMessageScript(_UI::TUIScriptInterface* pScriptInterface) // FUNCTION: SHH 0x10db5880
	: TUIScript(pScriptInterface), m_pCurrentMessageData(0), m_cooldownBetweenMessages(0.0f)
{
}

_UI::TUIPopupMessageScript::~TUIPopupMessageScript() // FUNCTION: SHH 0x10db5900
{
}

_UI::TUIControllerPopupMessageTrigger::TUIControllerPopupMessageTrigger(_UI::TUIController* pParent, _UI::TUIScreen* pScreen) // STUB: SHH 0x10db7820
	: TUIController(pParent, pScreen)
{
}

_UI::TUIControllerPopupMessageTrigger::~TUIControllerPopupMessageTrigger() // FUNCTION: SHH 0x10db78d0
{
}

void _UI::TUIControllerPopupMessageTrigger::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10db7950
{
}

void _UI::TUIControllerPopupMessageTrigger::Trigger(_UI::TUIElement* pCaller) // STUB: SHH 0x10db7a00
{
}

const char* _UI::TUIControllerPopupMessageTrigger::XML_GetInstName() const // FUNCTION: SHH 0x10db8690
{
	return "PopupMessageTrigger";
}

// FUNCTION: SHH 0x10db87b0 ??_ETUIControllerPopupMessageTrigger@_UI@@UAEPAXI@Z


bool _UI::TUIPopupMessageScript::IsActive() const // FUNCTION: SHH 0x10db5960
{
	if (GetCurrentPopupMessage())
		return true;
	return m_dPopupMessageDataList.Length() > 0;
}

void _UI::TUIPopupMessageScript::ClearOutAllPopups() // FUNCTION: SHH 0x10db6830
{
	ClearAndDelete(m_dPopupMessageDataList);
	EndCurrentPopupMessage(true);
}

void _UI::TUIPopupMessageScript::OnMapUnload() // FUNCTION: SHH 0x10db6860
{
	ClearOutAllPopups();
}
