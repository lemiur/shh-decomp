// SHV_AdamCharacter.cpp -- Adam character script
#include "SHV_AdamCharacter.h"
#include "StdDynArray.hpp"
static scripting::TScriptCharacterDefImpl<char_script_Adam> tmp_cs_Adam_("Adam");

bool char_script_Adam::m_unDeadStripped;
// FUNCTION: SHH 0x10937970 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Adam@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// Sets up the data that all Adams share: the human attack, reaction and dodge tables, and Alex's face.
SCRIPT_CHARACTER_CLASS_INFO(char_script_Adam) // FUNCTION: SHH 0x10937190 // FUNCTION: SHH 0x10937210

	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";

	m_classInfo->m_charType2 = "Adam";

	m_classInfo->m_categories.Add("HumanMale");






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

	FacialAnimation_Setup("Alex_MeshAnim_EyeBalls", "Alex_MeshAnim_EyeBrows", "Alex_MeshAnim_Eyes", "Alex_MeshAnim_Mouth", "Alex_MeshAnim_Head");

}
// Adds no states of its own: Adam idles, walks, limps and dies like any human.
void char_script_Adam::AddStates() // FUNCTION: SHH 0x109373b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam); parent::AddStates();
}


// Adds nothing to what every human character loads in advance: effects and camera animations, but no sounds.
void char_script_Adam::PreCache() // FUNCTION: SHH 0x109373d0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Adam); }

// Gives Adam 150 hit points, with 10 or less counting as critical.
void char_script_Adam::InitScript() // FUNCTION: SHH 0x109373f0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);


	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);








	c.iCurrentWatch = 5;








}
// Adds nothing to what every human does when a level starts.
void char_script_Adam::InitInLevel() // FUNCTION: SHH 0x10937450
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Adam); }

// Starts no effects of its own.
void char_script_Adam::StartFX() // FUNCTION: SHH 0x10937470
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Adam); }
// Has no effects of its own to stop.
void char_script_Adam::StopFX() // FUNCTION: SHH 0x10937490
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Adam); }

// Does nothing of its own each frame.
void char_script_Adam::TickScript(float elapsed) // FUNCTION: SHH 0x109374b0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Adam); }

// Has no move conditions of its own; the human ones decide.
bool char_script_Adam::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109374e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Adam); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Adam::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10937530
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam); parent::ExecuteCommonMoves(elapsed);
}


// Adds no rules of its own for AI actions; the human ones decide whether an action may start.
bool char_script_Adam::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10937560
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
// Leaves every AI action to the human script. Only the invalid action is swallowed here.
void char_script_Adam::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10937590
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	} }
// Knows no script commands of its own; passes each one on to the human script.
bool char_script_Adam::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109375f0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Adam); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
void char_script_Adam::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10937620
{ SCRIPT_CHARACTER_CONTEXT(char_script_Adam); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Adam::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10937670
{ SCRIPT_CHARACTER_CONTEXT(char_script_Adam); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }






// Updates the variables, then picks and runs the current state. The first-tick script runs once, after the
// first state update, and the conditional scripts run on every tick.
void char_script_Adam::TickStateManager(float elapsed) // FUNCTION: SHH 0x109376c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



// Has no variables of its own to update beyond the human ones.
void char_script_Adam::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10937740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);
	parent::UpdateVariables(elapsed);
}






// Does nothing special on Adam's first tick.
void char_script_Adam::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10937770
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);
	parent::ExecuteFirstScriptTick(elapsed);

}




// Has no conditional scripts of its own; the check for being alive has an empty body.
void char_script_Adam::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109377a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Adam);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }
















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10937bf0 ??_Gchar_script_Adam@@UAEPAXI@Z
