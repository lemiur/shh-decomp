// include: c:\slayer\PC
#include "AIActionTargetSquadEnemy.h"
#include "SrcCore\GCore\GObjects\AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "AIMgr.h"
#include "AISquadMgr.h"
#include "AISquad.h"
#include "AITriggers.h"
#include "AIEvents.h"























// Creates the action that takes over an enemy from a squad member. It does not record the first threat.
TAIActionTargetSquadEnemy::TAIActionTargetSquadEnemy() : m_bRecordFirstThreat(false) // FUNCTION: SHH 0x10682b60
{

}
// Nothing to release beyond the members.
TAIActionTargetSquadEnemy::~TAIActionTargetSquadEnemy() // FUNCTION: SHH 0x10682b90
{

}








// Allows the action if someone in the AI's squad has recently seen an enemy that this AI would attack.
bool TAIActionTargetSquadEnemy::ValidateContextPreconditions(TAI* pAI, TAIWorldState& worldStateGoal, bool bIsPlanning) // FUNCTION: SHH 0x10682bb0
{


	if (!Parent::ValidateContextPreconditions(pAI, worldStateGoal, bIsPlanning))
	{
		return false;
	}



	if (!FindSquadTarget(pAI))
	{
		return false;
	}


	return true;
}








// Makes an enemy known to the squad the AI's target, unless it is the target already.
void TAIActionTargetSquadEnemy::ActivateAction(TAI* pAI, TAIWorldState& worldStateGoal) // FUNCTION: SHH 0x10682bf0
{



	if (!pAI)
		return;





	TAIWMFact* pFact = FindSquadTarget(pAI);
	if (!pFact)
		return;





	unsigned int hTarget = pFact->GetTargetObject();

	if (hTarget == pAI->GetBrain()->Get_TargetObject() && pAI->GetBrain()->Get_TargetType() == TARGET_Character)
		return;





	TargetCharacter(pAI, pFact);

	Parent::ActivateAction(pAI, worldStateGoal);

}







// Looks for the first squad member that has recently seen an enemy this AI would attack. Returns that member's
// own memory of the enemy, or null if there is no such member or the AI has no squad.
TAIWMFact* TAIActionTargetSquadEnemy::FindSquadTarget(TAI* pAI) // FUNCTION: SHH 0x10682c90
{


	if (!pAI)
	{
		return 0;
	}



	unsigned int squadID = TAIMgr::GetSquadMgr()->GetSquadID(pAI);
	if (squadID == -1)
	{
		return 0;
	}



	TAISquad* pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
	if (pSquad)
	{

		for (unsigned int i = 0; i < pSquad->GetNumSquadMembers(); ++i)
		{
			TAI* pMember = pSquad->GetSquadMembers()[i];
			if (pMember)
			{


				if (pMember->GetBrain()->Get_TargetObject() && pMember->GetBrain()->Get_TargetVisibleRecently() && TAITools::ShouldAttack(pAI, pMember->GetBrain()->Get_TargetObject(), true))
				{


					TAIWMFact factQuery;
					factQuery.SetFactType(FACT_Character, 1.0f);
					factQuery.SetTargetObject(pMember->GetBrain()->Get_TargetObject(), 1.0f);
					return pMember->GetWorkingMemory()->FindWMFact(factQuery);
				}
			}
		}
	}

	return 0;
}







// Makes the enemy the AI's target at its real current position, as one that the squad tracks. A new target also
// puts the AI on alert. If the AI did not know the enemy, the squad member's knowledge is copied into its
// memory.
void TAIActionTargetSquadEnemy::TargetCharacter(TAI* pAI, TAIWMFact* pFact) // FUNCTION: SHH 0x10682f00
{


	if (!pAI)
		return;



	float fCurTime = TAITools::GetElapsedTime();
	unsigned int hTarget = pFact->GetTargetObject();



	if (!hTarget)
		return;






	if (m_bRecordFirstThreat && pAI->GetBrain()->Get_TargetFirstThreatTime() == 0.0f)
	{
		pAI->GetBrain()->Set_TargetFirstThreatTime(fCurTime);
		pAI->GetEvents()->HandleEvent(AIEVENT_FirstThreatDetected, (void*)hTarget);
	}




	if (hTarget != pAI->GetBrain()->Get_TargetObject())
	{
		pAI->GetBrain()->Set_TargetChangeTime(fCurTime);
		pAI->GetBrain()->Set_PreviousTargetObject(pAI->GetBrain()->Get_TargetObject());
		pAI->GetBrain()->Set_TargetObject(hTarget);
		pAI->GetBrain()->Set_SelectAction(true);
		pAI->GetBrain()->Set_Awareness(AWARE_Alert);
	}


	TVector vTargetPos;
	TAITools::GetObjectPosition(hTarget, vTargetPos);
	pAI->GetBrain()->Set_TargetPosition(vTargetPos);
	pAI->GetBrain()->Set_TargetType(TARGET_Character);
	pAI->GetBrain()->Set_TargetTrackFlags(2);


	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Character, 1.0f);
	factQuery.SetTargetObject(hTarget, 1.0f);
	TAIWMFact* pMyFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
	if (!pMyFact)
	{
		EAIStimulusType eStimulusType;
		unsigned int nStimID;
		pFact->GetStimulus(&eStimulusType, &nStimID);

		pMyFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Character);
		pMyFact->SetTargetObject(hTarget, 1.0f);
		pMyFact->SetSourceObject(0, 1.0f);
		pMyFact->SetStimulus(eStimulusType, nStimID, pFact->GetConfidence(TAIWMFact::FACTMASK_Stimulus));
		pMyFact->SetPos(vTargetPos, 1.0f);
	}


	pAI->GetWorldState()->SetWSProp(WSK_TargetIsDead, 0, WST_Int, 0);

}








// Keeps the target until it is dead.
bool TAIActionTargetSquadEnemy::ValidateAction(TAI* pAI) // FUNCTION: SHH 0x10683300
{


	if (!pAI)
	{
		return false;
	}



	if (TAITools::ObjectIsDead(pAI->GetBrain()->Get_TargetObject()))
	{
		return false;
	}







	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10683540 ??_GTAIActionTargetSquadEnemy@@UAEPAXI@Z
