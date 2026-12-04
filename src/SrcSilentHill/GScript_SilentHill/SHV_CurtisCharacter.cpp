#include "SHV_CurtisCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_HumanState_Stalk.h"
#include "AutoGenCharSeq.h"

// FUNCTION: SHH 0x108fe7d0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Curtis@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Curtis>::GetTypeInfo() const;
// FUNCTION: SHH 0x108fe800 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Curtis@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Curtis>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x108fe880 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Curtis@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Curtis>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x108fe8b0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Curtis@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Curtis>::GetTypeName();
// FUNCTION: SHH 0x108fe910 ??_G?$TScriptStateImpl@Uchar_script_Curtis@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Curtis>::TScriptStateImpl(char_script_Curtis*, const char*, unsigned int, int);

// FUNCTION: SHH 0x108fe950 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Curtis@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Curtis>::Construct();
// FUNCTION: SHH 0x108fda60 ?Init@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXXZ
template void TScriptState_stalk<char_script_Curtis>::Init();
// FUNCTION: SHH 0x108fe790 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Curtis>::DuringCommitted(float);
// FUNCTION: SHH 0x108fe8d0 ??_G?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEPAXI@Z
template TScriptState_stalk<char_script_Curtis>::TScriptState_stalk(char_script_Curtis*);

void char_script_Curtis::PreCache() // FUNCTION: SHH 0x108fc790
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

void char_script_Curtis::InitInLevel() // FUNCTION: SHH 0x108fc9b0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

void char_script_Curtis::StartFX() // FUNCTION: SHH 0x108fc9d0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

void char_script_Curtis::StopFX() // FUNCTION: SHH 0x108fc9f0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

void char_script_Curtis::TickScript(float elapsed) // FUNCTION: SHH 0x108fca10
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

bool char_script_Curtis::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x108fca40
{ SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }

bool char_script_Curtis::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x108fcd90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

bool char_script_Curtis::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x108fcfa0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); return parent::Script_ExecuteScript(ScriptName, __pOptionalData); }

void char_script_Curtis::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108fcfd0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); if (!bHandled) parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Curtis::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108fd020
{ SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); if (!bHandled) parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Curtis::InitLocals() // FUNCTION: SHH 0x108febd0
{
	parent::InitLocals();
	iPrevTauntType = 0;
	tTauntCooldown = 0;
	sStun = sq_idx_Human_Stunned_Base;
	bHumanCharIsCurtis = true;
}

void char_script_Curtis::TickStateManager(float elapsed) // FUNCTION: SHH 0x108fd070
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

// STUB: SHH 0x108fec40 ??_Gchar_script_Curtis@@UAEPAXI@Z
