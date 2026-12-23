// include: c:\slayer\PC
#include "AIActionTargetCharacter.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "AIWorkingMemory.h"
#include "AITools.h"
#include "AIMgr.h"
#include "AIPathFinder.h"
#include "AIBrain.h"
#include "AIWeaponTools.h"
#include "AITriggers.h"
#include "AIEvents.h"
#include <float.h>






















// Creates the action that picks an enemy as the target. It records when the AI first noticed a threat.
TAIActionTargetCharacter::TAIActionTargetCharacter() : m_bRecordFirstThreat(true) // FUNCTION: SHH 0x10681550
{

}








// Allows the action if the AI knows of a living enemy that it could attack.
bool TAIActionTargetCharacter::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10681580
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!FindValidTarget(pAI))
	{
		return false;
	}

	return true;
}








// Chooses the enemy that the AI is most certain about as its target.
void TAIActionTargetCharacter::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x106815c0
{

	Parent::ActivateAction(pAI, worldStateGoal);



	if (!pAI)
		return;





	TAIWMFact* pFact = FindValidTarget(pAI);
	if (!pFact)
		return;





	if (pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == 0.0f)
	{

		TAIWMFact* pNearest = pAI->GetWorkingMemory()->FindFactCharacterNearest(pAI, pAI->GetPosition(), true, false);
		if (pNearest)
		{




			if (TAITools::ShouldAttack(pAI, pFact->GetTargetObject(), true) && TAIMgr::GetPathFinder()->HasPath(pAI, pFact->GetPos(), PATHTYPE_INVALID))

				pFact = pNearest;
		}
		else
		{
			return;
		}
	}





	TargetCharacter(pAI, pFact);

}






// Searches the AI's memory for the enemy it is most certain about; the closest enemy of all wins if the AI is
// just as certain about that one. Skips the dead, characters this AI does not attack, those it can neither
// shoot at nor move to, and those with a confidence of 0.1 or less. Returns null if none is left.
TAIWMFact* TAIActionTargetCharacter::FindValidTarget(TAI* pAI) // FUNCTION: SHH 0x106816b0
{


	if (!pAI)
	{
		return 0;
	}






	float fBestConf = 0.0f;

	float fClosestDistSqr = FLT_MAX;
	const TArray<TAIWMFact*>& factList = pAI->GetWorkingMemory()->GetFactList();
	TAIWMFact* pFact = 0;
	TAIWMFact* pBestFact = 0;
	TAIWMFact* pClosestFact = 0;
	for (TAIWMFact* const* it = factList.Begin(); it != factList.End(); ++it)
	{
		pFact = *it;

		if (pFact->IsDeleted())
			continue;

		if (pFact->GetFactType() != FACT_Character)
			continue;

		unsigned int hObject = pFact->GetTargetObject();
		TVector vObjectPos;
		TAITools::GetObjectPosition(hObject, vObjectPos);

		if (TAITools::ObjectIsDead(hObject))
			continue;

		if (!TAITools::ShouldAttack(pAI, hObject, false))
			continue;

		if (!TAIWeaponTools::CanShoot(pAI) && !TAITools::CanMoveTo(pAI, vObjectPos, 6.0f))
			continue;

		float fConf = pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus);
		if (fConf <= 0.1f)
			continue;

		float fDistSqr = (vObjectPos - pAI->GetPosition()).LengthSquared();
		if (fDistSqr < fClosestDistSqr)
		{
			fClosestDistSqr = fDistSqr;
			pClosestFact = pFact;
		}

		if (fConf >= fBestConf)
		{
			fBestConf = fConf;
			pBestFact = pFact;
		}
	}

	if (pBestFact && pClosestFact && pBestFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == pClosestFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus))
	{
		pBestFact = pClosestFact;
	}

	return pBestFact;
}








































// Makes the character the AI's target. A new target also puts the AI on alert and makes it choose a new action.
// The first threat of all is recorded with its time and reported as an event.
void TAIActionTargetCharacter::TargetCharacter(TAI* pAI, TAIWMFact* pFact) // FUNCTION: SHH 0x10681900
{


	if (!pAI)
		return;



	float fCurTime = TAITools::GetElapsedTime();
	unsigned int hTarget = pFact->GetTargetObject();



	ASSERTMSG( TAITools::GetCharacterObject( hTarget ), "TAIActionTargetCharacter::TargetCharacter(): The target object is not a character." );





	if (m_bRecordFirstThreat && pAI->GetBrain()->Get_TargetFirstThreatTime() == 0.0f)
	{
		pAI->GetBrain()->Set_TargetFirstThreatTime(fCurTime);
		pAI->GetEvents()->HandleEvent(AIEVENT_FirstThreatDetected, (void*)hTarget);
	}





	if (pAI->GetBrain()->Get_TargetObject() != hTarget || pAI->GetBrain()->Get_TargetType() != TARGET_Character)
	{
		pAI->GetBrain()->Set_TargetChangeTime(fCurTime);
		pAI->GetBrain()->Set_PreviousTargetObject(pAI->GetBrain()->Get_TargetObject());
		pAI->GetBrain()->Set_TargetObject(hTarget);
		pAI->GetBrain()->Set_SelectAction(true);
		pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


	pAI->GetBrain()->Set_TargetType(TARGET_Character);

	pAI->GetBrain()->Set_TargetPosition(pFact->GetPos());
	pAI->GetBrain()->Set_TargetTrackFlags(0);


	pAI->GetWorldState()->SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);

}








// Keeps the target while it is alive, is one to attack and the AI is still aware of it.
bool TAIActionTargetCharacter::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10681ba0
{


	if (!pAI)
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_TargetObject()))
	{
		return false;
	}



	if (!TAITools::ShouldAttack(pAI, pAI->GetBrain()->Get_TargetObject(), true))
	{
		return false;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Character, 1.0f);
	factQuery.SetTargetObject(pAI->GetBrain()->Get_TargetObject(), 1.0f);
	TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pFact || pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus) == 0.0f)
	{
		return false;
	}



	return true;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10681f30 ??_GTAIActionTargetCharacter@@UAEPAXI@Z
