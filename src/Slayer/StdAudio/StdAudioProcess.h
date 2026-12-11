#ifndef STDAUDIOPROCESS_H
#define STDAUDIOPROCESS_H

#include "StdAudioItem.h"
#include "StdAudioError.h"
#include "StdAudioPatchType.h"
#include "StdAudioLock.h"

namespace StdAudio { struct StdAudioContext; }
template <class T> struct THashMulti;
namespace StdAudio { struct StdAudioString; }
namespace StdAudio { struct StdAudioPatchMinorType; }
namespace StdAudio { struct StdAudioPlug; }
struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioEvent; }

namespace StdAudio
{
enum SA_PROCESS_STATE
{
	SA_PROCESS_PREROLL = 0,
	SA_PROCESS_PLAY = 1,
	SA_PROCESS_PAUSE = 2,
	SA_PROCESS_PAUSING = 3,
	SA_PROCESS_UNPAUSING = 4,
	SA_PROCESS_STOP = 5,
	SA_PROCESS_RECORDING = 6,
	SA_PROCESS_USER_DEFINED = 7,
};

struct StdAudioProcess : public StdAudioItem
{
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName() { return "StdAudioProcess"; }
	StdAudioProcess();
	virtual ~StdAudioProcess();
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual SA_ERROR Play();
	virtual SA_ERROR Play(const int id);
	virtual SA_ERROR Play(const StdAudioString);
	virtual SA_ERROR Stop();
	virtual SA_ERROR Stop(const int id);
	virtual SA_ERROR Stop(const StdAudioString);
	virtual SA_ERROR Pause();
	virtual SA_ERROR Pause(const int id);
	virtual SA_ERROR Pause(const StdAudioString);
	virtual SA_ERROR Resume();
	virtual SA_ERROR Destroy();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual unsigned int CountInputPlugs();
	virtual unsigned int CountOutputPlugs();
	virtual SA_ERROR GetInputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType);
	virtual SA_ERROR GetOutputType(SA_PATCH_MAJOR_TYPE** ppMajorType, StdAudioPatchMinorType** ppMinorType);
	template <class T> T* CacheInputPatch(StdAudioString sPlugName);
	template <class T> T* GetInputPatch();
	template <class T> T* GetOutputPatch();
	StdAudioPlug* GetNamedPlug(const StdAudioString& sPlugName, const int idPlugs);
	virtual float GetPlugControlVariable(StdAudioString) const;
	virtual void SetPlugControlVariable(StdAudioString, float);
	virtual bool IsPlaying();
	virtual bool IsStopped();
	virtual double GetOffset();
	virtual double GetLength();
	bool HasEventsPending();
	virtual SA_ERROR ProcessEvents();
	virtual SA_ERROR Halt();
	virtual SA_ERROR Reset();
	virtual SA_ERROR CreatePossessions();
	int m_InputPlugs;
	int m_OutputPlugs;
	bool m_bIsAttached;
	int m_EventGroup;
	virtual SA_ERROR BecomeBusProcess();
	int m_PossessionGroup;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR DequeueEvent(StdAudioEvent** theEvent);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual unsigned int DetermineFramesToProcess(const double& timeToWork);
	virtual unsigned int CountPlugs(int idPlugs);
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR CreatePatches();
	virtual StdAudioPlug* GetFirstPlug(int idPlugs);
	StdAudioPlug* LockPlug(int idPlugs, unsigned int nPlug);
	virtual SA_ERROR AttachTo(int idDownstreamProcess);
	virtual SA_ERROR AttachToDefaultOutput();
	virtual SA_ERROR InsertToPossessions(int idToInsert);
	virtual SA_ERROR RemoveFromPossessions(int idToRemove);
	virtual bool DoesProduceSound();
	virtual SA_ERROR SetParent(StdAudioProcess* pParent);
	virtual StdAudioProcess* GetParent();
	virtual SA_ERROR ChangeImpedance(SA_PATCH_MAJOR_TYPE* pMajorType, StdAudioPatchMinorType* pMinorType);
protected: friend struct StdAudioContext;
	StdAudioSafeBool m_bEventsEnqueuedLastTick;
	SA_PROCESS_STATE m_State;
};
}

#endif
