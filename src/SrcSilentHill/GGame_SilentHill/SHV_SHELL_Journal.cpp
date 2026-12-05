#include "StdDynArray.hpp"
#include "SHV_SHELL_Journal.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"

























_UI::TUIObjectiveScript::TUIObjectiveScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91210
	: TUISilentHillScript(pMasterScript), m_bActive(false)
{
}

_UI::TUIObjectiveScript::~TUIObjectiveScript() // FUNCTION: SHH 0x10d91280
{
}


int _UI::TUIObjectiveScript::GetEntriesPerPage() const // FUNCTION: SHH 0x10d912f0
{
	TArray<TUITextScreenItem*> dObjectiveScreenItemList;
	GetObjectiveScreenItemList(dObjectiveScreenItemList);
	return dObjectiveScreenItemList.Length();
}


void _UI::TUIObjectiveScript::SetupLocalObjectiveList() // STUB: SHH 0x10d91350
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

void _UI::TUIObjectiveScript::UpdateCurrentPage() // STUB: SHH 0x10d91500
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

void _UI::TUIObjectiveScript::Deactivate() // FUNCTION: SHH 0x10d919e0
{
	if (!IsActive())
		return;

	m_bActive = false;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectiveList_Deactivate"));

	if (pController)
		pController->Trigger(0);
}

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

_UI::TUIScreenItem* _UI::TUIObjectiveScript::GetObjectiveListScreenItem() const // FUNCTION: SHH 0x10d91b80
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("ObjectiveList"));
}







_UI::TUIJournalScript::TUIJournalScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d91c30
	: TUISilentHillScript(pMasterScript), m_pCurrentPhoto(0), m_countdownUntilNextInput(0.0f), m_bActive(false)
{
}

_UI::TUIJournalScript::~TUIJournalScript() // FUNCTION: SHH 0x10d91cc0
{
}


bool _UI::TUIJournalScript::Call(TIDString) // STUB: SHH 0x10d91d40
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


	return false;
}

void _UI::TUIJournalScript::OnMapUnload() // FUNCTION: SHH 0x10d92260
{
	if (IsActive())
		Deactivate();
}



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

void _UI::TUIJournalScript::Deactivate() // FUNCTION: SHH 0x10d922f0
{
	if (!IsActive())
		return;

	m_bActive = false;
}

void _UI::TUIJournalScript::PopulateLocalJournalEntryList(EJournalEntryType eJournalEntryType) // STUB: SHH 0x10d92320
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

}

void _UI::TUIJournalScript::UpdateJournalEntryScreenItems() // STUB: SHH 0x10d925b0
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


	// statement
}

void _UI::TUIJournalScript::CreatePage() // FUNCTION: SHH 0x10d92910
{
	if (m_dPageList.Length() < 1)
		m_dPageList.Add(TJournalPage(0, 0));
	else
		m_dPageList.Add(TJournalPage(m_dPageList[m_currentPage - 1].lastEntry + 1, 0));
}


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




void _UI::TUIJournalScript::UpdateArrows() // STUB: SHH 0x10d92be0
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

void _UI::TUIJournalScript::UpdateEmptyText(EJournalEntryType eJournalEntryType) // STUB: SHH 0x10d92d90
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

}

void _UI::TUIJournalScript::Tick(float elapsed) // STUB: SHH 0x10d93090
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



}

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

_UI::TUIScreenItem* _UI::TUIJournalScript::GetJournalTextContainer() const // FUNCTION: SHH 0x10d93450
{
	return rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetScreenItem("Journal_Text_Container"));
}

_UI::TUIController* _UI::TUIJournalScript::GetJournalIncrementController() const // FUNCTION: SHH 0x10d93500
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("JournalScreen"))->GetController("IncrementJournal"));
}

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

template TArray<_UI::TUITextScreenItem*>::TArray();
template TArray<_UI::TUITextScreenItem*>::~TArray();
template void TArray<_UI::TUITextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUITextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUITextScreenItem*>::Add(_UI::TUITextScreenItem* const&);
template TArray<_UI::TUIWordWrappedTextScreenItem*>::~TArray();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapSwitch();
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::OnHeapReset();
template int TArray<_UI::TUIWordWrappedTextScreenItem*>::Add(_UI::TUIWordWrappedTextScreenItem* const&);
template _UI::TUITextScreenItem*& TArray<_UI::TUITextScreenItem*>::At(int);
template void TArray<_UI::TUITextScreenItem*>::Expand(int);
template void TArray<_UI::TUITextScreenItem*>::MoveToNewBuffer();
template _UI::TUIWordWrappedTextScreenItem*& TArray<_UI::TUIWordWrappedTextScreenItem*>::At(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Expand(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::MoveToNewBuffer();
template void TArray<_UI::TUITextScreenItem*>::SetAllocLength(int);
template _UI::TUITextScreenItem** TArray<_UI::TUITextScreenItem*>::Allocate(int);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::SetAllocLength(int);
template _UI::TUIWordWrappedTextScreenItem** TArray<_UI::TUIWordWrappedTextScreenItem*>::Allocate(int);
template void TArray<_UI::TUITextScreenItem*>::Erase(_UI::TUITextScreenItem**, _UI::TUITextScreenItem**);
template void TArray<_UI::TUIWordWrappedTextScreenItem*>::Erase(_UI::TUIWordWrappedTextScreenItem**, _UI::TUIWordWrappedTextScreenItem**);
// FUNCTION: SHH 0x10d95040 ??_E?$TArray@PAUTUITextScreenItem@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d95080 ??_G?$TArray@PAUTUIWordWrappedTextScreenItem@_UI@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d94310 ?Clear@?$TArray@UTSilentHillObjective@@@@QAEXXZ
template void TArray<TSilentHillObjective>::Clear();
// FUNCTION: SHH 0x10d943a0 ?Clear@?$TArray@UTSilentHillJournalEntry@@@@QAEXXZ
template void TArray<TSilentHillJournalEntry>::Clear();

// FUNCTION: SHH 0x10d940b0 ??_GTUIObjectiveScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d94280 ??_ETUIJournalScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d94430 ??0?$TArray@UTJournalPage@_UI@@@@QAE@XZ
template TArray<_UI::TJournalPage>::TArray();
// FUNCTION: SHH 0x10d944b0 ??1?$TArray@UTJournalPage@_UI@@@@UAE@XZ
template TArray<_UI::TJournalPage>::~TArray();
// FUNCTION: SHH 0x10d945c0 ?Clear@?$TArray@UTJournalPage@_UI@@@@QAEXXZ
template void TArray<_UI::TJournalPage>::Clear();
// FUNCTION: SHH 0x10d94660 ?OnHeapSwitch@?$TArray@UTJournalPage@_UI@@@@UAEXXZ
template void TArray<_UI::TJournalPage>::OnHeapSwitch();
// FUNCTION: SHH 0x10d946a0 ?OnHeapReset@?$TArray@UTJournalPage@_UI@@@@UAEXXZ
template void TArray<_UI::TJournalPage>::OnHeapReset();
// FUNCTION: SHH 0x10d94780 ?Add@?$TArray@UTJournalPage@_UI@@@@QAEHABUTJournalPage@_UI@@@Z
template int TArray<_UI::TJournalPage>::Add(_UI::TJournalPage const&);
// FUNCTION: SHH 0x10d950c0 ?At@?$TArray@UTJournalPage@_UI@@@@QAEAAUTJournalPage@_UI@@H@Z
template _UI::TJournalPage& TArray<_UI::TJournalPage>::At(int);
// FUNCTION: SHH 0x10d951b0 ?Expand@?$TArray@UTJournalPage@_UI@@@@AAEXH@Z
template void TArray<_UI::TJournalPage>::Expand(int);
// FUNCTION: SHH 0x10d95250 ?MoveToNewBuffer@?$TArray@UTJournalPage@_UI@@@@AAEXXZ
template void TArray<_UI::TJournalPage>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d957b0 ?SetAllocLength@?$TArray@UTJournalPage@_UI@@@@QAEXH@Z
template void TArray<_UI::TJournalPage>::SetAllocLength(int);
// FUNCTION: SHH 0x10d959e0 ?Allocate@?$TArray@UTJournalPage@_UI@@@@CAPAUTJournalPage@_UI@@H@Z
template _UI::TJournalPage* TArray<_UI::TJournalPage>::Allocate(int);
// FUNCTION: SHH 0x10d95e30 ?Erase@?$TArray@UTJournalPage@_UI@@@@QAEXPAUTJournalPage@_UI@@0@Z
template void TArray<_UI::TJournalPage>::Erase(_UI::TJournalPage*, _UI::TJournalPage*);
// FUNCTION: SHH 0x10d95000 ??_G?$TArray@UTJournalPage@_UI@@@@UAEPAXI@Z
