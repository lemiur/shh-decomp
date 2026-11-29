// SHV_JudgeCharacter.cpp -- Judge character script
#include "SHV_JudgeCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
static scripting::TScriptCharacterDefImpl<char_script_Judge> tmp_cs_Judge_("Judge");
#include "AutoGenCharSeq.h"
bool char_script_Judge::m_unDeadStripped;
// FUNCTION: SHH 0x10928710 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Judge@@@scripting@@UAEPAUTScriptCharacter@2@XZ

SCRIPT_CHARACTER_CLASS_INFO(char_script_Judge) // FUNCTION: SHH 0x10927e70 // FUNCTION: SHH 0x10927ef0

	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_HumanFemale";
	m_classInfo->m_soundTable = "s_HumanFemale";

	m_classInfo->m_charType2 = "Judge";

	m_classInfo->m_categories.Add("HumanFemale");






	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "face_head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");




	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");

	FacialAnimation_Setup("margaretholloway_MeshAnim_EyeBalls", "margaretholloway_MeshAnim_EyeBrows", "margaretholloway_MeshAnim_Eyes", "margaretholloway_MeshAnim_Mouth", "alex_MeshAnim_Head");

}
void char_script_Judge::AddStates() // FUNCTION: SHH 0x10928050
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge); parent::AddStates();
}

// PreCache
void char_script_Judge::PreCache() // FUNCTION: SHH 0x10928070
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Judge); }
// InitScript
void char_script_Judge::InitScript() // FUNCTION: SHH 0x10928090
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);


	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(10.0f);













	c.iCurrentWatch = 5;









	c.sIdle = sq_idx_Female_Idle;

	c.sIdle_Look = sq_idx_Female_Look;
	c.sOmni_NavF = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB = sq_idx_Female_Omni_NavB;
	c.sTurnL = sq_idx_Female_TurnL;

	c.sTurnR = sq_idx_Female_TurnR;
	c.sIdle_Hurt = sq_idx_Female_Idle;

	c.sIdle_Look_Hurt = sq_idx_Female_Look;
	c.sOmni_NavF_Hurt = sq_idx_Female_Omni_NavF;
	c.sOmni_NavB_Hurt = sq_idx_Female_Omni_NavB;
	c.sTurnL_Hurt = sq_idx_Female_TurnL;

	c.sTurnR_Hurt = sq_idx_Female_TurnR;

	c.sStun = sq_idx_Female_Idle;

	c.sDeath = sq_idx_Female_Death; }
void char_script_Judge::InitInLevel() // FUNCTION: SHH 0x109281d0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Judge); }
// StartFX
void char_script_Judge::StartFX() // FUNCTION: SHH 0x109281f0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Judge); }
// StopFX
void char_script_Judge::StopFX() // FUNCTION: SHH 0x10928210
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Judge); }
// TickScript
void char_script_Judge::TickScript(float elapsed) // FUNCTION: SHH 0x10928230
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Judge); }
// IsMoveConditionMet
bool char_script_Judge::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10928260
{ SCRIPT_CHARACTER_CONTEXT(char_script_Judge); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Judge::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x109282b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge); parent::ExecuteCommonMoves(elapsed);
}

// CheckActionPreconditions
bool char_script_Judge::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109282e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Judge::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10928310
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	} }
bool char_script_Judge::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10928370
{ SCRIPT_CHARACTER_CONTEXT(char_script_Judge); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);

}
void char_script_Judge::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109283a0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Judge); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Judge::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109283f0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Judge); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }






// TickStateManager
void char_script_Judge::TickStateManager(float elapsed) // FUNCTION: SHH 0x10928440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}



// UpdateVariables
void char_script_Judge::UpdateVariables(float elapsed) // FUNCTION: SHH 0x109284c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);
	parent::UpdateVariables(elapsed);
}






// ExecuteFirstScriptTick
void char_script_Judge::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109284f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);
	parent::ExecuteFirstScriptTick(elapsed);

}




// ExecuteConditionalScripts
void char_script_Judge::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10928520
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Judge);


	parent::ExecuteConditionalScripts(elapsed);





	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }















}





// Deleting destructor frame differs around the inlined base destructors.
// FUNCTION: SHH 0x10928990 ??_Gchar_script_Judge@@UAEPAXI@Z
