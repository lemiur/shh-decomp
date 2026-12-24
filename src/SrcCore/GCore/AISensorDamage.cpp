#include "AISensorDamage.h"
#include "AIWorldState.h"
#include <float.h>
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"
#include "AITools.h"
#include "gobjects\ICharacter.h"
#include "AIBrain.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "AITriggers.h"
#include "AIEvents.h"
#include "AISquad.h"




















// Sets no confidence limit (1 is the cap anyway) and lets any damage set the alarm level, which nothing reads.
TAISensorDamage::TAISensorDamage() // FUNCTION: SHH 0x1068f060
{
	m_fStimulationThreshold = 0.0f;
	m_fStimulationMax = FLT_MAX;
}
// Has nothing to release beyond the members.
TAISensorDamage::~TAISensorDamage() // FUNCTION: SHH 0x1068f0a0
{

}








// Does nothing: there is no damage sensor data to save.
void TAISensorDamage::Save() // FUNCTION: SHH 0x1068f0c0
{

}
// Does nothing: there is no damage sensor data to load.
void TAISensorDamage::Load() // FUNCTION: SHH 0x1068f0d0
{

}








// Returns an unlimited range: distance doesn't matter for damage.
float TAISensorDamage::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x1068f0e0
{
	return FLT_MAX;
}








// Makes the AI choose a new action when it notices damage, and a new target too if somebody other than its
// current target caused it. In a damage stimulus the source is the victim and the target is the attacker.
bool TAISensorDamage::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x1068f100
{
	if (Parent::StimulateSensor(pStimulusRecord))
	{
		ICharacter* pDamager = TAITools::GetCharacterObject(pStimulusRecord->m_hStimulusTarget);



		AI_DEBUG_MSG(32, m_pAI, "Senses", TString("An \"%s\" damaged me (dmg=%.2f) !", pDamager ? pDamager->GetScriptName() : "Unknown", pStimulusRecord->m_fDamageAmount));

		// Damage from anyone but the current target forces a new target choice.



		unsigned int hDamager = pStimulusRecord->m_hStimulusTarget;
		if (!IsDamagerMyTarget(hDamager))
			m_pAI->GetBrain()->Set_InvalidateTarget(true);




		m_pAI->GetBrain()->Set_SelectAction(true);

		return true;
	}

	return false;

}








// Returns true if the attacker is the AI's current target, or if the attacker is unknown (0).
bool TAISensorDamage::IsDamagerMyTarget(unsigned int hDamager) // FUNCTION: SHH 0x1068f240
{
	if (!hDamager || hDamager == m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}
	return false;

}






// Remembers the damage in one fact for each pair of victim and attacker, which is updated on every further hit.
// The last step, meant to refresh the AI's character fact about itself, has no effect: there is never such a
// fact.
TAIWMFact* TAISensorDamage::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068f280
{



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Damage, 1.0f);
	factQuery.SetSourceObject(pStimRecord->m_hStimulusSource, 1.0f);
	factQuery.SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
	TAIWMFact* pFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);



	if (!pFact)
	{
		pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Damage);
	}

	if (pFact)
	{



		pFact->SetDamage(pStimRecord->m_eDamageType, pStimRecord->m_fDamageAmount, pStimRecord->m_vDamageDir, 1.0f);

		pFact->SetPos(pStimRecord->m_vStimulusPos, 1.0f);
		pFact->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
		pFact->SetSourceObject(pStimRecord->m_hStimulusSource, 1.0f);
		pFact->SetTime(TAITools::GetElapsedTime(), 1.0f);
	}

	// Damage I dealt myself refreshes the stimulus on my own character fact.

	if (pStimRecord->m_hStimulusSource == m_pAI->GetHOBJECT())
	{



		factQuery.SetFactType(FACT_Character, 1.0f);
		factQuery.SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);
		TAIWMFact* pCharFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (pCharFact)
		{
			pCharFact->SetConfidence(TAIWMFact::FACTMASK_Stimulus, 1.0f);
		}
	}





















	return pFact;

}








// Stores the attacker as the object the fact is about, where other sensors store the source.
void TAISensorDamage::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x1068f4a0
{
	if (!pFact || !pStimRecord)
	{
		return;
	}


	pFact->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
}










// Collects the damage facts that were last updated before now, so that they start to fade.
void TAISensorDamage::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x1068f4d0
{
	if (!pFactList)
	{
		return;
	}

	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Damage, pFactList, TAITools::GetElapsedTime());

}







// Decides which damage matters to the AI: damage to itself, damage it does to its own target, and damage to its
// leader. Being hurt itself sets the time of the last attack and sends an event to the rest of its squad.
bool TAISensorDamage::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x1068f510
{

	if (pRecord->m_hStimulusSource == TAITools::GetAIObjectID(m_pAI))
	{
		// I was hurt: remember when, and tell my squad.

		m_pAI->GetBrain()->Set_LastTimeAttacked(TAITools::GetElapsedTime());
		m_pAI->GetEvents()->HandleEvent(AIEVENT_TookDamage, 0);



		TAISquad* pSquad = m_pAI->GetCurrentSquad();
		if (pSquad)
		{
			const TArray<TAI*>& dMembers = pSquad->GetSquadMembers();
			for (TAI* const* itAI = dMembers.Begin(); itAI != dMembers.End(); ++itAI)
			{
				TAI* pSquadAI = *itAI;
				if (pSquadAI && pSquadAI != m_pAI)
				{
					pSquadAI->GetEvents()->HandleEvent(AIEVENT_SquadMemberTookDamage, 0);
				}
			}
		}
	}

	else if (pRecord->m_hStimulusSource == m_pAI->GetBrain()->Get_TargetObject() && pRecord->m_hStimulusTarget == m_pAI->GetHOBJECT())
	{
		// My target hurt me.

		m_pAI->GetEvents()->HandleEvent(AIEVENT_DamagedEnemy, 0);
	}
	else
	{
		// Damage from anyone else only counts when it comes from my leader.
		if (pRecord->m_hStimulusSource == m_pAI->GetBrain()->Get_Leader())
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068f910 ??_GTAISensorDamage@@UAEPAXI@Z
