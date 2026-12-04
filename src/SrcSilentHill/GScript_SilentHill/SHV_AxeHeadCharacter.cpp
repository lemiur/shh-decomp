#include "SHV_AxeHeadCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_AxeHeadState_Idle.h"
#include "SHV_AxeHeadState_Nav.h"
#include "SHV_AxeHeadState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
// FUNCTION: SHH 0x10992e80 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_AxeHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_AxeHead> tmp_cs_AxeHead_("AxeHead"); bool char_script_AxeHead::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_AxeHead) // FUNCTION: SHH 0x1098fa40 // FUNCTION: SHH 0x1098fac0
	m_classInfo->m_attackTable.Add("a_Axehead");
	m_classInfo->m_reactionTable.Add("r_Axehead");
	m_classInfo->m_bodyTable = "b_Axehead";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "AxeHead";
	m_classInfo->m_categories.Add("AxeHead");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");
	RegisterBoneGroup(14, "face_head");
	FacialAnimation_Setup("", "", "", "", "");







}
void char_script_AxeHead::AddStates() // FUNCTION: SHH 0x1098fc50
{

	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	TScriptState_interaction<char_script_AxeHead>* new_state_interaction = new TScriptState_interaction<char_script_AxeHead>(this); AddState(new_state_interaction);
	TScriptState_axehead_idle<char_script_AxeHead>* new_state_axehead_idle = new TScriptState_axehead_idle<char_script_AxeHead>(this); AddState(new_state_axehead_idle);
	TScriptState_axehead_navigation<char_script_AxeHead>* new_state_axehead_navigation = new TScriptState_axehead_navigation<char_script_AxeHead>(this); AddState(new_state_axehead_navigation);
	TScriptState_axehead_stalk<char_script_AxeHead>* new_state_axehead_stalk = new TScriptState_axehead_stalk<char_script_AxeHead>(this); AddState(new_state_axehead_stalk);
	TScriptState_nightmare_death<char_script_AxeHead>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_AxeHead>(this); AddState(new_state_nightmare_death);
}
void char_script_AxeHead::InitCollision() // STUB: SHH 0x1098ff50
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

}
void char_script_AxeHead::PreCache() // FUNCTION: SHH 0x10990150
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	c.SoundPreCache("axehead");
	c.SoundPreCache("axehead_slurp13");
	c.SoundPreCache("axehead_breath_long1");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_AXEHEADSMASH"));
}
void char_script_AxeHead::InitScript() // STUB: SHH 0x109901f0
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



}
void char_script_AxeHead::InitInLevel() // FUNCTION: SHH 0x10990430
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::StartFX() // FUNCTION: SHH 0x10990450
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::StopFX() // FUNCTION: SHH 0x10990470
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::TickScript(float elapsed) // FUNCTION: SHH 0x10990490
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

bool char_script_AxeHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x109904c0
{

	// statement

	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_AxeHead::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10990530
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



}
bool char_script_AxeHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10990a20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_AxeHead::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x10990a50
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


}
bool char_script_AxeHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10990e40
{

	// statement

	// statement
	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_AxeHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f20
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_AxeHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f70
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_AxeHead::TickStateManager(float elapsed) // FUNCTION: SHH 0x10990fc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_AxeHead::UpdateVariables(float elapsed) // STUB: SHH 0x10991040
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
}




void char_script_AxeHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10991140
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_AxeHead::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10991170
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
















}





void char_script_AxeHead::Bounds_Update() // FUNCTION: SHH 0x10991260
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); // NOTE: original declares c and never uses it




































}





bool char_script_AxeHead::Nav_SelectWalkSequence(short& sequence) // STUB: SHH 0x10991280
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
	return false; // STUB placeholder: the body is not reconstructed yet
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10991970 ?Init@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991990 ?Enter@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a00 ?Exit@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a60 ?SetAnim@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991a80 ?ScoreControl@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10991aa0 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991b20 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991b40 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991bc0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10991bf0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10991c70 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10991ca0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10991cc0 ?Init@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991ce0 ?Enter@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d20 ?Exit@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d40 ?SetAnim@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991d80 ?ScoreControl@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10991da0 ?ExecuteNavigation@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e30 ?ExecuteMoves@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e50 ?DuringCommitted@?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10991e70 ?Init@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991e90 ?Enter@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991f10 ?Exit@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10991f80 ?SetAnim@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992010 ?ScoreControl@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAE_NXZ
// STUB: SHH 0x109923e0 ?ExecuteNavigation@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x109927f0 ?ExecuteMoves@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992810 ?DuringCommitted@?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992830 ?Init@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992850 ?Enter@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x109928d0 ?Exit@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992940 ?SetAnim@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992980 ?ScoreControl@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10992a20 ?ExecuteNavigation@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992a60 ?ExecuteMoves@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992b10 ?DuringCommitted@?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992b50 ?Init@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992b70 ?Enter@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992ba0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992bd0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXXZ
// FUNCTION: SHH 0x10992c00 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10992c80 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992ca0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992cd0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10992d00 ??_G?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992d40 ??_G?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992d80 ??_E?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992dc0 ??_G?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992e00 ??_G?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10992e40 ??_G?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10993370 ??_Echar_script_AxeHead@@UAEPAXI@Z
