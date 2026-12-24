#include "AISensorHearCharacter.h"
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






















// Has no state of its own to set up.
TAISensorHearCharacter::TAISensorHearCharacter() // FUNCTION: SHH 0x1068fa90
{

}








// Does nothing: there is no hearing data to save.
void TAISensorHearCharacter::Save() // FUNCTION: SHH 0x1068fab0
{

}
// Does nothing: there is no hearing data to load.
void TAISensorHearCharacter::Load() // FUNCTION: SHH 0x1068fac0
{

}









// Returns the squared distance at which the AI hears a noise: its hearing range plus the noise's own radius.
float TAISensorHearCharacter::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x1068fad0
{
	float fSenseDist = m_pAI->GetHearingRange() + fStimRadius;
	return fSenseDist * fSenseDist;
}






// Finds or creates the "disturbance" fact for the character that made the noise. Raises a "heard noise" event
// for every new noise. For a character not heard before it also marks the disturbance in the world state, and
// reports a new threat if the AI should attack that character.
TAIWMFact* TAISensorHearCharacter::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068fb10
{



	TAIWMFact* pFact = 0;
	TAIWMFact charFactQuery;
	charFactQuery.SetFactType(FACT_Disturbance, 1.0f);
	charFactQuery.SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);

	// A noise is new unless the fact already remembers this very stimulus.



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

		pFact->SetPos(pStimRecord->m_vStimulusPos, 1.0f);



		if (TAITools::ShouldAttack(m_pAI, pStimRecord->m_hStimulusSource, false))
		{
			m_pAI->GetEvents()->HandleEvent(AIEVENT_NewThreatDetected, pStimRecord);
		}



		m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, TAITools::GetAIObjectID(m_pAI), WST_Int, 1);
	}

	return pFact;
}









// Adds a reaction to the normal rise in confidence: when a noise made by an enemy reaches full confidence, the
// AI becomes at least suspicious and chooses a new target and action.
float TAISensorHearCharacter::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x1068fd90
{


	float fNewStim = Parent::IncreaseStimulation(fCurrentStim, fRateModifier, pStimRecord, pStimulus);

	// Hearing an enemy reach full stimulation makes the AI at least suspicious.


	if (fCurrentStim < 1.0 && fNewStim >= 1.0)
	{
		ICharacter* pCharacter = TAITools::GetCharacterObject(pStimRecord->m_hStimulusSource);
		if (pCharacter && TAITools::ShouldAttack(m_pAI, pCharacter->GetID(), true))
		{


			if (m_pAI->GetBrain()->Get_Awareness() < AWARE_Suspicious)
			{
				m_pAI->GetBrain()->Set_Awareness(AWARE_Suspicious);
			}


			m_pAI->GetBrain()->Set_InvalidateTarget(true);


			m_pAI->GetBrain()->Set_SelectAction(true);


			m_pAI->GetEvents()->HandleEvent(AIEVENT_HeardEnemy, (void*)pStimRecord->m_hStimulusSource);
		}
	}

	return fNewStim;

}








// Collects the disturbances that made no new noise since the current pass over the stimuli began.
void TAISensorHearCharacter::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x1068fef0
{
	if (!pFactList)
	{
		return;
	}




	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Disturbance, pFactList, fCompareTime);
}








// Accepts only noises made by characters the AI should attack. If the stimulus asks for it, the AI must also be
// able to see the place the noise came from.
bool TAISensorHearCharacter::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x1068ff60
{


	if (!TAITools::ShouldAttack(m_pAI, pRecord->m_hStimulusSource, true))
	{
		return false;
	}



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
// FUNCTION: SHH 0x10690150 ??_GTAISensorHearCharacter@@UAEPAXI@Z
