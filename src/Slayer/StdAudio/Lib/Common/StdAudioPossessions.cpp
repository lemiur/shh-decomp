#include "../../StdAudioGroup.h"

















StdAudio::StdAudioPossessions::StdAudioPossessions() // FUNCTION: SHH 0x10c533c0
{
	m_Type = SA_ITEM_POSSESSIONS;
	m_bSerializeInContext = false;
	m_bSerializeAsGroup = false;
	m_Size = sizeof(StdAudioPossessions);
}

StdAudio::StdAudioPossessions::~StdAudioPossessions() // FUNCTION: SHH 0x10c53410
{
	StdAudioArray<StdAudioItem*> items;
	FillLockedPtrArray(items);
	for (unsigned int i = 0; i < items.Length(); i++)
		delete items[i];
	items.Clear();



}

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





void StdAudio::StdAudioPossessions::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10c535e0
{
	if (m_bSerializeAsGroup)
		StdAudioGroup::XML_Serialize(f);
	// The possession list still needs the Standard XML formatter and array API.


















}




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





// void StdAudio::StdAudioPossessions::FillLockedPtrArray(StdAudio::StdAudioArray<StdAudio::StdAudioItem *>& itemList) // STUB: SHH 0x10c53830
// The bounded lock retry path needs StdAudioContext::IsDying.













// Compiler-generated in this object:
// FUNCTION: SHH 0x10c53b00 ??_EStdAudioPossessions@StdAudio@@UAEPAXI@Z
