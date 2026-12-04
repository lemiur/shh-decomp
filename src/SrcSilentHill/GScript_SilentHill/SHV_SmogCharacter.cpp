#include "StdDynArray.hpp"
#include "SHV_BaseCharacter.h"
#include "StdRTTI.h"
#include "SHV_SmogCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_NightmareState_Death.h"
#include "SHV_SmogState_Idle.h"
#include "SHV_SmogState_Nav.h"

// FUNCTION: SHH 0x109db930 ?Init@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db950 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db980 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db9b0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db9e0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAE_NXZ
template bool TScriptState_nightmare_death<char_script_Smog>::ScoreControl();
// FUNCTION: SHH 0x109dba60 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109dba80 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109dbab0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Smog>::DuringCommitted(float);


namespace scripting { struct TScriptCharacter; }

SCRIPT_CHARACTER_CLASS_INFO(char_script_Smog) // FUNCTION: SHH 0x109d8830 // FUNCTION: SHH 0x109d88b0
	m_classInfo->m_attackTable.Add("a_Smog");
	m_classInfo->m_reactionTable.Add("r_Smog");
	m_classInfo->m_bodyTable = "b_smog";
	m_classInfo->m_soundTable = "s_Smog";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Smog";
	m_classInfo->m_categories.Add("Smog");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(23, "lumpsNBumps");
}












void char_script_Smog::AddStates() // STUB: SHH 0x109d89e0
{

	// statement
	// statement
	// statement

}




void char_script_Smog::InitCollision() // STUB: SHH 0x109d8bb0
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




void char_script_Smog::PreCache() // STUB: SHH 0x109d8d60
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



void char_script_Smog::InitScript() // STUB: SHH 0x109d8f40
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



void char_script_Smog::InitInLevel() // FUNCTION: SHH 0x109d94f0
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }





void char_script_Smog::StartFX() // FUNCTION: SHH 0x109d9510
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }




void char_script_Smog::StopFX() // STUB: SHH 0x109d9530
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




void char_script_Smog::TickScript(float elapsed) // FUNCTION: SHH 0x109d95f0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Smog); }





bool char_script_Smog::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x109d9620
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	if (moveCondition & 0x1000000) pass &= c.tImmuneToShotgunTime > 0;
	return pass;
}



void char_script_Smog::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x109d9690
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




bool char_script_Smog::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x109d9910
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Smog::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x109d9940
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




void char_script_Smog::Action_UpdateFaceTarget(TAIBrain& Brain) // STUB: SHH 0x109d9b90
{


	// statement
	// statement

	// statement


	// statement
	// statement
	// statement
}




bool char_script_Smog::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x109d9d00
{




	// statement


	// statement
	// statement

	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}




void char_script_Smog::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109d9df0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Smog); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }





















void char_script_Smog::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x109d9e40
{ SCRIPT_CHARACTER_CONTEXT(char_script_Smog); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }




void char_script_Smog::TickStateManager(float elapsed) // FUNCTION: SHH 0x109d9e90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog);

	c.UpdateVariables(elapsed);

	parent::TickStateManager(elapsed);

	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);

	c.ExecuteConditionalScripts(elapsed);
}




void char_script_Smog::UpdateVariables(float elapsed) // STUB: SHH 0x109d9f10
{


	// statement






	// statement
	// statement



	// statement
	// statement
	// statement
	// statement
}




void char_script_Smog::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x109d9ff0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); parent::ExecuteFirstScriptTick(elapsed);


}






void char_script_Smog::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x109da020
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





void char_script_Smog::Bounds_Update() // FUNCTION: SHH 0x109da1d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Smog); // NOTE: original declares c and never uses it





































}




void char_script_Smog::Anim_UpdateBlisters() // STUB: SHH 0x109da1f0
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







void char_script_Smog::Effects_UpdateSmokeCloud() // STUB: SHH 0x109da300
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





bool char_script_Smog::Damage_AreaEffect(float rAmount, float rRadius) // STUB: SHH 0x109da750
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
	return false; // STUB placeholder: the body is not reconstructed yet
}


// FUNCTION: SHH 0x109db300 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Smog>::GetTypeInfo() const;
// FUNCTION: SHH 0x109db330 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Smog>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x109db3b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Smog>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x109db3e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Smog>::GetTypeName();

// Compiler-generated in this object:
// FUNCTION: SHH 0x109db0e0 ?Init@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db100 ?Enter@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db140 ?Exit@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db160 ?SetAnim@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_idle<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db1c0 ?ScoreControl@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAE_NXZ
template bool TScriptState_smog_idle<char_script_Smog>::ScoreControl();
// FUNCTION: SHH 0x109db2c0 ?ExecuteMoves@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_idle<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109db2e0 ?DuringCommitted@?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_idle<char_script_Smog>::DuringCommitted(float);
// FUNCTION: SHH 0x109dbae0 ??_G?$TScriptState_smog_idle@Uchar_script_Smog@@@@UAEPAXI@Z
template TScriptState_smog_idle<char_script_Smog>::TScriptState_smog_idle(char_script_Smog*);
// FUNCTION: SHH 0x109db400 ?Init@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Init();
// FUNCTION: SHH 0x109db420 ?Enter@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Enter();
// FUNCTION: SHH 0x109db460 ?Exit@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::Exit();
// FUNCTION: SHH 0x109db4a0 ?SetAnim@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXXZ
template void TScriptState_smog_nav<char_script_Smog>::SetAnim();
// FUNCTION: SHH 0x109db8b0 ?ExecuteNavigation@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::ExecuteNavigation(float);
// FUNCTION: SHH 0x109db8f0 ?ExecuteMoves@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::ExecuteMoves(float);
// FUNCTION: SHH 0x109db910 ?DuringCommitted@?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEXM@Z
template void TScriptState_smog_nav<char_script_Smog>::DuringCommitted(float);
// FUNCTION: SHH 0x109dbb20 ??_G?$TScriptState_smog_nav@Uchar_script_Smog@@@@UAEPAXI@Z
template TScriptState_smog_nav<char_script_Smog>::TScriptState_smog_nav(char_script_Smog*);
// FUNCTION: SHH 0x109dbb60 ??_G?$TScriptState_nightmare_death@Uchar_script_Smog@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109dbba0 ??_G?$TScriptStateImpl@Uchar_script_Smog@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Smog>::TScriptStateImpl(char_script_Smog*, const char*, unsigned int, int);
// FUNCTION: SHH 0x109dc070 ??_E?$TArray@PAUTScriptCharacter@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x109dc840 ??_Gchar_script_Smog@@UAEPAXI@Z

struct TRTTI;

// FUNCTION: SHH 0x109dbbe0 ??0?$TArray@PAUTScriptCharacter@scripting@@@@QAE@XZ
// FUNCTION: SHH 0x109dbc60 ??1?$TArray@PAUTScriptCharacter@scripting@@@@UAE@XZ
// FUNCTION: SHH 0x109dbd50 ?OnHeapSwitch@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbd90 ?OnHeapReset@?$TArray@PAUTScriptCharacter@scripting@@@@UAEXXZ
// FUNCTION: SHH 0x109dbe50 ?SetAllocLength@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x109dc000 ??$rtti_cast@Uchar_script_BaseCharacter@@@@YAPAUchar_script_BaseCharacter@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x109dc0b0 ?At@?$TArray@PAUTScriptCharacter@scripting@@@@QAEAAPAUTScriptCharacter@scripting@@H@Z
// FUNCTION: SHH 0x109dc1a0 ?Erase@?$TArray@PAUTScriptCharacter@scripting@@@@QAEXPAPAUTScriptCharacter@scripting@@0@Z
// FUNCTION: SHH 0x109dc280 ?Allocate@?$TArray@PAUTScriptCharacter@scripting@@@@CAPAPAUTScriptCharacter@scripting@@H@Z

template TArray<scripting::TScriptCharacter*>::TArray();
template TArray<scripting::TScriptCharacter*>::~TArray();
template void TArray<scripting::TScriptCharacter*>::OnHeapSwitch();
template void TArray<scripting::TScriptCharacter*>::OnHeapReset();
template void TArray<scripting::TScriptCharacter*>::SetAllocLength(int);
template char_script_BaseCharacter* rtti_cast<char_script_BaseCharacter>(TRTTI*);
template scripting::TScriptCharacter*& TArray<scripting::TScriptCharacter*>::At(int);
template void TArray<scripting::TScriptCharacter*>::Erase(scripting::TScriptCharacter**, scripting::TScriptCharacter**);
template scripting::TScriptCharacter** TArray<scripting::TScriptCharacter*>::Allocate(int);

// FUNCTION: SHH 0x109dc2d0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Smog@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Smog>::Construct();
template TScriptState_nightmare_death<char_script_Smog>::TScriptState_nightmare_death(char_script_Smog*);
