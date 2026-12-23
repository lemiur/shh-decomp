#include "XMLHeader.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "IWoundManager.h"
#undef GetObject
#include "GO.h"
#include "TargetFinder.h"
#include "CharScriptImplement.h"
#include "AI.h"
#include "../../GScriptCore/ScriptAPIDefs.h"















void scripting::TScriptCharacter::Health_SetCritical(float critical) // FUNCTION: SHH 0x105bbe90
{
	m_owner->m_fCriticalHealth = critical;
}

bool scripting::TScriptCharacter::Health_Critical() // FUNCTION: SHH 0x105bbeb0
{
	return m_owner->Health_Critical();
}

float scripting::TScriptCharacter::Health_GetCriticalPoints() // FUNCTION: SHH 0x105bbf00
{
	return m_owner->m_fCriticalHealth;
}

bool scripting::TScriptCharacter::Target_IsDeathInitiated() // FUNCTION: SHH 0x105bbf20
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	if (!pTarget)
		return false;
	return pTarget->IsDeathInitiated();
}

bool scripting::TScriptCharacter::Target_Health_Critical() // FUNCTION: SHH 0x105bbf70
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	if (!pTarget)
		return false;
	return pTarget->Health_Critical();
}

void scripting::TScriptCharacter::Health_InitialSetup(float health) // FUNCTION: SHH 0x105bbff0
{
	m_owner->Health_InitialSetup(health);
}


void scripting::TScriptCharacter::Health_InitialSetup(float health, float max) // FUNCTION: SHH 0x105bc010
{
	m_owner->Health_InitialSetup(health, max);
}

float scripting::TScriptCharacter::Health_GetPercentage() // FUNCTION: SHH 0x105bc050
{
	return m_owner->Health_Get() * 100.0f / m_owner->Health_GetMax();
}

float scripting::TScriptCharacter::Health_GetPoints() // FUNCTION: SHH 0x105bc090
{
	return m_owner->Health_Get();
}

float scripting::TScriptCharacter::Health_GetMax() // FUNCTION: SHH 0x105bc0b0
{
	return m_owner->Health_GetMax();
}

void scripting::TScriptCharacter::Health_SetAmount(float amount) // FUNCTION: SHH 0x105bc0d0
{
	m_owner->Health_SetAmount(amount);
}

void scripting::TScriptCharacter::Health_RestorePoints(float amount) // FUNCTION: SHH 0x105bc0f0
{
	m_owner->Health_Change(amount, false, 0);
}

void scripting::TScriptCharacter::Health_RestorePercentage(float amount) // FUNCTION: SHH 0x105bc120
{
	m_owner->Health_Change(
		m_owner->Health_GetMax() * amount / 100.0, false, 0);
}
float scripting::TScriptCharacter::TargetHealth_GetPercentage() // FUNCTION: SHH 0x105bc170
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));

	if (!pTarget && m_owner->IsAIControlled())
		pTarget = m_owner->GetAI()->Enemy();

	if (pTarget)
		return pTarget->Health_Get() * 100.0f / pTarget->Health_GetMax();
	else
		return 0.0f;
}

float scripting::TScriptCharacter::TargetHealth_GetPoints(int optionalID) // FUNCTION: SHH 0x105bc210
{
	IObject* obj = TGO::GetObject(optionalID ? optionalID : m_scriptData->m_pTargetFinder->GetTarget(), false);
	ICharacter* pTarget = rtti_cast<ICharacter>(obj);

	if (!pTarget && m_owner->IsAIControlled())
		pTarget = m_owner->GetAI()->Enemy();

	if (pTarget)
		return pTarget->Health_Get();
	else
	{
		if (obj)
			return obj->m_health.current;
		return 0.0f;
	}
}

void scripting::TScriptCharacter::Damage(float amount, int optionalType) // FUNCTION: SHH 0x105bc2c0
{
	TScriptData_Damage dmg;
	dmg.m_attackerID = 0;
	dmg.m_damage = amount;
	dmg.m_defenderCurrentHealth = m_owner->m_health.current;
	dmg.m_defenderID = m_owner->GetID();
	dmg.m_hitLocation = 0;
	dmg.m_pAttackCollision = NULL;
	dmg.m_willKill = m_owner->m_health.current - amount <= 0.0f;

	m_owner->Health_Change(-amount, false, NULL);


	m_scriptData->pState->ExecuteScript(TIDStringLiteral("DamageReceived"), &dmg);
}

void scripting::TScriptCharacter::Damage_Target(float amount, int optionalType, int optionalID) // FUNCTION: SHH 0x105bc3f0
{
	if (ScriptFunc_GetStreamMode())
		return;





	int targetID = 0;
	if (optionalID)
		targetID = optionalID;
	else
		targetID = m_scriptData->m_pTargetFinder->GetTarget();

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));
	if (pTarget)
	{
		TScriptData_Damage dmg;
		dmg.m_attackerID = 0;
		dmg.m_damage = amount;
		dmg.m_defenderCurrentHealth = pTarget->m_health.current;
		dmg.m_defenderID = pTarget->GetID();
		dmg.m_hitLocation = 0;
		dmg.m_pAttackCollision = NULL;
		dmg.m_willKill = pTarget->m_health.current - amount <= 0.0f;

		pTarget->Health_Change(-amount, false, NULL);
		pTarget->pScriptData->Activation_Push("Damage_Target");
		pTarget->pState->ExecuteScript(TIDStringLiteral("DamageReceived"), &dmg);
		pTarget->pScriptData->Activation_Pop();
	}
}

void scripting::TScriptCharacter::Damage_Kill() // FUNCTION: SHH 0x105bc590
{
	Damage(Health_GetPoints() + 1.0f, 0);
}


void scripting::TScriptCharacter::Wounds_KillAll(int CharID) // FUNCTION: SHH 0x105bc5c0
{
	GetWoundManager()->KillAll(CharID);
}
