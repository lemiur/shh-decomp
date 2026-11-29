#ifndef STDAUDIOGROUP_H
#define STDAUDIOGROUP_H

#include "StdAudioProcess.h"
#include "StdAudioError.h"
#include "StdAudioArray.h"

namespace StdAudio { struct StdAudioContext; }
template <class T> struct THashMulti;
namespace StdAudio { struct StdAudioItem; }
namespace StdAudio { struct StdAudioEvent; }
namespace StdAudio { struct StdAudioString; }
struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioProcess; }
namespace StdAudio { template <class T> class StdAudioArray; }
namespace StdAudio { struct StdAudioCue; }

namespace StdAudio
{
struct StdAudioGroup : public StdAudioProcess
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	static const char* XML_GetName() { return "StdAudioGroup"; }
	StdAudioGroup();
	virtual ~StdAudioGroup();
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	int operator[](int index);
	int Get(int index);
	int GetLockless(int index);
	int GetFirst();
	int GetFirstLockless();
	SA_ERROR Insert(int itemToInsert);
	SA_ERROR Insert(StdAudioItem* itemToInsert);
	SA_ERROR InsertLockless(int itemToInsert);
	SA_ERROR InsertLockless(StdAudioItem* itemToInsert);
	SA_ERROR Remove(int itemToRemove);
	SA_ERROR Remove(StdAudioItem* itemToRemove);
	bool ContainsLockless(int id);
	SA_ERROR RemoveLockless(int itemToRemove);
	unsigned int Length();
	unsigned int LengthLockless();
	SA_ERROR Purge();
	SA_ERROR PurgeLockless();
	SA_ERROR Sort();
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR EnqueueEventToChildren(StdAudioEvent& theEvent);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR DeleteDependents();
	virtual SA_ERROR AttachTo(int idDownstreamProcess);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual int Find(const int idToFind);
	virtual int Find(const StdAudioString);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
protected:
	StdAudioArray<int> m_Group;
};

struct StdAudioTimeline : public StdAudioGroup
{
	StdAudioTimeline();
	virtual ~StdAudioTimeline();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c63a70
	static const char* XML_GetName() { return "StdAudioTimeline"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual double GetOffset();
	virtual double GetLength();
	virtual bool IsPlaying();
	virtual bool IsPrerolling();
	virtual bool IsPaused();
	virtual bool IsStopped();
	virtual bool SetFermata(bool bFermata);
	virtual bool DoesProduceSound();
	virtual SA_ERROR EnqueueEventToChildren(StdAudioEvent& theEvent);
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR SetParent(StdAudioProcess* pParent);
	virtual SA_ERROR DeleteDependents();
	virtual StdAudioProcess* GetParent();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR StopAllExcept(int exceptId);
	virtual SA_ERROR InsertToPlaylist(int id, StdAudioProcess* pProcess);
	virtual SA_ERROR RemoveFromPlaylist(int id, StdAudioProcess* pProcess);
	virtual SA_ERROR SetCompletionCallback(SA_ERROR (*pfCompletionCallback)(StdAudioTimeline*));
	virtual SA_ERROR (*GetCompletionCallback())(StdAudioTimeline*);
	void GetPlayingCues(StdAudioArray<StdAudioCue *>& cueList);
protected:
	StdAudioGroup* m_pgNowPlaying;
	int m_nPlayRefCount;
	int m_idParent;
	StdAudioTimeline* m_pParent;
	bool m_bFermata;
	StdAudioTimeline* m_pFavoriteChild;
	SA_ERROR (*m_pfCompletionCallback)(StdAudioTimeline*);
};

struct StdAudioPossessions : public StdAudioGroup
{
	StdAudioPossessions();
	virtual ~StdAudioPossessions();
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c53ae0
	static const char* XML_GetName() { return "StdAudioPossessions"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
protected:
	void FillPtrArray(StdAudioArray<StdAudioItem *>& itemList);
	void FillLockedPtrArray(StdAudioArray<StdAudioItem *>& itemList);
	bool m_bSerializeAsGroup;
};
struct StdAudioSelector : public StdAudioTimeline
{
	enum SelectionType
{
	    SelType_Random = 0,
	    SelType_RandomNoRepeat = 1,
	    SelType_Sequential = 2,
	};
	StdAudioSelector();

	virtual ~StdAudioSelector();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5d680
	static const char* XML_GetName() { return "StdAudioSelector"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR StopAllExcept(int exceptId);
	void SetSelectionType(StdAudioSelector::SelectionType SelType);
	StdAudioSelector::SelectionType GetSelectionType() const;
	static const char* const* GetSelectionTypeNames();
protected:
	int Select();
	int SelectRandom();
	int SelectRandomNoRepeat();
	int SelectSequential();
	int m_nLastSelection;
	StdAudioSelector::SelectionType m_SelType;



};
}

#endif
