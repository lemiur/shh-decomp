#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "StdMap.h"
struct TAIObjectBase;
struct TAIDebugMsg;
struct TAI;
struct IAIHint;
#include "AIDebug.h"
// FUNCTION: SHH 0x1066f080 ??0?$TArray@PAUTAIObjectBase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1066f3b0 ??0?$TArray@PAUTAIDebugMsg@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1066f710 ?Add@?$TArray@PAX@@QAEHABQAX@Z
// FUNCTION: SHH 0x1066f870 ?Remove@?$TArray@PAX@@QAE_NH@Z
// FUNCTION: SHH 0x1066f970 ?Remove@?$TArray@PAUTAIObjectBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x1066f9e0 ?Clear@?$TArray@PAUTAI@@@@QAEXXZ
// FUNCTION: SHH 0x1066fa60 ?Clear@?$TArray@PAUTAIDebugMsg@@@@QAEXXZ
// FUNCTION: SHH 0x1066fb70 ?Remove@?$TArray@PAUTAIDebugMsg@@@@QAE_NH@Z
// FUNCTION: SHH 0x1066fbe0 ?At@?$TArray@PAX@@QAEAAPAXH@Z
// FUNCTION: SHH 0x1066fcd0 ?Erase@?$TArray@PAX@@QAEXPAPAX0@Z
// FUNCTION: SHH 0x1066fdb0 ?Expand@?$TArray@PAX@@AAEXH@Z
// FUNCTION: SHH 0x1066fe50 ?MoveToNewBuffer@?$TArray@PAX@@AAEXXZ
// FUNCTION: SHH 0x1066ff00 ?At@?$TArray@PAUTAIObjectBase@@@@QBEABQAUTAIObjectBase@@H@Z
// FUNCTION: SHH 0x1066fff0 ??$Add@PBQAUTAIObjectBase@@@?$TArray@PAUTAIObjectBase@@@@QAEXPBQAUTAIObjectBase@@0@Z
// FUNCTION: SHH 0x10670030 ?At@?$TArray@PAUTAIDebugMsg@@@@QBEABQAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x10670120 ??$Add@PBQAUTAIDebugMsg@@@?$TArray@PAUTAIDebugMsg@@@@QAEXPBQAUTAIDebugMsg@@0@Z
// FUNCTION: SHH 0x10670160 ?SetAllocLength@?$TArray@PAX@@QAEXH@Z
// FUNCTION: SHH 0x10670310 ?Allocate@?$TArray@PAX@@CAPAPAXH@Z
// FUNCTION: SHH 0x10670360 ??0?$TArray@PAX@@QAE@XZ
// FUNCTION: SHH 0x106703e0 ??1?$TArray@PAX@@UAE@XZ
// FUNCTION: SHH 0x106704d0 ?OnHeapSwitch@?$TArray@PAX@@UAEXXZ
// FUNCTION: SHH 0x10670510 ?OnHeapReset@?$TArray@PAX@@UAEXXZ
// FUNCTION: SHH 0x106705d0 ??_E?$TArray@PAX@@UAEPAXI@Z

template TArray<TAIObjectBase*>::TArray(TArray<TAIObjectBase*> const&);
template TArray<TAIDebugMsg*>::TArray(TArray<TAIDebugMsg*> const&);
template int TArray<void*>::Add(void* const&);
template bool TArray<void*>::Remove(int);
template bool TArray<TAIObjectBase*>::Remove(int);
template void TArray<TAI*>::Clear();
template void TArray<TAIDebugMsg*>::Clear();
template bool TArray<TAIDebugMsg*>::Remove(int);
template void*& TArray<void*>::At(int);
template void TArray<void*>::Erase(void**, void**);
template void TArray<void*>::Expand(int);
template void TArray<void*>::MoveToNewBuffer();
template TAIObjectBase* const& TArray<TAIObjectBase*>::At(int)const ;
template void TArray<TAIObjectBase*>::Add<TAIObjectBase* const*>(TAIObjectBase* const*, TAIObjectBase* const*);
template TAIDebugMsg* const& TArray<TAIDebugMsg*>::At(int)const ;
template void TArray<TAIDebugMsg*>::Add<TAIDebugMsg* const*>(TAIDebugMsg* const*, TAIDebugMsg* const*);
template void TArray<void*>::SetAllocLength(int);
template void** TArray<void*>::Allocate(int);
template TArray<void*>::TArray();
template TArray<void*>::~TArray();
template void TArray<void*>::OnHeapSwitch();
template void TArray<void*>::OnHeapReset();
// FUNCTION: SHH 0x1066f650 ?Clear@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IAIHint> >::Clear();
// FUNCTION: SHH 0x1066f8e0 ?Add@?$TArray@PAUTAIObjectBase@@@@QAEXABU1@@Z
template void TArray<TAIObjectBase*>::Add(TArray<TAIObjectBase*> const&);
// FUNCTION: SHH 0x1066fae0 ?Add@?$TArray@PAUTAIDebugMsg@@@@QAEXABU1@@Z
template void TArray<TAIDebugMsg*>::Add(TArray<TAIDebugMsg*> const&);
// GLOBAL: SHH 0x11a9d800
TMap<TAI*, unsigned int> TAIDebugMgr::m_dPathCounts;

// GLOBAL: SHH 0x11a9d840
TMap<TAI*, unsigned int> TAIDebugMgr::m_dPlanCounts;

// GLOBAL: SHH 0x11a9d7c0
TMap<TAI*, unsigned int> TAIDebugMgr::m_dCloseNodeCounts;

// GLOBAL: SHH 0x11a9d900
TMap<TAI*, unsigned int> TAIDebugMgr::m_dWalkableCounts;


























































































































































































































































































































































































































































































void TAIDebugMgr::IncrementPathCounter(TAI* pAI) // STUB: SHH 0x1066e9b0 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dPathCounts.Get(pAI, nExisting);
	m_dPathCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementPlanCounter(TAI* pAI) // STUB: SHH 0x1066e9f0 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dPlanCounts.Get(pAI, nExisting);
	m_dPlanCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementClosestNodesCounter(TAI* pAI) // STUB: SHH 0x1066ea30 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dCloseNodeCounts.Get(pAI, nExisting);
	m_dCloseNodeCounts.Set(pAI, nExisting + 1);
}

void TAIDebugMgr::IncrementWalkableCounter(TAI* pAI) // STUB: SHH 0x1066ea70 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dWalkableCounts.Get(pAI, nExisting);
	m_dWalkableCounts.Set(pAI, nExisting + 1);
}

unsigned int TAIDebugMgr::GetNumClosestNodes(TAI* pAI) // STUB: SHH 0x1066eab0 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dCloseNodeCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumPaths(TAI* pAI) // STUB: SHH 0x1066eae0 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dPathCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumPlans(TAI* pAI) // STUB: SHH 0x1066eb10 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dPlanCounts.Get(pAI, nExisting);
	return nExisting;
}

unsigned int TAIDebugMgr::GetNumWalkable(TAI* pAI) // STUB: SHH 0x1066eb40 // StdMap.h defines TMap::Get and Set in the class, so this compile expands them; retail calls them out of line.
{
	unsigned int nExisting = 0;
	m_dWalkableCounts.Get(pAI, nExisting);
	return nExisting;

}




