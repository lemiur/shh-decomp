#include "SHV_SHELL_OnScreenText.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
#include "SHV_SHELL_GameScript.h"
#include "StdDynArray.hpp"
#include "SHV_DialogueTreeSystem.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "StdAssert.h"
#include "GO.h"



































_UI::TUISubtitleScript::TUISubtitleScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d9e1c0
	: TUISilentHillScript(pMasterScript), m_pCurrentSubtitle(0), m_cooldownBetweenSubtitles(0.0f), m_bSubtitleScreenItemActive(false)
{
}

_UI::TUISubtitleScript::~TUISubtitleScript() // FUNCTION: SHH 0x10d9e240
{
	delete m_pCurrentSubtitle;
	ClearAndDelete(m_dSubtitleDataList);
}

void _UI::TUISubtitleScript::ForceTick(float elapsed) // FUNCTION: SHH 0x10d9e330
{
	Tick(elapsed);
}






































































_UI::TSubtitleData* _UI::TUISubtitleScript::GetCurrentSubtitle() const // FUNCTION: SHH 0x10d9e5b0
{
	return m_pCurrentSubtitle;
}

bool _UI::TUISubtitleScript::IsSubtitleActive() const // FUNCTION: SHH 0x10d9e5d0
{
	return m_pCurrentSubtitle != 0;
}

void _UI::TUISubtitleScript::CleanupLevelData() // FUNCTION: SHH 0x10d9e5f0
{
	ClearAndDelete(m_dSubtitleDataList);
	if (m_pCurrentSubtitle)
		EndSubtitle();
}

void _UI::TUISubtitleScript::QueueSubtitle(localization::TText speakerTag, localization::TText dialogueTag, int mSoundHandle, float overrideTime) // FUNCTION: SHH 0x10d9e620
{
	if (!IStandard->base.pIF->pDynamicParams->subTitles)
		return;

	TSubtitleData* pSubtitleData = new TSubtitleData;

	pSubtitleData->speakerTag = speakerTag;
	pSubtitleData->dialogueTag = dialogueTag;
	pSubtitleData->timeToDisplay = overrideTime;
	pSubtitleData->soundHandle = mSoundHandle;
	if (pSubtitleData->timeToDisplay < 0.5f)
		pSubtitleData->timeToDisplay = 2.0f;

	m_dSubtitleDataList.Add(pSubtitleData);
}











































void _UI::TUISubtitleScript::ActivateSubtitleScreenItem() // FUNCTION: SHH 0x10d9ea00
{
	if (m_bSubtitleScreenItemActive)
		return;

	m_bSubtitleScreenItemActive = true;
	TUIController* pController = GetSubtitleTurnOnController();
	if (pController)
		pController->Trigger(0);
}



void _UI::TUISubtitleScript::DeactivateSubtitleScreenItem() // FUNCTION: SHH 0x10d9ea50
{
	if (!m_bSubtitleScreenItemActive)
		return;

	m_bSubtitleScreenItemActive = false;
	TUIController* pController = GetSubtitleTurnOffController();
	if (pController)
		pController->Trigger(0);
}







































_UI::TUITextMessageScript::TUITextMessageScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d9ef40
	: TUISilentHillScript(pMasterScript), m_pCurrentTextMessage(0), m_cooldownBetweenTextMessages(0.0f), m_bTextMessageScreenItemActive(false)
{
}

_UI::TUITextMessageScript::~TUITextMessageScript() // FUNCTION: SHH 0x10d9efc0
{
	delete m_pCurrentTextMessage;
	ClearAndDelete(m_dTextMessageDataList);
}
























































_UI::TTextMessageData* _UI::TUITextMessageScript::GetCurrentTextMessage() const // FUNCTION: SHH 0x10d9f220
{
	return m_pCurrentTextMessage;
}

bool _UI::TUITextMessageScript::IsTextMessgeActive() const // FUNCTION: SHH 0x10d9f240
{
	if (GetCurrentTextMessage())
		return true;

	if (m_dTextMessageDataList.Length())
		return true;

	return false;
}





































void _UI::TUITextMessageScript::QueueTextMessage(TIDString textTag, TIDString colorName, float timeToDisplay, TextMessageLocation eLocation, UIJustification eJustification, bool bForceToTop) // STUB: SHH 0x10d9f580 // The blank-tag warning creates a different temporary and unwind frame.
{
	if (textTag.IsEmpty())
	{
		Warning(WARNING_LevelDesign, TString("Text Message with blank textTag is being Queued."));
		return;
	}

	TTextMessageData* pTextMessage = new TTextMessageData;
	pTextMessage->textTag = textTag;
	pTextMessage->colorName = colorName;
	pTextMessage->eLocation = eLocation;
	pTextMessage->eJustification = eJustification;
	pTextMessage->timeToDisplay = timeToDisplay;

	if (bForceToTop == true)
	{
		if (m_pCurrentTextMessage)
		{
			TTextMessageData* pOldTextMessage = new TTextMessageData;
			pOldTextMessage->textTag = m_pCurrentTextMessage->textTag;
			pOldTextMessage->colorName = m_pCurrentTextMessage->colorName;
			pOldTextMessage->eLocation = m_pCurrentTextMessage->eLocation;
			pOldTextMessage->eJustification = m_pCurrentTextMessage->eJustification;
			pOldTextMessage->timeToDisplay = m_pCurrentTextMessage->timeToDisplay;
			m_dTextMessageDataList.InsertAtIndex(0, pOldTextMessage);
			EndTextMessage();
		}
		m_dTextMessageDataList.InsertAtIndex(0, pTextMessage);
	}
	else
	{
		m_dTextMessageDataList.Add(pTextMessage);
	}
}































































void _UI::TUITextMessageScript::ActivateTextMessageScreenItem() // FUNCTION: SHH 0x10d9fbe0
{
	if (m_bTextMessageScreenItemActive)
		return;

	m_bTextMessageScreenItemActive = true;
	TUIController* pController = GetTextMessageActivateController();
	if (pController)
		pController->Trigger(0);
}



void _UI::TUITextMessageScript::DeactivateTextMessageScreenItem() // FUNCTION: SHH 0x10d9fc30
{
	if (!m_bTextMessageScreenItemActive)
		return;

	m_bTextMessageScreenItemActive = false;
	TUIController* pController = GetTextMessageDeactivateController();
	if (pController)
		pController->Trigger(0);
}











































_UI::TUIStrugglePromptScript::TUIStrugglePromptScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da0010
	: TUISilentHillScript(pMasterScript), m_bActive(false)
{
}

_UI::TUIStrugglePromptScript::~TUIStrugglePromptScript() // FUNCTION: SHH 0x10da0040
{
}



















void _UI::TUIStrugglePromptScript::DeactivateStrugglePrompt() // FUNCTION: SHH 0x10da00e0
{
	if (!IsStrugglePromptActive())
		return;

	TUIController* pController = GetStrugglePromptDeactivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = false;
}



































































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


_UI::TUIDialogueTreeScript::TUIDialogueTreeScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da0960
	: TUISilentHillScript(pMasterScript), m_bActive(false), m_bResponseListActive(false), m_lastSelectedResponse(-1)
{
}

_UI::TUIDialogueTreeScript::~TUIDialogueTreeScript() // FUNCTION: SHH 0x10da09e0
{
}





















void _UI::TUIDialogueTreeScript::Activate() // FUNCTION: SHH 0x10da1130
{
	m_bActive = true;
}

void _UI::TUIDialogueTreeScript::Deactivate() // FUNCTION: SHH 0x10da1150
{
	m_bActive = false;
}























































































_UI::TUIAmmoCountScript::TUIAmmoCountScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da1590
	: TUISilentHillScript(pMasterScript),
	  m_pCurrentAmmoScreenItem(0), m_pTotalAmmoScreenItem(0), m_pOldAmmoScreenItem(0), m_pAmmoSlashScreenItem(0),
	  m_bActive(false), m_bAutoControl(true), m_lastKnownAmmoInClip(0), m_lastKnownWeaponID(0)
{
	for (unsigned int i = 0; i < 4; ++i)
		m_dAmmoDataListScreenItem[i] = 0;
}

_UI::TUIAmmoCountScript::~TUIAmmoCountScript() // FUNCTION: SHH 0x10da1670
{
}





























































































































































void _UI::TUIAmmoCountScript::ActivateAmmoCount() // FUNCTION: SHH 0x10da2190
{
	TUIController* pController = GetAmmoCountActivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = true;
}


void _UI::TUIAmmoCountScript::DeactivateAmmoCount() // FUNCTION: SHH 0x10da21d0
{
	TUIController* pController = GetAmmoCountDeactivateController();
	if (pController)
		pController->Trigger(0);

	m_bActive = false;
}



















_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetCurrentAmmoScreenItem() const // FUNCTION: SHH 0x10da2320
{
	return m_pCurrentAmmoScreenItem;
}

_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetTotalAmmoScreenItem() const // FUNCTION: SHH 0x10da2340
{
	return m_pTotalAmmoScreenItem;
}

_UI::TUINonLocalizedTextScreenItem* _UI::TUIAmmoCountScript::GetOldAmmoScreenItem() const // FUNCTION: SHH 0x10da2360
{
	return m_pOldAmmoScreenItem;
}

















_UI::TUIInspectionScript::TUIInspectionScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da2520
	: TUISilentHillScript(pMasterScript), m_pInspectItem(0), m_timeUntilCanInteract(0.0f), m_bGamePaused(false)
{
}























































































































































void _UI::TUIInspectionScript::EnableHelpButtons() // FUNCTION: SHH 0x10da2e10
{
}








void _UI::TUIInspectionScript::DisableHelpButtons() // FUNCTION: SHH 0x10da2e20
{
}













bool _UI::TUIInspectionScript::IsActive() const // FUNCTION: SHH 0x10da2e30
{
	return m_pInspectItem != 0;
}













_UI::TUISelectionAnimationScript::TUISelectionAnimationScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da2e50
	: TUIScript(pMasterScript), m_pCurrentScreenItem(0), m_pBackupTextScreenItem(0), m_pBackupTextScreenItem_2(0), m_pMovementTimer_Main(0), m_pMovementTimer_Backup(0), m_pMovementTimer_Backup_2(0), m_eSelectionAnimationState(SelectionAnimation_Flicker), m_cooldownUntilNextAnimation(0.0f), m_numberOfSteps(0), m_bDisabled(false)
{
}

_UI::TUISelectionAnimationScript::~TUISelectionAnimationScript() // FUNCTION: SHH 0x10da2f20
{
}










































































































































void _UI::TUISelectionAnimationScript::ChangeState() // FUNCTION: SHH 0x10da45e0
{
	m_eSelectionAnimationState = SelectionAnimation_Blur;

	m_numberOfSteps = TGO::RandInt(15) + 10;
}




































bool _UI::TUISelectionAnimationScript::IsActive() const // FUNCTION: SHH 0x10da47e0
{
	return m_pCurrentScreenItem && m_pCurrentScreenItem->IsVisible();
}

_UI::TUITextScreenItem* _UI::TUISelectionAnimationScript::GetCurrentScreenItem() const // FUNCTION: SHH 0x10da4820
{
	return rtti_cast<TUITextScreenItem>(m_pCurrentScreenItem);
}





_UI::TUISelectionHighlightScript::TUISelectionHighlightScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da4840
	: TUISilentHillScript(pMasterScript), m_pCurrentScreenItem(0), m_pSelectionHighlightOn(0), m_pSelectionHighlightOff(0)
{
}

_UI::TUISelectionHighlightScript::~TUISelectionHighlightScript() // FUNCTION: SHH 0x10da4890
{
}





































void _UI::TUISelectionHighlightScript::Deactivate() // FUNCTION: SHH 0x10da4bc0
{
	SetTargetScreenItem(m_pSelectionHighlightOff);
	if (m_pSelectionHighlightOff)
		m_pSelectionHighlightOff->Trigger(0);
	m_pCurrentScreenItem = 0;
}

























bool _UI::TUISelectionHighlightScript::IsActive() const // FUNCTION: SHH 0x10da4d30
{
	return m_pCurrentScreenItem != 0;
}

_UI::TUITextScreenItem* _UI::TUISelectionHighlightScript::GetCurrentScreenItem() const // FUNCTION: SHH 0x10da4d50
{
	return rtti_cast<TUITextScreenItem>(m_pCurrentScreenItem);
}




_UI::TUIBurnInTextScript::TUIBurnInTextScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da4d70
	: TUISilentHillScript(pMasterScript), m_pBurnInText_Container(0), m_pBurnInText_AlphaTimer(0)
{
}

_UI::TUIBurnInTextScript::~TUIBurnInTextScript() // FUNCTION: SHH 0x10da4db0
{
}










bool _UI::TUIBurnInTextScript::Call(TIDString message) // FUNCTION: SHH 0x10da4f00
{
	Activate(message);
	return true;
}






















































_UI::TUIHelpButtonScript::TUIHelpButtonScript(TUIScriptInterface* pMasterScript) // FUNCTION: SHH 0x10da5290
	: TUIScript(pMasterScript)
{
}

_UI::TUIHelpButtonScript::~TUIHelpButtonScript() // FUNCTION: SHH 0x10da52c0
{
}

















void _UI::TUIHelpButtonScript::Deactivate(int numberOfButtons) // FUNCTION: SHH 0x10da5430
{
	TurnOffButtons(numberOfButtons);
}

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

// FUNCTION: SHH 0x10da7fa0 ??_GTUISubtitleScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8210 ??_GTUITextMessageScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8430 ??_ETUIStrugglePromptScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da85b0 ??_ETUIDialogueTreeScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8760 ??_ETUIAmmoCountScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8900 ??_ETUIInspectionScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8ad0 ??_ETUISelectionAnimationScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8f50 ??_GTUIHelpButtonScript@_UI@@UAEPAXI@Z

// FUNCTION: SHH 0x10daae00 ?At@?$TArray@UTDialogueTreeUIData@@@@QBEABUTDialogueTreeUIData@@H@Z
template TDialogueTreeUIData const& TArray<TDialogueTreeUIData>::At(int)const ;
// FUNCTION: SHH 0x10da87a0 ??1TUIAmmoCountData@_UI@@QAE@XZ

// FUNCTION: SHH 0x10da8c50 ??_GTUISelectionHighlightScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10da8dd0 ??_GTUIBurnInTextScript@_UI@@UAEPAXI@Z
