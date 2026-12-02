#include "SHV_NurseCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10a21250 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Nurse@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Nurse>::Construct();










// macro expansion (lines 16-27): char_script_Nurse::SetupClassInfo, char_script_Nurse::InitClassInfo // STUB: SHH 0x10a1d450 // STUB: SHH 0x10a1d4d0











void char_script_Nurse::AddStates() // STUB: SHH 0x10a1d580
{

	// statement
	// statement
	// statement
	// statement
	// statement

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
void char_script_Nurse::PreCache() // STUB: SHH 0x10a1d9c0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Nurse);
	SoundPreCache("nurse");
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
bool char_script_Nurse::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10a1e2e0
{

	// statement

	// statement


	// statement

	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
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


// Compiler-generated in this object:
// STUB: SHH 0x10a210d0 ??_G?$TScriptState_interaction@Uchar_script_Nurse@@@@UAEPAXI@Z
// STUB: SHH 0x10a21110 ??_G?$TScriptState_nurse_idle@Uchar_script_Nurse@@@@UAEPAXI@Z
// STUB: SHH 0x10a21150 ??_G?$TScriptState_nurse_navigation@Uchar_script_Nurse@@@@UAEPAXI@Z
// STUB: SHH 0x10a21190 ??_E?$TScriptState_nurse_stalk@Uchar_script_Nurse@@@@UAEPAXI@Z
// STUB: SHH 0x10a211d0 ??_E?$TScriptState_nightmare_death@Uchar_script_Nurse@@@@UAEPAXI@Z
// STUB: SHH 0x10a21210 ??_E?$TScriptStateImpl@Uchar_script_Nurse@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x10a21810 ??_Echar_script_Nurse@@UAEPAXI@Z
