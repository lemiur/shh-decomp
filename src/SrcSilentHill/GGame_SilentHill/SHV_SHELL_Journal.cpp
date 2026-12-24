#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "SHV_SHELL_Journal.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../SrcCore/GCore/GObjects/CommandManager.h"























// Starts with the objective list on the map screen closed.
_UI::TUIObjectiveScript::TUIObjectiveScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91210
	: TUISilentHillScript(pMasterScript), m_bActive(false)
{
}
// Nothing to release beyond the members.
_UI::TUIObjectiveScript::~TUIObjectiveScript() // FUNCTION: SHH 0x10d91280
{
}

// Returns how many objectives fit on the screen, which is the number of text items in the list.
int _UI::TUIObjectiveScript::GetEntriesPerPage() const // FUNCTION: SHH 0x10d912f0
{
	TArray<TUITextScreenItem*> dObjectiveScreenItemList;
	GetObjectiveScreenItemList(dObjectiveScreenItemList);
	return dObjectiveScreenItemList.Length();
}

// Collects the objectives that are currently open, or a "no objectives available" line if there are none.
void _UI::TUIObjectiveScript::SetupLocalObjectiveList() // FUNCTION: SHH 0x10d91350
{
	m_dLocalObjectiveList.Clear();

	TArray<TSilentHillObjective> dObjectiveList;
	static_cast<ISilentHillObjectiveManager*>(ISilentHillObjectiveManager::GetSingleton())->GetDatabase()->GetObjectiveList(dObjectiveList);

	for (int i = 0; i < dObjectiveList.Length(); ++i)
	{
		if (dObjectiveList[i].GetObjectiveState() != ObjectiveState_On)
			continue;

		m_dLocalObjectiveList.Add(dObjectiveList[i]);
	}

	if (m_dLocalObjectiveList.Length() < 1)
	{
		TSilentHillObjective dummyObjective(TIDStringLiteral("IDS_SHELL_NO_OBJECTIVES_AVAILABLE"), TIDStringLiteral("IDS_SHELL_NO_OBJECTIVES_AVAILABLE"));
		dummyObjective.SetObjectiveState(ObjectiveState_On);
		m_dLocalObjectiveList.Add(dummyObjective);
	}
}
// Writes the collected objectives into the text items, coloured by state. Those that do not fit are left out.
void _UI::TUIObjectiveScript::UpdateCurrentPage() // FUNCTION: SHH 0x10d91500
{
	TArray<TUITextScreenItem *> dObjectiveScreenItemList;
	GetObjectiveScreenItemList(dObjectiveScreenItemList);

	for (int i = 0; i < dObjectiveScreenItemList.Length(); ++i)
		dObjectiveScreenItemList[i]->SetVisible(false);

	int screenItemListIndex = 0;
	for (int i = 0; i < m_dLocalObjectiveList.Length(); ++i)
	{
		if (screenItemListIndex >= dObjectiveScreenItemList.Length())
			break;

		dObjectiveScreenItemList[screenItemListIndex]->SetVisible(true);
		dObjectiveScreenItemList[screenItemListIndex]->SetText(m_dLocalObjectiveList[i].GetTextTag());

		switch (m_dLocalObjectiveList[i].GetObjectiveState())
		{
		case ObjectiveState_Complete:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("Green"));
			break;
		case ObjectiveState_Failed:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("Red"));
			break;
		case ObjectiveState_On:
			dObjectiveScreenItemList[screenItemListIndex]->SetTextColorName(TIDStringLiteral("White"));
			break;
		}
		++screenItemListIndex;
	}
}
// Collects the open objectives and shows the list on the map screen. Does nothing if it is already open.
void _UI::TUIObjectiveScript::Activate() // FUNCTION: SHH 0x10d91900
{
	if (IsActive())
		return;

	m_bActive = true;

	SetupLocalObjectiveList();
	UpdateCurrentPage();

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectiveList_Activate"));

	if (pController)
		pController->Trigger(0);
}
// Hides the objective list on the map screen.
void _UI::TUIObjectiveScript::Deactivate() // FUNCTION: SHH 0x10d919e0
{
	if (!IsActive())
		return;

	m_bActive = false;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectiveList_Deactivate"));

	if (pController)
		pController->Trigger(0);
}
// Adds the text items directly under the "ObjectiveList" screen item to the array, one per objective line.
void _UI::TUIObjectiveScript::GetObjectiveScreenItemList(TArray<_UI::TUITextScreenItem *>& dObjectiveScreenItemList) const // FUNCTION: SHH 0x10d91ab0
{
	TUIScreenItem* pObjectiveList = GetObjectiveListScreenItem();

	if (!pObjectiveList)
		return;

	TArray<TUIScreenItem *> dChildren;
	pObjectiveList->GetChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); i++)
	{
		TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(dChildren[i]);

		if (pTextScreenItem)
			dObjectiveScreenItemList.Add(pTextScreenItem);
	}
}
// Returns the item on the map screen that holds the objective lines.
_UI::TUIScreenItem* _UI::TUIObjectiveScript::GetObjectiveListScreenItem() const // FUNCTION: SHH 0x10d91b80
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("ObjectiveList"));
}






// Starts with the journal closed, no photo shown and page turning allowed at once.
_UI::TUIJournalScript::TUIJournalScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91c30
	: TUISilentHillScript(pMasterScript), m_pCurrentPhoto(0), m_countdownUntilNextInput(0.0f), m_bActive(false)
{
}
// Nothing to release beyond the members.
_UI::TUIJournalScript::~TUIJournalScript() // FUNCTION: SHH 0x10d91cc0
{
}

// Opens the journal section named by the message (clues, notes, combat, photos or drawings), or closes it.
bool _UI::TUIJournalScript::Call(TIDString scriptMessage) // FUNCTION: SHH 0x10d91d40
{
	if (scriptMessage == TIDStringLiteral("Clues"))
	{
		Activate(JournalEntryType_Clue);
	}
	else if (scriptMessage == TIDStringLiteral("Notes"))
	{
		Activate(JournalEntryType_Note);
	}
	else if (scriptMessage == TIDStringLiteral("Combat"))
	{
		Activate(JournalEntryType_Combat);
	}
	else if (scriptMessage == TIDStringLiteral("Photos"))
	{
		Activate(JournalEntryType_Photo);
	}
	else if (scriptMessage == TIDStringLiteral("Drawings"))
	{
		Activate(JournalEntryType_Drawing);
	}
	else if (scriptMessage == TIDStringLiteral("Deactivate"))
	{
		Deactivate();
	}
	return true;
}
// Closes the journal when the map is unloaded.
void _UI::TUIJournalScript::OnMapUnload() // FUNCTION: SHH 0x10d92260
{
	if (IsActive())
		Deactivate();
}


// Opens the first page of one journal section, with its page arrows and the text for an empty section.
void _UI::TUIJournalScript::Activate(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92290
{
	m_bActive = true;
	m_currentPage = 0;
	m_dPageList.Clear();

	PopulateLocalJournalEntryList(eJournalEntryType);
	UpdateJournalEntryScreenItems();
	UpdateArrows();
	UpdateEmptyText(eJournalEntryType);
}
// Marks the journal as closed, so it no longer takes input. The screen items are left as they are.
void _UI::TUIJournalScript::Deactivate() // FUNCTION: SHH 0x10d922f0
{
	if (!IsActive())
		return;

	m_bActive = false;
}
// Collects the unlocked entries of one section, last in the database first. Warns about entries without text.
void _UI::TUIJournalScript::PopulateLocalJournalEntryList(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92320
{
	m_dLocalJournalEntryList.Clear();

	TArray<TSilentHillJournalEntry> dEntireJournalEntryList;
	static_cast<ISilentHillJournalManager*>(ISilentHillJournalManager::GetSingleton())->GetDatabase()->GetJournalEntryList(dEntireJournalEntryList);

	for (int i = dEntireJournalEntryList.Length() - 1; i >= 0; --i)
	{
		if (dEntireJournalEntryList[i].GetJournalEntryType() != eJournalEntryType)
			continue;

		if (dEntireJournalEntryList[i].GetJournalEntryState() == JournalEntryState_Locked)
			continue;

		if (!IStandard->base.pIF->pStringTable->GetLocalText(dEntireJournalEntryList[i].GetTextTag(), 0).UnicodeString()[0])
			Warning(WARNING_LevelDesign, TString("Journal Entry with blank or invalid Text Tag"));

		m_dLocalJournalEntryList.Add(dEntireJournalEntryList[i]);
	}
}
// Lays out the entries of the current page from top to bottom until it is full. A photo ends the page.
void _UI::TUIJournalScript::UpdateJournalEntryScreenItems() // FUNCTION: SHH 0x10d925b0
{
	TArray<TUIWordWrappedTextScreenItem *> dJournalTextList;
	GetJournalTextList(dJournalTextList);

	int yPosition = 130;

	if (m_dPageList.Length() <= m_currentPage)
		CreatePage();

	ClearPhoto();

	int currentEntry = m_dPageList[m_currentPage].firstEntry;

	for (int i = 0; i < dJournalTextList.Length(); ++i)
	{
		dJournalTextList[i]->SetVisible(false);

		if (yPosition > 578)
			continue;

		if (currentEntry > m_dLocalJournalEntryList.Length() - 1)
			continue;

		dJournalTextList[i]->SetBaseYCoordinate(static_cast<float>(yPosition));
		dJournalTextList[i]->SetText(m_dLocalJournalEntryList[currentEntry].GetTextTag());

		yPosition += dJournalTextList[i]->GetNumberLines() * dJournalTextList[i]->GetLineSpacing();

		if (UpdatePhoto(m_dLocalJournalEntryList[currentEntry].GetEntryName()))
		{
			dJournalTextList[i]->SetVisible(true);
			yPosition += 578;
			++currentEntry;
			continue;
		}

		if (yPosition < 578)
		{
			dJournalTextList[i]->SetVisible(true);
			++currentEntry;
		}
		yPosition += 20;
	}

	m_dPageList[m_currentPage].lastEntry = currentEntry - 1;
}
// Adds a page to the page list. It starts at the entry after the last one of the previous page.
void _UI::TUIJournalScript::CreatePage() // FUNCTION: SHH 0x10d92910
{
	if (m_dPageList.Length() < 1)
		m_dPageList.Add(TJournalPage(0, 0));
	else
		m_dPageList.Add(TJournalPage(m_dPageList[m_currentPage - 1].lastEntry + 1, 0));
}

// Goes to the next page and plays the page animation. Returns false if this page holds the last entry.
bool _UI::TUIJournalScript::IncrementPage() // FUNCTION: SHH 0x10d929a0
{
	if (m_dPageList[m_currentPage].lastEntry >= m_dLocalJournalEntryList.Length() - 1)
		return false;

	++m_currentPage;

	TUIController* pController = GetJournalIncrementController();
	if (pController)
		pController->Trigger(0);

	return true;
}

// Goes to the previous page and plays the page animation. Returns false on the first page.
bool _UI::TUIJournalScript::DecrementPage() // FUNCTION: SHH 0x10d92a20
{
	if (m_dPageList[m_currentPage].firstEntry <= 0)
		return false;

	--m_currentPage;

	TUIController* pController = GetJournalDecrementController();
	if (pController)
		pController->Trigger(0);

	return true;
}
// Shows the photo with this name and starts streaming it in. Returns false if the entry has no photo.
bool _UI::TUIJournalScript::UpdatePhoto(const TIDString& photoName) // FUNCTION: SHH 0x10d92a90
{
	m_pCurrentPhoto = rtti_cast<TUIMeshScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem(photoName));

	if (!m_pCurrentPhoto)
		return false;

	m_pCurrentPhoto->SetVisible(true);

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentPhoto->GetStreamGroup();

	if (!pStreamGroup)
		return false;

	pStreamGroup->Trigger(0);

	return true;
}
// Hides the current photo and stops its streaming. A photo without a stream group is left as it is.
void _UI::TUIJournalScript::ClearPhoto() // FUNCTION: SHH 0x10d92b80
{
	if (!m_pCurrentPhoto)
		return;

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentPhoto->GetStreamGroup();
	if (!pStreamGroup)
		return;
	pStreamGroup->Untrigger();
	m_pCurrentPhoto->SetVisible(false);
	m_pCurrentPhoto = 0;
}



// Shows the left arrow when there is an earlier page, and the right arrow when there are more entries.
void _UI::TUIJournalScript::UpdateArrows() // FUNCTION: SHH 0x10d92be0
{
	TUIScreenItem* pLeftArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_LeftArrow"));
	TUIScreenItem* pRightArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_RightArrow"));

	if (pLeftArrow)
	{
		if (m_dPageList[m_currentPage].firstEntry <= 0)
			pLeftArrow->SetVisible(false);
		else
			pLeftArrow->SetVisible(true);
	}

	if (pRightArrow)
	{
		if (m_dPageList[m_currentPage].lastEntry >= m_dLocalJournalEntryList.Length() - 1)
			pRightArrow->SetVisible(false);
		else
			pRightArrow->SetVisible(true);
	}
}
// Shows a "none yet" text for the chosen section if it has no entries, and hides that text otherwise.
void _UI::TUIJournalScript::UpdateEmptyText(EJournalEntryType eJournalEntryType) // FUNCTION: SHH 0x10d92d90
{
	TUITextScreenItem* pScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_Empty_Text"));

	if (!pScreenItem)
		return;

	if (m_dLocalJournalEntryList.Length() != 0)
	{
		pScreenItem->SetVisible(false);
		return;
	}

	pScreenItem->SetVisible(true);

	switch (eJournalEntryType)
	{
	case JournalEntryType_Clue:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_CLUES"));
		break;
	case JournalEntryType_Note:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_NOTES"));
		break;
	case JournalEntryType_Combat:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_COMBAT_MANUAL"));
		break;
	case JournalEntryType_Photo:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_PHOTOS"));
		break;
	case JournalEntryType_Drawing:
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_NO_DRAWINGS"));
		break;
	}
}
// Turns pages with left and right, or by clicking the arrows with the mouse, at most once per half second.
void _UI::TUIJournalScript::Tick(float elapsed) // FUNCTION: SHH 0x10d93090
{
	if (!IsActive())
		return;

	m_countdownUntilNextInput -= elapsed;

	if (m_countdownUntilNextInput > 0.0f)
		return;

	unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream());

	if (TGO::GetButton(0x26, inputStream, true) || TGO::GetControl(0x2a, inputStream) < -0.25f)
	{
		if (DecrementPage())
		{
			m_countdownUntilNextInput = 0.5f;
			UpdateJournalEntryScreenItems();
			UpdateArrows();
			return;
		}
	}

	if (TGO::GetButton(0x27, inputStream, true) || TGO::GetControl(0x2b, inputStream) > 0.25f)
	{
		if (IncrementPage())
		{
			m_countdownUntilNextInput = 0.5f;
			UpdateJournalEntryScreenItems();
			UpdateArrows();
			return;
		}
	}

	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		if (TGO::GetButton(0x4f, inputStream, true))
		{
			static TIDString hoverNames[2] = { TIDString("LeftArrowHover"), TIDString("RightArrowHover") };
			const int nCount = 2;
			int nFound = -1;
			for (int i = 0; i < nCount; ++i)
			{
				TUICursorHoverController* pHover = static_cast<TUICursorHoverController*>(IUIManager::Instance()->GetController(hoverNames[i]));
				if (pHover && pHover->IsHovering())
				{
					nFound = i;
					break;
				}
			}
			switch (nFound)
			{
			case 0:
				if (DecrementPage())
				{
					m_countdownUntilNextInput = 0.5f;
					UpdateJournalEntryScreenItems();
					UpdateArrows();
					return;
				}
				break;
			case 1:
				if (IncrementPage())
				{
					m_countdownUntilNextInput = 0.5f;
					UpdateJournalEntryScreenItems();
					UpdateArrows();
				}
				break;
			}
		}
	}
}
// Collects the children of the journal text container, which are the text blocks that entries are put in.
void _UI::TUIJournalScript::GetJournalTextList(TArray<_UI::TUIWordWrappedTextScreenItem *>& dJournalTextList) const // FUNCTION: SHH 0x10d93390
{
	TUIScreenItem* pContainer = GetJournalTextContainer();

	if (!pContainer)
		return;

	TArray<TUIScreenItem *> dChildren;
	pContainer->GetChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); i++)
	{
		dJournalTextList.Add(rtti_cast<TUIWordWrappedTextScreenItem>(dChildren[i]));
	}
}
// Returns the item on the journal screen that holds the text blocks.
_UI::TUIScreenItem* _UI::TUIJournalScript::GetJournalTextContainer() const // FUNCTION: SHH 0x10d93450
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_Text_Container"));
}
// Returns the controller that plays the animation for turning to the next page.
_UI::TUIController* _UI::TUIJournalScript::GetJournalIncrementController() const // FUNCTION: SHH 0x10d93500
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetController("IncrementJournal"));
}
// Returns the controller that plays the animation for turning to the previous page.
_UI::TUIController* _UI::TUIJournalScript::GetJournalDecrementController() const // FUNCTION: SHH 0x10d935b0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetController("DecrementJournal"));
}




// FUNCTION: SHH 0x10d948e0 ??0?$TArray@PAUTUITextScreenItem@_UI@@@@QAE@XZ
// FUNCTION: SHH 0x10d94960 ??1?$TArray@PAUTUITextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d94a50 ?OnHeapSwitch@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94a90 ?OnHeapReset@?$TArray@PAUTUITextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94b50 ?Add@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEHABQAUTUITextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10d94cb0 ??1?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAE@XZ
// FUNCTION: SHH 0x10d94da0 ?OnHeapSwitch@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94de0 ?OnHeapReset@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEXXZ
// FUNCTION: SHH 0x10d94ea0 ?Add@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEHABQAUTUIWordWrappedTextScreenItem@_UI@@@Z
// FUNCTION: SHH 0x10d95330 ?At@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEAAPAUTUITextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95420 ?Expand@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d954c0 ?MoveToNewBuffer@?$TArray@PAUTUITextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d95570 ?At@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEAAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95660 ?Expand@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXH@Z
// FUNCTION: SHH 0x10d95700 ?MoveToNewBuffer@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@AAEXXZ
// FUNCTION: SHH 0x10d95a30 ?SetAllocLength@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d95be0 ?Allocate@?$TArray@PAUTUITextScreenItem@_UI@@@@CAPAPAUTUITextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95c30 ?SetAllocLength@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXH@Z
// FUNCTION: SHH 0x10d95de0 ?Allocate@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@CAPAPAUTUIWordWrappedTextScreenItem@_UI@@H@Z
// FUNCTION: SHH 0x10d95f30 ?Erase@?$TArray@PAUTUITextScreenItem@_UI@@@@QAEXPAPAUTUITextScreenItem@_UI@@0@Z
// FUNCTION: SHH 0x10d96010 ?Erase@?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@QAEXPAPAUTUIWordWrappedTextScreenItem@_UI@@0@Z






















// FUNCTION: SHH 0x10d95040 ??_E?$TArray@PAUTUITextScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d95080 ??_G?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d94310 ?Clear@?$TArray@UTSilentHillObjective@@@@QAEXXZ

// FUNCTION: SHH 0x10d943a0 ?Clear@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ


// FUNCTION: SHH 0x10d940b0 ??_GTUIObjectiveScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d94280 ??_ETUIJournalScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d94430 ??0?$TArray@UTJournalPage@_UI@@@@QAE@XZ

// FUNCTION: SHH 0x10d944b0 ??1?$TArray@UTJournalPage@_UI@@@@UAE@XZ

// FUNCTION: SHH 0x10d945c0 ?Clear@?$TArray@UTJournalPage@_UI@@@@QAEXXZ

// FUNCTION: SHH 0x10d94660 ?OnHeapSwitch@?$TArray@UTJournalPage@_UI@@@@UAEXXZ

// FUNCTION: SHH 0x10d946a0 ?OnHeapReset@?$TArray@UTJournalPage@_UI@@@@UAEXXZ

// FUNCTION: SHH 0x10d94780 ?Add@?$TArray@UTJournalPage@_UI@@@@QAEHABUTJournalPage@_UI@@@Z

// FUNCTION: SHH 0x10d950c0 ?At@?$TArray@UTJournalPage@_UI@@@@QAEAAUTJournalPage@_UI@@H@Z

// FUNCTION: SHH 0x10d951b0 ?Expand@?$TArray@UTJournalPage@_UI@@@@AAEXH@Z

// FUNCTION: SHH 0x10d95250 ?MoveToNewBuffer@?$TArray@UTJournalPage@_UI@@@@AAEXXZ

// FUNCTION: SHH 0x10d957b0 ?SetAllocLength@?$TArray@UTJournalPage@_UI@@@@QAEXH@Z

// FUNCTION: SHH 0x10d959e0 ?Allocate@?$TArray@UTJournalPage@_UI@@@@CAPAUTJournalPage@_UI@@H@Z

// FUNCTION: SHH 0x10d95e30 ?Erase@?$TArray@UTJournalPage@_UI@@@@QAEXPAUTJournalPage@_UI@@0@Z

// FUNCTION: SHH 0x10d95000 ??_G?$TArray@UTJournalPage@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d940f0 ?GetTextTag@TSilentHillObjective@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x10d942c0 ?GetTextTag@TSilentHillJournalEntry@@QBE?AUTIDString@@XZ
