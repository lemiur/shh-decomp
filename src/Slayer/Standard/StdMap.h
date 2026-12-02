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
	void Add(const Key& key, const Data& data)
	{
		m_dKey.Add(key);
		m_dData.Add(data);
	}

private:
	TArray<Key> m_dKey;
	TArray<Data> m_dData;
};

#endif
