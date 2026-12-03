#include "SHV_SHELL_SaveGame.h"
#include "../../SrcCore/GCore/UIControllers.h"

namespace
{
	const float POPUP_MESSAGE_DURATION = 3.5f;
}










































































































































































































_UI::TCheatCodeChecker::TCheatCodeChecker() // FUNCTION: SHH 0x10dc2ea0
{
	m_bFailed = false;
}















































void _UI::TCheatCodeChecker::Init(int inputStream, const TArray<int> cheatStack) // FUNCTION: SHH 0x10dc30b0
{
	m_inputStream = inputStream;
	m_dCheatStack = cheatStack;
	m_dOriginalCheatStack = m_dCheatStack;
}

void _UI::TCheatCodeChecker::Reset() // FUNCTION: SHH 0x10dc3120
{
	m_dCheatStack = m_dOriginalCheatStack;
	m_bFailed = false;
}

bool _UI::TCheatCodeChecker::IsEntered() // FUNCTION: SHH 0x10dc3150
{
	return m_dCheatStack.IsEmpty();
}

bool _UI::TCheatCodeChecker::IsFailed() // FUNCTION: SHH 0x10dc3170
{
	return m_bFailed;
}







_UI::TUISaveGameScript::TUISaveGameScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dc3190
	: TUISilentHillScript(pMasterScript), m_bDeviceWasRemoved(false), m_bDeviceWasSelected(false), m_bSelectedNewGame(false)
{
}

_UI::TUISaveGameScript::~TUISaveGameScript() // FUNCTION: SHH 0x10dc31d0
{
}


void _UI::TUISaveGameScript::Init() // FUNCTION: SHH 0x10dc3200
{
	ClearSaveGameState();
}


bool _UI::TUISaveGameScript::Call(TIDString message) // FUNCTION: SHH 0x10dc3220
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUISaveGameScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc3290
{
	DecrementPopupTimer(elapsed);
}









void _UI::TUISaveGameScript::ResetPopupTimer() // FUNCTION: SHH 0x10dc32b0
{
	m_popupMessageTimer = POPUP_MESSAGE_DURATION;
}
void _UI::TUISaveGameScript::DecrementPopupTimer(float elapsed) // FUNCTION: SHH 0x10dc32d0
{
	if (m_popupMessageTimer - elapsed > 0.0)
	{
		m_popupMessageTimer -= elapsed;
	}
}

void _UI::TUISaveGameScript::ClearSaveGameState() // FUNCTION: SHH 0x10dc3320
{
	m_eSaveGameState = SaveGameState_None;
	m_bDeviceWasRemoved = false;
	m_bDeviceWasSelected = false;

	TUIControllerInputListener::SetTimeUntilNextScane(0.5f);
}







void _UI::TUISaveGameScript::OnUserSignedIn() // FUNCTION: SHH 0x10dc3380
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		StartLoadGame();
	}
}

void _UI::TUISaveGameScript::OnDeviceSelected() // FUNCTION: SHH 0x10dc33b0
{
	if (m_eSaveGameState == SaveGameState_Loading)
	{
		ClearSaveGameState();
		m_bDeviceWasSelected = true;
		StartLoadGame();
	}
}




































































































void _UI::TUISaveGameScript::OnTryToLoadAgain() // FUNCTION: SHH 0x10dc47b0
{
	ClearSaveGameState();
	StartLoadGame();
}






































































































































































































































































































































































































































































































































































































































































































_UI::TUIStartScreenScript::TUIStartScreenScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dcac10
	: TUISilentHillScript(pMasterScript), m_bDisabled(false), m_bAttractActive(false)
{
}

_UI::TUIStartScreenScript::~TUIStartScreenScript() // FUNCTION: SHH 0x10dcac90
{
}

#include "StdDynArray.hpp"

namespace _UI { struct TUINonLocalizedTextScreenItem; }

// FUNCTION: SHH 0x10dce250 ??1?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10dce340 ?OnHeapSwitch@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce380 ?OnHeapReset@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10dce440 ?Add@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEHABQAUTUINonLocalizedTextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10dce5e0 ?At@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEAAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dce6d0 ?Expand@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10dce770 ?MoveToNewBuffer@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10dce820 ?SetAllocLength@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10dce9d0 ?Allocate@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@CAPAPAUTUINonLocalizedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10dcea20 ?Erase@?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@QAEXPAPAUTUINonLocalizedTextScreenItem@_UI@@0@Z

template TArray<_UI::TUINonLocalizedTextScreenItem*>::~TArray();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUINonLocalizedTextScreenItem*>::Add(_UI::TUINonLocalizedTextScreenItem* const&);
template _UI::TUINonLocalizedTextScreenItem*& TArray<_UI::TUINonLocalizedTextScreenItem*>::At(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::SetAllocLength(int);
template _UI::TUINonLocalizedTextScreenItem** TArray<_UI::TUINonLocalizedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUINonLocalizedTextScreenItem*>::Erase(_UI::TUINonLocalizedTextScreenItem**, _UI::TUINonLocalizedTextScreenItem**);
// FUNCTION: SHH 0x10dce5a0 ??_G?$TArray@PAUTUINonLocalizedTextScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dce030 ??_GTUISaveGameScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce1b0 ??_GTUIStartScreenScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dce1f0 ??1TCheatCodeChecker@_UI@@QAE@XZ
