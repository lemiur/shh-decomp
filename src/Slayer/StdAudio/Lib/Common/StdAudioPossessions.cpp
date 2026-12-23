#include "../../StdAudioGroup.h"
#include <TXMLPropertyFormatter.hpp>
#include <StdDynArray.hpp>
#include "StdAudioFactory.h"
#include "StdAudioContext.h"
#include "../../StdAudioFilter.h"
#include "XMLHeader.h"










// Starts an empty group of owned items. It is saved along with its owner, not separately with the context.
StdAudio::StdAudioPossessions::StdAudioPossessions() // FUNCTION: SHH 0x10c533c0
{
	m_Type = SA_ITEM_POSSESSIONS;
	m_bSerializeInContext = false;
	m_bSerializeAsGroup = false;
	m_Size = sizeof(StdAudioPossessions);
}
// Deletes all items that the process owned, such as its plugs, patches and event queue.
StdAudio::StdAudioPossessions::~StdAudioPossessions() // FUNCTION: SHH 0x10c53410
{
	StdAudioArray<StdAudioItem*> items;
	FillLockedPtrArray(items);
	for (unsigned int i = 0; i < items.Length(); i++)
		delete items[i];
	items.Clear();



}
// Moves the group and all items in it to another audio context.
int StdAudio::StdAudioPossessions::MoveToContext(StdAudio::StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c534f0
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioArray<StdAudioItem*> itemList;
		FillPtrArray(itemList);
		StdAudioGroup::MoveToContext(context, idHash);
		for (int nItem = 0, nNumItems = itemList.Length(); nItem < nNumItems; nItem++)
		{
			StdAudioItem* pItem = itemList[nItem];
			pItem->MoveToContext(context, idHash);
		}
	}
	return m_Id;















}




// Serializes the group, followed by each owned item in full.
void StdAudio::StdAudioPossessions::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c535e0
{
	StdAudioGroup::XML_Serialize(f);

	TArray<StdAudioItem*> itemListTArray;

	StdAudioArray<StdAudioItem*> itemListStdAudioArray;
	if (!f.XML_IsReading())
		FillPtrArray(itemListStdAudioArray);


	itemListTArray.Reserve(itemListStdAudioArray.Length());

	for (unsigned int i = 0; i < itemListStdAudioArray.Length(); ++i)
		itemListTArray[i] = itemListStdAudioArray[i];

	f.XML_ElementInstanceList(StdAudioController(), itemListTArray, 0x100000);

	itemListStdAudioArray.Clear();
	itemListStdAudioArray.Reserve(itemListTArray.Length());

	for (int i = 0; i < itemListTArray.Length(); ++i)
		itemListStdAudioArray[i] = itemListTArray[i];
}



// Collects pointers to the owned items and leaves the items unlocked. Items that cannot be locked are skipped.
void StdAudio::StdAudioPossessions::FillPtrArray(StdAudio::StdAudioArray<StdAudio::StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c53790
{
	int nNumItems = LengthLockless();
	itemList.Reserve(nNumItems);
	for (int nItem = 0; nItem < nNumItems; ++nItem)
	{
		StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem));
		if (!IsError(pItem))
		{
			itemList.Add(pItem);
			pItem->Unlock();
		}
	}
}



// Collects pointers to the owned items and keeps the items locked. While the context is shutting down, it gives
// up on a locked item after 16384 tries instead of waiting forever.
void StdAudio::StdAudioPossessions::FillLockedPtrArray(StdAudio::StdAudioArray<StdAudio::StdAudioItem*>& itemList) // FUNCTION: SHH 0x10c53830
{
	int nNumItems = LengthLockless();
	itemList.Reserve(nNumItems);
	if (m_pContext->IsDying())
	{
		for (int nItem = 0; nItem < nNumItems; ++nItem)
		{
			StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem), 0x4000);
			if (!IsError(pItem))
				itemList.Add(pItem);
		}
	}
	else
	{
		for (int nItem = 0; nItem < nNumItems; ++nItem)
		{
			StdAudioItem* pItem = LockTurn<StdAudioItem>(GetLockless(nItem));
			if (!IsError(pItem))
				itemList.Add(pItem);
		}
	}
}// Compiler-generated in this object:
// FUNCTION: SHH 0x10c53b00 ??_EStdAudioPossessions@StdAudio@@UAEPAXI@Z
