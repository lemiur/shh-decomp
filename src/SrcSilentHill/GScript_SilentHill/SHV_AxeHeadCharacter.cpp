#include "SHV_AxeHeadCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10992e80 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_AxeHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_AxeHead>::Construct();



// macro expansion (lines 9-38): char_script_AxeHead::SetupClassInfo, char_script_AxeHead::InitClassInfo // STUB: SHH 0x1098fa40 // STUB: SHH 0x1098fac0





























void char_script_AxeHead::AddStates() // STUB: SHH 0x1098fc50
{

	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_AxeHead::InitCollision() // STUB: SHH 0x1098ff50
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

}
void char_script_AxeHead::PreCache() // STUB: SHH 0x10990150
{
	// statement
	// statement
	// statement
	// statement

}
void char_script_AxeHead::InitScript() // STUB: SHH 0x109901f0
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
void char_script_AxeHead::InitInLevel() // FUNCTION: SHH 0x10990430
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::StartFX() // FUNCTION: SHH 0x10990450
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::StopFX() // FUNCTION: SHH 0x10990470
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

void char_script_AxeHead::TickScript(float elapsed) // FUNCTION: SHH 0x10990490
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); }

bool char_script_AxeHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x109904c0
{

	// statement

	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_AxeHead::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10990530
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



}
bool char_script_AxeHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10990a20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_AxeHead::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x10990a50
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


}
bool char_script_AxeHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10990e40
{

	// statement

	// statement
	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_AxeHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f20
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_AxeHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10990f70
{ SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_AxeHead::TickStateManager(float elapsed) // STUB: SHH 0x10990fc0
{


	// statement

	// statement

	// statement
	// statement

	// statement
}




void char_script_AxeHead::UpdateVariables(float elapsed) // STUB: SHH 0x10991040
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
}




void char_script_AxeHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10991140
{
	SCRIPT_CHARACTER_CONTEXT(char_script_AxeHead); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_AxeHead::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10991170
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
















}





void char_script_AxeHead::Bounds_Update() // STUB: SHH 0x10991260
{





































}





bool char_script_AxeHead::Nav_SelectWalkSequence(short& sequence) // STUB: SHH 0x10991280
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
	return false; // STUB placeholder: the body is not reconstructed yet
}


// Compiler-generated in this object:
// STUB: SHH 0x10992d00 ??_G?$TScriptState_interaction@Uchar_script_AxeHead@@@@UAEPAXI@Z
// STUB: SHH 0x10992d40 ??_G?$TScriptState_axehead_idle@Uchar_script_AxeHead@@@@UAEPAXI@Z
// STUB: SHH 0x10992d80 ??_E?$TScriptState_axehead_navigation@Uchar_script_AxeHead@@@@UAEPAXI@Z
// STUB: SHH 0x10992dc0 ??_G?$TScriptState_axehead_stalk@Uchar_script_AxeHead@@@@UAEPAXI@Z
// STUB: SHH 0x10992e00 ??_G?$TScriptState_nightmare_death@Uchar_script_AxeHead@@@@UAEPAXI@Z
// STUB: SHH 0x10992e40 ??_G?$TScriptStateImpl@Uchar_script_AxeHead@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x10993370 ??_Echar_script_AxeHead@@UAEPAXI@Z
