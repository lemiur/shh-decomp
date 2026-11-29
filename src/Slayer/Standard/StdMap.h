#ifndef STDMAP_H
#define STDMAP_H

#include "StdDynArray.h"

template <class Key, class Data>
struct TMap
{
	TMap();
	bool Get(const Key& key, Data& dataOut) const;
	void Add(const Key& key, const Data& data);

private:
	TArray<Key> m_dKey;
	TArray<Data> m_dData;
};

#endif
