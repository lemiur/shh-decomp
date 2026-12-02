#include "SHV_NeedlerCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x109f9130 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Needler@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Needler>::Construct();



// macro expansion (lines 9-30): char_script_Needler::SetupClassInfo, char_script_Needler::InitClassInfo // STUB: SHH 0x109f4580 // STUB: SHH 0x109f4600





















void char_script_Needler::AddStates() // STUB: SHH 0x109f4720
{



	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_Needler::InitCollision() // STUB: SHH 0x109f4ab0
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
void char_script_Needler::PreCache() // STUB: SHH 0x109f4c40
{

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement

}
void char_script_Needler::InitScript() // STUB: SHH 0x109f4e10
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

}
void char_script_Needler::InitInLevel() // FUNCTION: SHH 0x109f57b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::StartFX() // FUNCTION: SHH 0x109f57d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::StopFX() // FUNCTION: SHH 0x109f57f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

void char_script_Needler::TickScript(float elapsed) // FUNCTION: SHH 0x109f5810
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Needler); }

bool char_script_Needler::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x109f5840
{

	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Needler::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109f5960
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
bool char_script_Needler::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109f6190
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Needler);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Needler::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x109f61c0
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
bool char_script_Needler::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x109f6430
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
	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_Needler::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109f6aa0
{

	// statement

	// statement

	// statement
	// statement





}
void char_script_Needler::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109f6ca0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Needler); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }


// Compiler-generated in this object:
// STUB: SHH 0x109f8f70 ??_E?$TScriptState_needler_idle@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f8fb0 ??_E?$TScriptState_needler_navigation@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f8ff0 ??_G?$TScriptState_needler_stalk@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f9030 ??_E?$TScriptState_needler_fall@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f9070 ??_G?$TScriptState_needler_interaction@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f90b0 ??_E?$TScriptState_nightmare_death@Uchar_script_Needler@@@@UAEPAXI@Z
// STUB: SHH 0x109f90f0 ??_E?$TScriptStateImpl@Uchar_script_Needler@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x109f92e0 ??1char_script_Nightmare@@UAE@XZ
// STUB: SHH 0x109f9800 ??_Echar_script_Needler@@UAEPAXI@Z
