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














// Sets the number of hit points at or below which the character's health counts as critical.
void scripting::TScriptCharacter::Health_SetCritical(float critical) // FUNCTION: SHH 0x105bbe90
{
	m_owner->m_fCriticalHealth = critical;
}
// Returns true if the character's hit points are at or below the critical level.
bool scripting::TScriptCharacter::Health_Critical() // FUNCTION: SHH 0x105bbeb0
{
	return m_owner->Health_Critical();
}
// Returns the number of hit points at or below which health counts as critical.
float scripting::TScriptCharacter::Health_GetCriticalPoints() // FUNCTION: SHH 0x105bbf00
{
	return m_owner->m_fCriticalHealth;
}
// Returns true if the current target has begun to die. False without a target.
bool scripting::TScriptCharacter::Target_IsDeathInitiated() // FUNCTION: SHH 0x105bbf20
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	if (!pTarget)
		return false;
	return pTarget->IsDeathInitiated();
}
// Returns true if the current target's hit points are at or below its critical level.
bool scripting::TScriptCharacter::Target_Health_Critical() // FUNCTION: SHH 0x105bbf70
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	if (!pTarget)
		return false;
	return pTarget->Health_Critical();
}
// Gives the character this many current and maximum hit points, if it has none yet and is not dead.
void scripting::TScriptCharacter::Health_InitialSetup(float health) // FUNCTION: SHH 0x105bbff0
{
	m_owner->Health_InitialSetup(health);
}

// Sets the current and maximum hit points, but only if the character has none yet and is not dead.
void scripting::TScriptCharacter::Health_InitialSetup(float health, float max) // FUNCTION: SHH 0x105bc010
{
	m_owner->Health_InitialSetup(health, max);
}
// Returns the current hit points as a percentage of the maximum.
float scripting::TScriptCharacter::Health_GetPercentage() // FUNCTION: SHH 0x105bc050
{
	return m_owner->Health_Get() * 100.0f / m_owner->Health_GetMax();
}
// Returns the current hit points.
float scripting::TScriptCharacter::Health_GetPoints() // FUNCTION: SHH 0x105bc090
{
	return m_owner->Health_Get();
}
// Returns the maximum number of hit points.
float scripting::TScriptCharacter::Health_GetMax() // FUNCTION: SHH 0x105bc0b0
{
	return m_owner->Health_GetMax();
}
// Sets the current hit points, at least 0. Ignored if the character is invincible.
void scripting::TScriptCharacter::Health_SetAmount(float amount) // FUNCTION: SHH 0x105bc0d0
{
	m_owner->Health_SetAmount(amount);
}
// Gives back hit points, up to the maximum.
void scripting::TScriptCharacter::Health_RestorePoints(float amount) // FUNCTION: SHH 0x105bc0f0
{
	m_owner->Health_Change(amount, false, 0);
}
// Gives back a percentage of the maximum hit points, up to the maximum.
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
// Returns the hit points of the given object or the current target, or 0 if there is none.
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
// Damages the character and runs its "DamageReceived" script. The damage type is not used.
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
// Damages the given character or the current target and runs its "DamageReceived" script.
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
// Deals one point more damage than the character has left. God mode and damage scaling can still save it.
void scripting::TScriptCharacter::Damage_Kill() // FUNCTION: SHH 0x105bc590
{
	Damage(Health_GetPoints() + 1.0f, 0);
}

// Removes the wounds of the character with this ID, or of all characters if it is -1.
void scripting::TScriptCharacter::Wounds_KillAll(int CharID) // FUNCTION: SHH 0x105bc5c0
{
	GetWoundManager()->KillAll(CharID);
}
