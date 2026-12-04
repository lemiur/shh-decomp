#include "SHV_OrderCharacter.h"
#include "../../Slayer/Standard/StdDynArray.hpp"
#include "AutoGenCharSeq.h"
static scripting::TScriptCharacterDefImpl<char_script_Order> tmp_cs_Order_("Order");
bool char_script_Order::m_unDeadStripped;
#include "SHV_HumanState_Wade.h"
#include "SHV_HumanState_Stalk.h"
#include "SHV_HumanState_Precision.h"
SCRIPT_CHARACTER_CLASS_INFO(char_script_Order) // FUNCTION: SHH 0x108f9220 // STUB: SHH 0x108f92a0 // Needs the generated class resource and bone group registration.
	// Needs the generated class resource and bone group registration.





























}



void char_script_Order::AddStates() // FUNCTION: SHH 0x108f93f0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_Order); parent::AddStates();

	TScriptState_wade_nav<char_script_Order>* new_state_wade_nav = new TScriptState_wade_nav<char_script_Order>(this); AddState(new_state_wade_nav);
	TScriptState_stalk<char_script_Order>* new_state_stalk = new TScriptState_stalk<char_script_Order>(this); AddState(new_state_stalk);
	TScriptState_precision<char_script_Order>* new_state_precision = new TScriptState_precision<char_script_Order>(this); AddState(new_state_precision);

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




// FUNCTION: SHH 0x108fc420 ??_Echar_script_Order@@UAEPAXI@Z
// FUNCTION: SHH 0x108fc190 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Order@@@scripting@@UAEPAUTScriptCharacter@2@XZ

void char_script_Order::InitLocals() // FUNCTION: SHH 0x108fc3f0
{
	parent::InitLocals();
	sStun = sq_idx_Human_Stunned_Base;
}

// FUNCTION: SHH 0x108fa4f0 ?Init@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Order>::Init();
// FUNCTION: SHH 0x108fa510 ?Enter@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Order>::Enter();
// FUNCTION: SHH 0x108fa560 ?Exit@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Order>::Exit();
// FUNCTION: SHH 0x108fa590 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Order>::SetAnim();
// FUNCTION: SHH 0x108fa5d0 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAE_NXZ
template bool TScriptState_wade_nav<char_script_Order>::ScoreControl();
// STUB: SHH 0x108fa610 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Order>::ExecuteNavigation(float);
// FUNCTION: SHH 0x108fa690 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Order>::ExecuteMoves(float);
// FUNCTION: SHH 0x108fa6b0 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Order>::DuringCommitted(float);
// FUNCTION: SHH 0x108fc090 ??_G?$TScriptState_wade_nav@Uchar_script_Order@@@@UAEPAXI@Z
template TScriptState_wade_nav<char_script_Order>::TScriptState_wade_nav(char_script_Order*);
// FUNCTION: SHH 0x108fa6d0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Order>::GetTypeInfo() const;
// FUNCTION: SHH 0x108fa700 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Order>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x108fa780 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Order>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x108fa7b0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Order>::GetTypeName();
// FUNCTION: SHH 0x108fc150 ??_G?$TScriptStateImpl@Uchar_script_Order@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Order>::TScriptStateImpl(char_script_Order*, const char*, unsigned int, int);
// FUNCTION: SHH 0x108fa7d0 ?Init@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_stalk<char_script_Order>::Init();
// FUNCTION: SHH 0x108fa7f0 ?Enter@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_stalk<char_script_Order>::Enter();
// FUNCTION: SHH 0x108fa900 ?Exit@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_stalk<char_script_Order>::Exit();
// STUB: SHH 0x108fa9a0 ?SetAnim@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_stalk<char_script_Order>::SetAnim();
// STUB: SHH 0x108fab30 ?ScoreControl@?$TScriptState_stalk@Uchar_script_Order@@@@UAE_NXZ
// FUNCTION: SHH 0x108faf00 ?ExecuteNavigation@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Order>::ExecuteNavigation(float);
// STUB: SHH 0x108fb020 ?ExecuteMoves@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z
// FUNCTION: SHH 0x108fb500 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Order>::DuringCommitted(float);
// FUNCTION: SHH 0x108fc0d0 ??_G?$TScriptState_stalk@Uchar_script_Order@@@@UAEPAXI@Z
template TScriptState_stalk<char_script_Order>::TScriptState_stalk(char_script_Order*);
// FUNCTION: SHH 0x108fb540 ?Init@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_precision<char_script_Order>::Init();
// FUNCTION: SHH 0x108fb560 ?Enter@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_precision<char_script_Order>::Enter();
// FUNCTION: SHH 0x108fb6d0 ?Exit@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_precision<char_script_Order>::Exit();
// FUNCTION: SHH 0x108fb820 ?SetAnim@?$TScriptState_precision@Uchar_script_Order@@@@UAEXXZ
template void TScriptState_precision<char_script_Order>::SetAnim();
// STUB: SHH 0x108fb860 ?ScoreControl@?$TScriptState_precision@Uchar_script_Order@@@@UAE_NXZ
// STUB: SHH 0x108fbc40 ?ExecuteNavigation@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z
// FUNCTION: SHH 0x108fbfc0 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_precision<char_script_Order>::ExecuteMoves(float);
// FUNCTION: SHH 0x108fbfe0 ?DuringCommitted@?$TScriptState_precision@Uchar_script_Order@@@@UAEXM@Z
template void TScriptState_precision<char_script_Order>::DuringCommitted(float);
// FUNCTION: SHH 0x108fc110 ??_G?$TScriptState_precision@Uchar_script_Order@@@@UAEPAXI@Z
template TScriptState_precision<char_script_Order>::TScriptState_precision(char_script_Order*);
