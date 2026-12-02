#include "SHV_PyramidHeadCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

// FUNCTION: SHH 0x10a60f20 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_PyramidHead>::Construct();



// macro expansion (lines 9-20): char_script_PyramidHead::SetupClassInfo, char_script_PyramidHead::InitClassInfo // STUB: SHH 0x10a5f0d0 // STUB: SHH 0x10a5f150











void char_script_PyramidHead::AddStates() // STUB: SHH 0x10a5f200
{
	// statement
	// statement
	// statement
	// statement
	// statement

}
void char_script_PyramidHead::InitCollision() // STUB: SHH 0x10a5f500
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
void char_script_PyramidHead::PreCache() // STUB: SHH 0x10a5f680
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	SoundPreCache("pyramidhead");
}
void char_script_PyramidHead::InitScript() // STUB: SHH 0x10a5f6b0
{
	// statement




	// statement
	// statement










	// statement




}
void char_script_PyramidHead::InitInLevel() // FUNCTION: SHH 0x10a5f720
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::StartFX() // FUNCTION: SHH 0x10a5f740
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::StopFX() // FUNCTION: SHH 0x10a5f760
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

void char_script_PyramidHead::TickScript(float elapsed) // FUNCTION: SHH 0x10a5f780
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); }

bool char_script_PyramidHead::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a5f7b0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }
void char_script_PyramidHead::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x10a5f800
{

	// statement

	// statement

	// statement

}
bool char_script_PyramidHead::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a5f880
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
bool char_script_PyramidHead::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a5f8b0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_PyramidHead::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f8e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }
void char_script_PyramidHead::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a5f930
{ SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_PyramidHead::TickStateManager(float elapsed) // STUB: SHH 0x10a5f980
{


	// statement

	// statement

	// statement
	// statement

	// statement
}




void char_script_PyramidHead::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a5fa00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::UpdateVariables(elapsed);

}







void char_script_PyramidHead::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a5fa30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_PyramidHead); parent::ExecuteFirstScriptTick(elapsed);


}





void char_script_PyramidHead::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10a5fa60
{



	// statement





	// statement















}


// Compiler-generated in this object:
// STUB: SHH 0x10a60da0 ??_G?$TScriptState_interaction@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// STUB: SHH 0x10a60de0 ??_E?$TScriptState_pyramidhead_idle@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// STUB: SHH 0x10a60e20 ??_G?$TScriptState_pyramidhead_navigation@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// STUB: SHH 0x10a60e60 ??_E?$TScriptState_pyramidhead_stalk@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// STUB: SHH 0x10a60ea0 ??_E?$TScriptState_nightmare_death@Uchar_script_PyramidHead@@@@UAEPAXI@Z
// STUB: SHH 0x10a60ee0 ??_G?$TScriptStateImpl@Uchar_script_PyramidHead@@@scripting@@UAEPAXI@Z
// STUB: SHH 0x10a61260 ??_Gchar_script_PyramidHead@@UAEPAXI@Z
