#ifndef RNDVISUALHINT_H
#define RNDVISUALHINT_H
#include "../../../Standard/StdAssert.h"
#include "../RndAccess.h"
enum eRndVisualHintLife
{
	RND_VISUALHINTLIFE_PERSISTENT = 0,
	RND_VISUALHINTLIFE_TEMPORARY = 1,
	RND_VISUALHINTLIFE_INVALID = 2,
	RND_VISUALHINTLIFE_MAX = 2,
};
enum eRndVisualHintType
{
	RND_VISUALHINT_NONE = 0,
	RND_VISUALHINT_ADDLIGHT = 1,
	RND_VISUALHINT_STATES = 2,
	RND_VISUALHINT_TEXTURE = 3,
	RND_VISUALHINT_TINT = 4,
	RND_VISUALHINT_UVMOD = 5,
	RND_VISUALHINT_SORTINGHINTS = 6,
	RND_VISUALHINT_DEBUG = 7,
	RND_VISUALHINT_LERP = 8,
	RND_VISUALHINT_GROUND_FOG_HOLE = 9,
	RND_VISUALHINT_BEAUTYLIGHT_TINT = 10,
	RND_VISUALHINT_WEATHER_DATA = 11,
	RND_VISUALHINT_MOTIONBLURNUDGE = 12,
	RND_VISUALHINT_LIGHTBATCH = 13,
	RND_VISUALHINT_NUMTYPES = 14,
};

struct TRndVisualHintQueue;
// Links together the hint queues that have received temporary hints, so that Clean() can empty them.
struct TRndVisualHintManagerLink
{
	TRndVisualHintQueue* m_pQueue;
	TRndVisualHintManagerLink* m_pNext;
};
// A request to draw one object differently, such as with another texture, a tint or an extra light.
struct TRndVisualHint
{
protected:
	TRndVisualHint() { m_type = RND_VISUALHINT_NONE; m_lifespan = RND_VISUALHINTLIFE_INVALID; m_pNext = 0; }
	eRndVisualHintType m_type;
	eRndVisualHintLife m_lifespan;
RND_PROTECTED:
	virtual TRndVisualHint* Duplicate() { return this; }
	virtual ~TRndVisualHint() {}
public:
	eRndVisualHintType GetType();
	eRndVisualHintLife GetLifespan();
	TRndVisualHint* m_pNext;
};
struct TRndVisualHintQueue : public TRndVisualHint
{
	const TRndVisualHint* m_pParent;
	TRndVisualHintQueue() { m_pNext = 0; m_pParent = 0; } // FUNCTION: SHH 0x10fe9920
	virtual ~TRndVisualHintQueue() { m_pNext = 0; m_pParent = 0; m_type = RND_VISUALHINT_NUMTYPES; } // FUNCTION: SHH 0x10fe9990
	void Clean();
	TRndVisualHint* GetHead() const;
	void Remove(eRndVisualHintType hintType);
	void Remove(TRndVisualHint* pDeadHint);
private:
	friend struct TRndVisualHintManager;
	void Add(TRndVisualHint* pHint);
};













// Empties the queue without deleting its hints: the list then continues directly with the parent's hints.
inline void TRndVisualHintQueue::Clean() // FUNCTION: SHH 0x10fe8e40
{
	ASSERTMSG(m_type == RND_VISUALHINT_NONE, "Deleted!");
	m_pNext = const_cast<TRndVisualHint*>(m_pParent);
}





// Puts a hint at the front of the queue, before the parent's hints.
inline void TRndVisualHintQueue::Add(TRndVisualHint* pHint) // FUNCTION: SHH 0x1115b0c0
{
	ASSERT(pHint);
	ASSERTMSG(m_type == RND_VISUALHINT_NONE, "Deleted!");

	pHint->m_pNext = m_pNext;
	m_pNext = pHint;
}
// Holds the persistent and temporary hints of one object; searches run on into the parent object's hints.
struct TRndVisualHintManager
{
	enum { RND_VISUALHINT_THREAD_BUFFER_COUNT = 1 };
	TRndVisualHintQueue m_hintQueue[2];
	int m_threadIndex;
	static TRndVisualHintManagerLink* s_pTempLink[1];
	static unsigned int s_bIsValid[1];
	static void Init();
	static void Clean();
private:
	void CopyTemporaryHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent);
	void CopyPersistentHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent);
public:
	TRndVisualHintManager();
	~TRndVisualHintManager();
	void SetParent(const TRndVisualHintManager* pParent);
	void SynchronizeForMultiThreading(TRndVisualHintManager& original);
	void Add(TRndVisualHint* pHint);
	TRndVisualHint* GetFirstHintOfType(eRndVisualHintType visualHintType, eRndVisualHintLife hintLife);
	void Remove(eRndVisualHintType hintType);
	void Remove(TRndVisualHint*);
	TRndVisualHintQueue& GetQueue(eRndVisualHintLife lifeSpan);
	TRndVisualHint* GetTemporaryHintHead() const { return m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext; }
	void OnMapUnload();
	static void BeginFrame();
	static void EndFrame();
};
// Deletes the persistent hints of one type, then empties both queues, so that all other hints are dropped too.
inline void TRndVisualHintManager::Remove(eRndVisualHintType hintType)
{
	m_hintQueue[0].Remove(hintType);
	m_hintQueue[0].Clean();
	m_hintQueue[1].Clean();
}

// The temporary queue's parent is the persistent queue.
inline TRndVisualHintManager::TRndVisualHintManager() // FUNCTION: SHH 0x10fe9880
{
	m_threadIndex = -1;
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pParent = &m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT];
	m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].Clean();
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].Clean();
}
// Deletes all persistent hints; temporary ones are only unlinked, as they live in the frame's stack pool.
inline TRndVisualHintManager::~TRndVisualHintManager() // FUNCTION: SHH 0x10fe9a50
{
	Remove(RND_VISUALHINT_NUMTYPES);
	m_threadIndex = -1;
}
// Returns which kind of hint this is; it tells the caller which subclass to cast to.
inline eRndVisualHintType TRndVisualHint::GetType()
{
	return m_type;
}
// Returns the first hint; when the queue is empty this is the parent queue, or null without a parent.
inline TRndVisualHint* TRndVisualHintQueue::GetHead() const
{
	return m_pNext;
}
// Returns whether the hint is temporary (one frame) or persistent.
inline eRndVisualHintLife TRndVisualHint::GetLifespan()
{
	return m_lifespan;
}
// Returns the queue of persistent or temporary hints; lifeSpan is not checked.
inline TRndVisualHintQueue& TRndVisualHintManager::GetQueue(eRndVisualHintLife lifeSpan)
{
	return m_hintQueue[lifeSpan];
}
// Makes hint searches continue in the parent's hints, or end here if pParent is null. Empties both queues.
inline void TRndVisualHintManager::SetParent(const TRndVisualHintManager* pParent)
{
	if (pParent)
		m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].m_pParent = &pParent->m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY];
	else
		m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].m_pParent = 0;
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pParent = &m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT];
	m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].Clean();
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].Clean();
}

#endif
