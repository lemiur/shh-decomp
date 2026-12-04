#include "StdDynArray.hpp"
#include "SHV_MapSystem.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
struct TRTTI;
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_Map.h"


































_UI::TUIMapScript::TUIMapScript(TUISilentHillScriptInterface* pMasterScript) // STUB: SHH 0x10d99530 // The PC flag group is 0x10 bytes later than the current class layout.
	: TUISilentHillScript(pMasterScript), m_pCurrentMapScreenItem(0), m_bZoomedIn(false), m_bActive(false), m_bRenderedLastFrame(false)
{
}

_UI::TUIMapScript::~TUIMapScript() // FUNCTION: SHH 0x10d995c0
{
}


void _UI::TUIMapScript::Init() // FUNCTION: SHH 0x10d99640
{
}


void _UI::TUIMapScript::OnMapUnload() // STUB: SHH 0x10d99650 // The PC flag group is 0x10 bytes later than the current class layout.
{
	if (IsActive())
		Deactivate();
}



bool _UI::TUIMapScript::Call(TIDString) // FUNCTION: SHH 0x10d99680
{
	Activate();
	return true;
}
















































































































































































































bool _UI::TUIMapScript::IsMapHorizontal() const // FUNCTION: SHH 0x10d9a640
{
	if (!m_pCurrentMapScreenItem)
		return false;

	if (m_pCurrentMapScreenItem->GetZRotation() == 0.0)
		return true;
	return false;
}

void _UI::TUIMapScript::ClearNotationList() // FUNCTION: SHH 0x10d9a690
{
	m_dNotationList.Clear();
}

void _UI::TUIMapScript::ClearMapList() // FUNCTION: SHH 0x10d9a6b0
{
	m_dMapList.Clear();
}









































































































































































































































































































































































































float _UI::TUIMapScript::GetTimeCountdown() const // FUNCTION: SHH 0x10d9c7e0
{
	return 0.25f;
}








// FUNCTION: SHH 0x10d9d6c0 ??0?$TArray@PAUIMapNotation@@@@QAE@XZ
// FUNCTION: SHH 0x10d9d740 ??1?$TArray@PAUIMapNotation@@@@UAE@XZ
// FUNCTION: SHH 0x10d9d830 ?Clear@?$TArray@PAUIMapNotation@@@@QAEXXZ
// FUNCTION: SHH 0x10d9d8b0 ?OnHeapSwitch@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d8f0 ?OnHeapReset@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d9b0 ?Add@?$TArray@PAUIMapNotation@@@@QAEHABQAUIMapNotation@@@Z
// FUNCTION: SHH 0x10d9dbf0 ??_E?$TArray@PAUIMapNotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d9dc30 ?At@?$TArray@PAUIMapNotation@@@@QAEAAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9dd20 ?Expand@?$TArray@PAUIMapNotation@@@@AAEXH@Z
// FUNCTION: SHH 0x10d9ddc0 ?MoveToNewBuffer@?$TArray@PAUIMapNotation@@@@AAEXXZ
// FUNCTION: SHH 0x10d9dee0 ?SetAllocLength@?$TArray@PAUIMapNotation@@@@QAEXH@Z
// FUNCTION: SHH 0x10d9e090 ?Allocate@?$TArray@PAUIMapNotation@@@@CAPAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9e0e0 ?Erase@?$TArray@PAUIMapNotation@@@@QAEXPAPAUIMapNotation@@0@Z

template TArray<IMapNotation*>::TArray();
template TArray<IMapNotation*>::~TArray();
template void TArray<IMapNotation*>::Clear();
template void TArray<IMapNotation*>::OnHeapSwitch();
template void TArray<IMapNotation*>::OnHeapReset();
template int TArray<IMapNotation*>::Add(IMapNotation* const&);
template IMapNotation*& TArray<IMapNotation*>::At(int);
template void TArray<IMapNotation*>::Expand(int);
template void TArray<IMapNotation*>::MoveToNewBuffer();
template void TArray<IMapNotation*>::SetAllocLength(int);
template IMapNotation** TArray<IMapNotation*>::Allocate(int);
template void TArray<IMapNotation*>::Erase(IMapNotation**, IMapNotation**);

// FUNCTION: SHH 0x10d9d630 ?Clear@?$TArray@UTSilentHillMap@@@@QAEXXZ
template void TArray<TSilentHillMap>::Clear();
// FUNCTION: SHH 0x10d9db10 ??$rtti_cast@UTUICursorHoverController@_UI@@@@YAPAUTUICursorHoverController@_UI@@PAUTRTTI@@@Z
template _UI::TUICursorHoverController* rtti_cast<_UI::TUICursorHoverController>(TRTTI*);
// FUNCTION: SHH 0x10d9db80 ??$rtti_cast@UICurrentMap@@@@YAPAUICurrentMap@@PAUTRTTI@@@Z
template ICurrentMap* rtti_cast<ICurrentMap>(TRTTI*);
// FUNCTION: SHH 0x10d9de70 ??$rtti_cast@UIMapNotation@@@@YAPAUIMapNotation@@PAUTRTTI@@@Z
template IMapNotation* rtti_cast<IMapNotation>(TRTTI*);

// FUNCTION: SHH 0x10d9d5f0 ??_GTUIMapScript@_UI@@UAEPAXI@Z
