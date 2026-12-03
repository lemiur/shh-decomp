#include "SHV_SepulcherCharacter.h"
#include "SHV_SepulcherState_Idle.h"
#include "SHV_SepulcherState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

static scripting::TScriptCharacterDefImpl<char_script_Sepulcher> tmp_cs_Sepulcher_("Sepulcher"); bool char_script_Sepulcher::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Sepulcher) // FUNCTION: SHH 0x10a666d0 // FUNCTION: SHH 0x10a66750
	m_classInfo->m_attackTable.Add("a_Sepulcher");
	m_classInfo->m_reactionTable.Add("r_Sepulcher");
	m_classInfo->m_bodyTable = "b_Sepulcher";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Sepulcher";
	m_classInfo->m_categories.Add("Sepulcher");
}

void char_script_Sepulcher::AddStates() // FUNCTION: SHH 0x10a66800
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	TScriptState_sepulcher_idle<char_script_Sepulcher>* new_state_sepulcher_idle = new TScriptState_sepulcher_idle<char_script_Sepulcher>(this); AddState(new_state_sepulcher_idle);
	TScriptState_sepulcher_navigation<char_script_Sepulcher>* new_state_sepulcher_navigation = new TScriptState_sepulcher_navigation<char_script_Sepulcher>(this); AddState(new_state_sepulcher_navigation);
	TScriptState_nightmare_death<char_script_Sepulcher>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Sepulcher>(this); AddState(new_state_nightmare_death);
}

void char_script_Sepulcher::InitCollision() // STUB: SHH 0x10a669d0
{
}

void char_script_Sepulcher::PreCache() // STUB: SHH 0x10a66ba0
{
}

void char_script_Sepulcher::InitScript() // STUB: SHH 0x10a66ca0
{
}

void char_script_Sepulcher::InitInLevel() // FUNCTION: SHH 0x10a674b0
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}

void char_script_Sepulcher::StartFX() // FUNCTION: SHH 0x10a674d0
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}

void char_script_Sepulcher::StopFX() // FUNCTION: SHH 0x10a674f0
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
}

void char_script_Sepulcher::TickScript(float elapsed) // STUB: SHH 0x10a67510
{
}

bool char_script_Sepulcher::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10a67660
{
	return false;
}

void char_script_Sepulcher::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a67780
{
}

bool char_script_Sepulcher::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a67cc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

bool char_script_Sepulcher::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10a67cf0
{
	return false;
}

void char_script_Sepulcher::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a68620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Sepulcher::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a68670
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Sepulcher::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a686c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

void char_script_Sepulcher::UpdateVariables(float elapsed) // STUB: SHH 0x10a68740
{
}

void char_script_Sepulcher::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a689e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::ExecuteFirstScriptTick(elapsed);
}

void char_script_Sepulcher::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a68a10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Sepulcher);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) {}
}

void char_script_Sepulcher::HandleSepulRotation() // STUB: SHH 0x10a68a50
{
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a694d0 ?Init@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a694f0 ?Enter@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69520 ?Exit@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69540 ?SetAnim@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69580 ?ScoreControl@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a695a0 ?ExecuteNavigation@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a697c0 ?ExecuteMoves@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a697e0 ?DuringCommitted@?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69800 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a69830 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a698b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a698e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a69900 ?Init@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69920 ?Enter@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69940 ?Exit@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69960 ?SetAnim@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69980 ?ScoreControl@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a699a0 ?ExecuteNavigation@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a699c0 ?ExecuteMoves@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a699e0 ?DuringCommitted@?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69a00 ?Init@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a20 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a50 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69a80 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXXZ
// FUNCTION: SHH 0x10a69ab0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAE_NXZ
// FUNCTION: SHH 0x10a69b30 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69b50 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69b80 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEXM@Z
// FUNCTION: SHH 0x10a69bb0 ??_E?$TScriptState_sepulcher_idle@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69bf0 ??_E?$TScriptState_sepulcher_navigation@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69c30 ??_E?$TScriptState_nightmare_death@Uchar_script_Sepulcher@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69c70 ??_G?$TScriptStateImpl@Uchar_script_Sepulcher@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a69cb0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Sepulcher@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a6a170 ??_Echar_script_Sepulcher@@UAEPAXI@Z
