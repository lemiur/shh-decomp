#include "SHV_NeedlerCharacter.h"
#include "SHV_NeedlerState_Idle.h"
#include "SHV_NeedlerState_Nav.h"
#include "SHV_NeedlerState_Stalk.h"
#include "SHV_NeedlerState_Fall.h"
#include "SHV_NeedlerState_OnElevator.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x109f9130 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Needler@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_Needler> tmp_cs_Needler_("Needler"); bool char_script_Needler::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Needler) // FUNCTION: SHH 0x109f4580 // FUNCTION: SHH 0x109f4600
	m_classInfo->m_attackTable.Add("a_Needler");
	m_classInfo->m_reactionTable.Add("r_Needler");
	m_classInfo->m_bodyTable = "b_Needler";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Needler";
	m_classInfo->m_categories.Add("Needler");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(24, "lLeg");
	RegisterBoneGroup(25, "rLeg");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(7, "fullBody");





}
void char_script_Needler::AddStates() // FUNCTION: SHH 0x109f4720
{


	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	TScriptState_needler_idle<char_script_Needler>* new_state_needler_idle = new TScriptState_needler_idle<char_script_Needler>(this); AddState(new_state_needler_idle);
	TScriptState_needler_navigation<char_script_Needler>* new_state_needler_navigation = new TScriptState_needler_navigation<char_script_Needler>(this); AddState(new_state_needler_navigation);
	TScriptState_needler_stalk<char_script_Needler>* new_state_needler_stalk = new TScriptState_needler_stalk<char_script_Needler>(this); AddState(new_state_needler_stalk);
	TScriptState_needler_fall<char_script_Needler>* new_state_needler_fall = new TScriptState_needler_fall<char_script_Needler>(this); AddState(new_state_needler_fall);
	TScriptState_needler_interaction<char_script_Needler>* new_state_needler_interaction = new TScriptState_needler_interaction<char_script_Needler>(this); AddState(new_state_needler_interaction);
	TScriptState_nightmare_death<char_script_Needler>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Needler>(this); AddState(new_state_nightmare_death);

}
void char_script_Needler::InitCollision() // STUB: SHH 0x109f4ab0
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
void char_script_Needler::PreCache() // STUB: SHH 0x109f4c40
{

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement

}
void char_script_Needler::InitScript() // STUB: SHH 0x109f4e10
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

}
void char_script_Needler::InitInLevel() // FUNCTION: SHH 0x109f57b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::StartFX() // FUNCTION: SHH 0x109f57d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::StopFX() // FUNCTION: SHH 0x109f57f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::TickScript(float elapsed) // FUNCTION: SHH 0x109f5810
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

bool char_script_Needler::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x109f5840
{

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Needler::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109f5960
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



}
bool char_script_Needler::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109f6190
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Needler::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x109f61c0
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


}
bool char_script_Needler::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x109f6430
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
	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Needler::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109f6aa0
{

	// statement

	// statement

	// statement
	// statement





}
void char_script_Needler::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109f6ca0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Needler); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Header-owned state methods in this object:
// FUNCTION: SHH 0x109f76d0 ?Init@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f76f0 ?Enter@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7730 ?Exit@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7750 ?SetAnim@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7790 ?ScoreControl@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f77b0 ?ExecuteNavigation@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f78a0 ?ExecuteMoves@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f7920 ?DuringCommitted@?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f7950 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x109f7980 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x109f7a00 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x109f7a30 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x109f7a50 ?Init@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7a70 ?Enter@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7ab0 ?Exit@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f7af0 ?SetAnim@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXXZ
// STUB: SHH 0x109f7bf0 ?ScoreControl@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f80a0 ?ExecuteNavigation@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f83b0 ?ExecuteMoves@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8430 ?DuringCommitted@?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8460 ?Init@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8480 ?Enter@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f84c0 ?Exit@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8500 ?SetAnim@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8570 ?ScoreControl@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f8630 ?ExecuteNavigation@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8680 ?ExecuteMoves@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f86a0 ?DuringCommitted@?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f86f0 ?Init@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8710 ?Enter@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8740 ?Exit@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8790 ?SetAnim@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8870 ?ScoreControl@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f8900 ?ExecuteNavigation@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8930 ?ExecuteMoves@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z
// STUB: SHH 0x109f8950 ?DuringCommitted@?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8b40 ?Init@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8b60 ?Enter@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8bc0 ?Exit@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8c50 ?SetAnim@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8c70 ?ScoreControl@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f8ca0 ?ExecuteNavigation@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8d20 ?ExecuteMoves@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8d40 ?DuringCommitted@?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8dc0 ?Init@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8de0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8e10 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8e40 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXXZ
// FUNCTION: SHH 0x109f8e70 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAE_NXZ
// FUNCTION: SHH 0x109f8ef0 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8f10 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z
// FUNCTION: SHH 0x109f8f40 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEXM@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x109f8f70 ??_E?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f8fb0 ??_E?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f8ff0 ??_G?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f9030 ??_E?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f9070 ??_G?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f90b0 ??_E?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109f90f0 ??_E?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x109f92e0 ??1char_script_Nightmare@@UAE@XZ
// FUNCTION: SHH 0x109f9800 ??_Echar_script_Needler@@UAEPAXI@Z
