#include "SHV_NurseCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_NurseState_Idle.h"
#include "SHV_NurseState_Nav.h"
#include "SHV_NurseState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10a21250 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Nurse@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_Nurse> tmp_cs_Nurse_("Nurse");
bool char_script_Nurse::m_unDeadStripped;
int char_script_Nurse::iRandomPose;
int char_script_Nurse::iRandomCooldown;
int char_script_Nurse::iRandomWalk;
SCRIPT_CHARACTER_CLASS_INFO(char_script_Nurse) // FUNCTION: SHH 0x10a1d450 // FUNCTION: SHH 0x10a1d4d0
	m_classInfo->m_attackTable.Add("a_Nurse");
	m_classInfo->m_reactionTable.Add("r_Nurse");
	m_classInfo->m_bodyTable = "b_Nurse";
	m_classInfo->m_soundTable = "s_Nurse";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Nurse";
	m_classInfo->m_categories.Add("Nurse");



}
void char_script_Nurse::AddStates() // FUNCTION: SHH 0x10a1d580
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	TScriptState_interaction<char_script_Nurse>* new_state_interaction = new TScriptState_interaction<char_script_Nurse>(this); AddState(new_state_interaction);
	TScriptState_nurse_idle<char_script_Nurse>* new_state_nurse_idle = new TScriptState_nurse_idle<char_script_Nurse>(this); AddState(new_state_nurse_idle);
	TScriptState_nurse_navigation<char_script_Nurse>* new_state_nurse_navigation = new TScriptState_nurse_navigation<char_script_Nurse>(this); AddState(new_state_nurse_navigation);
	TScriptState_nurse_stalk<char_script_Nurse>* new_state_nurse_stalk = new TScriptState_nurse_stalk<char_script_Nurse>(this); AddState(new_state_nurse_stalk);
	TScriptState_nightmare_death<char_script_Nurse>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Nurse>(this); AddState(new_state_nightmare_death);

}
void char_script_Nurse::InitCollision() // STUB: SHH 0x10a1d880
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

}
void char_script_Nurse::PreCache() // FUNCTION: SHH 0x10a1d9c0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	c.SoundPreCache("nurse");
}
void char_script_Nurse::InitScript() // STUB: SHH 0x10a1d9f0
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




	// statement
	// statement












	// statement



	// statement




}
void char_script_Nurse::InitInLevel() // FUNCTION: SHH 0x10a1e0f0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::StartFX() // FUNCTION: SHH 0x10a1e110
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::StopFX() // FUNCTION: SHH 0x10a1e130
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); }

void char_script_Nurse::TickScript(float elapsed) // STUB: SHH 0x10a1e150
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

}
bool char_script_Nurse::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a1e2e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	bool pass = true;

	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);

	if (moveCondition & 0x20000)
		pass &= bLeftLegHit;
	if (moveCondition & 0x40000)
		pass &= bRightLegHit;

	return pass;
}
void char_script_Nurse::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a1e360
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
bool char_script_Nurse::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a1e4f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
bool char_script_Nurse::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10a1e520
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
	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Nurse::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a1f320
{ SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Nurse::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a1f370
{ SCRIPT_CHARACTER_CONTEXT(char_script_Nurse); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }











bool char_script_Nurse::Stalk_UpdateAIInput(TAIBrain& Brain) // STUB: SHH 0x10a1f3c0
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
	return false; // STUB placeholder: the body is not reconstructed yet
}


// Header-owned state methods in this object:
// FUNCTION: SHH 0x10a1fe30 ?Init@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a1fe50 ?Enter@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a1fec0 ?Exit@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a1ff20 ?SetAnim@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a1ff40 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAE_NXZ
// FUNCTION: SHH 0x10a1ff60 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a1ffe0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20000 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20080 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a200b0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a20130 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a20160 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a20180 ?Init@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a201a0 ?Enter@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a201f0 ?Exit@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20230 ?SetAnim@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20270 ?ScoreControl@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAE_NXZ
// STUB: SHH 0x10a20290 ?ExecuteNavigation@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a205e0 ?ExecuteMoves@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20600 ?DuringCommitted@?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20620 ?Init@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20640 ?Enter@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a206a0 ?Exit@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a206f0 ?SetAnim@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20790 ?ScoreControl@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAE_NXZ
// FUNCTION: SHH 0x10a20980 ?ExecuteNavigation@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20c50 ?ExecuteMoves@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20c70 ?DuringCommitted@?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20c90 ?Init@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20cb0 ?Enter@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20cf0 ?Exit@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20d30 ?SetAnim@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20d70 ?ScoreControl@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAE_NXZ
// FUNCTION: SHH 0x10a20ea0 ?ExecuteNavigation@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20ee0 ?ExecuteMoves@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20f00 ?DuringCommitted@?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a20f20 ?Init@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20f40 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20f70 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20fa0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXXZ
// FUNCTION: SHH 0x10a20fd0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAE_NXZ
// FUNCTION: SHH 0x10a21050 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a21070 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z
// FUNCTION: SHH 0x10a210a0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEXM@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x10a210d0 ??_G?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a21110 ??_G?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a21150 ??_G?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a21190 ??_E?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a211d0 ??_E?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a21210 ??_E?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a21810 ??_Echar_script_Nurse@@UAEPAXI@Z
