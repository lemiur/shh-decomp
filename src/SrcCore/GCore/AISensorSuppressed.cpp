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
#include "GObjects/ICharacter.h"
#include "AIDatabase.h"
#include "AIWeaponTools.h"





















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









void TAISensorSuppressed::SetFactTargetObject(TAIWMFact* pFact, TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x10694ae0
{
	if (!pFact || !pStimRecord)
	{
		return;
	}


	pFact->SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);
}











void TAISensorSuppressed::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // STUB: SHH 0x10694b10 // The iterator erase expansion reserves one fewer temporary than retail.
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
			pFactList->Erase(itFact);
			--itFact;
		}
	}

}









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
