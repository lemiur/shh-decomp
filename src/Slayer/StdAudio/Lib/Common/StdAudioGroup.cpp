#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioEvent.h"
#include "XMLDataLoader.hpp"
#include "StdAudioDebug.h"
#include "../../StdAudioFilter.h"
using namespace StdAudio;
// include: c:\slayer\PC
namespace
{
// Inferred name for the maximum number of item IDs in a group.
const unsigned int MAX_GROUP_LENGTH = 0x100000;
}





StdAudioGroup::StdAudioGroup() // FUNCTION: SHH 0x10c3ea90
{
	m_Type = SA_ITEM_GROUP;
	m_Size = sizeof(StdAudioGroup);
}




StdAudioGroup::~StdAudioGroup() // FUNCTION: SHH 0x10c3eaf0
{
}

int StdAudioGroup::MoveToContext(StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c3eb50
{
	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{
		StdAudioProcess::MoveToContext(context, idHash);
		for (int nItem = 0, nNumItems = m_Group.Length(); nItem < nNumItems; ++nItem)
		{
			int& id = m_Group[nItem];
			pNewContext->MapUniqueId(id, idHash);
		}
	}
	return m_Id;
}






SA_ERROR StdAudioGroup::Insert(int itemToInsert) // FUNCTION: SHH 0x10c3ebe0
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
	{
		Unlock();
		return SA_ERROR_GROUP_FULL;
	}

	m_Group.Add(itemToInsert);
	Unlock();
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::InsertLockless(int itemToInsert) // FUNCTION: SHH 0x10c3ec50
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert);
	return SA_ERROR_OK;
}


SA_ERROR StdAudioGroup::Insert(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c3eca0
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
	{
		Unlock();
		return SA_ERROR_GROUP_FULL;
	}

	m_Group.Add(itemToInsert->m_Id);
	Unlock();
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::InsertLockless(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c3ed10
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert->m_Id);
	return SA_ERROR_OK;
}



SA_ERROR StdAudioGroup::Remove(int itemToRemove) // FUNCTION: SHH 0x10c3ed60
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.RemoveItem(itemToRemove))
	{
		Unlock();
		return SA_ERROR_OK;
	}
	Unlock();
	return SA_ERROR_NOT_FOUND;
}




SA_ERROR StdAudioGroup::Purge() // FUNCTION: SHH 0x10c3edc0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	m_Group.Clear();
	Unlock();
	return SA_ERROR_OK;
}


SA_ERROR StdAudioGroup::PurgeLockless() // FUNCTION: SHH 0x10c3ee00
{
	m_Group.Clear();
	return SA_ERROR_OK;
}

SA_ERROR StdAudioGroup::RemoveLockless(int itemToRemove) // FUNCTION: SHH 0x10c3ee20
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	m_Group.RemoveItem(itemToRemove);
	// BUG: Retail reports failure even after removing an item.
	return SA_ERROR_NOT_FOUND;
}


SA_ERROR StdAudioGroup::Remove(StdAudioItem* itemToRemove) // FUNCTION: SHH 0x10c3ee50
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.RemoveItem(itemToRemove->m_Id))
	{
		Unlock();
		return SA_ERROR_OK;
	}
	Unlock();
	return SA_ERROR_NOT_FOUND;
}




int StdAudioGroup::Get(int index) // FUNCTION: SHH 0x10c3eeb0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (index < 0 || index >= m_Group.Length())
	{
		Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	int result = m_Group.At(index);
	Unlock();
	return result;
}




int StdAudioGroup::GetLockless(int index) // FUNCTION: SHH 0x10c3ef20
{
	if (index < 0 || index >= m_Group.Length())
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(index);
	return result;
}



int StdAudioGroup::GetFirstLockless() // FUNCTION: SHH 0x10c3ef70
{
	if (m_Group.Length() < 1)
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(0);
	return result;
}



int StdAudioGroup::GetFirst() // FUNCTION: SHH 0x10c3efb0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	if (m_Group.Length() < 1)
	{
		Unlock();
		return SA_ERROR_NOT_AN_ITEM;
	}
	int result = m_Group.At(0);
	Unlock();
	return result;
}




SA_ERROR StdAudioGroup::Sort() // FUNCTION: SHH 0x10c3f010
{
	m_Group.QuickSort();
	return SA_ERROR_OK;
}


int StdAudioGroup::Find(const int idToFind) // FUNCTION: SHH 0x10c3f030
{
	int id = StdAudioItem::Find(idToFind);
	if (!IsError(id))
	{
		Unlock();
		return id;
	}

	StdAudioItem* pItem;
	unsigned int nLength = m_Group.Length();
	for (unsigned int t = 0; t < nLength; ++t)
	{
		pItem = LockTurn<StdAudioItem>(m_Group.At(t));
		if (IsError(pItem))
			continue;
		id = pItem->Find(idToFind);
		if (IsError(id))
		{
			pItem->Unlock();
			continue;
		}
		pItem->Unlock();
		return id;
	}

	return SA_ERROR_NOT_FOUND;
}








int StdAudioGroup::Find(const StdAudioString nameToFind) // FUNCTION: SHH 0x10c3f140
{
	int id = StdAudioItem::Find(nameToFind);
	if (!IsError(id))
	{
		Unlock();
		return id;
	}

	StdAudioItem* pItem;
	unsigned int nLength = m_Group.Length();
	for (unsigned int t = 0; t < nLength; ++t)
	{
		pItem = LockTurn<StdAudioItem>(m_Group.At(t));
		if (IsError(pItem))
			continue;
		id = pItem->Find(nameToFind);
		if (IsError(id))
		{
			pItem->Unlock();
			continue;
		}
		pItem->Unlock();
		return id;
	}

	Unlock();
	return SA_ERROR_NOT_FOUND;
}








bool StdAudioGroup::ContainsLockless(int id) // FUNCTION: SHH 0x10c3f2e0
{
	return m_Group.Contains(id);
}

int StdAudioGroup::operator[](int index) // FUNCTION: SHH 0x10c3f300
{
	return Get(index);
}

SA_ERROR StdAudioGroup::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c3f320
{
	return SA_ERROR_OK;
}



unsigned int StdAudioGroup::Length() // FUNCTION: SHH 0x10c3f330
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	unsigned int result = m_Group.Length();
	Unlock();
	return result;
}



unsigned int StdAudioGroup::LengthLockless() // FUNCTION: SHH 0x10c3f370
{
	unsigned int result = m_Group.Length();
	return result;
}




SA_ERROR StdAudioGroup::EnqueueEventToChildren(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c3f390
{
	int id;
	unsigned int nLength;
	SA_ERROR result;
	if (!m_bIsAttached)
	{
		SA_ERROR result = Attach();
		if (IsError(result))
			return result;
	}

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_EVENT_GROUP_FULL;
		StdAudioEvent* pNewEvent = m_pContext->GetFreeEvent();
		if (IsError(pNewEvent))
		{
			pProcess->Unlock();















			STDAUDIO_DEBUG("Group cannot get free event to duplicate for children");


			return SA_ERROR_EVENT_GROUP_FULL;
		}
		pNewEvent->m_bActive = theEvent.m_bActive;
		pNewEvent->m_Callback = theEvent.m_Callback;
		pNewEvent->m_CallbackParameter = theEvent.m_CallbackParameter;
		pNewEvent->m_DispatchTime = theEvent.m_DispatchTime;
		pNewEvent->m_EventType = theEvent.m_EventType;
		pNewEvent->m_Process = theEvent.m_Process;
		result = pProcess->EnqueueEvent(*pNewEvent);
		pProcess->SetParent(this);
		pProcess->Unlock();
		if (IsError(result))
			break;
	}
	return result;
}









SA_ERROR StdAudioGroup::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c3f570
{
	SA_ERROR result = EnqueueEventToChildren(theEvent);
	m_pContext->ReleaseEvent(&theEvent);
	m_bEventsEnqueuedLastTick.Set(false);
	return result;
}








SA_ERROR StdAudioGroup::Attach() // FUNCTION: SHH 0x10c3f5c0
{
	int id;
	unsigned int nLength;
	SA_ERROR result;
	SA_ERROR eLast = SA_ERROR_OK;

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
			return SA_ERROR_CANNOT_ATTACH;
		if (pProcess->m_bIsProcess)
			result = pProcess->Attach();
		// Retail checks the previous result for a non-process item.
		if (IsError(result))
			eLast = result;

		pProcess->Unlock();
	}
	if (IsError(eLast))
		return eLast;
	return StdAudioProcess::Attach();
}














SA_ERROR StdAudioGroup::AttachTo(int idDownstreamProcess) // FUNCTION: SHH 0x10c3f6c0
{
	int id;
	unsigned int nLength;
	SA_ERROR result = SA_ERROR_OK;
	SA_ERROR eLast = result;

	nLength = LengthLockless();
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		if (IsError(pProcess))
		{
			eLast = SA_ERROR_CANNOT_ATTACH;
			continue;
		}
		if (pProcess->m_bIsProcess)
			result = pProcess->AttachTo(idDownstreamProcess);
		if (IsError(result))
			eLast = result;


		pProcess->Unlock();
	}
	if (IsError(eLast))
		return eLast;
	return StdAudioProcess::Attach();
}













SA_ERROR StdAudioGroup::Detach() // FUNCTION: SHH 0x10c3f7d0
{
	int id;
	unsigned int nLength = LengthLockless();
	SA_ERROR result;
	if (!nLength)
		return SA_ERROR_OK;

	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioProcess* pProcess = LockTurn<StdAudioProcess>(id);
		StdAudioItem* pItem = pProcess; // unused: retail keeps the store
		if (IsError(pProcess))
			return SA_ERROR_CANNOT_ATTACH;

		if (pProcess->m_bIsProcess)
			result = pProcess->Detach();
		pProcess->Unlock();
		if (IsError(result))
			break;
	}
	return StdAudioProcess::Detach();
}








SA_ERROR StdAudioGroup::DeleteDependents() // FUNCTION: SHH 0x10c3f8b0
{
	int id;
	unsigned int nLength = LengthLockless();
	for (int t = 0; t < nLength; ++t)
	{
		id = GetLockless(t);
		StdAudioItem* pItem = LockTurn<StdAudioProcess>(id);
		if (!IsError(pItem))
		{
			if (id != pItem->m_Id)








				STDAUDIO_DEBUG("Incorrect id lookup -- hash table corrupted?!");
			SA_ERROR result = pItem->DeleteDependents();
			if (result == SA_INFORMATION_ALREADY_INITIALIZED)
			{
				pItem->Unlock();
				return SA_ERROR_OK;
			}
			delete pItem;
		}
	}
	m_Group.Clear();
	return SA_ERROR_OK;
}



void StdAudioGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c3f9e0
{
	int nItems = m_Group.Length();
	StdAudioProcess::XML_Serialize(f);
	f.XML_Attr("Length", nItems);
	TArray<int> tempArray;
	m_Group.ToTArray(tempArray);
	f.XML_ChildValueList("GroupEntry", tempArray);
	m_Group.FromTArray(tempArray);
}




// FUNCTION: SHH 0x10c40010 ??_EStdAudioGroup@StdAudio@@UAEPAXI@Z
// Verify the compiler-generated deleting destructor with the group vtable.

// FUNCTION: SHH 0x10c40050 ??$XML_ChildValueList@H@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@H@@@Z

template void TXMLPropertyFormatter::XML_ChildValueList<int>(char const*, TArray<int>&);
// Needs the XML formatter value-list template.

// FUNCTION: SHH 0x10c401a0 ??$XML_ChildValueList@H@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z
template void TXMLPropertyTextStreamReader::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML text-reader value-list template.

// FUNCTION: SHH 0x10c403a0 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z
template void TXMLPropertyBinaryStreamReader::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML binary-reader value-list template.

// FUNCTION: SHH 0x10c40450 ??$XML_ChildValueList@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z
template void TXMLPropertyTextStreamWriter::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML text-writer value-list template.

// FUNCTION: SHH 0x10c40620 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z
template void TXMLPropertyBinaryStreamWriter::XML_ChildValueList<int>(TXMLPropertyFormatter&, char const*, TArray<int>&);
// Needs the XML binary-writer value-list template.

// FUNCTION: SHH 0x10c3faa0 static ValidateName
// Needs the Standard XML name validator at its original header path.
