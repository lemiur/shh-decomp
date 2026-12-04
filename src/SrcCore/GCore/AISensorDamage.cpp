#include "AISensorDamage.h"
#include "AIWorldState.h"
#include <float.h>
#include "GObjects/AI.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"
#include "AITools.h"



























TAISensorDamage::TAISensorDamage() // FUNCTION: SHH 0x1068f060
{
	m_fStimulationThreshold = 0.0f;
	m_fStimulationMax = FLT_MAX;
}

TAISensorDamage::~TAISensorDamage() // FUNCTION: SHH 0x1068f0a0
{

}









void TAISensorDamage::Save() // FUNCTION: SHH 0x1068f0c0
{

}

void TAISensorDamage::Load() // FUNCTION: SHH 0x1068f0d0
{

}









float TAISensorDamage::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x1068f0e0
{
	return FLT_MAX;
}










bool TAISensorDamage::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // STUB: SHH 0x1068f100
{

	// Recover the retail control flow and call sites.

	return false;






















}









bool TAISensorDamage::IsDamagerMyTarget(unsigned int hDamager) // FUNCTION: SHH 0x1068f240
{
	if (!hDamager || hDamager == m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}
	return false;

}









TAIWMFact* TAISensorDamage::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // STUB: SHH 0x1068f280
{




	// Recover the retail control flow and call sites.
	return 0;





























































}









void TAISensorDamage::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068f4a0
{
	if (!pFact || !pStimRecord)
	{
		return;
	}


	pFact->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
}











void TAISensorDamage::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x1068f4d0
{
	if (!pFactList)
	{
		return;
	}

	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Damage, pFactList, TAITools::GetElapsedTime());

}









bool TAISensorDamage::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // STUB: SHH 0x1068f510
{


	// Recover the retail control flow and call sites.



	return false;





































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068f910 ??_GTAISensorDamage@@UAEPAXI@Z
