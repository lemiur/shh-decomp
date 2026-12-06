#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10694000 ?At@?$TArray@_N@@QBEAB_NH@Z

template bool const& TArray<bool>::At(int)const ;

// FUNCTION: SHH 0x10693c60 ??1?$TMap@I_N@@QAE@XZ
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "AISensorSeeCharacter.h"
#include "AI.h"
#include "GObjects/GO.h"
#include "AISensorMgr.h"
#include "AIWorkingMemory.h"
#include "GObjects/ICharacter.h"
#include "AITriggers.h"
#include "AITools.h"
#include "AIEvents.h"
















TAISensorSeeCharacter::TAISensorSeeCharacter() // FUNCTION: SHH 0x10692900
	: m_bUseFOV(false)
{
	m_bUseFOV = true;
	m_hForceNoCacheObject = 0;


}









void TAISensorSeeCharacter::Save() // FUNCTION: SHH 0x106929b0
{

}

void TAISensorSeeCharacter::Load() // FUNCTION: SHH 0x106929c0
{

}










float TAISensorSeeCharacter::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106929d0
{
	float fSenseDist = m_pAI->GetSightRange() + fStimRadius;
	fSenseDist *= fSenseDist;
	return fSenseDist;
}









TAIWMFact* TAISensorSeeCharacter::CreateWorkingMemoryFact(TAIStimulusRecord* pStimRecord) // FUNCTION: SHH 0x10692a20
{

	TAIWMFact* pFact = 0;

	TAIWMFact charFactQuery;
	charFactQuery.SetFactType(FACT_Character, 1.0f);
	charFactQuery.SetTargetObject(pStimRecord->m_hStimulusSource, 1.0f);
	pFact = m_pAI->GetWorkingMemory()->FindWMFact(charFactQuery);



	if (!pFact)

		pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Character);


	return pFact;
}











float TAISensorSeeCharacter::IncreaseStimulation(float fCurrentStim, float fRateModifier, TAIStimulusRecord* pStimRecord, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x10692b20
{


	float fNewStim = Parent::IncreaseStimulation(fCurrentStim, fRateModifier, pStimRecord, pStimulus);




	if (fCurrentStim < 1.0 && fNewStim >= 1.0 && TAITools::ShouldAttack(m_pAI, pStimRecord->m_hStimulusSource, false))
	{
		m_pAI->GetEvents()->HandleEvent(AIEVENT_NewThreatSpotted, (void*)pStimRecord->m_hStimulusSource);



		m_pAI->GetBrain()->Set_Awareness(AWARE_Alert);



		m_pAI->GetBrain()->Set_InvalidateTarget(true);
		m_pAI->GetBrain()->Set_SelectAction(true);
	}










	return fNewStim;

}










float TAISensorSeeCharacter::DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x10692c40
{


	if (m_pAI->GetCharacter() == TGO::GetPlayer())

		return 0.0f;


	return Parent::DecreaseStimulation(fCurrentStim, pStimulus);
}









void TAISensorSeeCharacter::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x10692c80
{
	if (!pFactList)
	{
		return;
	}



	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Character, pFactList, fCompareTime);
}











bool TAISensorSeeCharacter::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // STUB: SHH 0x10692cf0
{
	// Recover the retail control flow and call sites.
	return false;













































































































































































}









bool TAISensorSeeCharacter::CheckVisibility(const TVector& vMyPos, float fSeeDistSq, unsigned int hObject, bool bHostile) // FUNCTION: SHH 0x10693650
{


	ICharacter* pCharacter = TAITools::GetCharacterObject(hObject);
	if (pCharacter)
	{
		TArray<TVector> dTestPoints;



		if (bHostile)
		{
			if (TAITools::GetObjectExtents(hObject, dTestPoints, vMyPos))
			{
				for (unsigned int i = 0; i < dTestPoints.Length(); ++i)
				{
					TAITools::IncrementRayCastCounter();
					TVector& vTo = dTestPoints.At(i);
					if (TAITools::TargetVisibleFrom(m_pAI, 0, &vTo, 0, 0))
					{
						return true;
					}
				}
			}
		}
		else
		{
			TAITools::IncrementRayCastCounter();
			TVector vTo = TGO::GetEyeLocation(pCharacter);
			TArray<IObject*> dummyIgnoreList;
			if (vTo.ValidNumbers() && TAITools::TargetVisibleFrom(m_pAI, 0, &vTo, 0, 0))
			{
				return true;
			}
		}

		return false;
	}

	return false;
}



// FUNCTION: SHH 0x10693c20 ??_ETAISensorSeeCharacter@@UAEPAXI@Z

// FUNCTION: SHH 0x10693cc0 ??1TAISensorSeeCharacter@@UAE@XZ

// FUNCTION: SHH 0x10693d80 ?Get@?$TMap@I_N@@QBE_NABIAA_N@Z
template bool TMap<unsigned int, bool>::Get(const unsigned int&, bool&) const;
// FUNCTION: SHH 0x10693e10 ?Set@?$TMap@I_N@@QAEXABIAB_N@Z
template void TMap<unsigned int, bool>::Set(const unsigned int&, const bool&);
// FUNCTION: SHH 0x10693ec0 ?Get@?$TMap@IM@@QBE_NABIAAM@Z
template bool TMap<unsigned int, float>::Get(const unsigned int&, float&) const;
// FUNCTION: SHH 0x10693f50 ?Set@?$TMap@IM@@QAEXABIABM@Z
template void TMap<unsigned int, float>::Set(const unsigned int&, const float&);
