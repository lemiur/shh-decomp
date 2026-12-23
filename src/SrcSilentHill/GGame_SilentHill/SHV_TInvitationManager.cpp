#include "SHV_TInvitationManager.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
TInvitationManager::TInvitationManager() // FUNCTION: SHH 0x10ea6c00
{
}
// Drops all waiting messages.
TInvitationManager::~TInvitationManager() // FUNCTION: SHH 0x10ea6c30
{
	RemoveAll();
}
// Shows a new prompt on top of the current one. A display time of 0 keeps it up until it is popped.
void TInvitationManager::Push(TIDString tidMessage, float disptime) // FUNCTION: SHH 0x10ea6c90
{
	if (tidMessage.IsEmpty() || PushingTheSameTIDTwice(tidMessage))
		return;

	RemoveTopItemFromDisplay();

	RemoveExpiredItems();

	TInvitation newmsg;
	newmsg.msg = tidMessage;
	newmsg.disptime = disptime;

	m_msgStack.Push(newmsg);

	DisplayTopItem();
}
// Drops the newest prompt and shows an untimed one below it again. A timed prompt still on screen stays up.
void TInvitationManager::Pop() // FUNCTION: SHH 0x10ea6db0
{
	if (!m_msgStack.Length())
		return;


	RemoveTopItemFromDisplay();
	m_msgStack.Pop();
	RemoveExpiredItems();
	DisplayTopItem();



}
// Forgets up to 10 stacked prompts. A prompt that is already on screen is not taken down.
void TInvitationManager::RemoveAll() // FUNCTION: SHH 0x10ea6df0
{
	int nRemaining = 10;
	while (m_msgStack.Length() && nRemaining > 0) { m_msgStack.Pop(); --nRemaining; }
}

// Takes the top prompt off the screen if it has no time limit or its time is up.
void TInvitationManager::RemoveTopItemFromDisplay() // FUNCTION: SHH 0x10ea6e30
{



	_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();

	if (m_msgStack.Length() && pUIManager)
	{
		if (m_msgStack.Top().disptime == 0.0 || (m_msgStack.Top().starttime + m_msgStack.Top().disptime) < TGO::GetTotalElapsedGameTimeWithPause())
		{
			int nRemaining = 10;
			while (pUIManager->UntriggerTip(m_msgStack.Top().msg) && nRemaining > 0) --nRemaining;
		}
	}
}
// Shows the top prompt and notes the time. A timed prompt that was already shown is not started again.
void TInvitationManager::DisplayTopItem() // FUNCTION: SHH 0x10ea6f00
{
	_UI::IUIManager* pUImgr = _UI::IUIManager::Instance();


	if (m_msgStack.Length())
	{
		if (pUImgr)
		{
			if (m_msgStack.Top().starttime > 0.0 && m_msgStack.Top().disptime > 0.0)
				return;

			pUImgr->TriggerTip(m_msgStack.Top().msg, m_msgStack.Top().disptime, false, 93);

			TInvitation newtop = m_msgStack.Top();
			newtop.starttime = TGO::GetTotalElapsedGameTimeWithPause();
			m_msgStack.Pop();
			m_msgStack.Push(newtop);
		}
	}
}
// Returns true if the message is the same as the prompt on top of the stack.
bool TInvitationManager::PushingTheSameTIDTwice(TIDString newmsg) // FUNCTION: SHH 0x10ea7050
{
	if (m_msgStack.Length())
	{

		if (newmsg == m_msgStack.Top().msg)
			return true;
	}
	return false;
}
// Drops timed prompts from the top of the stack once their time is up, stopping at the first live one.
void TInvitationManager::RemoveExpiredItems() // FUNCTION: SHH 0x10ea7150
{



	_UI::IUIManager* pUIManager = _UI::IUIManager::Instance();


	if (m_msgStack.Length())
	{
		while (m_msgStack.Length() && m_msgStack.Top().disptime > 0.0 && (m_msgStack.Top().starttime + m_msgStack.Top().disptime) < TGO::GetTotalElapsedGameTimeWithPause())
		{
			m_msgStack.Pop();
		}
	}
}






// FUNCTION: SHH 0x10ea7350 ??1TInvitation@@QAE@XZ

// FUNCTION: SHH 0x10ea7780 ??0?$TArray@UTInvitation@@@@QAE@H@Z

// FUNCTION: SHH 0x10ea8230
// FUNCTION: SHH 0x10ea82c0

// FUNCTION: SHH 0x10ea7370 ??1?$TArray@UTInvitation@@@@UAE@XZ

// FUNCTION: SHH 0x10ea7470 ?OnHeapSwitch@?$TArray@UTInvitation@@@@UAEXXZ

// FUNCTION: SHH 0x10ea74b0 ?OnHeapReset@?$TArray@UTInvitation@@@@UAEXXZ

// FUNCTION: SHH 0x10ea7580 ??1?$TStack@UTInvitation@@@@UAE@XZ

// FUNCTION: SHH 0x10ea75b0 ?Pop@?$TStack@UTInvitation@@@@QAEXXZ

// FUNCTION: SHH 0x10ea7670 ?Top@?$TStack@UTInvitation@@@@QBEABUTInvitation@@XZ

// FUNCTION: SHH 0x10ea78a0 ?Add@?$TArray@UTInvitation@@@@QAEHABUTInvitation@@@Z

// FUNCTION: SHH 0x10ea7b10 ??$Destroy@PAUTInvitation@@@opt@@YAXPAUTInvitation@@0@Z

// FUNCTION: SHH 0x10ea7b70 ?SetLength@?$TArray@UTInvitation@@@@QAEXHABUTInvitation@@@Z

// FUNCTION: SHH 0x10ea7cf0 ?At@?$TArray@UTInvitation@@@@QBEABUTInvitation@@H@Z

// FUNCTION: SHH 0x10ea7de0 ?Erase@?$TArray@UTInvitation@@@@QAEXPAUTInvitation@@0@Z

// FUNCTION: SHH 0x10ea7ee0 ?Expand@?$TArray@UTInvitation@@@@AAEXH@Z

// FUNCTION: SHH 0x10ea7f80 ?MoveToNewBuffer@?$TArray@UTInvitation@@@@AAEXXZ

// FUNCTION: SHH 0x10ea8040 ?SetAllocLength@?$TArray@UTInvitation@@@@QAEXH@Z

// FUNCTION: SHH 0x10ea81e0 ?Allocate@?$TArray@UTInvitation@@@@CAPAUTInvitation@@H@Z

// FUNCTION: SHH 0x10ea76f0 ??_E?$TArray@UTInvitation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ea7730 ??_G?$TStack@UTInvitation@@@@UAEPAXI@Z
