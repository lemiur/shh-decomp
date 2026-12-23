// NM_FaceBlocker.cpp -- object IDs and per-face blocker lists.
#include "nm_faceblocker.h"
#include "StdDynArray.hpp"
#include <exception>
namespace { const unsigned int InvalidBlocker = -1; const unsigned short InvalidIndex = 0xffff; }
unsigned int TNMBlockerObjectMgr::RegisterBlocker(IObject* pObj) // FUNCTION: SHH 0x10072820
{
	unsigned int id = GetBlockerID(pObj);
	if (id != InvalidBlocker)
		return id;

	if (m_nFreeCount > 0)
	{
		id = GetBlockerID(0);
		if (id != InvalidBlocker)
		{
			m_pObjectList[id] = pObj;
			--m_nFreeCount;
			return id;
		}
	}

	return m_pObjectList.Add(pObj);
}

// Frees an object's blocker ID, so that another object can get it. Unknown IDs are ignored.
void TNMBlockerObjectMgr::UnregisterBlocker(unsigned int id) // FUNCTION: SHH 0x100728a0
{
	if (id == InvalidBlocker)
		return;

	if (id >= 0 && id < m_pObjectList.Length())
	{
		m_pObjectList[id] = 0;
		++m_nFreeCount;
	}
}

// Returns the blocker ID of an object, or -1 if it has none. Passing 0 looks for a freed ID.
unsigned int TNMBlockerObjectMgr::GetBlockerID(IObject* pObj) // FUNCTION: SHH 0x100728f0
{
	for (int i = 0; i < m_pObjectList.Length(); ++i)
	{
		if (m_pObjectList[i] == pObj)
			return i;
	}
	return InvalidBlocker;
}

// Returns the object with this blocker ID, or 0 when the ID is free or out of range.
IObject* TNMBlockerObjectMgr::GetIObject(unsigned int id) // FUNCTION: SHH 0x10072950
{
	if (id >= 0 && id < m_pObjectList.Length())
		return m_pObjectList.At(id);
	return 0;
}


// Starts empty, with room reserved for 8 blockers.
TNMFaceBlockerIDSet::TNMFaceBlockerIDSet() // FUNCTION: SHH 0x10072990
{
	m_blockers.Reserve(8);
}

// Adds an object ID unless the set already has it, and returns its position in the set.
unsigned short TNMFaceBlockerIDSet::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x100729f0
{
	unsigned short i = GetIndex(nObjID);
	if (i != InvalidIndex)
		return i;

	return m_blockers.Add(nObjID);
}

// Returns the n-th blocker ID, or -1 when there are fewer.
unsigned int TNMFaceBlockerIDSet::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072a30
{
	if (n < m_blockers.Length())
		return m_blockers.At(n);
	return InvalidBlocker;
}

// Returns the position of an object ID in the set, or 0xffff when it is not there.
unsigned short TNMFaceBlockerIDSet::GetIndex(unsigned int nObjID) // FUNCTION: SHH 0x10072a70
{
	for (int i = 0; i < m_blockers.Length(); ++i)
	{
		if (m_blockers[i] == nObjID)
			return i;
	}
	return InvalidIndex;
}
// Returns true when the set contains this object ID.
bool TNMFaceBlockerIDSet::IsBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ad0
{
	unsigned short i = GetIndex(nObjID);
	if (i == InvalidIndex)
		return false;

	return true;
}

// Removes the n-th blocker from the set. Does nothing when there are fewer.
void TNMFaceBlockerIDSet::ClearBlocker(unsigned char n) // FUNCTION: SHH 0x10072b10
{
	// The original compares the byte index against the 16-bit sentinel.
	if (n == InvalidIndex)
		return;
	if (n < m_blockers.Length())
		m_blockers.Remove(n);
}


// Starts unblocked; the blocker set is only created with the first blocker.
TNMFaceBlockerList::TNMFaceBlockerList() : m_pBlockerSet(0) // FUNCTION: SHH 0x10072b50
{
}
// Frees the blocker set, if one was ever created.
TNMFaceBlockerList::~TNMFaceBlockerList() // FUNCTION: SHH 0x10072b70
{
	delete m_pBlockerSet;
	m_pBlockerSet = 0;
}

// Marks the face as blocked by this object. The same object is only listed once.
void TNMFaceBlockerList::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072bd0
{
	if (!m_pBlockerSet)
	{
		m_pBlockerSet = new TNMFaceBlockerIDSet;
	}
	// NOTE: The original saves the returned index without using it.
	unsigned short index = m_pBlockerSet->AddBlocker(nObjID);
}


// Returns the ID of the n-th object that blocks the face, or -1.
unsigned int TNMFaceBlockerList::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072c70
{
	if (!m_pBlockerSet)
		return InvalidBlocker;

	return m_pBlockerSet->GetBlocker(n);
}

// Returns true when this object is one of those that block the face.
bool TNMFaceBlockerList::IsBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ca0
{
	if (!m_pBlockerSet)
		return false;

	unsigned short i = m_pBlockerSet->GetIndex(nObjID);
	if (i != InvalidIndex)
		return true;
	else
		return false;
}

// Takes an object off the list. Other objects may still block the face.
void TNMFaceBlockerList::ClearBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ce0
{
	if (!m_pBlockerSet)
		return;

	unsigned short i = m_pBlockerSet->GetIndex(nObjID);
	if (i != InvalidIndex)
		m_pBlockerSet->ClearBlocker(i);
}



// Returns true when at least one object blocks the face.
bool TNMFaceBlockerList::IsBlocked() // FUNCTION: SHH 0x10072d30
{
	if (!m_pBlockerSet)
		return false;

	return m_pBlockerSet->GetBlocker(0) != InvalidBlocker;
}

// FUNCTION: SHH 0x10072f30 ?SetManagedFlags@TStdContainerManaged@@UAEXG@Z
// FUNCTION: SHH 0x10072f70 (no PDB evidence: ?OnHeapResetComplete@TStdContainerManaged@@MAEXXZ)
// FUNCTION: SHH 0x100730c0 (no PDB evidence: ??1TArrayManaged@@UAE@XZ)
// FUNCTION: SHH 0x10072f80 ??_GTArrayManaged@@UAEPAXI@Z
// FUNCTION: SHH 0x10073510 ??_E?$TArray@I@@UAEPAXI@Z

// FUNCTION: SHH 0x10072eb0 ??0?$TArray@I@@QAE@XZ
// FUNCTION: SHH 0x10072fd0 ??1?$TArray@I@@UAE@XZ
// FUNCTION: SHH 0x100730f0 ?OnHeapSwitch@?$TArray@I@@UAEXXZ
// FUNCTION: SHH 0x10073130 ?OnHeapReset@?$TArray@I@@UAEXXZ
// FUNCTION: SHH 0x100731f0 ?Add@?$TArray@I@@QAEHABI@Z

// FUNCTION: SHH 0x10073340 ?Remove@?$TArray@I@@QAE_NH@Z
// FUNCTION: SHH 0x100733b0 ?Add@?$TArray@PAUIObject@@@@QAEHABQAUIObject@@@Z
// FUNCTION: SHH 0x10073550 ?At@?$TArray@I@@QAEAAIH@Z
// FUNCTION: SHH 0x10073640 ?Erase@?$TArray@I@@QAEXPAI0@Z
// FUNCTION: SHH 0x10073720 ?SetAllocLength@?$TArray@I@@QAEXH@Z
// FUNCTION: SHH 0x100738d0 ?Expand@?$TArray@I@@AAEXH@Z
// FUNCTION: SHH 0x10073970 ?MoveToNewBuffer@?$TArray@I@@AAEXXZ
// FUNCTION: SHH 0x10073a20 ?At@?$TArray@PAUIObject@@@@QAEAAPAUIObject@@H@Z
// FUNCTION: SHH 0x10073b10 ?Expand@?$TArray@PAUIObject@@@@AAEXH@Z
// FUNCTION: SHH 0x10073bb0 ?MoveToNewBuffer@?$TArray@PAUIObject@@@@AAEXXZ
// FUNCTION: SHH 0x10073c60 ?Allocate@?$TArray@I@@CAPAIH@Z
// FUNCTION: SHH 0x10073cb0 ?SetAllocLength@?$TArray@PAUIObject@@@@QAEXH@Z
// FUNCTION: SHH 0x10073e60 ?Allocate@?$TArray@PAUIObject@@@@CAPAPAUIObject@@H@Z
// FUNCTION: SHH 0x10073eb0 ?Erase@?$TArray@PAUIObject@@@@QAEXPAPAUIObject@@0@Z
