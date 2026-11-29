// SHV_DoctorCharacter.cpp -- Doctor character script
#include "SHV_DoctorCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
static scripting::TScriptCharacterDefImpl<char_script_Doctor> tmp_cs_Doctor_("Doctor");

bool char_script_Doctor::m_unDeadStripped;
// FUNCTION: SHH 0x1090cfc0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Doctor@@@scripting@@UAEPAUTScriptCharacter@2@XZ

SCRIPT_CHARACTER_CLASS_INFO(char_script_Doctor) // FUNCTION: SHH 0x1090c7a0 // FUNCTION: SHH 0x1090c820

	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";

	m_classInfo->m_charType2 = "Doctor";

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

	FacialAnimation_Setup("Doctor_MeshAnim_EyeBalls", "Doctor_MeshAnim_EyeBrows", "Doctor_MeshAnim_Eyes", "Doctor_MeshAnim_Mouth", "Alex_MeshAnim_Head");
	FacialAnimation_SetupHeadTracking("bind_head", "bind_head", "bind_leftShoulder", "bind_rightShoulder");

}
void char_script_Doctor::AddStates() // FUNCTION: SHH 0x1090c9b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); parent::AddStates();
}

// PreCache
void char_script_Doctor::PreCache() // FUNCTION: SHH 0x1090c9d0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); }
// InitScript
void char_script_Doctor::InitScript() // FUNCTION: SHH 0x1090c9f0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);


	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);
	c.Coll_EnableAllDefensive(false);
	c.Coll_EnableAllOffensive(false);
	c.CombatBound_Scale(1.25f, 1.25f);













	c.iCurrentWatch = 5;






}
void char_script_Doctor::InitInLevel() // FUNCTION: SHH 0x1090ca80
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); }
// StartFX
void char_script_Doctor::StartFX() // FUNCTION: SHH 0x1090caa0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); }
// StopFX
void char_script_Doctor::StopFX() // FUNCTION: SHH 0x1090cac0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); }
// TickScript
void char_script_Doctor::TickScript(float elapsed) // FUNCTION: SHH 0x1090cae0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); }
// IsMoveConditionMet
bool char_script_Doctor::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1090cb10
{ SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Doctor::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1090cb60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);
	parent::ExecuteCommonMoves(elapsed);


	c.Coll_EnableAllDefensive(false);
	c.Coll_EnableAllOffensive(false);
}
bool char_script_Doctor::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1090cba0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Doctor::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x1090cbd0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	} }
bool char_script_Doctor::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x1090cc30
{ SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);

}
void char_script_Doctor::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1090cc60
{ SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Doctor::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1090ccb0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Doctor); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }






// TickStateManager
void char_script_Doctor::TickStateManager(float elapsed) // FUNCTION: SHH 0x1090cd00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



// UpdateVariables
void char_script_Doctor::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1090cd80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);
	parent::UpdateVariables(elapsed);
}






// ExecuteFirstScriptTick
void char_script_Doctor::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1090cdb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);
	parent::ExecuteFirstScriptTick(elapsed);





}




// ExecuteConditionalScripts
void char_script_Doctor::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x1090cde0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Doctor);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }















}





// Deleting destructor frame differs around the inlined base destructors.
// FUNCTION: SHH 0x1090d240 ??_Echar_script_Doctor@@UAEPAXI@Z
