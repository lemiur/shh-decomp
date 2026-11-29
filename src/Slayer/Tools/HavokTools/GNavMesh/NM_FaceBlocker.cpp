// NM_FaceBlocker.cpp -- object IDs and per-face blocker lists.
#include "nm_faceblocker.h"
#include "StdDynArray.hpp"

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


unsigned int TNMBlockerObjectMgr::GetBlockerID(IObject* pObj) // FUNCTION: SHH 0x100728f0
{
	for (int i = 0; i < m_pObjectList.Length(); ++i)
	{
		if (m_pObjectList[i] == pObj)
			return i;
	}
	return InvalidBlocker;
}


IObject* TNMBlockerObjectMgr::GetIObject(unsigned int id) // FUNCTION: SHH 0x10072950
{
	if (id >= 0 && id < m_pObjectList.Length())
		return m_pObjectList.At(id);
	return 0;
}



TNMFaceBlockerIDSet::TNMFaceBlockerIDSet() // FUNCTION: SHH 0x10072990
{
	m_blockers.Reserve(8);
}


unsigned short TNMFaceBlockerIDSet::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x100729f0
{
	unsigned short i = GetIndex(nObjID);
	if (i != InvalidIndex)
		return i;

	return m_blockers.Add(nObjID);
}


unsigned int TNMFaceBlockerIDSet::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072a30
{
	if (n < m_blockers.Length())
		return m_blockers.At(n);
	return InvalidBlocker;
}


unsigned short TNMFaceBlockerIDSet::GetIndex(unsigned int nObjID) // FUNCTION: SHH 0x10072a70
{
	for (int i = 0; i < m_blockers.Length(); ++i)
	{
		if (m_blockers[i] == nObjID)
			return i;
	}
	return InvalidIndex;
}

bool TNMFaceBlockerIDSet::IsBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ad0
{
	unsigned short i = GetIndex(nObjID);
	if (i == InvalidIndex)
		return false;

	return true;
}


void TNMFaceBlockerIDSet::ClearBlocker(unsigned char n) // STUB: SHH 0x10072b10 // The shared TArray::Remove body inlines here, while retail calls its out-of-line instance.
{
	// The original compares the byte index against the 16-bit sentinel.
	if (n == InvalidIndex)
		return;
	if (n < m_blockers.Length())
		m_blockers.Remove(n);
}



TNMFaceBlockerList::TNMFaceBlockerList() : m_pBlockerSet(0) // FUNCTION: SHH 0x10072b50
{
}

TNMFaceBlockerList::~TNMFaceBlockerList() // FUNCTION: SHH 0x10072b70
{
	delete m_pBlockerSet;
	m_pBlockerSet = 0;
}


void TNMFaceBlockerList::AddBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072bd0
{
	if (!m_pBlockerSet)
	{
		m_pBlockerSet = new TNMFaceBlockerIDSet;
	}
	// NOTE: The original saves the returned index without using it.
	unsigned short index = m_pBlockerSet->AddBlocker(nObjID);
}



unsigned int TNMFaceBlockerList::GetBlocker(unsigned char n) // FUNCTION: SHH 0x10072c70
{
	if (!m_pBlockerSet)
		return InvalidBlocker;

	return m_pBlockerSet->GetBlocker(n);
}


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


void TNMFaceBlockerList::ClearBlocker(unsigned int nObjID) // FUNCTION: SHH 0x10072ce0
{
	if (!m_pBlockerSet)
		return;

	unsigned short i = m_pBlockerSet->GetIndex(nObjID);
	if (i != InvalidIndex)
		m_pBlockerSet->ClearBlocker(i);
}




bool TNMFaceBlockerList::IsBlocked() // FUNCTION: SHH 0x10072d30
{
	if (!m_pBlockerSet)
		return false;

	return m_pBlockerSet->GetBlocker(0) != InvalidBlocker;
}

// STUB: SHH 0x10072f30 (no PDB evidence: ?SetManagedFlags@TStdContainerManaged@@UAEXG@Z) // The shared managed-flags setter emits a different body.
// FUNCTION: SHH 0x10072f70 (no PDB evidence: ?OnHeapResetComplete@TStdContainerManaged@@MAEXXZ)
// FUNCTION: SHH 0x100730c0 (no PDB evidence: ??1TArrayManaged@@UAE@XZ)
// FUNCTION: SHH 0x10072f80 ??_GTArrayManaged@@UAEPAXI@Z
// FUNCTION: SHH 0x10073510 ??_E?$TArray@I@@UAEPAXI@Z

// FUNCTION: SHH 0x10072eb0 ??0?$TArray@I@@QAE@XZ
// STUB: SHH 0x10072fd0 ??1?$TArray@I@@UAE@XZ // The unsigned array destructor differs in cleanup temporaries.
// FUNCTION: SHH 0x100730f0 ?OnHeapSwitch@?$TArray@I@@UAEXXZ
// STUB: SHH 0x10073130 ?OnHeapReset@?$TArray@I@@UAEXXZ // The unsigned array's heap reset differs in cleanup temporaries.
// STUB: SHH 0x100731f0 ?Add@?$TArray@I@@QAEHABI@Z // The unsigned array's Add expands placement and buffer access differently.
template bool TArray<unsigned int>::Remove(int);
// STUB: SHH 0x10073340 ?Remove@?$TArray@I@@QAE_NH@Z // The emitted unsigned array Remove has a different inline Erase path.
// STUB: SHH 0x100733b0 ?Add@?$TArray@PAUIObject@@@@QAEHABQAUIObject@@@Z // The object-pointer array's Add expands placement and buffer access differently.
// FUNCTION: SHH 0x10073550 ?At@?$TArray@I@@QAEAAIH@Z
// FUNCTION: SHH 0x10073640 ?Erase@?$TArray@I@@QAEXPAI0@Z
// STUB: SHH 0x10073720 ?SetAllocLength@?$TArray@I@@QAEXH@Z // The unsigned array's SetAllocLength differs in allocation and copy emission.
// FUNCTION: SHH 0x100738d0 ?Expand@?$TArray@I@@AAEXH@Z
// FUNCTION: SHH 0x10073970 ?MoveToNewBuffer@?$TArray@I@@AAEXXZ
// FUNCTION: SHH 0x10073a20 ?At@?$TArray@PAUIObject@@@@QAEAAPAUIObject@@H@Z
// FUNCTION: SHH 0x10073b10 ?Expand@?$TArray@PAUIObject@@@@AAEXH@Z
// FUNCTION: SHH 0x10073bb0 ?MoveToNewBuffer@?$TArray@PAUIObject@@@@AAEXXZ
// STUB: SHH 0x10073c60 ?Allocate@?$TArray@I@@CAPAIH@Z // The unsigned array's conditional allocator needs a separate return temporary.
// STUB: SHH 0x10073cb0 ?SetAllocLength@?$TArray@PAUIObject@@@@QAEXH@Z // The object-pointer array's SetAllocLength differs in allocation and copy emission.
// STUB: SHH 0x10073e60 ?Allocate@?$TArray@PAUIObject@@@@CAPAPAUIObject@@H@Z // The object-pointer array's conditional allocator needs a separate return temporary.
// FUNCTION: SHH 0x10073eb0 ?Erase@?$TArray@PAUIObject@@@@QAEXPAPAUIObject@@0@Z
