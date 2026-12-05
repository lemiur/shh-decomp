#include "ICinematicLoader.h"
#include "IStreamedCinematicManager.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdTrivialMemoryPool.h"
#include "../../Slayer/StdOS/PC/StdThreading_PCXbox.h"
#include "StdTimer.h"
#include "../../Slayer/StdOS/StdThreading.h"
// GLOBAL: SHH 0x11aa12a4
IStreamedCinematicManager* ICinematicLoader::s_pFinalizeCinematic;
// GLOBAL: SHH 0x11aa12a8
TSynchronizationEvent* ICinematicLoader::s_pLoadSync;
// Equal order values follow the same return branch as greater values.
int CompareCinematics(const IStreamedCinematicManager** ppCine1, const IStreamedCinematicManager** ppCine2) // FUNCTION: SHH 0x10756a80
{
	int order1 = (*ppCine1)->GetCinematicOrder();
	int order2 = (*ppCine2)->GetCinematicOrder();
	if (order1 >= order2)
	{
		return 1;
	}
	return -1;
}

INSTANCE_IMPLEMENT(ICinematicLoader, IEntity) // FUNCTION: SHH 0x10756ac0 // FUNCTION: SHH 0x10756ad0 // FUNCTION: SHH 0x10756ae0 // FUNCTION: SHH 0x10756af0 // FUNCTION: SHH 0x10756b00
#include "GO.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"




ICinematicLoader* GetCinematicLoader() // FUNCTION: SHH 0x10756b40
{
	return static_cast<ICinematicLoader*>(ICinematicLoader::GetSingleton());
}




ICinematicLoader::ICinematicLoader() : m_CurrentCinematic(-1), m_MemorySize(0), m_MemoryPool(0) // FUNCTION: SHH 0x10756b50
{
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK8;
	s_pLoadSync = new TSynchronizationEvent(true, true);
	m_timerGroup = 18;
}

ICinematicLoader::~ICinematicLoader() // FUNCTION: SHH 0x10756c40
{
	delete m_MemoryPool;
	m_MemoryPool = 0;

	delete s_pLoadSync;
	s_pLoadSync = 0;

	m_Cinematics.Clear();
}

bool ICinematicLoader::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10756d50
{
	IObject::SerializePersistentData(aArchive);

	aArchive << m_CurrentCinematic;

	return aArchive.errorMessage == 0;
}

void ICinematicLoader::CleanupSingleton() // FUNCTION: SHH 0x10756d90
{

	s_pLoadSync->WaitDone();
	s_pFinalizeCinematic = 0;

	if (m_CurrentCinematic >= 0 && m_CurrentCinematic < m_Cinematics.Length())
	{
		m_Cinematics[m_CurrentCinematic]->FreeAnims();
	}

	m_CurrentCinematic = -1;
	m_Cinematics.Reset();
	delete m_MemoryPool;
	m_MemoryPool = 0;
}

void ICinematicLoader::InitInLevel() // FUNCTION: SHH 0x10756e70
{
	m_Cinematics.Clear();


	TArray<IStreamedCinematicManager*> Cinematics;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(Cinematics), TProximity(), IStreamedCinematicManager::GetClassScriptDef(), true, (unsigned int)-1, false);


	Cinematics.Sort(reinterpret_cast<int (__cdecl*)(IStreamedCinematicManager* const*, IStreamedCinematicManager* const*)>(CompareCinematics));
	for (int i = 0; i < Cinematics.Length(); ++i)
	{
		if (Cinematics[i]->GetCinematicOrder() > 0 && Cinematics[i]->IsAssetDataValid())
		{
			m_Cinematics.Add(Cinematics[i]);
			Cinematics[i]->m_cinematicOrder = m_Cinematics.Length();
		}
	}


	for (int i = 0, count = m_Cinematics.Length() - 1; i < count; ++i)
	{
		if (m_Cinematics[i]->GetCinematicOrder() == m_Cinematics[i + 1]->GetCinematicOrder())
		{


			ASSERTMSG(NULL, TString("!!! Warning cinematics %s and %s have same order of %d! This can cause a crash when playing some cinematics.", m_Cinematics[i]->m_instanceName.ToCharPtr(), m_Cinematics[i + 1]->m_instanceName.ToCharPtr(), m_Cinematics[i]->GetCinematicOrder()));
		}
	}





	CalculatePoolSize();
	CreateMemoryPool();


	if (m_Cinematics.Length())
	{
		if (m_CurrentCinematic == -1)
		{
			LoadNext(0, true);
		}
		else
		{
			int current = m_CurrentCinematic;
			m_CurrentCinematic = -1;
			LoadNext(current, true);
		}
	}
}







void ICinematicLoader::EnsureLoaded(int cinematicIndex) // FUNCTION: SHH 0x107572e0
{
	if (cinematicIndex >= 0)
	{

		s_pLoadSync->WaitDone();


		FinalizeAsyncLoad();



		if (!m_Cinematics[cinematicIndex]->IsCinematicLoaded())


			LoadNext(cinematicIndex, false);
	}



	ASSERTMSG(cinematicIndex < 0 || m_Cinematics[cinematicIndex]->IsCinematicLoaded(), "Cinematic didn't load, wtf!");
}




void ICinematicLoader::AsyncStreamFunc(const TIDString& jobID, void* pUserData) // FUNCTION: SHH 0x107573f0
{
	s_pLoadSync->WaitDone();
	s_pLoadSync->Reset();
	s_bWaitingOnStreamTask = false;

	IStreamedCinematicManager* pCinematic = static_cast<IStreamedCinematicManager*>(pUserData);
	if (pCinematic)
	{
		ICinematicLoader* pStreamingLoader = static_cast<ICinematicLoader*>(GetSingleton());
		TTrivialMemoryPool* pPool = pStreamingLoader->m_MemoryPool;
		s_bAnimsAreLoading = true;
		s_bAsyncLoadFailed = false;
		TTrivialMemoryPool::PushMemoryPool(pPool);
		bool bLoaded = pCinematic->LoadAnims();
		TTrivialMemoryPool::PopMemoryPool();
		s_pFinalizeCinematic = pCinematic;
		s_bAnimsAreLoading = false;
		s_bAsyncLoadFailed = !bLoaded;
	}
	s_pLoadSync->Set();
}


void ICinematicLoader::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10757490
{
	FinalizeAsyncLoad();
}

#define RunningFromMainThread (Threading_GetCurrentThreadIndex() == 0)




void ICinematicLoader::FinalizeAsyncLoad() // FUNCTION: SHH 0x107574b0
{
	ASSERT(RunningFromMainThread);
	if (s_pFinalizeCinematic)
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "FinalizeStreamedCinematic");
		s_pFinalizeCinematic->InitializeObjects();
		s_pFinalizeCinematic = 0;
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}
}


#undef RunningFromMainThread

bool ICinematicLoader::LoadNext(int cinematicIndex, bool bAllowAsync) // FUNCTION: SHH 0x10757540
{
	while (s_bWaitingOnStreamTask)
	{
		Threading_Sleep(1.0f, false);
	}

	s_pLoadSync->WaitDone();
	FinalizeAsyncLoad();

	if (m_CurrentCinematic >= 0 && m_CurrentCinematic < m_Cinematics.Length())
	{
		m_Cinematics[m_CurrentCinematic]->FreeAnims();
	}

	m_CurrentCinematic = cinematicIndex;
	if (m_Cinematics.Length() == m_CurrentCinematic)
		return false;

	if (m_Cinematics[cinematicIndex]->IsCinematicLoaded())
		return true;

	if (m_MemoryPool)
		m_MemoryPool->Reset();

	if (IStandard->base.pIF->pStreamMgr->IsInInitialLoadPhase())
		bAllowAsync = false;

	if (bAllowAsync && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->setPackMode)
	{
		TIDString name = TIDStringLiteral("StreamCinematicAnims");
		s_bWaitingOnStreamTask = true;
		IStandard->base.pIF->pStreamMgr->AddExternalJob(name, AsyncStreamFunc, NULL, m_Cinematics[m_CurrentCinematic]);
	}
	else
	{
		TTrivialMemoryPool::PushMemoryPool(m_MemoryPool);
		m_Cinematics[cinematicIndex]->InitFinal();
		TTrivialMemoryPool::PopMemoryPool();
	}

	return true;
}

// GLOBAL: SHH 0x11aa12a0
volatile bool ICinematicLoader::s_bAnimsAreLoading; // volatile: The PC map records flags shared with the streaming task.
// GLOBAL: SHH 0x11aa12a1
volatile bool ICinematicLoader::s_bAsyncLoadFailed; // volatile: The PC map records flags shared with the streaming task.
// GLOBAL: SHH 0x11aa12a2
volatile bool ICinematicLoader::s_bWaitingOnStreamTask; // volatile: The PC map records flags shared with the streaming task.





bool ICinematicLoader::CreateMemoryPool() // FUNCTION: SHH 0x10757770
{
	if (m_MemoryPool && m_MemoryPool != m_MemoryPool) // BUG: Retail compares the pool member with itself.
	{
		TTrivialMemoryPool::Disable();
	}

	Mem_PushCategory("Cinematic Pool", MEMORYGROUP_CINEMATIC);
	m_MemoryPool = new TTrivialMemoryPool(reinterpret_cast<int>(this), m_MemorySize, m_MemorySize, PoolUse_GenericBlock);
	Mem_PopCategory("Cinematic Pool");

	if (!m_MemoryPool)
		return false;

	m_MemoryPool->Init();

	return true;
}

void ICinematicLoader::CalculatePoolSize() // FUNCTION: SHH 0x10757870
{
	m_MemorySize = 0;
	enum { CINEMATIC_POOL_OVERHEAD = 50 * 1024 };
	m_MemorySize += CINEMATIC_POOL_OVERHEAD;

	int largestCinematicSize = 0;
	int currentCinematicSize = 0;
	// The retail loop also accumulates the total size of all cinematics.
	int totalSize = 0;
	for (int i = 0; i < m_Cinematics.Length(); ++i)
	{
		currentCinematicSize = m_Cinematics[i]->GetAnimSize();
		totalSize += currentCinematicSize;
		if (currentCinematicSize > largestCinematicSize)
			largestCinematicSize = currentCinematicSize;
	}

	m_MemorySize += largestCinematicSize;
}

// FUNCTION: SHH 0x10757cf0 ?GetTypeInfo@ICinematicLoader@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10757d20 ?IsTypeOf@ICinematicLoader@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10757db0 ?GetParentTypeInfo@ICinematicLoader@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10757de0 ?GetTypeName@ICinematicLoader@@UAEPBDXZ
// FUNCTION: SHH 0x10757e00 ?IsEditorType@ICinematicLoader@@UBE_NXZ
// FUNCTION: SHH 0x10757e10 ??_EICinematicLoader@@UAEPAXI@Z
// FUNCTION: SHH 0x10758570 ?CreateInstance@?$TScriptDefTemplate@UICinematicLoader@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107586f0 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicLoader@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10758720 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicLoader@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107588c0 ??_G?$TScriptDefTemplate@UICinematicLoader@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10757e50 ?Clear@?$TArray@PAUIStreamedCinematicManager@@@@QAEXXZ
// FUNCTION: SHH 0x10757ed0 ?Reset@?$TArray@PAUIStreamedCinematicManager@@@@QAEXXZ
// FUNCTION: SHH 0x10757f80 ?Add@?$TArray@PAUIStreamedCinematicManager@@@@QAEHABQAUIStreamedCinematicManager@@@Z
// FUNCTION: SHH 0x107580e0 ?Sort@?$TArray@PAUIStreamedCinematicManager@@@@QAEXP6AHPBQAUIStreamedCinematicManager@@0@Z@Z
// FUNCTION: SHH 0x10758110 ?Sort@?$TArray@PAUIStreamedCinematicManager@@@@QAEXHHP6AHPBQAUIStreamedCinematicManager@@0@Z@Z
// FUNCTION: SHH 0x10758220 ?Expand@?$TArray@PAUIStreamedCinematicManager@@@@AAEXH@Z
// FUNCTION: SHH 0x107582c0 ?MoveToNewBuffer@?$TArray@PAUIStreamedCinematicManager@@@@AAEXXZ
// FUNCTION: SHH 0x10758370 ?SetAllocLength@?$TArray@PAUIStreamedCinematicManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10758520 ?Allocate@?$TArray@PAUIStreamedCinematicManager@@@@CAPAPAUIStreamedCinematicManager@@H@Z

template void TArray<IStreamedCinematicManager*>::Clear();
template void TArray<IStreamedCinematicManager*>::Reset();
template int TArray<IStreamedCinematicManager*>::Add(IStreamedCinematicManager* const&);
template void TArray<IStreamedCinematicManager*>::Sort(int (__cdecl*)(IStreamedCinematicManager* const*, IStreamedCinematicManager* const*));
template void TArray<IStreamedCinematicManager*>::Sort(int, int, int (__cdecl*)(IStreamedCinematicManager* const*, IStreamedCinematicManager* const*));
template void TArray<IStreamedCinematicManager*>::Expand(int);
template void TArray<IStreamedCinematicManager*>::MoveToNewBuffer();
template void TArray<IStreamedCinematicManager*>::SetAllocLength(int);
template IStreamedCinematicManager** TArray<IStreamedCinematicManager*>::Allocate(int);
