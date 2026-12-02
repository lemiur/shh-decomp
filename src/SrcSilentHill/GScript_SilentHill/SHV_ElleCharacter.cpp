#include "SHV_ElleCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10911cf0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Elle@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Elle>::Construct();



// macro expansion (lines 9-44): char_script_Elle::SetupClassInfo, char_script_Elle::InitClassInfo // STUB: SHH 0x1090d2e0 // STUB: SHH 0x1090d360






































void char_script_Elle::AddStates() // STUB: SHH 0x1090d4e0
{

	// statement
	// statement
	// statement
	// statement

}
void char_script_Elle::InitCollision() // STUB: SHH 0x1090d740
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


void char_script_Elle::PreCache() // FUNCTION: SHH 0x1090d890
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::InitScript() // STUB: SHH 0x1090d8b0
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

}



void char_script_Elle::InitInLevel() // FUNCTION: SHH 0x1090da60
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::StartFX() // FUNCTION: SHH 0x1090da80
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }




void char_script_Elle::StopFX() // FUNCTION: SHH 0x1090daa0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





void char_script_Elle::TickScript(float elapsed) // FUNCTION: SHH 0x1090dac0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Elle); }





bool char_script_Elle::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1090daf0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Elle); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }



void char_script_Elle::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1090db40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::ExecuteCommonMoves(elapsed);
}






bool char_script_Elle::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1090db70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Elle::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x1090dba0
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

}




bool char_script_Elle::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x1090e660
{ SCRIPT_CHARACTER_CONTEXT(char_script_Elle);
	return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}



void char_script_Elle::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x1090e690
{
}
void char_script_Elle::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x1090e6e0
{
}








void char_script_Elle::TickStateManager(float elapsed) // STUB: SHH 0x1090e730
{


	// statement

	// statement

	// statement
	// statement

	// statement
}




void char_script_Elle::UpdateVariables(float elapsed) // FUNCTION: SHH 0x1090e7b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::UpdateVariables(elapsed);

}







void char_script_Elle::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1090e7e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Elle); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_Elle::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x1090e810
{



	// statement





	// statement















}


// Compiler-generated in this object:
// STUB: SHH 0x10911bb0 ??_G?$TScriptState_interaction@Uchar_script_Elle@@@@UAEPAXI@Z
// STUB: SHH 0x10911bf0 ??_E?$TScriptState_elle_idle@Uchar_script_Elle@@@@UAEPAXI@Z
// STUB: SHH 0x10911c30 ??_E?$TScriptState_elle_navigation@Uchar_script_Elle@@@@UAEPAXI@Z
// STUB: SHH 0x10911c70 ??_E?$TScriptState_death@Uchar_script_Elle@@@@UAEPAXI@Z
// STUB: SHH 0x10911cb0 ??_E?$TScriptStateImpl@Uchar_script_Elle@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x10911fd0 ??_Echar_script_Elle@@UAEPAXI@Z
