#include "AISensorSuppressed.h"
#include "AIWorldState.h"
#include <float.h>
#include "GObjects/AI.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"




























TAISensorSuppressed::TAISensorSuppressed() // FUNCTION: SHH 0x10694270
{
	m_fStimulationThreshold = 0.0f;
	m_fStimulationMax = FLT_MAX;
}

TAISensorSuppressed::~TAISensorSuppressed() // FUNCTION: SHH 0x106942b0
{

}









void TAISensorSuppressed::Save() // FUNCTION: SHH 0x106942d0
{

}

void TAISensorSuppressed::Load() // FUNCTION: SHH 0x106942e0
{

}









float TAISensorSuppressed::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106942f0
{
	return FLT_MAX;
}










bool TAISensorSuppressed::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // STUB: SHH 0x10694310
{
	// Recover the retail control flow and call sites.

	return false;






























}









bool TAISensorSuppressed::IsSuppressorMyTarget(unsigned int hSuppressor) // FUNCTION: SHH 0x10694510
{
	if (hSuppressor && hSuppressor == m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}
	return false;

}

bool TAISensorSuppressed::IsSuppressorMyAlly(unsigned int hSuppressor) // FUNCTION: SHH 0x10694550
{
	if (!TAITools::ShouldAttack(m_pAI, hSuppressor, true))
	{
		return true;
	}
	return false;

}










TAIWMFact* TAISensorSuppressed::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // STUB: SHH 0x10694580
{


	// Recover the retail control flow and call sites.
	return 0;















































































}









void TAISensorSuppressed::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x10694ae0
{
	if (!pFact || !pStimRecord)
	{
		return;
	}


	pFact->SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);
}











void TAISensorSuppressed::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // STUB: SHH 0x10694b10
{
	// Recover the retail control flow and call sites.

















}









bool TAISensorSuppressed::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // STUB: SHH 0x10694bc0
{





	// Recover the retail control flow and call sites.

	return false;

































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106951d0 ??_ETAISensorSuppressed@@UAEPAXI@Z
