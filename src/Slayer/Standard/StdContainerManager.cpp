#include "StdContainerManager.h"
#include "StdCriticalSection.h"
#include "StdMemory.h"

// GLOBAL: SHH 0x11a00bf8
TStdContainerManager* TStdContainerManager::s_pInstance;










TStdContainerManaged::TStdContainerManaged() : m_eManagedFlags(MANAGED_None) // FUNCTION: SHH 0x100a5a20
{

}

TStdContainerManaged::~TStdContainerManaged() // FUNCTION: SHH 0x100a5a40
{

}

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

void TStdContainerManaged::Managed_UnRegister() // FUNCTION: SHH 0x100a5ac0
{
	if (!TStdContainerManager::GetInstance())
		return;

	if (m_eManagedFlags & MANAGED_Registered)
		TStdContainerManager::GetInstance()->UnRegister(this);






}

void TStdContainerManaged::Test() // FUNCTION: SHH 0x100a5b00
{
}



TStdContainerManager::TStdContainerManager() // FUNCTION: SHH 0x100a5b10
{
	m_pCritSec = new TCriticalSection;
}

TStdContainerManager::~TStdContainerManager() // FUNCTION: SHH 0x100a5be0
{
	delete m_pCritSec;
}

void TStdContainerManager::OnHeapSwitch() // STUB: SHH 0x100a5ca0 // Retail declines the iterator(THashInternal*) constructor inside begin()/end() (inline budget) where this build expands it.
{
	m_bListDirty = false;
	int nCount = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.second())
		{
			TStdContainerManaged* pContainer = it.second();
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

	for (it = m_dRegisteredItems.begin(); it != m_dRegisteredItems.end(); ++it)
	{
		if (it.pNode && it.second())
			it.second()->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
	}















}

void TStdContainerManager::OnHeapReset() // STUB: SHH 0x100a5ea0 // Retail declines the iterator(THashInternal*) constructor inside begin()/end() (inline budget) where this build expands it.
{
	m_bListDirty = false;
	int nCount = 0;
	int nVisited = 0;
	THashInternal<TStdContainerManaged*>::iterator it(&m_dRegisteredItems, 0, -1);
	it++;
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.second())
		{
			TStdContainerManaged* pContainer = it.second();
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

	for (it = m_dRegisteredItems.begin(); it != m_dRegisteredItems.end(); ++it)
	{
		if (it.pNode && it.second())
			it.second()->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
	}

	m_dRegisteredItems.OnMapUnload();











}

void TStdContainerManager::OnHeapResetComplete() // STUB: SHH 0x100a60e0 // Retail declines the iterator(THashInternal*) constructor inside begin()/end() (inline budget) where this build expands it.
{
	m_bListDirty = false;
	int nCount = 0;
	TStdContainerManaged* pPrev = 0;
	THashInternal<TStdContainerManaged*>::iterator it = m_dRegisteredItems.begin();
	while (it != m_dRegisteredItems.end())
	{
		if (it.pNode && it.second())
		{
			TStdContainerManaged* pContainer = it.second();
			if (pContainer->m_eManagedFlags & TStdContainerManaged::MANAGED_ResetCallbackIssued)
			{
				++it;
				++nCount;
				continue;
			}

			pContainer->OnHeapResetComplete();
			pContainer->m_eManagedFlags |= TStdContainerManaged::MANAGED_ResetCallbackIssued;
			pPrev = it.second();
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

	for (it = m_dRegisteredItems.begin(); it != m_dRegisteredItems.end(); ++it)
	{
		if (it.pNode && it.second())
			it.second()->m_eManagedFlags &= ~TStdContainerManaged::MANAGED_ResetCallbackIssued;
	}

















}

void TStdContainerManager::DebugNotify(void* pData, unsigned int nSize) // FUNCTION: SHH 0x100a62e0
{


}

void TStdContainerManager::DebugNotify(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a62f0
{
}

void TStdContainerManager::Test() // FUNCTION: SHH 0x100a6300
{


}

void TStdContainerManager::Register(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6310
{
	AddItem(pContainer);










}

void TStdContainerManager::UnRegister(TStdContainerManaged* pContainer) // FUNCTION: SHH 0x100a6330
{
	RemoveItem(pContainer);










}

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
