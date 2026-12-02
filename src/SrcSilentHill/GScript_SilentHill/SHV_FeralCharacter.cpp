#include "SHV_FeralCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10962f20 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Feral@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Feral>::Construct();



// macro expansion (lines 9-21): char_script_Feral::SetupClassInfo, char_script_Feral::InitClassInfo // STUB: SHH 0x1095f680 // STUB: SHH 0x1095f700












void char_script_Feral::AddStates() // STUB: SHH 0x1095f7c0
{

	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_Feral::InitCollision() // STUB: SHH 0x1095fac0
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
void char_script_Feral::PreCache() // STUB: SHH 0x1095fc50
{
	// statement
	// statement
	// statement

}
void char_script_Feral::InitScript() // STUB: SHH 0x1095fd10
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
void char_script_Feral::InitInLevel() // STUB: SHH 0x10960310
{

	// statement

}
void char_script_Feral::StartFX() // FUNCTION: SHH 0x109603a0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Feral); }

void char_script_Feral::StopFX() // FUNCTION: SHH 0x109603c0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Feral); }

void char_script_Feral::TickScript(float elapsed) // STUB: SHH 0x109603e0
{

	// statement

	// statement

	// statement

	// statement



	// statement

	// statement

	// statement

	// statement

}
bool char_script_Feral::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x109604e0
{


	// statement

	// statement









	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_Feral::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10960550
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
bool char_script_Feral::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10960730
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Feral);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
bool char_script_Feral::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10960760
{

	// statement
	// statement
	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}



void char_script_Feral::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10960840
{ SCRIPT_CHARACTER_CONTEXT(char_script_Feral); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_Feral::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10960890
{ SCRIPT_CHARACTER_CONTEXT(char_script_Feral); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Compiler-generated in this object:
// STUB: SHH 0x10962da0 ??_G?$TScriptState_interaction@Uchar_script_Feral@@@@UAEPAXI@Z
// STUB: SHH 0x10962de0 ??_G?$TScriptState_feral_idle@Uchar_script_Feral@@@@UAEPAXI@Z
// STUB: SHH 0x10962e20 ??_G?$TScriptState_feral_navigation@Uchar_script_Feral@@@@UAEPAXI@Z
// STUB: SHH 0x10962e60 ??_E?$TScriptState_feral_stalk@Uchar_script_Feral@@@@UAEPAXI@Z
// STUB: SHH 0x10962ea0 ??_G?$TScriptState_nightmare_death@Uchar_script_Feral@@@@UAEPAXI@Z
// STUB: SHH 0x10962ee0 ??_G?$TScriptStateImpl@Uchar_script_Feral@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x109637b0 ??_Echar_script_Feral@@UAEPAXI@Z
