#include "AISensorSuppressed.h"
#include "AIWorldState.h"
#include <float.h>
#include "AI.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "AIStimulusMgr.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "AITriggers.h"
#include "AIEvents.h"
#include "AIBrain.h"
#include "gobjects\ICharacter.h"
#include "AIDatabase.h"
#include "AIWeaponTools.h"




















// Sets no confidence limit (1 is the cap anyway) and lets any shot set the alarm level, which nothing reads.
TAISensorSuppressed::TAISensorSuppressed() // FUNCTION: SHH 0x10694270
{
	m_fStimulationThreshold = 0.0f;
	m_fStimulationMax = FLT_MAX;
}
// Has nothing to release beyond the members.
TAISensorSuppressed::~TAISensorSuppressed() // FUNCTION: SHH 0x106942b0
{

}








// Does nothing: there is no suppression data to save.
void TAISensorSuppressed::Save() // FUNCTION: SHH 0x106942d0
{

}
// Does nothing: there is no suppression data to load.
void TAISensorSuppressed::Load() // FUNCTION: SHH 0x106942e0
{

}








// Returns an unlimited range; DoComplexCheck() tests how close the bullet passed.
float TAISensorSuppressed::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106942f0
{
	return FLT_MAX;
}








// Makes the AI alert and lets it choose a new action when an enemy's bullet passes close by. It also chooses a
// new target if the shooter is not its current one. Returns true if the shot was noticed.
bool TAISensorSuppressed::StimulateSensor(TAIStimulusRecord* pStimulusRecord) // FUNCTION: SHH 0x10694310
{
	if (Parent::StimulateSensor(pStimulusRecord))
	{
		ICharacter* pSuppressor = TAITools::GetCharacterObject(pStimulusRecord->m_hStimulusSource);
		m_pAI->GetBrain()->Set_Awareness(AWARE_Alert);



		AI_DEBUG_MSG(32, m_pAI, "Senses", TString("An \"%s\" suppressed me !", pSuppressor ? pSuppressor->GetScriptName() : "Unknown", pStimulusRecord->m_fDamageAmount));

		// Fire from anyone but the current target forces a new target choice.



		unsigned int hSuppressor = pStimulusRecord->m_hStimulusSource;

		if (!IsSuppressorMyTarget(hSuppressor))
			m_pAI->GetBrain()->Set_InvalidateTarget(true);



		m_pAI->GetBrain()->Set_SelectAction(true);



		m_pAI->GetBrain()->Set_LastTimeAttacked(TAITools::GetElapsedTime());
		m_pAI->GetBrain()->Set_LastTimeSuppressed(TAITools::GetElapsedTime());
		m_pAI->GetEvents()->HandleEvent(AIEVENT_Suppressed, 0);

		return true;
	}

	return false;

}








// Returns true if the shooter is the AI's current target; false for an unknown shooter.
bool TAISensorSuppressed::IsSuppressorMyTarget(unsigned int hSuppressor) // FUNCTION: SHH 0x10694510
{
	if (hSuppressor && hSuppressor == m_pAI->GetBrain()->Get_TargetObject())
	{
		return true;
	}
	return false;

}
// Returns true if the AI should not attack the shooter, which includes cutscenes without combat.
bool TAISensorSuppressed::IsSuppressorMyAlly(unsigned int hSuppressor) // FUNCTION: SHH 0x10694550
{
	if (!TAITools::ShouldAttack(m_pAI, hSuppressor, true))
	{
		return true;
	}
	return false;

}








// Remembers the bullet as a danger, and gives the AI the wish to dodge. An AI without a ranged weapon also
// wants to flee, and one that isn't using a hint wants to take cover.
TAIWMFact* TAISensorSuppressed::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x10694580
{


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Danger, 1.0f);
	factQuery.SetDangerType(DANGERTYPE_Bullet, 1.0f);
	TAIWMFact* pDangerFact = m_pAI->GetWorkingMemory()->FindWMFact(factQuery);



	if (!pDangerFact)
	{
		pDangerFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Danger);
	}

	if (pDangerFact)
	{



		pDangerFact->SetDangerType(DANGERTYPE_Bullet, 1.0f);
		pDangerFact->SetSourceObject(pStimRecord->m_hStimulusSource, 1.0f);
		pDangerFact->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
		pDangerFact->SetPos(m_bulletNearbyPos, 1.0f);
		pDangerFact->SetDir(pStimRecord->m_vStimulusDir, 1.0f);
		pDangerFact->SetStimulus(pStimRecord->m_eStimulusType, pStimRecord->m_stimulusID, 1.0f);
		pDangerFact->SetTime(TAITools::GetElapsedTime(), 1.0f);



		m_pAI->GetWorldState()->SetWSProp(WSK_DisturbanceExists, TAITools::GetAIObjectID(m_pAI), WST_Bool, 1);
	}



	if (!TAIWeaponTools::HasRangedWeapon(m_pAI, false))
	{



		TAIWMFact factFleeQuery;
		factFleeQuery.SetFactType(FACT_Desire, 1.0f);
		factFleeQuery.SetDesireType(DESIRE_Flee, 1.0f);
		TAIWMFact* pFleeFact = m_pAI->GetWorkingMemory()->FindWMFact(factFleeQuery);
		if (!pFleeFact)
		{
			pFleeFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
			pFleeFact->SetDesireType(DESIRE_Flee, 1.0f);
			pFleeFact->SetSourceObject(TAITools::GetAIObjectID(m_pAI), 1.0f);
			pFleeFact->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
			pFleeFact->SetStimulus(pStimRecord->m_eStimulusType, pStimRecord->m_stimulusID, 1.0f);
		}
	}



	TAIWMFact factDesireQuery;
	factDesireQuery.SetFactType(FACT_Desire, 1.0f);
	factDesireQuery.SetDesireType(DESIRE_Dodge, 1.0f);
	TAIWMFact* pFactDodge = m_pAI->GetWorkingMemory()->FindWMFact(factDesireQuery);
	if (!pFactDodge)
	{
		pFactDodge = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
		pFactDodge->SetDesireType(DESIRE_Dodge, 1.0f);
		pFactDodge->SetSourceObject(TAITools::GetAIObjectID(m_pAI), 1.0f);
		pFactDodge->SetTargetObject(pStimRecord->m_hStimulusTarget, 1.0f);
		pFactDodge->SetStimulus(pStimRecord->m_eStimulusType, pStimRecord->m_stimulusID, 1.0f);
	}




	TAIWorldStateProperty* pPropHint = m_pAI->GetWorldState()->GetWSProp(WSK_UsingNode);
	if (!pPropHint || !pPropHint->m_hWSValue)
	{
		TAIWMFact factCoverQuery;
		factCoverQuery.SetFactType(FACT_Desire, 1.0f);
		factCoverQuery.SetDesireType(DESIRE_Cover, 1.0f);
		TAIWMFact* pFactCover = m_pAI->GetWorkingMemory()->FindWMFact(factCoverQuery);
		if (!pFactCover)
		{
			pFactCover = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Desire);
			pFactCover->SetDesireType(DESIRE_Cover, 1.0f);
		}
	}

	return pDangerFact;
}








// Stores the shooter as the object the fact is about.
void TAISensorSuppressed::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x10694ae0
{
	if (!pFact || !pStimRecord)
	{
		return;
	}


	pFact->SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);
}









// Collects the danger facts that should fade, but then takes every one of them off the list again. As a result
// no danger fades through this sensor.
void TAISensorSuppressed::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x10694b10
{
	if (!pFactList)
	{
		return;
	}

	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Danger, pFactList, TAITools::GetElapsedTime());


	for (TAIWMFact** itFact = pFactList->Begin(); itFact != pFactList->End(); ++itFact)
	{
		TAIWMFact* pFact = *itFact;
		if (pFact || pFact->GetDangerType() == DANGERTYPE_Bullet)
		{
			pFactList->Erase(itFact--);

		}
	}

}







// Notices only shots by enemies that pass close to the AI's head or feet; the stimulus settings say how close.
// Keeps the nearest point on the bullet's path for the danger fact.
bool TAISensorSuppressed::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x10694bc0
{
	TVector start = pRecord->m_vStimulusPos;
	TVector end = pRecord->m_vStimulusPos2;



	if (IsSuppressorMyAlly(pRecord->m_hStimulusSource))
	{
		return false;
	}







	TVector charFootPos = m_pAI->GetPosition();
	TVector charHeadPos = charFootPos;
	charHeadPos += m_pAI->GetOrientationPlane().n * m_pAI->m_pCharacter->GetPrimaryBoundHeight();

	float fCompareDistSq = pRecord->m_pAIDB_Stimulus->fDistance * pRecord->m_pAIDB_Stimulus->fDistance;

	bool bCloseEnough = false;
	for (unsigned int i = 0; i < 2; ++i)
	{
		TVector* pTestPos = (i == 0) ? &charHeadPos : &charFootPos;


		TVector intersectPos = TAITools::ClosestPointOnLineToPosition(start, end, *pTestPos);


		float fDistToBulletSq = (intersectPos - *pTestPos).LengthSquared();

		if (fDistToBulletSq < fCompareDistSq)
		{
			m_bulletNearbyPos = intersectPos;
			bCloseEnough = true;
			break;
		}
	}

	return bCloseEnough;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106951d0 ??_ETAISensorSuppressed@@UAEPAXI@Z
