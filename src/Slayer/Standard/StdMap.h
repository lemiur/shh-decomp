#ifndef STDMAP_H
#define STDMAP_H

#include "StdDynArray.h"

template <class Key, class Data>
struct TMap
{
	TMap() {}
	TMap(const TMap<Key, Data>& in)
	{
		m_dKey.Add(in.m_dKey);
		m_dData.Add(in.m_dData);
	}
	TMap<Key, Data>& operator=(const TMap<Key, Data>& in)
	{
		m_dKey.Clear();
		m_dData.Clear();
		m_dKey.Add(in.m_dKey);
		m_dData.Add(in.m_dData);
		return *this;
	}
	bool Get(const Key& key, Data& dataOut) const;
	void Set(const Key& key, const Data& data);
	const TArray<Key>& EnumerateKeys() const { return m_dKey; }
	const TArray<Data>& EnumerateData() const { return m_dData; }
	void Clear()
	{
		m_dKey.Clear();
		m_dData.Clear();
	}
	void Add(const Key& key, const Data& data)
	{
		m_dKey.Add(key);
		m_dData.Add(data);
	}

private:
	TArray<Key> m_dKey;
	TArray<Data> m_dData;
};

template <class Key, class Data>
bool TMap<Key, Data>::Get(const Key& key, Data& dataOut) const
{
	int length = m_dKey.Length();
	const Key* pKey = m_dKey.Begin();
	for (int i = 0; i < length; ++i)
	{
		if (pKey[i] == key)
		{
			dataOut = m_dData[i];
			return true;
		}
	}
	return false;
}

template <class Key, class Data>
void TMap<Key, Data>::Set(const Key& key, const Data& data)
{
	for (int i = 0; i < m_dKey.Length(); ++i)
	{
		if (m_dKey[i] == key)
		{
			m_dData[i] = data;
			return;
		}
	}
	Add(key, data);
}

#endif
