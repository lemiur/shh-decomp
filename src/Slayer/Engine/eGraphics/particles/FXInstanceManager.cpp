#include "RenderAPI.h"
#include "FXInstanceManager.h"
#include "FXParticleInstance.h"
#include "FXMeshInstance.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include "StdMemory.h"
#include "StdSimple.h"
template <class T>
struct TEffectInstanceFixedPool
{
protected:
	enum { INVALID_INDEX = 0xFFFF };

	struct TDustinIsShit
	{
		T m_instance;
		unsigned short m_prev;
		unsigned short m_next;
		unsigned short Next() const { return m_next; } void SetLinks(unsigned short prev, unsigned short next) { m_prev = prev; m_next = next; }
		TDustinIsShit() : m_prev(INVALID_INDEX), m_next(INVALID_INDEX) {}
		bool Allocated() const { return m_prev == INVALID_INDEX && m_prev == m_next; }
		static void* operator new(unsigned int, TDustinIsShit* pItem) { return pItem; }
		static void operator delete(void*) {}
		static void operator delete(void*, TDustinIsShit*) {}
	};

private:
	TDustinIsShit* m_pMasterList;
	TDustinIsShit* m_pFreeList;
	int m_nCount;
	int m_nActive;
	int m_nAllocated;
	int m_nFreed;

protected:
	TDustinIsShit* GetItem(unsigned short nIndex);
	int GetIndex(TDustinIsShit* pItem);

public:
	TEffectInstanceFixedPool(int nCount = 0) : m_pMasterList(0) { Init(nCount); }
	~TEffectInstanceFixedPool() { Clear(); }
	void Init(int nCount);
	void Reset();
	void Clear();
	T* Allocate();
	void Free(T* pItem);
};










// Converts a slot index into a pointer to that slot, or returns null for INVALID_INDEX.
template <class T>
inline typename TEffectInstanceFixedPool<T>::TDustinIsShit* TEffectInstanceFixedPool<T>::GetItem(unsigned short nIndex)
{
	if (nIndex == INVALID_INDEX)
		return 0;
	ASSERT((nIndex >= 0) && (nIndex < m_nCount));
	return m_pMasterList + nIndex;
}
// Converts a slot pointer into its index in the pool, or returns INVALID_INDEX for null.
template <class T>
inline int TEffectInstanceFixedPool<T>::GetIndex(TDustinIsShit* pItem)
{
	if (pItem)
	{
		ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(TDustinIsShit) * m_nCount))));
		return (reinterpret_cast<unsigned int>(pItem) - reinterpret_cast<unsigned int>(m_pMasterList)) / sizeof(TDustinIsShit);
	}
	else
		return INVALID_INDEX;
}












// Discards the current contents and allocates one block with room for nCount instances, all on the free list. A
// count of 0 leaves the pool empty.
template <class T>
inline void TEffectInstanceFixedPool<T>::Init(int nCount)
{
	Clear();
	m_nCount = nCount;
	if (nCount == 0)
		m_pMasterList = 0;
	else
	{
		m_pMasterList = static_cast<TDustinIsShit*>(__Mem_Allocate(sizeof(TDustinIsShit) * nCount, __alignof(TDustinIsShit), __FILE__, __LINE__));
		MemSet(m_pMasterList, 0, sizeof(TDustinIsShit) * nCount);
		Reset();
	}
	m_pFreeList = m_pMasterList;
}

// Destroys the instances still in use and links every slot back into the free list. Needs over 3 slots.
template <class T>
inline void TEffectInstanceFixedPool<T>::Reset()
{
	ASSERTMSG(m_nCount > 3, TString("TEffectInstanceFixedPool::Reset() - The fixed pool only has %d elements!  Are you CRAZY?!?  Why do you even need a fixed pool?  -DAM", m_nCount));

	TDustinIsShit* pItem = m_pMasterList;
	if (pItem->Allocated())
		delete pItem;
	pItem->SetLinks(INVALID_INDEX, 1);

	++pItem;

	for (int i = 1; i < m_nCount - 1; ++i)
	{
		if (pItem->Allocated())
			delete pItem;
		pItem->SetLinks(static_cast<unsigned short>(i - 1),
			static_cast<unsigned short>(i + 1));
		++pItem;
	}

	if (pItem->Allocated())
		delete pItem;
	pItem->SetLinks(static_cast<unsigned short>(m_nCount - 2), INVALID_INDEX);

	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
	m_pFreeList = m_pMasterList;
}

// Destroys the instances still in use and releases the pool's memory block, unless it is in the global heap.
template <class T>
inline void TEffectInstanceFixedPool<T>::Clear()
{
	if (m_pMasterList)
	{
		Reset();
		if (!Mem_DataIsInGlobalHeap(m_pMasterList))
			Mem_Free(m_pMasterList);
	}
	m_pMasterList = 0;
	m_pFreeList = 0;
	m_nCount = 0;
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}





// Takes a slot from the free list and constructs an instance in it. Returns null when the pool is full.
template <class T>
inline T* TEffectInstanceFixedPool<T>::Allocate()
{
	ASSERT((m_nActive >= 0) && (m_nActive <= m_nCount));
	TDustinIsShit* pItem = m_pFreeList;
	if (m_pFreeList)
	{

		m_pFreeList = GetItem(m_pFreeList->Next());
		++m_nActive;
		++m_nAllocated;
		pItem = new (pItem) TDustinIsShit;
		return &pItem->m_instance;
	}
	return 0;
}




// Destroys an instance and puts its slot at the head of the free list. If the pool was full, the slot gets the
// same links as one in use, so a later Reset would destroy it a second time.
template <class T>
inline void TEffectInstanceFixedPool<T>::Free(T* pItem)
{
	ASSERT(pItem);
	ASSERT(((Slong)pItem >= (Slong)m_pMasterList) && ((Slong)pItem < ((Slong)m_pMasterList + (sizeof(TDustinIsShit) * m_nCount))));

	TDustinIsShit* pToDelete = reinterpret_cast<TDustinIsShit*>(pItem);

	ASSERT(pToDelete->Allocated());
	delete pToDelete;
	pToDelete->SetLinks(INVALID_INDEX, static_cast<unsigned short>(GetIndex(m_pFreeList)));


	m_pFreeList = pToDelete;
	--m_nActive;
	++m_nFreed;
}
// Pools of particle and mesh effect instances, with active and peak counts for each effect type.
struct TEffectsInstanceListData
{
	TEffectsInstanceListData();
	~TEffectsInstanceListData();
	void Reset();
	void SetParticleInstanceSize(unsigned int nSize) { m_aParticleInstList.Init(nSize); }
	void SetMeshInstanceSize(unsigned int nSize) { m_aMeshInstList.Init(nSize); }
	TFXInstance* AllocInstance(TResource<TFXTemplate>& pTemplate);
	void FreeInstance(TFXInstance* pFree);
	int GetInstancePeak(TFXType aInstanceType) { return m_nInstancePeak[aInstanceType]; }
	int GetInstanceActive(TFXType aInstanceType) { return m_nInstanceActive[aInstanceType]; }

	TEffectInstanceFixedPool<TFXParticleInstance> m_aParticleInstList;
	TEffectInstanceFixedPool<TFXMeshInstance> m_aMeshInstList;
private:
	int m_nInstanceActive[FXTOTAL];
	int m_nInstancePeak[FXTOTAL];
};
// Starts with empty pools; the pool sizes are set separately.
inline TEffectsInstanceListData::TEffectsInstanceListData()
{
	for (int i = 0, count = FXTOTAL; i < count; ++i)
	{
		m_nInstanceActive[i] = 0;
		m_nInstancePeak[i] = 0;
	}
}
// Destroys the particle and mesh instances still in use and frees both pools.
inline TEffectsInstanceListData::~TEffectsInstanceListData()
{
	m_aParticleInstList.Clear();
	m_aMeshInstList.Clear();
}
// Destroys all pooled effect instances and sets the active and peak counts back to 0.
inline void TEffectsInstanceListData::Reset()
{
	for (int i = 0, count = FXTOTAL; i < count; ++i)
	{
		m_nInstanceActive[i] = 0;
		m_nInstancePeak[i] = 0;
	}
	m_aMeshInstList.Reset();
	m_aParticleInstList.Reset();
}



// Takes an instance of the template's type from the particle or mesh pool and updates the active and peak
// counts. Returns null, with an art warning, when the pool is full. Strip effects are not supported and also
// return null.
inline TFXInstance* TEffectsInstanceListData::AllocInstance(TResource<TFXTemplate>& pTemplate)
{

























	ASSERTMSG(pTemplate.IsPtrValid(), TString("TEffectsInstanceListData::AllocInstance() - Invalid template passed in!  This should NEVER occur."));

	TFXInstance* pOut;
	TFXType fxType = pTemplate->GetType();
	switch (fxType)
	{
	case FXPARTICLE:
		pOut = m_aParticleInstList.Allocate();
		if (pOut)
			static_cast<TFXParticleInstance*>(pOut)->ClearEmitter();
		if (!pOut)
			Warning(WARNING_FXArt, "Particle instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXMESH:
		pOut = m_aMeshInstList.Allocate();
		if (!pOut)
			Warning(WARNING_FXArt, "Mesh instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXSTRIP:
		{
		}
	default:
		pOut = 0;
		break;
	}
	if (pOut)
	{
		++m_nInstanceActive[fxType];
		if (m_nInstanceActive[fxType] > m_nInstancePeak[fxType])
			m_nInstancePeak[fxType] = m_nInstanceActive[fxType];
	}
	return pOut;
}

typedef TPersistentData<TEffectsInstanceListData> TEffectsInstanceData;














// Returns a particle or mesh instance to its pool, or deletes a strip instance, and lowers the active count for
// its type.
inline void TEffectsInstanceListData::FreeInstance(TFXInstance* pFree)
{
	ASSERTMSG(pFree, TString("TFXEffectsInstanceManager::FreeInstance() - No instance to delete!"));
	TFXType type = pFree->GetType();
	switch (type)
	{
	case FXPARTICLE:
		m_aParticleInstList.Free(static_cast<TFXParticleInstance*>(pFree));
		break;
	case FXMESH:
		m_aMeshInstList.Free(static_cast<TFXMeshInstance*>(pFree));
		break;
	case FXSTRIP:
		delete pFree;
		break;
	}
	--m_nInstanceActive[type];
}
// Creates the shared instance data on the first call; later calls only add a user.
void TFXEffectsInstanceManager::Init() // FUNCTION: SHH 0x10ffacc0
{
	TEffectsInstanceData::Init();
}
// Drops one user of the shared instance data and deletes it when none are left.
void TFXEffectsInstanceManager::Deinit() // FUNCTION: SHH 0x10ffacd0
{
	TEffectsInstanceData::Deinit();
}
// Destroys all active particle and mesh instances and clears their counts, for example on map unload.
void TFXEffectsInstanceManager::Reset() // FUNCTION: SHH 0x10fface0
{
	TEffectsInstanceData::Get().Reset();
}
// Allocates the pool that limits how many particle instances can exist at once.
void TFXEffectsInstanceManager::InitParticleInstancePool(unsigned int nSize) // FUNCTION: SHH 0x10ffad20
{
	TEffectsInstanceData::Get().SetParticleInstanceSize(nSize);
}
// Allocates the pool that limits how many mesh effect instances can exist at once.
void TFXEffectsInstanceManager::InitMeshInstancePool(unsigned int nSize) // FUNCTION: SHH 0x10ffad60
{
	TEffectsInstanceData::Get().SetMeshInstanceSize(nSize);
}
// Returns the highest number of instances of this effect type that were active at the same time.
int TFXEffectsInstanceManager::GetInstancePeak(int aInstanceType) // FUNCTION: SHH 0x10ffada0
{
	return TEffectsInstanceData::FastGet().GetInstancePeak(static_cast<TFXType>(aInstanceType));
}
// Returns how many instances of this effect type are active now.
int TFXEffectsInstanceManager::GetInstanceActive(int aInstanceType) // FUNCTION: SHH 0x10ffadd0
{
	return TEffectsInstanceData::FastGet().GetInstanceActive(static_cast<TFXType>(aInstanceType));
}
// Returns a pooled instance for the template's effect type; null when the pool is full or for a strip.
TFXInstance* TFXEffectsInstanceManager::AllocDynamicInstance(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffae00 // Recover the inline frame for persistent-data and allocation dispatch.
{
	return TEffectsInstanceData::FastGet().AllocInstance(pTemplate);
}
// Gives an instance from AllocDynamicInstance back to its pool.
void TFXEffectsInstanceManager::FreeDynamicInstance(TFXInstance* pInstance) // FUNCTION: SHH 0x10ffae20
{
	TEffectsInstanceData::FastGet().FreeInstance(pInstance);
}

// FUNCTION: SHH 0x10ffaea0 ?Reset@TEffectsInstanceListData@@QAEXXZ
// FUNCTION: SHH 0x10ffaf20 ?AllocInstance@TEffectsInstanceListData@@QAEPAUTFXInstance@@AAU?$TResource@UTFXTemplate@@@@@Z
// FUNCTION: SHH 0x10ffb240 ?FreeInstance@TEffectsInstanceListData@@QAEXPAUTFXInstance@@@Z
// FUNCTION: SHH 0x10ffb400 ?Init@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXH@Z
// FUNCTION: SHH 0x10ffb4a0 ?Reset@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ffb850 ?Clear@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ffb8f0 ?Allocate@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEPAUTFXParticleInstance@@XZ
// FUNCTION: SHH 0x10ffba60 ?Free@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXPAUTFXParticleInstance@@@Z
// FUNCTION: SHH 0x10ffbc30 ?Init@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXH@Z
// FUNCTION: SHH 0x10ffbcd0 ?Reset@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ffc080 ?Clear@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10ffc120 ?Allocate@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEPAUTFXMeshInstance@@XZ
// FUNCTION: SHH 0x10ffc290 ?Free@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXPAUTFXMeshInstance@@@Z
// FUNCTION: SHH 0x10ffc460 ?Init@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ
// FUNCTION: SHH 0x10ffc540 ??0TEffectsInstanceListData@@QAE@XZ
// FUNCTION: SHH 0x10ffc620 ??1?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10ffc640 ?Deinit@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ
// FUNCTION: SHH 0x10ffc6d0 ??1TEffectsInstanceListData@@QAE@XZ
// FUNCTION: SHH 0x10ffc750 ??1?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10ffc770 ?GetItem@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc7f0 ?GetIndex@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc880 ?GetItem@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc900 ?GetIndex@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc990 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@SAXPAXPAU01@@Z
// FUNCTION: SHH 0x10ffc9a0 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@SAXPAXPAU01@@Z
