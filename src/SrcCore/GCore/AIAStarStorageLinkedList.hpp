#ifndef AIASTARSTORAGELINKEDLIST_HPP
#define AIASTARSTORAGELINKEDLIST_HPP

#include "AIAStarBase.h"

template <class TNode, class TMap>
struct TAIAStarStorageLinkedList : public TAIAStarStorageBase<TNode, TMap>
{
	TAIAStarStorageLinkedList();
	virtual ~TAIAStarStorageLinkedList();
	virtual TNode* CreateAStarNode(unsigned int nodeID);
	virtual void DestroyAStarNode(TNode* pAStarNode);
	void ResetAStarStorage();
	void AddToOpenList(TNode* pAStarNode, TMap* pAStarMap);
	void AddToClosedList(TNode* pAStarNode, TMap* pAStarMap);
	void RemoveFromOpenList(TNode* pAStarNode);
	void RemoveFromClosedList(TNode* pAStarNode);
	TNode* FindInOpenList(unsigned int eAStarNode);
	TNode* FindInClosedList(unsigned int eAStarNode);
	TNode* RemoveCheapestOpenNode();
	TNode* GetOpenListHead() { return m_pOpenListHead; }
	TNode* GetClosedListHead() { return m_pClosedListHead; }
	unsigned int GetClosedListLen() { return m_nClosedListLen; }
protected:
	void ClearList(TNode*& pListHead);
	void AddToList(TNode*& pListHead, TNode* pAStarNode);
	void RemoveFromList(TNode*& pListHead, TNode* pAStarNode);
	TNode* FindInList(TNode* pListHead, unsigned int eAStarNode);
	unsigned int m_nOpenListLen; /* +0x004 */
	unsigned int m_nClosedListLen; /* +0x008 */
	TNode* m_pOpenListHead; /* +0x00C */
	TNode* m_pClosedListHead; /* +0x010 */
};

template <class TNode, class TMap>
TAIAStarStorageLinkedList<TNode, TMap>::TAIAStarStorageLinkedList()
	: m_nOpenListLen(0), m_nClosedListLen(0), m_pOpenListHead(0), m_pClosedListHead(0)
{
}

template <class TNode, class TMap>
TAIAStarStorageLinkedList<TNode, TMap>::~TAIAStarStorageLinkedList()
{
	ResetAStarStorage();
}

template <class TNode, class TMap>
TNode* TAIAStarStorageLinkedList<TNode, TMap>::CreateAStarNode(unsigned int nodeID)
{
	return 0;
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::DestroyAStarNode(TNode* pAStarNode)
{
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::ResetAStarStorage()
{
	ClearList(m_pOpenListHead);
	ClearList(m_pClosedListHead);
	m_nOpenListLen = 0;
	m_nClosedListLen = 0;
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::ClearList(TNode*& pListHead)
{
	if (!pListHead)
		return;

	TNode* pNode = pListHead;
	TNode* pNodeDelete;
	pListHead = 0;
	while (pNode)
	{
		pNodeDelete = pNode;
		pNode = static_cast<TNode*>(pNode->m_pNext);
		DestroyAStarNode(pNodeDelete);
	}
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::AddToOpenList(TNode* pAStarNode, TMap* pAStarMap)
{
	unsigned int dwFlags = pAStarMap->GetAStarFlags(pAStarNode->m_AStarNodeID);
	if (dwFlags & 1)
		return;

	AddToList(m_pOpenListHead, pAStarNode);
	++m_nOpenListLen;
	pAStarMap->SetAStarFlags(pAStarNode->m_AStarNodeID, 1, 3);
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::AddToClosedList(TNode* pAStarNode, TMap* pAStarMap)
{
	AddToList(m_pClosedListHead, pAStarNode);
	++m_nClosedListLen;
	pAStarMap->SetAStarFlags(pAStarNode->m_AStarNodeID, 2, 3);
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::AddToList(TNode*& pListHead, TNode* pAStarNode)
{
	if (pListHead)
	{
		pListHead->m_pPrev = pAStarNode;
		pAStarNode->m_pNext = pListHead;
	}
	pListHead = pAStarNode;
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::RemoveFromOpenList(TNode* pAStarNode)
{
	RemoveFromList(m_pOpenListHead, pAStarNode);
	--m_nOpenListLen;
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::RemoveFromClosedList(TNode* pAStarNode)
{
	RemoveFromList(m_pClosedListHead, pAStarNode);
	--m_nClosedListLen;
}

template <class TNode, class TMap>
void TAIAStarStorageLinkedList<TNode, TMap>::RemoveFromList(TNode*& pListHead, TNode* pAStarNode)
{
	if (pAStarNode->m_pPrev)
	{
		pAStarNode->m_pPrev->m_pNext = pAStarNode->m_pNext;
	}
	else
	{
		pListHead = static_cast<TNode*>(pAStarNode->m_pNext);
	}

	if (pAStarNode->m_pNext)
	{
		pAStarNode->m_pNext->m_pPrev = pAStarNode->m_pPrev;
	}

	pAStarNode->m_pNext = 0;
	pAStarNode->m_pPrev = 0;
}

template <class TNode, class TMap>
TNode* TAIAStarStorageLinkedList<TNode, TMap>::RemoveCheapestOpenNode()
{
	TNode* pNode;
	TNode* pCheapest = m_pOpenListHead;
	for (pNode = m_pOpenListHead; pNode; pNode = static_cast<TNode*>(pNode->m_pNext))
	{
		if (pNode->m_Fitness < pCheapest->m_Fitness)
		{
			pCheapest = pNode;
		}
	}

	if (pCheapest)
	{
		RemoveFromOpenList(pCheapest);
		--m_nOpenListLen; // original quirk: decrements m_nOpenListLen a second time
	}
	return pCheapest;
}

template <class TNode, class TMap>
TNode* TAIAStarStorageLinkedList<TNode, TMap>::FindInOpenList(unsigned int eAStarNode)
{
	return FindInList(m_pOpenListHead, eAStarNode);
}

template <class TNode, class TMap>
TNode* TAIAStarStorageLinkedList<TNode, TMap>::FindInClosedList(unsigned int eAStarNode)
{
	return FindInList(m_pClosedListHead, eAStarNode);
}

template <class TNode, class TMap>
TNode* TAIAStarStorageLinkedList<TNode, TMap>::FindInList(TNode* pListHead, unsigned int eAStarNode)
{
	TNode* pNode = pListHead;
	while (pNode)
	{
		if (pNode->m_AStarNodeID == eAStarNode)
		{
			return pNode;
		}
		pNode = static_cast<TNode*>(pNode->m_pNext);
	}
	return 0;
}

#endif
