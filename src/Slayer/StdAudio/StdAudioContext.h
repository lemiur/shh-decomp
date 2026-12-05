#ifndef STDAUDIOCONTEXT_H
#define STDAUDIOCONTEXT_H

#include "StdAudioGroup.h"
#include "../Standard/StdHashMulti.h"
#include "Lib/Common/StdAudioDebug.h"

enum SA_FILE_ACCESS_METHOD
{
	SA_USING_STD_FILE = 0,
	SA_USING_RESOURCE_MANAGER = 1,
};

namespace StdAudio
{
struct StdAudioSpeaker;
struct StdAudioEventPool;
struct StdAudioHeart;
struct StdAudioClock;
struct StdAudioReaper;

struct StdAudioContext : public StdAudioTimeline
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	static const char* XML_GetName() { return "StdAudioContext"; }
	StdAudioContext();
	virtual ~StdAudioContext();
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR Play(const int id);
	virtual SA_ERROR Play(const StdAudioString name);
	virtual SA_ERROR Stop(const int id);
	virtual SA_ERROR Stop(const StdAudioString name);
	virtual SA_ERROR Pause(const int id);
	virtual SA_ERROR Pause(const StdAudioString name);
	SA_ERROR Insert(StdAudioItem* itemToInsert);
	void MapUniqueId(int& id, THashMulti<int>& idHash);
	SA_ERROR Remove(StdAudioItem* itemToRemove);











	template <class T>
	T* Lock(const int idToFind)
	{
		if (!idToFind || IsError(idToFind))
			return reinterpret_cast<T*>(SA_ERROR_NOT_AN_ITEM);

		SA_ERROR lockStatus = m_HashLock.Lock(idToFind);
		if (IsError(lockStatus))
			return reinterpret_cast<T*>(lockStatus);

		if (!m_ItemHash.Length() || !m_ItemHash.Contains(idToFind))
		{
			m_HashLock.Unlock();
			return reinterpret_cast<T*>(SA_ERROR_NOT_FOUND);
		}

		StdAudioItem* pItem = m_ItemHash.Find(idToFind)->Get();
		if (pItem)
		{
			SA_ERROR status = pItem->Lock();
			if (IsError(status))
			{
				lockStatus = m_HashLock.Unlock();
				if (IsError(lockStatus))
				{











					STDAUDIO_DEBUG("Could not unlock hash lock");
					return reinterpret_cast<T*>(lockStatus);
				}

				return reinterpret_cast<T*>(status);
			}

			lockStatus = m_HashLock.Unlock();
			if (IsError(lockStatus))
			{



				STDAUDIO_DEBUG("Could not unlock hash lock");
				return reinterpret_cast<T*>(lockStatus);
			}
			return static_cast<T*>(pItem);
		}
		return reinterpret_cast<T*>(SA_ERROR_NOT_FOUND);
	}
	int FindUnusedID();
	unsigned int GetPreferredChannels() const;
	int m_Benchmarks;
	int m_NextAvailableId;
	THashMulti<StdAudioItem*> m_ItemHash;
	THashMulti<int> m_NameHash;
	StdAudioEventPool* m_pEventPool;
	StdAudioEvent* GetFreeEvent();
	SA_ERROR ReleaseEvent(StdAudioEvent* pEvent);
	StdAudioHeart* m_pHeart;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	StdAudioSpeaker* m_pDefaultOutput;
	StdAudioClock* m_pDefaultClock;
	SA_ERROR SetSerializePossessions(bool bSerializePossessions);
	bool GetSerializePossessions();
	StdAudioSpeaker* GetDefaultOutput();
	SA_FILE_ACCESS_METHOD GetFileAccessMethod();
	StdAudioLock& GetTimelineCreationLock();
	virtual SA_ERROR Destroy(int id);
	virtual int Find(const StdAudioString& name);
	virtual SA_ERROR FindAll(const StdAudioString& nameToFind, StdAudioArray<int>& idList);
	virtual SA_ERROR Heartbeat();
	StdAudioLock& GetEventQueueCreationLock();
	StdAudioLock& GetPossessionCreationLock();
	void SetAsDefaultContext();
	static StdAudioContext* GetDefaultContext();
	SA_ERROR Load(StdAudioString name);
	SA_ERROR Save(StdAudioString name);
	SA_ERROR SetPreCaching(bool bIsPreCaching);
	bool GetPreCaching();
	bool IsDying();
	StdAudioReaper* m_pReaper;
	unsigned int m_nEventsProcessed;
	unsigned int m_nHeartbeatsProcessed;
	void ResetCounters() { m_nEventsProcessed = 0; m_nHeartbeatsProcessed = 0; }
	StdAudioLock m_IdLock;
	SA_ERROR ScheduleIDForRemoval(int id);
	SA_ERROR ExecutePendingRemovals();
	SA_ERROR HandleRemoval(StdAudioItem* pItem);
protected:
	friend struct StdAudioProcess;
	SA_ERROR RemoveFromHashLockless(int id);
	StdAudioGroup* m_pgPendingRemovals;
	void FillPtrArray(StdAudioArray<StdAudioItem*>& itemList);
	StdAudioProcess* ValidateProcess(const int id);
	StdAudioGroup* m_pgHasEventsPending;
	StdAudioLock m_HashLock;
	StdAudioLock m_PossessionCreationLock;
	StdAudioLock m_TimelineCreationLock;
	StdAudioLock m_EventQueueCreationLock;
	SA_ERROR InsertToEventsPending(int id);
	SA_ERROR RemoveFromEventsPending(int id);
	bool m_bSerializePossessions;
	StdAudioSafeBool m_bIsPreCaching;
};

extern StdAudioContext* g_pDefaultStdAudioContext;
}

#endif
