#include "SHV_OrderCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"

static scripting::TScriptCharacterDefImpl<char_script_Order> tmp_cs_Order_("Order");
bool char_script_Order::m_unDeadStripped;



SCRIPT_CHARACTER_CLASS_INFO(char_script_Order) // FUNCTION: SHH 0x108f9220 // STUB: SHH 0x108f92a0 // Needs the generated class resource and bone group registration.
	// Needs the generated class resource and bone group registration.





























}



void char_script_Order::AddStates() // STUB: SHH 0x108f93f0 // Needs the generated character state, script body, or class metadata.
{







}



void char_script_Order::PreCache() // FUNCTION: SHH 0x108f95d0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }


void char_script_Order::InitScript() // STUB: SHH 0x108f95f0 // Needs the generated character state, script body, or class metadata.
{















































}



void char_script_Order::InitInLevel() // FUNCTION: SHH 0x108f98b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }



void char_script_Order::StartFX() // FUNCTION: SHH 0x108f98d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }


void char_script_Order::StopFX() // FUNCTION: SHH 0x108f98f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }



void char_script_Order::TickScript(float elapsed) // FUNCTION: SHH 0x108f9910
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Order); }



bool char_script_Order::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x108f9940
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	return pass;
}




void char_script_Order::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x108f9990 // Needs the generated character state, script body, or class metadata.
{






}




bool char_script_Order::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // STUB: SHH 0x108f99e0 // Needs the class-specific action prerequisites.
{
	// Needs the class-specific action prerequisites.
	return false;















































}



void char_script_Order::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x108f9bf0 // Needs the generated character state, script body, or class metadata.
{




























































































































































}




void char_script_Order::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108f9d60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
void char_script_Order::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108f9db0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}




bool char_script_Order::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x108f9e00 // Needs the Order script dispatch table.
{
	// Needs the Order script dispatch table.
	return false;












}








void char_script_Order::TickStateManager(float elapsed) // STUB: SHH 0x108f9f30 // Needs the generated character state, script body, or class metadata.
{










}




void char_script_Order::UpdateVariables(float elapsed) // FUNCTION: SHH 0x108f9fb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	parent::UpdateVariables(elapsed);
}








void char_script_Order::ExecuteFirstScriptTick(float elapsed) // STUB: SHH 0x108f9fe0 // Needs the generated character state, script body, or class metadata.
{






































}





void char_script_Order::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x108fa0f0 // Needs the generated character state, script body, or class metadata.
{
	parent::ExecuteConditionalScripts(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_Order);
	// The generated script reads health points without using the result.
	c.Health_GetPoints();





















}


// Compiler-generated in this object:
// STUB: SHH 0x108fc090 ??_G?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEPAXI@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fc0d0 ??_E?$TScriptState_stalk@Uchar_script_Order@@@@UAEPAXI@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fc110 ??_E?$TScriptState_precision@Uchar_script_Order@@@@UAEPAXI@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fc150 ??_G?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPAXI@Z // Needs the generated character state, script body, or class metadata.
// FUNCTION: SHH 0x108fc420 ??_Echar_script_Order@@UAEPAXI@Z
// FUNCTION: SHH 0x108fc190 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Order@@@scripting@@UAEPAUTScriptCharacter@2@XZ

void char_script_Order::InitLocals() // STUB: SHH 0x108fc3f0 // Needs the generated Order locals initialization.
{
	parent::InitLocals();
	// Needs the generated Order locals initialization.
}

// STUB: SHH 0x108fa4f0 ?Init@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa510 ?Enter@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa560 ?Exit@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa590 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa5d0 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAE_NXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa610 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa690 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa6b0 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa6d0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa700 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE_NUTTypeInfoPrim@@@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa780 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa7b0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPBDXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa7d0 ?Init@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa7f0 ?Enter@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa900 ?Exit@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fa9a0 ?SetAnim@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fab30 ?ScoreControl@?$TScriptState_stalk@Uchar_script_Order@@@@UAE_NXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108faf00 ?ExecuteNavigation@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb020 ?ExecuteMoves@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb500 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb540 ?Init@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb560 ?Enter@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb6d0 ?Exit@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb820 ?SetAnim@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fb860 ?ScoreControl@?$TScriptState_precision@Uchar_script_Order@@@@UAE_NXZ // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fbc40 ?ExecuteNavigation@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fbfc0 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
// STUB: SHH 0x108fbfe0 ?DuringCommitted@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z // Needs the generated character state, script body, or class metadata.
