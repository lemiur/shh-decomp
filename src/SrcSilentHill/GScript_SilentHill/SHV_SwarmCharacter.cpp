#include "SHV_SwarmCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x109c9cb0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Swarm@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Swarm>::Construct();



// macro expansion (lines 9-20): char_script_Swarm::SetupClassInfo, char_script_Swarm::InitClassInfo // STUB: SHH 0x109c48b0 // STUB: SHH 0x109c4930











void char_script_Swarm::AddStates() // STUB: SHH 0x109c49e0
{

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_Swarm::InitCollision() // STUB: SHH 0x109c4d80
{


	// statement
	// statement

}
void char_script_Swarm::PreCache() // STUB: SHH 0x109c4dd0
{
	// statement
	// statement
	// statement
	// statement
	// statement
}
void char_script_Swarm::InitScript() // STUB: SHH 0x109c4f10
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
void char_script_Swarm::InitInLevel() // FUNCTION: SHH 0x109c5140
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::StartFX() // FUNCTION: SHH 0x109c5160
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::StopFX() // FUNCTION: SHH 0x109c5180
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); }

void char_script_Swarm::TickScript(float elapsed) // STUB: SHH 0x109c51a0
{

	// statement




	// statement

	// statement

	// statement



	// statement

	// statement


	// statement

}
bool char_script_Swarm::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109c5220
{ SCRIPT_CHARACTER_CONTEXT(char_script_Swarm); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_Swarm::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109c5270
{

	// statement

	// statement
	// statement
	// statement

}
bool char_script_Swarm::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109c5300
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Swarm);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_Swarm::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x109c5330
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

}
bool char_script_Swarm::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x109c5800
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
void char_script_Swarm::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109c5ab0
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

}
void char_script_Swarm::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x109c7d00
{
}




void char_script_Swarm::TickStateManager(float elapsed) // STUB: SHH 0x109c7d50
{


	// statement

	// statement

	// statement
	// statement

	// statement
}




void char_script_Swarm::UpdateVariables(float elapsed) // STUB: SHH 0x109c7dd0
{


	// statement


	// statement
}




void char_script_Swarm::ExecuteFirstScriptTick(float elapsed) // STUB: SHH 0x109c7e10
{



	// statement


	// statement

}




void char_script_Swarm::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x109c7e50
{



	// statement

	// statement





	// statement

	// statement

	// statement

	// statement
	// statement







}

void char_script_Swarm::Bounds_Update() // STUB: SHH 0x109c7ee0
{






}

void char_script_Swarm::Swarm_Death_UpdateState() // STUB: SHH 0x109c7f00
{


	// statement
	// statement
	// statement
	// statement







}


// Compiler-generated in this object:
// STUB: SHH 0x109c9af0 ??_E?$TScriptState_interaction@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9b30 ??_E?$TScriptState_swarm_idle@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9b70 ??_G?$TScriptState_swarm_nav@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9bb0 ??_G?$TScriptState_swarm_fly@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9bf0 ??_E?$TScriptState_swarm_fall@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9c30 ??_E?$TScriptState_swarm_death@Uchar_script_Swarm@@@@UAEPAXI@Z
// STUB: SHH 0x109c9c70 ??_E?$TScriptStateImpl@Uchar_script_Swarm@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x109ca0c0 ??_Echar_script_Swarm@@UAEPAXI@Z
