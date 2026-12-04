#include "AISensorHearCharacter.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "AISensorMgr.h"
#include "AIWorkingMemory.h"






























TAISensorHearCharacter::TAISensorHearCharacter() // FUNCTION: SHH 0x1068fa90
{

}









void TAISensorHearCharacter::Save() // FUNCTION: SHH 0x1068fab0
{

}

void TAISensorHearCharacter::Load() // FUNCTION: SHH 0x1068fac0
{

}










float TAISensorHearCharacter::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x1068fad0
{
	float fSenseDist = m_pAI->GetHearingRange() + fStimRadius;
	return fSenseDist * fSenseDist;
}









TAIWMFact* TAISensorHearCharacter::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // STUB: SHH 0x1068fb10
{



	// Recover the retail control flow and call sites.
	return 0;










































}











float TAISensorHearCharacter::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // STUB: SHH 0x1068fd90
{


	// Recover the retail control flow and call sites.




	return 0;
























}









void TAISensorHearCharacter::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x1068fef0
{
	if (!pFactList)
	{
		return;
	}




	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Disturbance, pFactList, fCompareTime);
}










bool TAISensorHearCharacter::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // STUB: SHH 0x1068ff60
{


	// Recover the retail control flow and call sites.

	return false;














}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690150 ??_GTAISensorHearCharacter@@UAEPAXI@Z
