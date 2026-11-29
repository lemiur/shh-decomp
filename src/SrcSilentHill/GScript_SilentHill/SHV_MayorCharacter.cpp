// SHV_MayorCharacter.cpp -- Mayor character script
#include "SHV_MayorCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
static scripting::TScriptCharacterDefImpl<char_script_Mayor> tmp_cs_Mayor_("Mayor");

bool char_script_Mayor::m_unDeadStripped;
// FUNCTION: SHH 0x109243b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Mayor@@@scripting@@UAEPAUTScriptCharacter@2@XZ

SCRIPT_CHARACTER_CLASS_INFO(char_script_Mayor) // FUNCTION: SHH 0x10923c20 // FUNCTION: SHH 0x10923ca0

	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_HumanFemale";
	m_classInfo->m_soundTable = "s_HumanFemale";

	m_classInfo->m_charType2 = "Mayor";

	m_classInfo->m_categories.Add("HumanFemale");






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

	FacialAnimation_Setup("mayor_MeshAnim_EyeBalls", "mayor_MeshAnim_EyeBrows", "mayor_MeshAnim_Eyes", "mayor_MeshAnim_Mouth", "Alex_MeshAnim_Head");

}
void char_script_Mayor::AddStates() // FUNCTION: SHH 0x10923e00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); parent::AddStates();
}

// PreCache
void char_script_Mayor::PreCache() // FUNCTION: SHH 0x10923e20
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); }
// InitScript
void char_script_Mayor::InitScript() // FUNCTION: SHH 0x10923e40
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);


	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);













	c.iCurrentWatch = 5;








}
void char_script_Mayor::InitInLevel() // FUNCTION: SHH 0x10923ea0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); }
// StartFX
void char_script_Mayor::StartFX() // FUNCTION: SHH 0x10923ec0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); }
// StopFX
void char_script_Mayor::StopFX() // FUNCTION: SHH 0x10923ee0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); }
// TickScript
void char_script_Mayor::TickScript(float elapsed) // FUNCTION: SHH 0x10923f00
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); }
// IsMoveConditionMet
bool char_script_Mayor::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10923f30
{ SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Mayor::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10923f80
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); parent::ExecuteCommonMoves(elapsed);
}

// CheckActionPreconditions
bool char_script_Mayor::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10923fb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Mayor::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10923fe0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	} }
bool char_script_Mayor::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10924040
{ SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);

}
void char_script_Mayor::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10924070
{ SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Mayor::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109240c0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Mayor); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }






// TickStateManager
void char_script_Mayor::TickStateManager(float elapsed) // FUNCTION: SHH 0x10924110
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



// UpdateVariables
void char_script_Mayor::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10924190
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);
	parent::UpdateVariables(elapsed);
}






// ExecuteFirstScriptTick
void char_script_Mayor::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109241c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);
	parent::ExecuteFirstScriptTick(elapsed);

}




// ExecuteConditionalScripts
void char_script_Mayor::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x109241f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Mayor);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }















}





// Deleting destructor frame differs around the inlined base destructors.
// FUNCTION: SHH 0x10924630 ??_Gchar_script_Mayor@@UAEPAXI@Z
