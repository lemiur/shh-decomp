#include "SHV_TInvitationManager.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
TInvitationManager::TInvitationManager() // FUNCTION: SHH 0x10ea6c00
{
}

TInvitationManager::~TInvitationManager() // FUNCTION: SHH 0x10ea6c30
{
	RemoveAll();
}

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

void TInvitationManager::Pop() // FUNCTION: SHH 0x10ea6db0
{
	if (!m_msgStack.Length())
		return;


	RemoveTopItemFromDisplay();
	m_msgStack.Pop();
	RemoveExpiredItems();
	DisplayTopItem();



}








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

void TInvitationManager::DisplayTopItem() // STUB: SHH 0x10ea6f00 // FRAME -4 (0x68 vs 0x6c), code exact: the first of the five declined Top() trials skips its nested At (TErrorString temp) while the other four try it; retail reserves it at all five. Neutral IL in the caller, TArray<T>::At/IsEmpty spellings in Top and the X360 StdStack.h layout (IsEmpty/Length multi-line, Length after Top) change nothing. // /Ob1 probe: frame 0x68 vs retail 0x6c; retail frame with 64 more caller statements first in the body (+64 caller IL)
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

bool TInvitationManager::PushingTheSameTIDTwice(TIDString newmsg) // FUNCTION: SHH 0x10ea7050
{
	if (m_msgStack.Length())
	{

		if (newmsg == m_msgStack.Top().msg)
			return true;
	}
	return false;
}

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

void TInvitationManager::RemoveAll() // FUNCTION: SHH 0x10ea6df0
{
	int nRemaining = 10;
	while (m_msgStack.Length() && nRemaining > 0) { m_msgStack.Pop(); --nRemaining; }
}
// FUNCTION: SHH 0x10ea7350 ??1TInvitation@@QAE@XZ

// FUNCTION: SHH 0x10ea7780 ??0?$TArray@UTInvitation@@@@QAE@H@Z
template TArray<TInvitation>::TArray(int);
// FUNCTION: SHH 0x10ea8230
// FUNCTION: SHH 0x10ea82c0

// FUNCTION: SHH 0x10ea7370 ??1?$TArray@UTInvitation@@@@UAE@XZ
template TArray<TInvitation>::~TArray();
// FUNCTION: SHH 0x10ea7470 ?OnHeapSwitch@?$TArray@UTInvitation@@@@UAEXXZ
template void TArray<TInvitation>::OnHeapSwitch();
// FUNCTION: SHH 0x10ea74b0 ?OnHeapReset@?$TArray@UTInvitation@@@@UAEXXZ
template void TArray<TInvitation>::OnHeapReset();
// FUNCTION: SHH 0x10ea7580 ??1?$TStack@UTInvitation@@@@UAE@XZ
template TStack<TInvitation>::~TStack();
// FUNCTION: SHH 0x10ea75b0 ?Pop@?$TStack@UTInvitation@@@@QAEXXZ
template void TStack<TInvitation>::Pop();
// FUNCTION: SHH 0x10ea7670 ?Top@?$TStack@UTInvitation@@@@QBEABUTInvitation@@XZ
template TInvitation const& TStack<TInvitation>::Top() const;
// FUNCTION: SHH 0x10ea78a0 ?Add@?$TArray@UTInvitation@@@@QAEHABUTInvitation@@@Z
template int TArray<TInvitation>::Add(TInvitation const&);
// FUNCTION: SHH 0x10ea7b10 ??$Destroy@PAUTInvitation@@@opt@@YAXPAUTInvitation@@0@Z
template void opt::Destroy<TInvitation*>(TInvitation*, TInvitation*);
// FUNCTION: SHH 0x10ea7b70 ?SetLength@?$TArray@UTInvitation@@@@QAEXHABUTInvitation@@@Z
template void TArray<TInvitation>::SetLength(int, TInvitation const&);
// FUNCTION: SHH 0x10ea7cf0 ?At@?$TArray@UTInvitation@@@@QBEABUTInvitation@@H@Z
template TInvitation const& TArray<TInvitation>::At(int) const;
// FUNCTION: SHH 0x10ea7de0 ?Erase@?$TArray@UTInvitation@@@@QAEXPAUTInvitation@@0@Z
template void TArray<TInvitation>::Erase(TInvitation*, TInvitation*);
// FUNCTION: SHH 0x10ea7ee0 ?Expand@?$TArray@UTInvitation@@@@AAEXH@Z
template void TArray<TInvitation>::Expand(int);
// FUNCTION: SHH 0x10ea7f80 ?MoveToNewBuffer@?$TArray@UTInvitation@@@@AAEXXZ
template void TArray<TInvitation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ea8040 ?SetAllocLength@?$TArray@UTInvitation@@@@QAEXH@Z
template void TArray<TInvitation>::SetAllocLength(int);
// FUNCTION: SHH 0x10ea81e0 ?Allocate@?$TArray@UTInvitation@@@@CAPAUTInvitation@@H@Z
template TInvitation* TArray<TInvitation>::Allocate(int);
// FUNCTION: SHH 0x10ea76f0 ??_E?$TArray@UTInvitation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ea7730 ??_G?$TStack@UTInvitation@@@@UAEPAXI@Z
