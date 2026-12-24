#include "SHV_PyramidHeadCharacter.h"
#include "SHV_BaseState_Interaction.h"
#include "SHV_PyrHeadState_Idle.h"
#include "SHV_PyrHeadState_Nav.h"
#include "SHV_PyrHeadState_Stalk.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
// FUNCTION: SHH 0x10a60f20 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ
static scripting::TScriptCharacterDefImpl<char_script_PyramidHead> tmp_cs_PyramidHead_("PyramidHead"); bool char_script_PyramidHead::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_PyramidHead) // FUNCTION: SHH 0x10a5f0d0 // FUNCTION: SHH 0x10a5f150
	m_classInfo->m_attackTable.Add("a_PyramidHead");
	m_classInfo->m_reactionTable.Add("r_PyramidHead");
	m_classInfo->m_bodyTable = "b_PyramidHead";
	m_classInfo->m_soundTable = "s_PyramidHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "PyramidHead";
	m_classInfo->m_categories.Add("PyramidHead");




}
void char_script_PyramidHead::AddStates() // FUNCTION: SHH 0x10a5f200
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	TScriptState_interaction<char_script_PyramidHead>* new_state_interaction = new TScriptState_interaction<char_script_PyramidHead>(this); AddState(new_state_interaction);
	TScriptState_pyramidhead_idle<char_script_PyramidHead>* new_state_pyramidhead_idle = new TScriptState_pyramidhead_idle<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_idle);
	TScriptState_pyramidhead_navigation<char_script_PyramidHead>* new_state_pyramidhead_navigation = new TScriptState_pyramidhead_navigation<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_navigation);
	TScriptState_pyramidhead_stalk<char_script_PyramidHead>* new_state_pyramidhead_stalk = new TScriptState_pyramidhead_stalk<char_script_PyramidHead>(this); AddState(new_state_pyramidhead_stalk);
	TScriptState_nightmare_death<char_script_PyramidHead>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_PyramidHead>(this); AddState(new_state_nightmare_death);
}
void char_script_PyramidHead::InitCollision() // FUNCTION: SHH 0x10a5f500
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);



	m_capsule_Dbind_rightUpLeg = DefineCollisionCapsule("Dbind_rightUpLeg", 0x10400);
	m_capsule_Dbind_rightLeg = DefineCollisionCapsule("Dbind_rightLeg", 0x20400);


	m_capsule_Dbind_leftUpLeg = DefineCollisionCapsule("Dbind_leftUpLeg", 0x100200);
	m_capsule_Dbind_leftLeg = DefineCollisionCapsule("Dbind_leftLeg", 0x200200);



	m_capsule_Dbind_neck1 = DefineCollisionCapsule("Dbind_neck1", 0x180);
	m_capsule_Dbind_spine2 = DefineCollisionCapsule("Dbind_spine2", 0xf800);





	m_capsule_Dbind_leftArm = DefineCollisionCapsule("Dbind_leftArm", 0x20000200);
	m_capsule_Dbind_leftForearm = DefineCollisionCapsule("Dbind_leftForearm", 0x10000200);
	m_capsule_Dbind_leftHand = DefineCollisionCapsule("Dbind_leftHand", 0x40000200);


	m_capsule_Dbind_rightArm = DefineCollisionCapsule("Dbind_rightArm", 0x2000400);
	m_capsule_Dbind_rightForearm = DefineCollisionCapsule("Dbind_rightForearm", 0x1000400);
	m_capsule_Dbind_rightHand = DefineCollisionCapsule("Dbind_rightHand", 0x4000400);

	m_capsule_Dbind_sword = DefineCollisionCapsule("Dbind_sword", 0x4000400);

}
void char_script_PyramidHead::PreCache() // FUNCTION: SHH 0x10a5f680
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.SoundPreCache("pyramidhead");
}
void char_script_PyramidHead::InitScript() // FUNCTION: SHH 0x10a5f6b0
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.SoundCache("pyramidhead", -1);
	c.Health_InitialSetup(100000.0f, 100000.0f);
	c.Health_SetCritical(10.0f);
	c.iCurrentWatch = 5;
}
void char_script_PyramidHead::InitInLevel() // FUNCTION: SHH 0x10a5f720
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }
// Starts no effects of its own.
void char_script_PyramidHead::StartFX() // FUNCTION: SHH 0x10a5f740
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }
// Stops no effects of its own.
void char_script_PyramidHead::StopFX() // FUNCTION: SHH 0x10a5f760
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }
// Does nothing beyond the parent's tick.
void char_script_PyramidHead::TickScript(float elapsed) // FUNCTION: SHH 0x10a5f780
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }
// Adds no move conditions of its own; the Nightmare class decides.
bool char_script_PyramidHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a5f7b0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_PyramidHead::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a5f800
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	parent::ExecuteCommonMoves(elapsed);
	c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_PH_Smash, 0, 10, false, 24);
	c.AI_Blend(c.gbCommand_WasOn(4, 0, 0, 2), sq_idx_PH_Slice_Left, 0, 10, false, 24);
}
bool char_script_PyramidHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a5f880
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
bool char_script_PyramidHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a5f8b0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Adds no wound types for Pyramid Head. The parent chooses one unless that has been done already.
void char_script_PyramidHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f8e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_PyramidHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f930
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Updates the variables, ticks the states and runs the conditional scripts, after the one-time script on the
// first tick.
void char_script_PyramidHead::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a5f980
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}



// Updates the parent's variables and adds none of its own.
void char_script_PyramidHead::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a5fa00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::UpdateVariables(elapsed);

}






// Runs the parent's first-tick script and adds nothing.
void char_script_PyramidHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a5fa30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::ExecuteFirstScriptTick(elapsed);


}




// Runs the parent's per-tick script and adds nothing, dead or alive.
void char_script_PyramidHead::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a5fa60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) {}
}


// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a5fd10 ?Init@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a5fd30 ?Enter@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a5fda0 ?Exit@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a5fe00 ?SetAnim@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a5fe20 ?ScoreControl@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10a5fe40 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a5fec0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a5fee0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a5ff60 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a5ff90 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a60010 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a60040 ?GetTypeName@?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a60060 ?Init@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60080 ?Enter@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a600c0 ?Exit@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a600e0 ?SetAnim@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60120 ?ScoreControl@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10a60140 ?ExecuteNavigation@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a602b0 ?ExecuteMoves@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a602d0 ?DuringCommitted@?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a602f0 ?Init@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60310 ?Enter@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60350 ?Exit@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60390 ?SetAnim@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a603f0 ?ScoreControl@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10a607c0 ?ExecuteNavigation@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60940 ?ExecuteMoves@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60960 ?DuringCommitted@?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60980 ?Init@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a609a0 ?Enter@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a609e0 ?Exit@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60a20 ?SetAnim@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60a40 ?ScoreControl@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10a60b50 ?ExecuteNavigation@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60b90 ?ExecuteMoves@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60bb0 ?DuringCommitted@?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60bf0 ?Init@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60c10 ?Enter@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60c40 ?Exit@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60c70 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXXZ
// FUNCTION: SHH 0x10a60ca0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAE_NXZ
// FUNCTION: SHH 0x10a60d20 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60d40 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60d70 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEXM@Z
// FUNCTION: SHH 0x10a60da0 ??_G?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a60de0 ??_E?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a60e20 ??_G?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a60e60 ??_E?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a60ea0 ??_E?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a60ee0 ??_G?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a61260 ??_Gchar_script_PyramidHead@@UAEPAXI@Z
