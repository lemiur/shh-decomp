#include "ICinematicLoader.h"
#include "IStreamedCinematicManager.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdTrivialMemoryPool.h"
#include "../../Slayer/StdOS/PC/StdThreading_PCXbox.h"
#include "../../Slayer/StdOS/StdThreading.h"
// GLOBAL: SHH 0x11aa12a4
IStreamedCinematicManager* ICinematicLoader::s_pFinalizeCinematic;
// GLOBAL: SHH 0x11aa12a8
TSynchronizationEvent* ICinematicLoader::s_pLoadSync;
#include "StdTimer.h"
#define RunningFromMainThread (Threading_GetCurrentThreadIndex() == 0)

int CompareCinematics(const IStreamedCinematicManager** ppCine1, const IStreamedCinematicManager** ppCine2) // STUB: SHH 0x10756a80 // Awaiting the project relocation comparison.
{
	int nFirstOrder = (*ppCine1)->GetCinematicOrder();
	int nSecondOrder = (*ppCine2)->GetCinematicOrder();
	if (nFirstOrder >= nSecondOrder)
		return 1;
	return -1;
}


INSTANCE_IMPLEMENT(ICinematicLoader, IEntity) // FUNCTION: SHH 0x10756ac0 // FUNCTION: SHH 0x10756ad0 // FUNCTION: SHH 0x10756ae0 // FUNCTION: SHH 0x10756af0 // FUNCTION: SHH 0x10756b00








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














































































































void ICinematicLoader::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10757490
{
	FinalizeAsyncLoad();
}






void ICinematicLoader::FinalizeAsyncLoad() // STUB: SHH 0x107574b0 // Awaiting the project relocation comparison.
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





// STUB: SHH 0x10756e70 ?InitInLevel@ICinematicLoader@@UAEXXZ // Recover collection, ordering, and memory-pool setup.
// STUB: SHH 0x107572e0 ?EnsureLoaded@ICinematicLoader@@QAEXH@Z // Recover the async load and retry branches.
// STUB: SHH 0x107573f0 ?AsyncStreamFunc@ICinematicLoader@@CAXABUTIDString@@PAX@Z // Recover the worker's ownership and synchronization.

// STUB: SHH 0x10757540 ?LoadNext@ICinematicLoader@@QAE_NH_N@Z // Recover the synchronous and asynchronous load paths.
// STUB: SHH 0x10757770 ?CreateMemoryPool@ICinematicLoader@@AAE_NXZ // Recover the pool allocation and lifetime.
// STUB: SHH 0x10757870 ?CalculatePoolSize@ICinematicLoader@@AAEXXZ // Recover peak memory sizing across cinematics.
// FUNCTION: SHH 0x10757cf0 ?GetTypeInfo@ICinematicLoader@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10757d20 ?IsTypeOf@ICinematicLoader@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10757db0 ?GetParentTypeInfo@ICinematicLoader@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10757de0 ?GetTypeName@ICinematicLoader@@UAEPBDXZ
// FUNCTION: SHH 0x10757e00 ?IsEditorType@ICinematicLoader@@UBE_NXZ
// FUNCTION: SHH 0x10757e10 ??_EICinematicLoader@@UAEPAXI@Z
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

// FUNCTION: SHH 0x10758570 ?CreateInstance@?$TScriptDefTemplate@UICinematicLoader@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107586f0 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicLoader@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10758720 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicLoader@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107588c0 ??_G?$TScriptDefTemplate@UICinematicLoader@@@@UAEPAXI@Z
