#include "SHV_LurkerCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x109b0810 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Lurker@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Lurker>::Construct();



// macro expansion (lines 9-20): char_script_Lurker::SetupClassInfo, char_script_Lurker::InitClassInfo // STUB: SHH 0x109aa9b0 // STUB: SHH 0x109aaa30











void char_script_Lurker::AddStates() // STUB: SHH 0x109aaae0
{


	// statement
	// statement
	// statement

}
void char_script_Lurker::InitCollision() // STUB: SHH 0x109aacb0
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
void char_script_Lurker::PreCache() // STUB: SHH 0x109aae10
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
}
void char_script_Lurker::InitScript() // STUB: SHH 0x109ab4f0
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
void char_script_Lurker::InitInLevel() // FUNCTION: SHH 0x109aba10
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::StartFX() // FUNCTION: SHH 0x109aba30
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::StopFX() // FUNCTION: SHH 0x109aba50
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }

void char_script_Lurker::TickScript(float elapsed) // FUNCTION: SHH 0x109aba70
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); }


bool char_script_Lurker::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109abaa0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Lurker::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109abaf0
{

	// statement

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement


}
bool char_script_Lurker::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x109abbe0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_Lurker::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109abc10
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












}

void char_script_Lurker::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109ad1e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Lurker); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }





void char_script_Lurker::TickStateManager(float elapsed) // STUB: SHH 0x109ad230
{


	// statement

	// statement

	// statement
	// statement

	// statement

}




void char_script_Lurker::UpdateVariables(float elapsed) // STUB: SHH 0x109ad2b0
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



}




void char_script_Lurker::ExecuteFirstScriptTick(float elapsed) // STUB: SHH 0x109ad5a0
{



	// statement
	// statement
}




void char_script_Lurker::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x109ad5f0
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

}
void char_script_Lurker::UpdateLurkerFacing(float fDegsToFacing) // STUB: SHH 0x109ae110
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

short char_script_Lurker::SelectLurkerAmbientSequence() // STUB: SHH 0x109ae320
{


	// statement





	// statement









	return 0; // STUB placeholder: the body is not reconstructed yet
}


short char_script_Lurker::RandomLurkerCrawlSequence() // STUB: SHH 0x109ae380
{


	// statement


	// statement


	// statement


	// statement





	// statement
	return 0; // STUB placeholder: the body is not reconstructed yet
}

bool char_script_Lurker::LurkerSplashEffect(TString, TString, bool) // STUB: SHH 0x109ae3f0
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

void char_script_Lurker::LurkerPlayNavSound() // STUB: SHH 0x109ae5c0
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

bool char_script_Lurker::LurkerFakeDeath() // STUB: SHH 0x109ae670
{

	// statement
	// statement


	// statement
	// statement
	// statement


	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}

void char_script_Lurker::LurkerTauntAttempt() // STUB: SHH 0x109ae6f0
{


	// statement

	// statement

	// statement
	// statement

}


// Compiler-generated in this object:
// STUB: SHH 0x109b0710 ??_E?$TScriptState_lurker_idle@Uchar_script_Lurker@@@@UAEPAXI@Z
// STUB: SHH 0x109b0750 ??_G?$TScriptState_lurker_navigation@Uchar_script_Lurker@@@@UAEPAXI@Z
// STUB: SHH 0x109b0790 ??_E?$TScriptState_nightmare_death@Uchar_script_Lurker@@@@UAEPAXI@Z
// STUB: SHH 0x109b07d0 ??_E?$TScriptStateImpl@Uchar_script_Lurker@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x109b0eb0 ??_Echar_script_Lurker@@UAEPAXI@Z
