#ifndef STDSORTEDARRAY_H
#define STDSORTEDARRAY_H

#include "StdMem_Track.h"
#include "StdAssert.h"

template <class T, class Key>
struct TArraySorted
{
	struct TNode
	{
		Key key;
		T data;
	};

	TArraySorted()
	{
		maxNode = 0;
		nNode = 0;
		datNode = 0;
	}
	TArraySorted(int);
	~TArraySorted()
	{
		if (datNode)
			Mem_Free(datNode);
	}

	T& operator[](int pIdx);
	const T& operator[](int pIdx) const;
	T Get(const Key& pKey) const;
	bool Get(const Key& pKey, T& data) const;
	T Get(int pIdx, Key& pKey) const;
	void Clear();
	void ClearAndDelete();
	void Reset() { nNode = 0; }
	int Add(const Key& pKey, const T& pData);
	void Add(const TArraySorted<T, Key>& other);
	bool Replace(const Key& pKey, const T& pData);
	bool Remove(int pIdx);
	bool RemoveKey(const Key& pKey)
	{
		int idx = SearchItem(pKey);
		if (idx == -1)
			return false;
		Remove(idx);
		return true;
	}
	bool RemoveItem(const T& data);
	int Idx(const Key& pKey) const;
	int IdxItem(const T& data) const;
	bool Contains(const Key& pKey) const { return SearchItem(pKey) != -1; }
	int Length() const { return nNode; }
	TNode& Node(int pIdx);
	struct iterator;
	iterator begin() const;
	iterator end() const;
	int SearchItemIndex(const Key& pKey) const;
	const Key& IndexSort(int pIdx) const;
	Key& IndexSort(int pIdx);

protected:
	int nNode;
	int maxNode;
	TNode* datNode;
	int SearchItem(const Key& pKey) const;
};


















































































template <class T, class Key> inline T& TArraySorted<T, Key>::operator[](int pIdx)
{
	ASSERT(pIdx >= 0 && pIdx < nNode);
	return datNode[pIdx].data;
}






template <class T, class Key>
inline bool TArraySorted<T, Key>::Get(const Key& pKey, T& data) const
{
	int idx = SearchItem(pKey);
	if (idx == -1)
		return false;
	data = datNode[idx].data;
	return true;
}
template <class T, class Key> inline T TArraySorted<T, Key>::Get(int pIdx, Key& pKey) const
{
	ASSERTMSG(pIdx >= 0 && pIdx < nNode, TErrorString("Array index (%d) out of bounds on TArraySorted", pIdx));
	pKey = datNode[pIdx].key;
	return datNode[pIdx].data;
}
template <class T, class Key> inline void TArraySorted<T, Key>::Clear()
{
	delete[] datNode;
	maxNode = 0;
	nNode = 0;
	datNode = 0;
}















template <class T, class Key>
inline int TArraySorted<T, Key>::Add(const Key& pKey, const T& pData)
{
	if (nNode == maxNode)
	{
		int nMax = maxNode ? maxNode * 2 : 1;
		TNode* newNode = new TNode[nMax];

		for (int i = 0; i < nNode; ++i)
		{
			newNode[i].key = datNode[i].key;
			newNode[i].data = datNode[i].data;
		}
		delete[] datNode;
		datNode = newNode;
		maxNode = nMax;
	}
	int idx = SearchItemIndex(pKey);
	for (int i = nNode; i > idx; --i)
		datNode[i] = datNode[i - 1];

	datNode[idx].key = pKey;
	datNode[idx].data = pData;
	++nNode;
	return idx;
}
template <class T, class Key>
inline void TArraySorted<T, Key>::Add(const TArraySorted<T, Key>& other)
{
	for (int i = other.Length() - 1; i >= 0; --i)
	{
		Add(other.datNode[i].key, other.datNode[i].data);
	}
}








template <class T, class Key>
inline bool TArraySorted<T, Key>::Remove(int pIdx)
{
	ASSERTMSG(pIdx >= 0 && pIdx < nNode, TErrorString("Array index (%d) out of bounds on TArraySorted", pIdx));
	--nNode;
	for (int i = pIdx; i < nNode; ++i)
		datNode[i] = datNode[i + 1];
	return true;
}


















































template <class T, class Key>
inline int TArraySorted<T, Key>::SearchItem(const Key& pKey) const
{
	if (!nNode)
		return -1;
	if (datNode[nNode - 1].key < pKey)
		return -1;
	if (pKey < datNode[0].key)
		return -1;

	int low = 0;
	int high = nNode - 1;
	while (low <= high)
	{
		int middle = (low + high) >> 1;
		if (pKey == datNode[middle].key)
			return middle;
		if (low == high)
			return -1;
		if (pKey < datNode[middle].key)
			high = middle;
		else if (datNode[middle].key < pKey)
		{
			if (low == high - 1)
				++low;
			else
				low = middle;
		}
	}
	return -1;
}





template <class T, class Key>
inline int TArraySorted<T, Key>::SearchItemIndex(const Key& pKey) const
{
	if (!nNode)
		return 0;
	if (nNode == 1)
	{
		if (pKey < datNode[0].key || !(datNode[0].key < pKey))
			return 0;
		return 1;
	}
	if (pKey < datNode[0].key)
		return 0;
	if (datNode[nNode - 1].key < pKey)
		return nNode;

	int low = 0;
	int high = nNode - 1;
	while (low <= high)
	{
		int middle = (low + high) >> 1;
		if (low == high)
			return low;

		if (pKey < datNode[middle].key)
			high = middle;
		else if (datNode[middle].key < pKey)
		{
			if (low == high - 1)
				++low;
			else
				low = middle;
		}
		else
			return middle;
	}
	return high;
}

#endif
