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











template <class T>
typename TEffectInstanceFixedPool<T>::TDustinIsShit* TEffectInstanceFixedPool<T>::GetItem(unsigned short nIndex)
{
	if (nIndex == INVALID_INDEX)
		return 0;
	ASSERT((nIndex >= 0) && (nIndex < m_nCount));
	return m_pMasterList + nIndex;
}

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
		pItem->m_prev = static_cast<unsigned short>(i - 1);
		pItem->m_next = static_cast<unsigned short>(i + 1);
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

inline TEffectsInstanceListData::TEffectsInstanceListData()
{
	for (int i = 0, count = FXTOTAL; i < count; ++i)
	{
		m_nInstanceActive[i] = 0;
		m_nInstancePeak[i] = 0;
	}
}

inline TEffectsInstanceListData::~TEffectsInstanceListData()
{
	m_aParticleInstList.Clear();
	m_aMeshInstList.Clear();
}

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






inline TFXInstance* TEffectsInstanceListData::AllocInstance(TResource<TFXTemplate>& pTemplate)
{
	TFXInstance* pInstance = 0;
	ASSERTMSG(pTemplate.IsPtrValid(), TString("TEffectsInstanceListData::AllocInstance() - Invalid template passed in!  This should NEVER occur."));

	TFXType type = pTemplate->GetType();
	switch (type)
	{
	case FXPARTICLE:
		pInstance = m_aParticleInstList.Allocate();
		if (pInstance)
			static_cast<TFXParticleInstance*>(pInstance)->ClearEmitter();
		if (!pInstance)
			Warning(WARNING_FXArt, "Particle instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXMESH:
		pInstance = m_aMeshInstList.Allocate();
		if (!pInstance)
			Warning(WARNING_FXArt, "Mesh instance limit reached! Tell MarkB the where and how this happened.");
		break;
	case FXSTRIP:
		break;
	}
	if (pInstance)
	{
		++m_nInstanceActive[type];
		if (m_nInstanceActive[type] > m_nInstancePeak[type])
			m_nInstancePeak[type] = m_nInstanceActive[type];
	}
	return pInstance;
}




















typedef TPersistentData<TEffectsInstanceListData> TEffectsInstanceData;


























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

void TFXEffectsInstanceManager::Init() // STUB: SHH 0x10ffacc0 // Recover the persistent-data wrapper's retail inline stack frame.
{
	TEffectsInstanceData::Init();
}

void TFXEffectsInstanceManager::Deinit() // STUB: SHH 0x10ffacd0 // Recover the persistent-data wrapper's retail inline stack frame.
{
	TEffectsInstanceData::Deinit();
}

void TFXEffectsInstanceManager::Reset() // STUB: SHH 0x10fface0 // Recover the persistent-data access helper's retail inline stack frame.
{
	TEffectsInstanceData::Get().Reset();
}

void TFXEffectsInstanceManager::InitParticleInstancePool(unsigned int nSize) // STUB: SHH 0x10ffad20 // Recover the inline frame for persistent-data and pool setup.
{
	TEffectsInstanceData::Get().SetParticleInstanceSize(nSize);
}

void TFXEffectsInstanceManager::InitMeshInstancePool(unsigned int nSize) // STUB: SHH 0x10ffad60 // Recover the inline frame for persistent-data and pool setup.
{
	TEffectsInstanceData::Get().SetMeshInstanceSize(nSize);
}

int TFXEffectsInstanceManager::GetInstancePeak(int aInstanceType) // FUNCTION: SHH 0x10ffada0
{
	return TEffectsInstanceData::FastGet().GetInstancePeak(static_cast<TFXType>(aInstanceType));
}

int TFXEffectsInstanceManager::GetInstanceActive(int aInstanceType) // FUNCTION: SHH 0x10ffadd0
{
	return TEffectsInstanceData::FastGet().GetInstanceActive(static_cast<TFXType>(aInstanceType));
}

TFXInstance* TFXEffectsInstanceManager::AllocDynamicInstance(TResource<TFXTemplate>& pTemplate) // FUNCTION: SHH 0x10ffae00 // Recover the inline frame for persistent-data and allocation dispatch.
{
	return TEffectsInstanceData::FastGet().AllocInstance(pTemplate);
}

void TFXEffectsInstanceManager::FreeDynamicInstance(TFXInstance* pInstance) // FUNCTION: SHH 0x10ffae20
{
	TEffectsInstanceData::FastGet().FreeInstance(pInstance);
}

// STUB: SHH 0x10ffaea0 ?Reset@TEffectsInstanceListData@@QAEXXZ // Recover the fixed-pool reset calls' inline stack layout.
// STUB: SHH 0x10ffaf20 ?AllocInstance@TEffectsInstanceListData@@QAEPAUTFXInstance@@AAU?$TResource@UTFXTemplate@@@@@Z // Recover object construction and resource lifetime in the instance-type switch.
// FUNCTION: SHH 0x10ffb240 ?FreeInstance@TEffectsInstanceListData@@QAEXPAUTFXInstance@@@Z
// STUB: SHH 0x10ffb400 ?Init@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXH@Z // Recover the allocation and list initialization inline frame.
// STUB: SHH 0x10ffb4a0 ?Reset@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ // Recover list rebuild and placement construction during reset.
// STUB: SHH 0x10ffb850 ?Clear@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXXZ // Recover fixed-pool array deletion and clearing inline frame.
// STUB: SHH 0x10ffb8f0 ?Allocate@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEPAUTFXParticleInstance@@XZ // Recover the lock lifetime and allocation unwind funclet.
// STUB: SHH 0x10ffba60 ?Free@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAEXPAUTFXParticleInstance@@@Z // Recover lock and list relinking temporary placement.
// STUB: SHH 0x10ffbc30 ?Init@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXH@Z // Recover the allocation and list initialization inline frame.
// STUB: SHH 0x10ffbcd0 ?Reset@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ // Recover list rebuild and placement construction during reset.
// STUB: SHH 0x10ffc080 ?Clear@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXXZ // Recover fixed-pool array deletion and clearing inline frame.
// STUB: SHH 0x10ffc120 ?Allocate@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEPAUTFXMeshInstance@@XZ // Recover the lock lifetime and allocation unwind funclet.
// STUB: SHH 0x10ffc290 ?Free@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAEXPAUTFXMeshInstance@@@Z // Recover lock and list relinking temporary placement.
// STUB: SHH 0x10ffc460 ?Init@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ // Recover the persistent-data allocation frame.
// STUB: SHH 0x10ffc540 ??0TEffectsInstanceListData@@QAE@XZ // Recover member construction and its unwind funclet.
// STUB: SHH 0x10ffc620 ??1?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@QAE@XZ // Recover the fixed-pool destructor's inline Clear frame.
// STUB: SHH 0x10ffc640 ?Deinit@?$TPersistentData@UTEffectsInstanceListData@@@@SA_NXZ // Recover persistent-data deletion and reference-count frame.
// STUB: SHH 0x10ffc6d0 ??1TEffectsInstanceListData@@QAE@XZ // Recover member destruction and its unwind funclet.
// STUB: SHH 0x10ffc750 ??1?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@QAE@XZ // Recover the fixed-pool destructor's inline Clear frame.
// FUNCTION: SHH 0x10ffc770 ?GetItem@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc7f0 ?GetIndex@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc880 ?GetItem@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEPAUTDustinIsShit@1@G@Z
// FUNCTION: SHH 0x10ffc900 ?GetIndex@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@IAEHPAUTDustinIsShit@1@@Z
// FUNCTION: SHH 0x10ffc990 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXParticleInstance@@@@SAXPAXPAU01@@Z
// FUNCTION: SHH 0x10ffc9a0 ??3TDustinIsShit@?$TEffectInstanceFixedPool@UTFXMeshInstance@@@@SAXPAXPAU01@@Z
