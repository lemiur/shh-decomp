#include "StdDynArray.hpp"
#include "AIAttributes.h"
// FUNCTION: SHH 0x10694000 ?At@?$TArray@_N@@QBEAB_NH@Z
#include "AIStimulusMgr.h"

#include "AIGoalBase.h"
// FUNCTION: SHH 0x10693c60 ??1?$TMap@I_N@@QAE@XZ
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "AISensorSeeCharacter.h"
#include "AI.h"
#include "GObjects/GO.h"
#include "AISensorMgr.h"
#include "AIWorkingMemory.h"
#include "gobjects\ICharacter.h"
#include "AITriggers.h"
#include "AITools.h"
#include "AIEvents.h"
#include "AITarget.h"
#include "StdTimer.h"













// Starts with the field-of-view check on and with cached visibility results allowed for every character.
TAISensorSeeCharacter::TAISensorSeeCharacter() // FUNCTION: SHH 0x10692900
	: m_bUseFOV(false)
{
	m_bUseFOV = true;
	m_hForceNoCacheObject = 0;


}








// Does nothing: there is no sight data to save.
void TAISensorSeeCharacter::Save() // FUNCTION: SHH 0x106929b0
{

}
// Does nothing: there is no sight data to load.
void TAISensorSeeCharacter::Load() // FUNCTION: SHH 0x106929c0
{

}








// Returns the squared distance at which the AI sees a character: its sight range plus the radius that the AI
// database gives this kind of stimulus.
float TAISensorSeeCharacter::GetSenseDistSq(float fStimRadius) // FUNCTION: SHH 0x106929d0
{
	float fSenseDist = m_pAI->GetSightRange() + fStimRadius;
	fSenseDist *= fSenseDist;
	return fSenseDist;
}








// Finds or creates the "character" fact for the character that was seen.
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









// Adds a reaction to the normal rise in confidence: when an enemy is seen with full confidence, the AI becomes
// alert, raises a "new threat" event and chooses a new target and action.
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









// Makes the player's own AI forget a character at once when it is out of sight; other AIs forget slowly.
float TAISensorSeeCharacter::DecreaseStimulation(float fCurrentStim, TAIDB_StimulusRecord* pStimulus) // FUNCTION: SHH 0x10692c40
{


	if (m_pAI->GetCharacter() == TGO::GetPlayer())

		return 0.0f;


	return Parent::DecreaseStimulation(fCurrentStim, pStimulus);
}








// Collects the characters that were not seen again in the current pass over the stimuli.
void TAISensorSeeCharacter::FindUnstimulatedWorkingMemoryFacts(TArray<TAIWMFact *>* pFactList) // FUNCTION: SHH 0x10692c80
{
	if (!pFactList)
	{
		return;
	}



	float fCompareTime = (float)m_pAI->GetSensorMgr()->GetStimulusListNewIterationTime();
	m_pAI->GetWorkingMemory()->CollectFactsUnupdated(FACT_Character, pFactList, fCompareTime);
}







// Returns true if the AI can see the character: not itself, alive, within the field of view and not hidden. If
// the AI controls its own character, the line-of-sight result is cached for about 1 to 7 seconds (0.2 for a
// hostile target out of sight), characters seen within 600 units reach full confidence at once, and an enemy
// clearly closer than the target makes it choose again.
bool TAISensorSeeCharacter::DoComplexCheck(TAIStimulusRecord* pRecord, float& fRateModifier) // FUNCTION: SHH 0x10692cf0
{


	if (pRecord->m_hStimulusSource == TAITools::GetAIObjectID(m_pAI))
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pRecord->m_hStimulusSource))
	{
		return false;
	}



	float fSenseDistSq = GetSenseDistSq(pRecord->m_fDistance);
	const TVector& vMyPos = m_pAI->GetPosition();
	TVector vEnemyPos;
	if (!TAITools::GetObjectPosition(pRecord->m_hStimulusSource, vEnemyPos))
	{
		return false;
	}



	if (m_bUseFOV)
	{
		TVector vMeToTarget = (vEnemyPos - vMyPos).Normal();
		TVector vMeLook = TGO::GetEyeDirection(m_pAI->m_pCharacter);


		m_pAI->GetOrientationPlane().ProjectVector(vMeLook, vMeLook);
		m_pAI->GetOrientationPlane().ProjectVector(vMeToTarget, vMeToTarget);
		vMeLook.Normalize();
		vMeToTarget.Normalize();
		float fCosA = vMeToTarget ^ vMeLook;
		float fSightFOV = m_pAI->GetAttributes()->Get_SightFOV();
		float fAngle = MACos(fCosA);
		fAngle *= 57.29578f;
		if (fSightFOV * 0.5 < fAngle)
			return false;
	}






	bool bVisible = false;
	float fDelayUntil = 0.0f;

	unsigned int hTarget = pRecord->m_hStimulusSource;



	bool bUseCache = hTarget != m_hForceNoCacheObject;

	if (bUseCache)
	{
		bUseCache = m_dVisibilityCacheDelay.Get(hTarget, fDelayUntil);
	}

	bool bHostile = TAITools::ShouldAttack(m_pAI, hTarget, false);




	if (!bUseCache || TAITools::GetElapsedTime() > fDelayUntil)

	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "_SeeCharVis");
		bVisible = CheckVisibility(vMyPos, fSenseDistSq, hTarget, bHostile);
		TTimerManager::PopTimer(__FILE__, __LINE__);

		m_dVisibilityCache.Set(hTarget, bVisible);


		float fBaseWait = 0.0f;
		if (m_pAI->GetCharacter() && m_pAI->GetCharacter()->IsAIControlled())
		{

			if (!bHostile && hTarget != m_pAI->GetBrain()->Get_TargetObject())
			{
				fBaseWait = m_pAI->GetBrain()->Get_OptimizationDelayFactor() * 3.0;

			}

			else if (bVisible)
			{


				fBaseWait = m_pAI->GetBrain()->Get_OptimizationDelayFactor() * 3.0;
			}
			else if (bHostile && hTarget == m_pAI->GetBrain()->Get_TargetObject())
			{


				fBaseWait = m_pAI->GetBrain()->Get_OptimizationDelayFactor() * 0.2f;

			}

			else
			{
				fBaseWait = m_pAI->GetBrain()->Get_OptimizationDelayFactor() * 1.0;
			}


			fBaseWait = TGO::RandInRange(fBaseWait * 0.75, fBaseWait * 1.25);
			fDelayUntil = TAITools::GetElapsedTime() + fBaseWait;

		}
		else
		{
			fDelayUntil = TAITools::GetElapsedTime();
		}
		m_dVisibilityCacheDelay.Set(hTarget, fDelayUntil);


	}
	else
	{

		m_dVisibilityCache.Get(hTarget, bVisible);
	}





	if (bVisible && m_pAI->GetCharacter()->IsAIControlled())
	{



		float fDistSq = (vEnemyPos - vMyPos).LengthSquared();
		if (fDistSq < 600.0f * 600.0f)
		{
			fRateModifier = 9999999.0f;
		}




		if (bHostile && bVisible && m_pAI->GetBrain()->Get_CurrentGoal() && m_pAI->GetBrain()->Get_CurrentGoal()->GetGoalType() == GOALTYPE_Idle)
		{
			m_pAI->GetBrain()->Set_SelectAction(true);
		}




		if (!m_pAI->GetBrain()->Get_TargetObject() || m_pAI->GetBrain()->Get_TargetType() != TARGET_Character)
		{
			m_pAI->GetBrain()->Set_InvalidateTarget(true);
		}
		else if (hTarget != m_pAI->GetBrain()->Get_TargetObject())
		{
			float fDistToTargetSq = (m_pAI->GetBrain()->Get_TargetPosition() - m_pAI->GetPosition()).LengthSquared();

			if ((fDistToTargetSq > fDistSq * 1.2f || !m_pAI->GetBrain()->Get_TargetVisibleFromEye()) && bHostile)
				m_pAI->GetBrain()->Set_InvalidateTarget(true);



		}

		else if (hTarget == m_pAI->GetBrain()->Get_TargetObject() && (m_pAI->GetBrain()->Get_TargetType() & TARGET_Character) && !m_pAI->GetBrain()->Get_TargetVisibleFromWeapon())
		{
			m_pAI->GetTarget()->UpdateVisibility(true);
		}
	}

	return bVisible;

}







// Tests the line of sight to a character with ray casts: to the eyes, chest and feet of an enemy, but only to
// the eyes of anyone else. One clear ray is enough. vMyPos and fSeeDistSq have no effect for characters.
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

// FUNCTION: SHH 0x10693e10 ?Set@?$TMap@I_N@@QAEXABIAB_N@Z

// FUNCTION: SHH 0x10693ec0 ?Get@?$TMap@IM@@QBE_NABIAAM@Z

// FUNCTION: SHH 0x10693f50 ?Set@?$TMap@IM@@QAEXABIABM@Z

