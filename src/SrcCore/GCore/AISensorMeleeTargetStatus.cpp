#include "AISensorMeleeTargetStatus.h"
#include "AIWorldState.h"
#include "AI.h"
#include "ICharacter.h"
#include "GObjects/CharScriptImplement.h"
#include "GObjects/GCharGrappling.h"
#include "GObjects/GameCharState.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIAttributes.h"
#include "VariableOperationNames.h"




















// Works out what the AI's enemy is doing (attacking, blocking, knocked down, grabbed, reacting to a hit, dead)
// and stores it in the brain as flags for the choice of melee attacks. Returns false without a living enemy.
// The enemy's recovery time never changes here: it would have to lie in the future.
bool TAISensorMeleeTargetStatus::UpdateSensor() // FUNCTION: SHH 0x106919e0
{
	if (!Parent::UpdateSensor())
	{
		return false;
	}

	unsigned int targetFlags = 0;
	unsigned int currentFlags = m_pAI->GetBrain()->Get_MeleeTargetStatusFlags();

	ICharacter* pEnemy = TAITools::GetCharacterObject(m_pAI->GetBrain()->Get_TargetObject());
	if (!pEnemy)
	{
		m_pAI->GetBrain()->Set_MeleeTargetStatusFlags(0);
		return false;
	}

	if (TAITools::ObjectIsDead(pEnemy->id))
	{
		targetFlags |= 0x20;
		m_pAI->GetBrain()->Set_MeleeTargetStatusFlags(targetFlags);
		return false;
	}

	if (pEnemy->pState->IsCurCategory(7))
	{
		targetFlags |= 0x1;
	}

	if (pEnemy->pState->IsCurCategory(4))
	{
		targetFlags |= 0x2;
	}

	if ((CharacterIsDown(pEnemy) && IsCharacterDoingHelplessAttack(pEnemy))
		|| (pEnemy->pState->IsCurCategory(0x10) && pEnemy->pState->IsCurCategory(2)))
	{
		targetFlags |= 0x4;
		float fRecoverUntilTime = TAITools::GetElapsedTime() + m_pAI->GetAttributes()->Get_EnemyRecoveryTime();
		if (fRecoverUntilTime < m_pAI->GetBrain()->Get_EnemyRecoverTime())
		{
			m_pAI->GetBrain()->Set_EnemyRecoverTime(fRecoverUntilTime);
		}
	}

	if (!(currentFlags & 0x400))
	{
		if (!IsCharacterFullyCommitted(pEnemy) || pEnemy->pState->IsCurCategory(0xa))
		{
			targetFlags |= 0x400;
			targetFlags &= ~0x4;
		}
	}

	if (pEnemy->pScriptData->m_grappleManager->IsFollower())
	{
		if (pEnemy->pScriptData->m_grappleManager->IsPartner(TAITools::GetAIObjectID(m_pAI)))
		{
			targetFlags |= 0x40;
		}
		else
		{
			targetFlags |= 0x80;
		}
	}

	if (pEnemy->pState->IsCurCategory(2))
	{
		targetFlags |= 0x800;
		if (pEnemy->DLG.m_lastHitBy != TAITools::GetAIObjectID(m_pAI))
		{
			targetFlags |= 0x200;
		}
		else
		{
			targetFlags |= 0x100;
		}
	}

	if (pEnemy->pState->IsCurCategory(0xe))
	{
		targetFlags |= 0x8;
	}

	if (pEnemy->pState->IsCurCategory(0x11))
	{
		targetFlags |= 0x10;
	}

	m_pAI->GetBrain()->Set_MeleeTargetStatusFlags(targetFlags);
	return true;


























































































































}
// Returns true if the character is dead, knocked down, or busy with somebody else's grab or hit.
bool TAISensorMeleeTargetStatus::CharacterIsDown(ICharacter* pCharacter) // FUNCTION: SHH 0x10691db0
{
	if (!pCharacter)
		return false;

	if (TAITools::CharacterIsDead(pCharacter))
		return true;


	if (pCharacter->pScriptData->m_grappleManager->IsFollower())
	{
		return !pCharacter->pScriptData->m_grappleManager->IsPartner(TAITools::GetAIObjectID(m_pAI));
	}




	if (pCharacter->pState->IsCurCategory(2) && pCharacter->DLG.m_lastHitBy != TAITools::GetAIObjectID(m_pAI))
		return true;


	return pCharacter->pState->IsCurCategory(0xe, 0x11);
}
