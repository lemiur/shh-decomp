#include "SHV_TInvitationManager.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"

TInvitationManager::TInvitationManager() // FUNCTION: SHH 0x10ea6c00
{
}

TInvitationManager::~TInvitationManager() // FUNCTION: SHH 0x10ea6c30
{
	RemoveAll();
}

void TInvitationManager::Push(TIDString, float) // STUB: SHH 0x10ea6c90
{
	// Pending the duplicate-message handling and display timing.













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








void TInvitationManager::RemoveTopItemFromDisplay() // STUB: SHH 0x10ea6e30
{
	// Pending the UI call that clears the invitation prompt.










}

void TInvitationManager::DisplayTopItem() // STUB: SHH 0x10ea6f00
{
	// Pending the UI call that displays the invitation prompt.

















}

bool TInvitationManager::PushingTheSameTIDTwice(TIDString) // STUB: SHH 0x10ea7050
{
	// Pending the invitation message comparison and duplicate timing.
	return false;





}

void TInvitationManager::RemoveExpiredItems() // STUB: SHH 0x10ea7150
{
	// Pending the top-entry expiry and timing checks.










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
