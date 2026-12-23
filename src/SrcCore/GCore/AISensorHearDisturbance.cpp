#include "AISensorHearDisturbance.h"
#include "AIWorldState.h"
#include "AI.h"
#include "AISensorMgr.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "gobjects\ICharacter.h"
#include "AIStimulusMgr.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "AITriggers.h"
#include "AIEvents.h"






















// Sets up nothing; the base class holds all the state.
TAISensorHearDisturbance::TAISensorHearDisturbance() // FUNCTION: SHH 0x10690190
{

}








// Returns the squared distance at which a disturbance is heard: the AI's hearing range plus the noise's own
// radius.
float TAISensorHearDisturbance::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106901b0
{
	float fSenseDist = m_pAI->GetHearingRange() + fStimRadius;
	return fSenseDist * fSenseDist;
}







// Finds or creates the "disturbance" fact for whatever made the noise. Raises a "heard noise" event for every
// new noise, and marks the disturbance in the world state when the source was not heard before.
TAIWMFact* TAISensorHearDisturbance::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x106901f0
{



	TAIWMFact* pFact = 0;
	TAIWMFact charFactQuery;
	charFactQuery.SetFactType(FACT_Disturbance, 1.0f);
	charFactQuery.SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);

	// A disturbance is new unless the fact already remembers this very stimulus.



	pFact = m_pAI->GetWorkingMemory()->FindWMFact(charFactQuery);
	bool bNewStimulus = true;

	if (pFact)
	{
		EAIStimulusType eStimType;
		unsigned int stimID;
		pFact->GetStimulus(&eStimType, &stimID);
		if (stimID == pStimRecord->m_stimulusID)
			bNewStimulus = false;
	}
	if (bNewStimulus)
	{
		m_pAI->GetEvents()->HandleEvent(AIEVENT_HeardNoise, pStimRecord);
	}

	if (!pFact)
	{
		pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Disturbance);



		m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
	}

	return pFact;
}









// Adds a reaction to the normal rise in confidence: when a noise reaches full confidence, the AI goes from calm
// to suspicious, or from suspicious to alert. If the source is an enemy it also looks for a new target.
float TAISensorHearDisturbance::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x106903d0
{


	float fNewStim = Parent::IncreaseStimulation(fCurrentStim, fRateModifier, pStimRecord, pStimulus);

	// Crossing the full-stimulation threshold raises awareness one step.

	if (fCurrentStim < 1.0 && fNewStim >= 1.0)
	{


		if (m_pAI->GetBrain()->Get_Awareness() < AWARE_Suspicious)
		{
			m_pAI->GetBrain()->Set_Awareness(AWARE_Suspicious);
		}
		else
		{
			m_pAI->GetBrain()->Set_Awareness(AWARE_Alert);
		}



		if (TAITools::ShouldAttack(m_pAI, pStimRecord->m_hStimulusSource, true))
		{

			m_pAI->GetBrain()->Set_InvalidateTarget(true);


			m_pAI->GetEvents()->HandleEvent(AIEVENT_HeardEnemy, (void*)pStimRecord->m_hStimulusSource);
		}


		m_pAI->GetBrain()->Set_SelectAction(true);
	}

	return fNewStim;

}








// Collects the disturbances that have made no noise in the current pass over the stimuli.
void TAISensorHearDisturbance::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x10690520
{
	if (!pFactList)
	{
		return;
	}




	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Disturbance, pFactList, fCompareTime);
}









// Accepts any noise, unless the stimulus asks for a line of sight and the AI can't see the place it came from.
bool TAISensorHearDisturbance::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x10690590
{


	if ((pRecord->m_dwDetectionFlags & TAIStimulusRecord::DETECTIONFLAG_LOS) > 0)
	{
		TVector vEyePos = TGO::GetEyeLocation(m_pAI->GetCharacter());
		if (!TAITools::TargetVisibleFrom(m_pAI, &vEyePos, &pRecord->m_vStimulusPos, 0, 0))
		{
			return false;
		}
	}

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690720 ??_ETAISensorHearDisturbance@@UAEPAXI@Z
