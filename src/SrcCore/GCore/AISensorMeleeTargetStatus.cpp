#include "AISensorMeleeTargetStatus.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"
#include "GObjects/ICharacter.h"
#include "GObjects/CharScriptImplement.h"
#include "GObjects/GCharGrappling.h"
#include "GObjects/GameCharState.h"
#include "AITools.h"


























bool TAISensorMeleeTargetStatus::UpdateSensor() // STUB: SHH 0x106919e0
{
	// Recover the update calls and state transitions.

	return false;


























































































































}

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
