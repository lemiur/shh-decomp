#ifndef STDAUDIOEVENTPOOL_H
#define STDAUDIOEVENTPOOL_H

#include "StdAudioEvent.h"
#include "StdAudioGroup.h"
#include "Lib/Common/StdAudioDebug.h"

namespace StdAudio
{
template <class T>
struct StdAudioPool : public StdAudioGroup
{
	StdAudioPool();
	T* Acquire();
	SA_ERROR Release(T* pItemToRelease);
protected:
	enum { POOL_SIZE = 512 };
	volatile unsigned int m_nNextFreeEvent; // volatile: PDB records the shared pool counters as volatile
	volatile unsigned int m_nAcquisitions; // volatile: PDB records the shared pool counters as volatile
	volatile unsigned int m_nReleases; // volatile: PDB records the shared pool counters as volatile
public:













	virtual ~StdAudioPool()
	{
		int id;
		StdAudioItem* pItem;
		LockTurn();


		for (unsigned int i = 0; i < POOL_SIZE; ++i) {
			id = GetFirstLockless();
			RemoveLockless(id);
			pItem = Lock<StdAudioItem>(id);

			if (!IsError(pItem))
			{
				delete pItem;
			} else {
				STDAUDIO_DEBUG("Event pool could not lock event for destruction; event may be leaked");
			}
		}
		Unlock();
	}
};





template <class T>
inline T* StdAudioPool<T>::Acquire()
{
	int idEvent;
	T* pItem;
	unsigned int nOriginalNextFreeEvent = m_nNextFreeEvent;
	++m_nNextFreeEvent;
	unsigned int nLength = LengthLockless();
	while (nOriginalNextFreeEvent != m_nNextFreeEvent)
	{
		if (m_nNextFreeEvent >= nLength)
			m_nNextFreeEvent = 0;
		idEvent = GetLockless(m_nNextFreeEvent);
		if (IsError(idEvent))
		{
			++m_nNextFreeEvent;
			continue;
		}
		pItem = Lock<T>(idEvent);
		if (IsError(pItem))
		{
			++m_nNextFreeEvent;
			continue;
		}
		if (pItem->m_bActive)
		{
			pItem->Unlock();
			++m_nNextFreeEvent;
			continue;
		}

		pItem->m_bActive = true;
		++m_nAcquisitions;
		return pItem;

	}











	STDAUDIO_DEBUG("Out of pool items; event request will be discarded");
	return reinterpret_cast<T*>(SA_ERROR_OUT_OF_POOL);
}







template <class T>
SA_ERROR StdAudioPool<T>::Release(T* pItemToRelease)
{
	if (!pItemToRelease->m_bActive)
		return SA_ERROR_ITEM_NOT_IN_USE;
	Lock();
	++m_nReleases;
	pItemToRelease->m_bActive = false;
	Unlock();
	return pItemToRelease->Unlock();
}
template <class T>
inline StdAudioPool<T>::StdAudioPool()
{
	LockTurn();
	m_bSerializeInContext = false;
	m_nNextFreeEvent = 0;
	m_nReleases = 0;
	m_nAcquisitions = 0;
	for (unsigned int i = 0; i < POOL_SIZE; ++i)
	{
		T* pItem = new T;
		InsertLockless(pItem->m_Id);
	}
	Unlock();
}






struct StdAudioEventPool : public StdAudioPool<StdAudioEvent>
{
	StdAudioEventPool() { m_bSerializeInContext = false; }
	virtual ~StdAudioEventPool() {}
};
}

#endif
