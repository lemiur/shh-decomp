#include "AISensorMgr.h"
#include "StdDynArray.hpp"
struct TAISensorBase;
#include "AITools.h"
// FUNCTION: SHH 0x1060b520 ??0?$TArray@PAUTAISensorBase@@@@QAE@XZ
// FUNCTION: SHH 0x1060b5a0 ??1?$TArray@PAUTAISensorBase@@@@UAE@XZ
// FUNCTION: SHH 0x1060b690 ?Clear@?$TArray@PAUTAISensorBase@@@@QAEXXZ
// FUNCTION: SHH 0x1060b710 ?OnHeapSwitch@?$TArray@PAUTAISensorBase@@@@UAEXXZ
// FUNCTION: SHH 0x1060b750 ?OnHeapReset@?$TArray@PAUTAISensorBase@@@@UAEXXZ
// FUNCTION: SHH 0x1060b810 ?Add@?$TArray@PAUTAISensorBase@@@@QAEHABQAUTAISensorBase@@@Z
// FUNCTION: SHH 0x1060b970 ??_E?$TArray@PAUTAISensorBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1060b9b0 ?At@?$TArray@PAUTAISensorBase@@@@QAEAAPAUTAISensorBase@@H@Z
// FUNCTION: SHH 0x1060baa0 ?Erase@?$TArray@PAUTAISensorBase@@@@QAEXPAPAUTAISensorBase@@0@Z
// FUNCTION: SHH 0x1060bb80 ?Expand@?$TArray@PAUTAISensorBase@@@@AAEXH@Z
// FUNCTION: SHH 0x1060bc20 ?MoveToNewBuffer@?$TArray@PAUTAISensorBase@@@@AAEXXZ
// FUNCTION: SHH 0x1060bcd0 ?SetAllocLength@?$TArray@PAUTAISensorBase@@@@QAEXH@Z
// FUNCTION: SHH 0x1060be80 ?Allocate@?$TArray@PAUTAISensorBase@@@@CAPAPAUTAISensorBase@@H@Z

template TArray<TAISensorBase*>::TArray();
template TArray<TAISensorBase*>::~TArray();
template void TArray<TAISensorBase*>::Clear();
template void TArray<TAISensorBase*>::OnHeapSwitch();
template void TArray<TAISensorBase*>::OnHeapReset();
template int TArray<TAISensorBase*>::Add(TAISensorBase* const&);
template TAISensorBase*& TArray<TAISensorBase*>::At(int);
template void TArray<TAISensorBase*>::Erase(TAISensorBase**, TAISensorBase**);
template void TArray<TAISensorBase*>::Expand(int);
template void TArray<TAISensorBase*>::MoveToNewBuffer();
template void TArray<TAISensorBase*>::SetAllocLength(int);
template TAISensorBase** TArray<TAISensorBase*>::Allocate(int);

























void TAISensorMgr::Load() // FUNCTION: SHH 0x1060aa10
{

}

void TAISensorMgr::Save() // FUNCTION: SHH 0x1060aa20
{

}









void TAISensorMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x1060aa30
{
	m_pAI = pAI;
}








































































































































































































































































































































void TAISensorMgr::ClearProcessedStimuli() // FUNCTION: SHH 0x1060b170
{
	m_dProcessedStimuli.Clear();
	m_fStimulusListNewIterationTime = TAITools::GetElapsedTime();
}



































int TAISensorMgr::GetRayCastCount() const // FUNCTION: SHH 0x1060b220
{
	return m_nRayCastCount;
}

void TAISensorMgr::ClearRayCastCount() // FUNCTION: SHH 0x1060b240
{
	m_nRayCastCount = 0;
}

void TAISensorMgr::IncrementRayCastCount() // FUNCTION: SHH 0x1060b260
{
	m_nRayCastCount++;
}





