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
	bool Get(const Key& key, Data& dataOut) const
	{
		int nTMapKey = m_dKey.Length();
		const Key* pList = m_dKey.Begin();
		const Data* pData = 0; // original unused local (Slayer_d.pdb: TMap::Get)

		for (int i = 0; i < nTMapKey; ++i)
		{
			if (pList[i] == key)
			{
				dataOut = m_dData[i];
				return true;
			}
		}

		return false;
	}
	Data& GetAsRef(const Key& key)
	{
		static Data s_default;
		int nTMapKey = m_dKey.Length();
		const Key* pList = m_dKey.Begin();
		const Data* pData = 0; // original unused local (same pattern as TMap::Get)
		for (int i = 0; i < nTMapKey; ++i)
		{
			if (pList[i] == key)
			{
				return m_dData.At(i);
			}
		}

		ASSERTMSG(FALSE, "TMap::GetAsRef(): asking for a reference for a key that isn't in the map.  This isn't supported.");
		return s_default;
	}
	bool Contains(const Key& key) const
	{
		int index = 0;
		return m_dKey.FindItem(key, index);
	}
	void Add(const Key& key, const Data& data)
	{
		m_dKey.Add(key);
		m_dData.Add(data);
	}
	void Set(const Key& key, const Data& data)
	{
		for (int i = 0; i < m_dKey.Length(); ++i)
		{
			if (m_dKey[i] == key)
			{
				m_dData.At(i) = data;
				return;
			}
		}
		m_dKey.Add(key);
		m_dData.Add(data);
	}
	void ClearAt(const Key& key)
	{
		for (int i = 0; i < m_dKey.Length(); ++i)
		{
			if (m_dKey[i] == key)
			{
				m_dKey.Remove(i);
				m_dData.Remove(i);
				return;
			}
		}
	}
	const TArray<Key>& EnumerateKeys() const { return m_dKey; }
	const TArray<Data>& EnumerateData() const { return m_dData; }
	void Clear()
	{
		m_dKey.Clear();
		m_dData.Clear();
	}
	bool Contains(const Key& key) const
	{
		int index = 0;
		return m_dKey.FindItem(key, index);
	}

private:
	TArray<Key> m_dKey;
	TArray<Data> m_dData;
};

#endif
