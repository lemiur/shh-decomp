#include "SHV_BloodBossCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_BloodBossState_Idle.h"
#include "SHV_BloodBossState_Nav.h"
#include "SHV_BloodBossState_Stalk.h"
#include "SHV_BloodBossState_Stun.h"
#include "SHV_NightmareState_Death.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"
// flags: /D GCORE_IMPORT
// FUNCTION: SHH 0x10942d40 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_BloodBoss@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_BloodBoss> tmp_cs_BloodBoss_("BloodBoss");
bool char_script_BloodBoss::m_unDeadStripped;







SCRIPT_CHARACTER_CLASS_INFO(char_script_BloodBoss) // FUNCTION: SHH 0x1093a8a0 // FUNCTION: SHH 0x1093a920
	m_classInfo->m_attackTable.Add("a_BloodBoss");
	m_classInfo->m_reactionTable.Add("r_BloodBoss");
	m_classInfo->m_bodyTable = "b_BloodBoss";
	m_classInfo->m_soundTable = "s_BloodBoss";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "BloodBoss";
	m_classInfo->m_categories.Add("BloodBoss");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(26, "heart");








}
void char_script_BloodBoss::AddStates() // FUNCTION: SHH 0x1093a9f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	TScriptState_interaction<char_script_BloodBoss>* new_state_interaction = new TScriptState_interaction<char_script_BloodBoss>(this); AddState(new_state_interaction);
	TScriptState_bloodboss_idle<char_script_BloodBoss>* new_state_bloodboss_idle = new TScriptState_bloodboss_idle<char_script_BloodBoss>(this); AddState(new_state_bloodboss_idle);
	TScriptState_bloodboss_nav<char_script_BloodBoss>* new_state_bloodboss_nav = new TScriptState_bloodboss_nav<char_script_BloodBoss>(this); AddState(new_state_bloodboss_nav);
	TScriptState_bloodboss_stalk<char_script_BloodBoss>* new_state_bloodboss_stalk = new TScriptState_bloodboss_stalk<char_script_BloodBoss>(this); AddState(new_state_bloodboss_stalk);
	TScriptState_bloodboss_stun<char_script_BloodBoss>* new_state_bloodboss_stun = new TScriptState_bloodboss_stun<char_script_BloodBoss>(this); AddState(new_state_bloodboss_stun);
	TScriptState_nightmare_death<char_script_BloodBoss>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_BloodBoss>(this); AddState(new_state_nightmare_death);

}
void char_script_BloodBoss::InitCollision() // STUB: SHH 0x1093ad60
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
void char_script_BloodBoss::PreCache() // STUB: SHH 0x1093af10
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
void char_script_BloodBoss::InitScript() // STUB: SHH 0x1093b080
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

}
void char_script_BloodBoss::InitInLevel() // FUNCTION: SHH 0x1093b9f0
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	c.Trans(sq_idx_BloodBoss_Bi_TransFromStun, 0, 0, 0.0f, false);
	c.PlayLayeredSequence(sq_idx_BloodBoss_HeartBeatStop_Layer, 26, 0, 0, 0, 0.0f, false);
}
void char_script_BloodBoss::StartFX() // FUNCTION: SHH 0x1093ba50
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); }

void char_script_BloodBoss::StopFX() // FUNCTION: SHH 0x1093ba70
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); }

void char_script_BloodBoss::TickScript(float elapsed) // STUB: SHH 0x1093ba90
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





}
bool char_script_BloodBoss::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x1093bea0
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

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_BloodBoss::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x1093bfe0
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






}
bool char_script_BloodBoss::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1093c630
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_BloodBoss::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x1093c660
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
bool char_script_BloodBoss::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x1093cb40
{

	// statement






	// statement




	// statement






	// statement

	// statement

	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_BloodBoss::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x1093ccf0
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







	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement
	// statement

	// statement



	// statement
	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement
	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement
	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement






	// statement

	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement







	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement

	// statement






	// statement

	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement






	// statement

	// statement
	// statement

	// statement

	// statement


	// statement

	// statement

	// statement

	// statement
	// statement


	// statement

	// statement

	// statement







	// statement


	// statement

	// statement

	// statement

	// statement
	// statement

	// statement




	// statement


	// statement


	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement





	// statement

	// statement


	// statement


	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement





	// statement

	// statement
	// statement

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

void char_script_BloodBoss::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x1093fb80
{

	// statement





















	// statement
	// statement



}






void char_script_BloodBoss::TickStateManager(float elapsed) // FUNCTION: SHH 0x1093fcd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_BloodBoss::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1093fd50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss);

	parent::UpdateVariables(elapsed);




	if (!c.bIsBiped)
	{
		if (CurSequence_IsCategory(_sqcat_ceiling, -1))
			c.ResetTargetingBone(-1);
		else
			c.SetTargetingBone("bind_torsoHeart", -1);
	}
	c.UpdateBBAmbientFX();


	c.Stun_Change(1000.0f);





}




void char_script_BloodBoss::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1093fdd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BloodBoss); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_BloodBoss::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x1093fe00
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


// Header-owned state and base methods in this object:
// FUNCTION: SHH 0x109415f0 ?Init@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941610 ?Enter@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941680 ?Exit@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109416e0 ?SetAnim@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941700 ?ScoreControl@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941720 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109417a0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109417c0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941840 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10941870 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x109418f0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10941920 ?GetTypeName@?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10941940 ?Init@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941960 ?Enter@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941990 ?Exit@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109419b0 ?SetAnim@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941a20 ?ScoreControl@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941a40 ?ExecuteNavigation@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941af0 ?ExecuteMoves@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941b10 ?DuringCommitted@?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10941b30 ?Init@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b50 ?Enter@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b70 ?Exit@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941b90 ?SetAnim@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10941c70 ?ScoreControl@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10941e90 ?ExecuteNavigation@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420b0 ?ExecuteMoves@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420d0 ?DuringCommitted@?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109420f0 ?Init@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942110 ?Enter@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942150 ?Exit@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942190 ?SetAnim@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109421d0 ?ScoreControl@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x109422d0 ?ExecuteNavigation@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942300 ?ExecuteMoves@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942320 ?DuringCommitted@?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942360 ?Init@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942380 ?Enter@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942510 ?Exit@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109425d0 ?SetAnim@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942690 ?ScoreControl@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x109426e0 ?ExecuteNavigation@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942700 ?ExecuteMoves@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942720 ?DuringCommitted@?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x109429d0 ?Init@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x109429f0 ?Enter@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a20 ?Exit@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a50 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXXZ
// FUNCTION: SHH 0x10942a80 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAE_NXZ
// FUNCTION: SHH 0x10942b00 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942b20 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z
// FUNCTION: SHH 0x10942b50 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEXM@Z








// Compiler-generated in this object:
// FUNCTION: SHH 0x10942b80 ??_E?$TScriptState_interaction@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942bc0 ??_E?$TScriptState_bloodboss_idle@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c00 ??_E?$TScriptState_bloodboss_nav@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c40 ??_E?$TScriptState_bloodboss_stalk@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942c80 ??_G?$TScriptState_bloodboss_stun@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942cc0 ??_G?$TScriptState_nightmare_death@Uchar_script_BloodBoss@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10942d00 ??_E?$TScriptStateImpl@Uchar_script_BloodBoss@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10943080 ??_Echar_script_Nightmare@@UAEPAXI@Z
// FUNCTION: SHH 0x109436f0 ??_Gchar_script_BloodBoss@@UAEPAXI@Z
