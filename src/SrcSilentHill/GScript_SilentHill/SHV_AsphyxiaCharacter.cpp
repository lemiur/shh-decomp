#include "SHV_AsphyxiaCharacter.h"
#include "SHV_AsphyxiaState_Idle.h"
#include "SHV_AsphyxiaState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

static scripting::TScriptCharacterDefImpl<char_script_Asphyxia> tmp_cs_Asphyxia_("Asphyxia"); bool char_script_Asphyxia::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Asphyxia) // FUNCTION: SHH 0x10a7a100 // FUNCTION: SHH 0x10a7a180
	m_classInfo->m_attackTable.Add("a_Asphyxia");
	m_classInfo->m_reactionTable.Add("r_Asphyxia");
	m_classInfo->m_bodyTable = "b_Asphyxia";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Asphyxia";
	m_classInfo->m_categories.Add("Asphyxia");
	RegisterBoneGroup(1, "upperbody");
	RegisterBoneGroup(2, "lowerbody");
	RegisterBoneGroup(19, "botharms");
	RegisterBoneGroup(7, "fullbody");
}

void char_script_Asphyxia::AddStates() // FUNCTION: SHH 0x10a7a270
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	TScriptState_asphyxia_idle<char_script_Asphyxia>* new_state_asphyxia_idle = new TScriptState_asphyxia_idle<char_script_Asphyxia>(this); AddState(new_state_asphyxia_idle);
	TScriptState_asphyxia_navigation<char_script_Asphyxia>* new_state_asphyxia_navigation = new TScriptState_asphyxia_navigation<char_script_Asphyxia>(this); AddState(new_state_asphyxia_navigation);
	TScriptState_nightmare_death<char_script_Asphyxia>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Asphyxia>(this); AddState(new_state_nightmare_death);
}

void char_script_Asphyxia::InitCollision() // STUB: SHH 0x10a7a440
{
}

void char_script_Asphyxia::PreCache() // STUB: SHH 0x10a7a5c0
{
}

void char_script_Asphyxia::InitScript() // STUB: SHH 0x10a7a770
{
}

void char_script_Asphyxia::InitInLevel() // FUNCTION: SHH 0x10a7aa80
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}

void char_script_Asphyxia::StartFX() // FUNCTION: SHH 0x10a7aaa0
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}

void char_script_Asphyxia::StopFX() // FUNCTION: SHH 0x10a7aac0
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}

void char_script_Asphyxia::TickScript(float elapsed) // FUNCTION: SHH 0x10a7aae0
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (c.Health_Critical())
		c.Health_SetAmount(49.0f);
	if (c.bFinishAsphyxia)
		c.CurSequence_SetCategory(_sqcat_stunned, true, -1);
}

bool char_script_Asphyxia::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a7ab40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	return pass;
}

void char_script_Asphyxia::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a7ab90
{
}

bool char_script_Asphyxia::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a7ac90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

bool char_script_Asphyxia::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10a7acc0
{
	return false;
}

void char_script_Asphyxia::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a7af70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Asphyxia::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a7afc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Asphyxia::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a7b010
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

void char_script_Asphyxia::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a7b090
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	parent::UpdateVariables(elapsed);
	if (c.iAttackDelay > 0)
		c.iAttackDelay--;
	c.Stun_Change(1000.0f);
}

void char_script_Asphyxia::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a7b0f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	parent::ExecuteFirstScriptTick(elapsed);
}

void char_script_Asphyxia::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10a7b120
{
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a7ba50 ?Init@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7ba70 ?Enter@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7baa0 ?Exit@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bac0 ?SetAnim@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bb00 ?ScoreControl@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7bb20 ?ExecuteNavigation@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb40 ?ExecuteMoves@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb60 ?DuringCommitted@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb80 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a7bbb0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a7bc30 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a7bc60 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a7bc80 ?Init@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bca0 ?Enter@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bcc0 ?Exit@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bce0 ?SetAnim@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bf10 ?ScoreControl@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7c0c0 ?ExecuteNavigation@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c4d0 ?ExecuteMoves@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c4f0 ?DuringCommitted@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c560 ?Init@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c580 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c5b0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c5e0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c610 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7c690 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c6b0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c6e0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c710 ??_G?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c750 ??_E?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c790 ??_E?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c7d0 ??_E?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c810 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Asphyxia@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a7cb90 ??_Gchar_script_Asphyxia@@UAEPAXI@Z
