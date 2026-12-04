#include "SHV_SiamCharacter.h"
#include "SHV_SiamState_Idle.h"
#include "SHV_SiamState_Nav.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_NightmareState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"



// FUNCTION: SHH 0x10a43580 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Siam@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_Siam> tmp_cs_Siam_("Siam"); bool char_script_Siam::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Siam) // FUNCTION: SHH 0x10a3e0d0 // FUNCTION: SHH 0x10a3e150
	m_classInfo->m_attackTable.Add("a_Siam");
	m_classInfo->m_reactionTable.Add("r_Siam");
	m_classInfo->m_bodyTable = "b_Siam";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Siam";
	m_classInfo->m_categories.Add("Siam");





}
void char_script_Siam::AddStates() // FUNCTION: SHH 0x10a3e1f0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	TScriptState_siam_idle<char_script_Siam>* new_state_siam_idle = new TScriptState_siam_idle<char_script_Siam>(this); AddState(new_state_siam_idle);
	TScriptState_siam_nav<char_script_Siam>* new_state_siam_nav = new TScriptState_siam_nav<char_script_Siam>(this); AddState(new_state_siam_nav);
	TScriptState_interaction<char_script_Siam>* new_state_interaction = new TScriptState_interaction<char_script_Siam>(this); AddState(new_state_interaction);
	TScriptState_nightmare_stalk<char_script_Siam>* new_state_nightmare_stalk = new TScriptState_nightmare_stalk<char_script_Siam>(this); AddState(new_state_nightmare_stalk);
	TScriptState_nightmare_death<char_script_Siam>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Siam>(this); AddState(new_state_nightmare_death);
}
void char_script_Siam::InitCollision() // STUB: SHH 0x10a3e4e0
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
void char_script_Siam::PreCache() // STUB: SHH 0x10a3e6a0
{

	// statement
	// statement
	// statement
	// statement

	// statement

}
void char_script_Siam::InitScript() // STUB: SHH 0x10a3e7e0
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
void char_script_Siam::InitInLevel() // FUNCTION: SHH 0x10a3eed0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::StartFX() // FUNCTION: SHH 0x10a3eef0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::StopFX() // FUNCTION: SHH 0x10a3ef10
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

void char_script_Siam::TickScript(float elapsed) // FUNCTION: SHH 0x10a3ef30
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Siam); }

bool char_script_Siam::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10a3ef60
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
	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Siam::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a3f120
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
bool char_script_Siam::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a3f440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Siam::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x10a3f470
{



	// statement

	// statement








	// statement

	// statement

	// statement

	// statement

















}
bool char_script_Siam::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10a3f570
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

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Siam::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a3fa90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Siam::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a3fae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}




void char_script_Siam::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a3fb30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_Siam::UpdateVariables(float elapsed) // STUB: SHH 0x10a3fbb0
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




void char_script_Siam::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a400e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Siam); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_Siam::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10a40110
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








void char_script_Siam::UpdateSiamFacing() // STUB: SHH 0x10a40260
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
	// statement




	// statement
	// statement
	// statement

}








void char_script_Siam::PlayerSiamFacingUpdate() // STUB: SHH 0x10a40cb0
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
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a42350 ?Init@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42370 ?Enter@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a423a0 ?Exit@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a423c0 ?SetAnim@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42400 ?ScoreControl@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42420 ?ExecuteNavigation@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424a0 ?ExecuteMoves@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424c0 ?DuringCommitted@?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a424e0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a42510 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a42590 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a425c0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a425e0 ?Init@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42600 ?Enter@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42640 ?Exit@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42680 ?SetAnim@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXXZ
// STUB: SHH 0x10a426e0 ?ScoreControl@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42a20 ?ExecuteNavigation@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42cd0 ?ExecuteMoves@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42cf0 ?DuringCommitted@?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42d10 ?Init@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42d30 ?Enter@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42da0 ?Exit@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42e00 ?SetAnim@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42e20 ?ScoreControl@?$TScriptState_interaction@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a42e40 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42ec0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42ee0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a42f60 ?Init@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42f80 ?Enter@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42fc0 ?Exit@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a42ff0 ?SetAnim@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43030 ?ScoreControl@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a431b0 ?ExecuteNavigation@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a431f0 ?ExecuteMoves@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43210 ?DuringCommitted@?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43250 ?Init@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43270 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a432a0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a432d0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXXZ
// FUNCTION: SHH 0x10a43300 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAE_NXZ
// FUNCTION: SHH 0x10a43380 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a433a0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a433d0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEXM@Z
// FUNCTION: SHH 0x10a43400 ??_E?$TScriptState_siam_idle@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43440 ??_G?$TScriptState_siam_nav@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43480 ??_G?$TScriptState_interaction@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a434c0 ??_E?$TScriptState_nightmare_stalk@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43500 ??_E?$TScriptState_nightmare_death@Uchar_script_Siam@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43540 ??_G?$TScriptStateImpl@Uchar_script_Siam@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a43b30 ??_Echar_script_Siam@@UAEPAXI@Z
