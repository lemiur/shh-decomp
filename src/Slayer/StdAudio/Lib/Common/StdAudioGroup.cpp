#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include "StdAudioContext.h"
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




// Starts as an empty group.
StdAudioGroup::StdAudioGroup() // FUNCTION: SHH 0x10c3ea90
{
	m_Type = SA_ITEM_GROUP;
	m_Size = sizeof(StdAudioGroup);
}



// Drops the list of IDs. The items in the group stay alive; DeleteDependents() is the call that deletes them.
StdAudioGroup::~StdAudioGroup() // FUNCTION: SHH 0x10c3eaf0
{
}
// Moves the group to another context and translates the IDs in its list. The items don't move with it.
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




// Adds an item's ID to the end of the group. Fails if the ID is 0, the group is locked or the group is full. An
// ID that is already in the group is added again.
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

// Adds an item's ID without locking the group, for callers that already hold the lock. Fails if the ID is 0 or
// the group is full.
SA_ERROR StdAudioGroup::InsertLockless(int itemToInsert) // FUNCTION: SHH 0x10c3ec50
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert);
	return SA_ERROR_OK;
}

// Adds an item by its ID. Fails if the item is null, or if the group is locked or full.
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

// Adds an item by its ID without locking the group, for callers that already hold the lock. Fails if the item
// is null or the group is full.
SA_ERROR StdAudioGroup::InsertLockless(StdAudioItem* itemToInsert) // FUNCTION: SHH 0x10c3ed10
{
	if (!itemToInsert)
		return SA_ERROR_NOT_AN_ITEM;

	if (m_Group.Length() >= MAX_GROUP_LENGTH)
		return SA_ERROR_GROUP_FULL;

	m_Group.Add(itemToInsert->m_Id);
	return SA_ERROR_OK;
}

// Removes an ID from the group; the item itself stays alive. Returns an error if the ID is not in the group or
// the group is locked.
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



// Empties the group; the items themselves stay alive. Fails if the group is locked.
SA_ERROR StdAudioGroup::Purge() // FUNCTION: SHH 0x10c3edc0
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	m_Group.Clear();
	Unlock();
	return SA_ERROR_OK;
}

// Empties the group without locking it, for callers that already hold the lock.
SA_ERROR StdAudioGroup::PurgeLockless() // FUNCTION: SHH 0x10c3ee00
{
	m_Group.Clear();
	return SA_ERROR_OK;
}
// Removes an ID without locking the group. Always returns an error code, even if the ID was removed.
SA_ERROR StdAudioGroup::RemoveLockless(int itemToRemove) // FUNCTION: SHH 0x10c3ee20
{
	if (!itemToRemove)
		return SA_ERROR_NOT_AN_ITEM;
	m_Group.RemoveItem(itemToRemove);
	// BUG: Retail reports failure even after removing an item.
	return SA_ERROR_NOT_FOUND;
}

// Removes an item from the group without deleting it. Fails if it is not in the group or the group is locked.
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



// Returns the item ID at this index. Returns an error code if the index is out of range or the group is locked.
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



// Returns the item ID at this index without locking the group, or an error code if the index is out of range.
int StdAudioGroup::GetLockless(int index) // FUNCTION: SHH 0x10c3ef20
{
	if (index < 0 || index >= m_Group.Length())
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(index);
	return result;
}


// Returns the first item ID without locking the group, or an error code if the group is empty.
int StdAudioGroup::GetFirstLockless() // FUNCTION: SHH 0x10c3ef70
{
	if (m_Group.Length() < 1)
		return SA_ERROR_NOT_AN_ITEM;
	int result = m_Group.At(0);
	return result;
}


// Returns the first item ID, or an error code if the group is empty or locked.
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



// Sorts the item IDs in ascending order. Doesn't lock the group.
SA_ERROR StdAudioGroup::Sort() // FUNCTION: SHH 0x10c3f010
{
	m_Group.QuickSort();
	return SA_ERROR_OK;
}

// Returns the ID if it belongs to the group or to an item in it, at any depth, or else an error code.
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





// Returns the ID of the group itself or of the first item in it, at any depth, that has this name, or else an
// error code. Unlocks the group if the name is its own or is not found, although only the caller can have
// locked it.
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







// Returns true if this ID is in the group's own list. Items of groups inside the group don't count.
bool StdAudioGroup::ContainsLockless(int id) // FUNCTION: SHH 0x10c3f2e0
{
	return m_Group.Contains(id);
}
// Same as Get(): returns the item ID at this index, or an error code.
int StdAudioGroup::operator[](int index) // FUNCTION: SHH 0x10c3f300
{
	return Get(index);
}
// Does nothing; a group makes no sound of its own.
SA_ERROR StdAudioGroup::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c3f320
{
	return SA_ERROR_OK;
}


// Returns the number of items, or an error code if the group is locked.
unsigned int StdAudioGroup::Length() // FUNCTION: SHH 0x10c3f330
{
	if (Lock() != SA_ERROR_OK)
		return SA_ERROR_CANNOT_LOCK;
	unsigned int result = m_Group.Length();
	Unlock();
	return result;
}


// Returns the number of items without locking the group.
unsigned int StdAudioGroup::LengthLockless() // FUNCTION: SHH 0x10c3f370
{
	unsigned int result = m_Group.Length();
	return result;
}

// Sends a copy of the event to each item in the group, in order. Items that are timelines, such as cues and
// players, also get the group as their parent. Attaches the group first if needed. Stops with an error at the
// first item that can't take the event.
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







// Passes the event on to the items in the group and gives the original back to the event pool. The group itself
// doesn't react to events.
SA_ERROR StdAudioGroup::EnqueueEvent(StdAudioEvent& theEvent) // FUNCTION: SHH 0x10c3f570
{
	SA_ERROR result = EnqueueEventToChildren(theEvent);
	m_pContext->ReleaseEvent(&theEvent);
	m_bEventsEnqueuedLastTick.Set(false);
	return result;
}






// Attaches every process in the group and, if none of them fails, the group itself. An empty group returns OK
// without being attached. If an item can't be found, the rest is skipped.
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












// Connects the output of every process in the group to the given process and, if none of them fails, marks the
// group as attached. An empty group returns OK without being attached.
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










// Detaches the processes in the group and then the group itself. Stops with the processes at the first one that
// returns a status code, even if it only was not attached. If an item can't be found, returns an error and the
// group itself stays attached. An empty group returns OK without being detached.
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





// Deletes the items in the group, each with its own dependents, and empties the group. If a player has to wait
// for the file thread before it can be deleted, stops there and leaves it and the rest of the group alone, but
// still returns OK.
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

// Reads or writes the settings of the base process and the list of item IDs. The items themselves are not
// included.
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


// Needs the XML formatter value-list template.

// FUNCTION: SHH 0x10c401a0 ??$XML_ChildValueList@H@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z

// Needs the XML text-reader value-list template.

// FUNCTION: SHH 0x10c403a0 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z

// Needs the XML binary-reader value-list template.

// FUNCTION: SHH 0x10c40450 ??$XML_ChildValueList@H@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z

// Needs the XML text-writer value-list template.

// FUNCTION: SHH 0x10c40620 ??$XML_ChildValueList@H@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@H@@@Z

// Needs the XML binary-writer value-list template.

// FUNCTION: SHH 0x10c3faa0 static ValidateName
// Needs the Standard XML name validator at its original header path.
