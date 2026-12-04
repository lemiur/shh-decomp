#include "AISensorHearDisturbance.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AISensorMgr.h"
#include "AIWorkingMemory.h"






























TAISensorHearDisturbance::TAISensorHearDisturbance() // FUNCTION: SHH 0x10690190
{

}










float TAISensorHearDisturbance::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106901b0
{
	float fSenseDist = m_pAI->GetHearingRange() + fStimRadius;
	return fSenseDist * fSenseDist;
}









TAIWMFact* TAISensorHearDisturbance::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // STUB: SHH 0x106901f0
{



	// Recover the retail control flow and call sites.
	return 0;

































}











float TAISensorHearDisturbance::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // STUB: SHH 0x106903d0
{


	// Recover the retail control flow and call sites.



	return 0;





























}









void TAISensorHearDisturbance::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x10690520
{
	if (!pFactList)
	{
		return;
	}




	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Disturbance, pFactList, fCompareTime);
}










bool TAISensorHearDisturbance::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // STUB: SHH 0x10690590
{


	// Recover the retail control flow and call sites.

	return false;







}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690720 ??_ETAISensorHearDisturbance@@UAEPAXI@Z
