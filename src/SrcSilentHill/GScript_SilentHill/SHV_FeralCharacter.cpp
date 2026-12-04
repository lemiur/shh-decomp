#include "SHV_FeralCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_FeralState_Idle.h"
#include "SHV_FeralState_Nav.h"
#include "SHV_FeralState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x10962f20 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Feral@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_Feral> tmp_cs_Feral_("Feral"); bool char_script_Feral::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Feral) // FUNCTION: SHH 0x1095f680 // FUNCTION: SHH 0x1095f700
	m_classInfo->m_attackTable.Add("a_Feral");
	m_classInfo->m_reactionTable.Add("r_Feral");
	m_classInfo->m_dodgeTable.Add("d_Feral");
	m_classInfo->m_bodyTable = "b_Feral";
	m_classInfo->m_soundTable = "s_Feral";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Feral";
	m_classInfo->m_categories.Add("Feral");



}
void char_script_Feral::AddStates() // FUNCTION: SHH 0x1095f7c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	TScriptState_interaction<char_script_Feral>* new_state_interaction = new TScriptState_interaction<char_script_Feral>(this); AddState(new_state_interaction);
	TScriptState_feral_idle<char_script_Feral>* new_state_feral_idle = new TScriptState_feral_idle<char_script_Feral>(this); AddState(new_state_feral_idle);
	TScriptState_feral_navigation<char_script_Feral>* new_state_feral_navigation = new TScriptState_feral_navigation<char_script_Feral>(this); AddState(new_state_feral_navigation);
	TScriptState_feral_stalk<char_script_Feral>* new_state_feral_stalk = new TScriptState_feral_stalk<char_script_Feral>(this); AddState(new_state_feral_stalk);
	TScriptState_nightmare_death<char_script_Feral>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Feral>(this); AddState(new_state_nightmare_death);

}
void char_script_Feral::InitCollision() // STUB: SHH 0x1095fac0
{

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_Feral::PreCache() // STUB: SHH 0x1095fc50
{
	// statement
	// statement
	// statement

}
void char_script_Feral::InitScript() // STUB: SHH 0x1095fd10
{



	// statement
	// statement
	// statement
	// statement


	// statement

	// statement

	// statement







	// statement

	// statement
	// statement



	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

	// statement















	// statement











	// statement
	// statement





}
void char_script_Feral::InitInLevel() // FUNCTION: SHH 0x10960310
{
	parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	NameAIState(STATE_Stalk, TIDStringLiteral("FeralStalk"));

}
void char_script_Feral::StartFX() // FUNCTION: SHH 0x109603a0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Feral); }

void char_script_Feral::StopFX() // FUNCTION: SHH 0x109603c0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Feral); }

void char_script_Feral::TickScript(float elapsed) // STUB: SHH 0x109603e0
{

	// statement

	// statement

	// statement

	// statement



	// statement

	// statement

	// statement

	// statement

}
bool char_script_Feral::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109604e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x1000)
		pass &= bJumpInAir;
	return pass;









}

void char_script_Feral::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10960550
{

	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement


	// statement
	// statement
	// statement




}
bool char_script_Feral::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10960730
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
bool char_script_Feral::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10960760
{

	// statement
	// statement
	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}



void char_script_Feral::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10960840
{ SCRIPT_CHARACTER_CONTEXT(char_script_Feral); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Feral::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10960890
{ SCRIPT_CHARACTER_CONTEXT(char_script_Feral); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Header-owned state methods in this object:
// FUNCTION: SHH 0x10960d80 ?Init@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10960da0 ?Enter@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10960e10 ?Exit@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10960e70 ?SetAnim@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10960e90 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Feral@@@@UAE_NXZ
// FUNCTION: SHH 0x10960eb0 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10960f30 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10960f50 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10960fd0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10961000 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10961080 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x109610b0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x109610d0 ?Init@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x109610f0 ?Enter@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10961150 ?Exit@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10961170 ?SetAnim@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x109611b0 ?ScoreControl@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAE_NXZ
// STUB: SHH 0x109611d0 ?ExecuteNavigation@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10961e20 ?ExecuteMoves@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10961e40 ?DuringCommitted@?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10961e60 ?Init@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10961e80 ?Enter@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10961ec0 ?Exit@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10961f00 ?SetAnim@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXXZ
// STUB: SHH 0x10962130 ?ScoreControl@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAE_NXZ
// STUB: SHH 0x10962420 ?ExecuteNavigation@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x109628d0 ?ExecuteMoves@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x109628f0 ?DuringCommitted@?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962910 ?Init@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962930 ?Enter@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962970 ?Exit@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x109629b0 ?SetAnim@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962a30 ?ScoreControl@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAE_NXZ
// FUNCTION: SHH 0x10962b70 ?ExecuteNavigation@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962bb0 ?ExecuteMoves@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962bd0 ?DuringCommitted@?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962bf0 ?Init@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962c10 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962c40 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962c70 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXXZ
// FUNCTION: SHH 0x10962ca0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAE_NXZ
// FUNCTION: SHH 0x10962d20 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962d40 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXM@Z
// FUNCTION: SHH 0x10962d70 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEXM@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x10962da0 ??_G?$TScriptState_interaction@Uchar_script_Feral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10962de0 ??_G?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10962e20 ??_G?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10962e60 ??_E?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10962ea0 ??_G?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10962ee0 ??_G?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x109637b0 ??_Echar_script_Feral@@UAEPAXI@Z
