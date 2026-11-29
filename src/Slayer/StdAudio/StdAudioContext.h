#ifndef STDAUDIOCONTEXT_H
#define STDAUDIOCONTEXT_H

#include "StdAudioGroup.h"

enum SA_FILE_ACCESS_METHOD
{
	SA_USING_STD_FILE = 0,
	SA_USING_RESOURCE_MANAGER = 1,
};

namespace StdAudio
{
struct StdAudioSpeaker;
// Entry points used by the audio library. The context's storage and its own virtuals are unrecovered.
struct StdAudioContext : public StdAudioTimeline
{
	SA_ERROR Insert(StdAudioItem* itemToInsert);
	void MapUniqueId(int& id, THashMulti<int>& idHash);
	SA_ERROR Remove(StdAudioItem* itemToRemove);
	StdAudioEvent* GetFreeEvent();
	SA_ERROR ReleaseEvent(StdAudioEvent* pEvent);
	StdAudioSpeaker* GetDefaultOutput();
	SA_FILE_ACCESS_METHOD GetFileAccessMethod();
	StdAudioLock& GetTimelineCreationLock();
	virtual SA_ERROR Destroy(int id);
	virtual int Find(const StdAudioString& name);
	StdAudioLock& GetEventQueueCreationLock();
	StdAudioLock& GetPossessionCreationLock();
protected:
	friend struct StdAudioProcess;
	SA_ERROR InsertToEventsPending(int id);
};
}

#endif
