#include "StdContainerManager.h"
#include "StdCriticalSection.h"
#include "StdMemory.h"
#include <exception>
// GLOBAL: SHH 0x11a00bf8
TStdContainerManager* TStdContainerManager::s_pInstance;









// Starts without any flags. The container is not known to the manager until Managed_Register() is called.
TStdContainerManaged::TStdContainerManaged() : m_eManagedFlags(MANAGED_None) // FUNCTION: SHH 0x100a5a20
{

}
// Does not remove the container from the manager; derived classes must call Managed_UnRegister() first.
TStdContainerManaged::~TStdContainerManaged() // FUNCTION: SHH 0x100a5a40
{

}
// Asks for heap callbacks. Skipped for a container that ignores them or that lives in the level heap itself.
void TStdContainerManaged::Managed_Register() // FUNCTION: SHH 0x100a5a60
{
	if (!TStdContainerManager::GetInstance())
		return;

	if (m_eManagedFlags & MANAGED_Ignore)
		return;

	if (Mem_IsInLevelHeap() && !Mem_DataIsInGlobalHeap(this))
		return;

	if (!(m_eManagedFlags & MANAGED_Registered))
		TStdContainerManager::GetInstance()->Register(this);







}
// Stops the heap callbacks for this container; does nothing when it is not registered.
void TStdContainerManaged::Managed_UnRegister() // FUNCTION: SHH 0x100a5ac0
{
	if (!TStdContainerManager::GetInstance())
		return;

	if (m_eManagedFlags & MANAGED_Registered)
		TStdContainerManager::GetInstance()->UnRegister(this);






}
// Does nothing.
void TStdContainerManaged::Test() // FUNCTION: SHH 0x100a5b00
{
}


// Creates the lock for the list of containers. The list itself is allocated when the first container registers.
TStdContainerManager::TStdContainerManager() // FUNCTION: SHH 0x100a5b10
{
	m_pCritSec = new TCriticalSection;
}
// Deletes the lock that guards the list of containers.
TStdContainerManager::~TStdContainerManager() // FUNCTION: SHH 0x100a5be0
{
	delete m_pCritSec;
}
// Tells each registered container once that the level heap is now in use, even if the list changes meanwhile.
void TStdContainerManager::OnHeapSwitch() // FUNCTION: SHH 0x100a5ca0
{

	m_bListDirty = false;




	int nCount = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				continue;
			}

			pContainer->OnHeapSwitch();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
		++nCount;
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}



}
// Tells each registered container once to drop its level heap data, then removes list nodes from that heap.
void TStdContainerManager::OnHeapReset() // FUNCTION: SHH 0x100a5ea0
{

	m_bListDirty = false;



	int nCount = 0;
	int nVisited = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				++nVisited;
				continue;
			}

			pContainer->OnHeapReset();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				nCount = 0;
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
		++nVisited;
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}

	m_dRegisteredItems.OnMapUnload();



}
// Tells each registered container once that the level heap has been reset and can be used again.
void TStdContainerManager::OnHeapResetComplete() // FUNCTION: SHH 0x100a60e0
{

	m_bListDirty = false;




	int nCount = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	TStdContainerManaged* pPrev = 0;
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			TStdContainerManaged* pContainer = it.pNode->object;
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				continue;
			}

			pContainer->OnHeapResetComplete();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;
			pPrev = it.pNode->object;

			if (m_bListDirty)
			{
				it = m_dRegisteredItems.begin();
				m_bListDirty = false;
			}
			else
			{
				++it;
				++nCount;
			}
		}
	}



	it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.pNode->object)
		{
			it.pNode->object->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
		}
		++it;
	}



}
// Does nothing.
void TStdContainerManager::DebugNotify(void* pData, unsigned int nSize) // FUNCTION: SHH 0x100a62e0
{


}
// Does nothing.
void TStdContainerManager::DebugNotify(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a62f0
{
}
// Does nothing, although the game calls it at several points.
void TStdContainerManager::Test() // FUNCTION: SHH 0x100a6300
{


}
// Adds a container to the list of those that get heap callbacks.
void TStdContainerManager::Register(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6310
{
	AddItem(pContainer);










}
// Takes a container off the list, so that it gets no more heap callbacks.
void TStdContainerManager::UnRegister(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6330
{
	RemoveItem(pContainer);










}
// Adds a container to the list under the lock and marks it as registered; an old entry for it is replaced.
void TStdContainerManager::AddItem(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6350
{
	ASSERT(m_pCritSec);

	TCriticalSectionLocker __lock(*m_pCritSec);
	if (!m_dRegisteredItems.GetDivisor())
	{
		Mem_PushCategory("StdContainerManager", MEMORYGROUP_PROGRAMMING);
		m_dRegisteredItems.SetDivisor(2717);
		m_dRegisteredItems.PreAllocate(50000);
		Mem_PopCategory("StdContainerManager");
	}

	unsigned int key = reinterpret_cast<unsigned int>(pContainer);
	while (m_dRegisteredItems.Contains(key))
		m_dRegisteredItems.Remove(key);

	Mem_PushCategory("StdContainerManager", MEMORYGROUP_PROGRAMMING);
	m_dRegisteredItems.Insert(key, pContainer);
	Mem_PopCategory("StdContainerManager");

	pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_Registered;
	m_bListDirty = true;







}

// Removes a container from the list under the lock and marks it as unregistered.
void TStdContainerManager::RemoveItem(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a64c0
{
	ASSERT(m_pCritSec);

	TCriticalSectionLocker __lock(*m_pCritSec);
	unsigned int key = reinterpret_cast<unsigned int>(pContainer);
	m_dRegisteredItems.Remove(key);

	pContainer->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_Registered;
	pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_UnRegistered;
	m_bListDirty = true;

	ASSERT(!m_dRegisteredItems.Contains( key ));


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100a68d0 ??_ETStdContainerManaged@@MAEPAXI@Z

// FUNCTION: SHH 0x100a6910 ??Eiterator@?$THashInternal@PAUTStdContainerManaged@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x100a69e0 ??0iterator@?$THashInternal@PAUTStdContainerManaged@@@@QAE@PAU1@@Z
// FUNCTION: SHH 0x100a6a30 ??Eiterator@?$THashInternal@PAUTStdContainerManaged@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x100a6aa0 ??1?$THashInternal@PAUTStdContainerManaged@@@@QAE@XZ
// FUNCTION: SHH 0x100a6af0 ?SetDivisor@?$THashInternal@PAUTStdContainerManaged@@@@QAEXI@Z
// FUNCTION: SHH 0x100a6d60 ?Insert@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NIPAUTStdContainerManaged@@@Z
// FUNCTION: SHH 0x100a6df0 ?Contains@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NI@Z
// FUNCTION: SHH 0x100a6e70 ?Remove@?$THashInternal@PAUTStdContainerManaged@@@@QAE_NI@Z
// FUNCTION: SHH 0x100a6f50 ?PreAllocate@?$THashInternal@PAUTStdContainerManaged@@@@QAEXI@Z
// FUNCTION: SHH 0x100a7030 ?OnMapUnload@?$THashInternal@PAUTStdContainerManaged@@@@QAEXXZ
// FUNCTION: SHH 0x100a7110 ?FindItem@?$THashInternal@PAUTStdContainerManaged@@@@QAE?AUiterator@1@I@Z
// FUNCTION: SHH 0x100a71d0 ?AllocNode@?$THashInternal@PAUTStdContainerManaged@@@@IAEPAXXZ
// FUNCTION: SHH 0x100a7240 ?Clear@?$THashInternal@PAUTStdContainerManaged@@@@QAEXXZ
