#include "SHV_AmnionCharacter.h"
#include "SHV_AmnionState_Idle.h"
#include "SHV_AmnionState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "../../SrcCore/GCore/AIBrain.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

static scripting::TScriptCharacterDefImpl<char_script_Amnion> tmp_cs_Amnion_("Amnion"); bool char_script_Amnion::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Amnion) // FUNCTION: SHH 0x10a89580 // FUNCTION: SHH 0x10a89600
	m_classInfo->m_attackTable.Add("a_Amnion");
	m_classInfo->m_reactionTable.Add("r_Amnion");
	m_classInfo->m_bodyTable = "b_Amnion";
	m_classInfo->m_soundTable = "s_Amnion";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Amnion";
	m_classInfo->m_categories.Add("Amnion");
}

void char_script_Amnion::AddStates() // FUNCTION: SHH 0x10a896b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	TScriptState_amnion_idle<char_script_Amnion>* new_state_amnion_idle = new TScriptState_amnion_idle<char_script_Amnion>(this); AddState(new_state_amnion_idle);
	TScriptState_amnion_nav<char_script_Amnion>* new_state_amnion_nav = new TScriptState_amnion_nav<char_script_Amnion>(this); AddState(new_state_amnion_nav);
	TScriptState_nightmare_death<char_script_Amnion>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Amnion>(this); AddState(new_state_nightmare_death);
}

void char_script_Amnion::InitCollision() // STUB: SHH 0x10a89880
{
}

void char_script_Amnion::PreCache() // STUB: SHH 0x10a89c00
{
}

void char_script_Amnion::InitScript() // STUB: SHH 0x10a89f40
{
}

void char_script_Amnion::InitInLevel() // FUNCTION: SHH 0x10a8af10
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.Tween(sq_idx_Amnion_HF_Taunt, 0, 0, false);
	c.AI_GetBrain().Set_CanAttackMelee(true);
}

void char_script_Amnion::StartFX() // FUNCTION: SHH 0x10a8af60
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
}

void char_script_Amnion::StopFX() // FUNCTION: SHH 0x10a8af80
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
}

void char_script_Amnion::TickScript(float elapsed) // STUB: SHH 0x10a8afa0
{
}

bool char_script_Amnion::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10a8b170
{
	return false;
}

void char_script_Amnion::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a8b2c0
{
}

bool char_script_Amnion::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a8b940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

bool char_script_Amnion::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10a8b970
{
	return false;
}

void char_script_Amnion::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a8be00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Amnion::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a8be50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Amnion::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a8bea0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

void char_script_Amnion::UpdateVariables(float elapsed) // STUB: SHH 0x10a8bf20
{
}

void char_script_Amnion::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a8c100
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Amnion);
	parent::ExecuteFirstScriptTick(elapsed);
	scripting::TScriptCharacter* pPlayer = c.GetScriptCharacter(c.Get_PlayerID());
	if (pPlayer)
	{
		pPlayer->Target_FindProspects();
		pPlayer->Target_FindCharacterProspects();
		pPlayer->stalkTarget = c.GetMyID();
	}
}

void char_script_Amnion::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10a8c160
{
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a8d300 ?Init@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d320 ?Enter@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d350 ?Exit@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d370 ?SetAnim@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d3b0 ?ScoreControl@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8d3d0 ?ExecuteNavigation@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d450 ?ExecuteMoves@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d470 ?DuringCommitted@?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8d490 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a8d4c0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a8d540 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a8d570 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a8d590 ?Init@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5b0 ?Enter@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5d0 ?Exit@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d5f0 ?SetAnim@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8d710 ?ScoreControl@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8d8c0 ?ExecuteNavigation@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db40 ?ExecuteMoves@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db60 ?DuringCommitted@?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8db80 ?Init@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dba0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dbd0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dc00 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXXZ
// FUNCTION: SHH 0x10a8dc30 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAE_NXZ
// FUNCTION: SHH 0x10a8dcb0 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dcd0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dd00 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEXM@Z
// FUNCTION: SHH 0x10a8dd30 ??_E?$TScriptState_amnion_idle@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8dd70 ??_E?$TScriptState_amnion_nav@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8ddb0 ??_E?$TScriptState_nightmare_death@Uchar_script_Amnion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8ddf0 ??_E?$TScriptStateImpl@Uchar_script_Amnion@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a8de30 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Amnion@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a8e3f0 ??_Gchar_script_Amnion@@UAEPAXI@Z
