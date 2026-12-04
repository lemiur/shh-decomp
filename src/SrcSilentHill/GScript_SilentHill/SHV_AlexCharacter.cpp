#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "SHV_SepulcherCharacter.h"
#include "StdRTTI.h"
#include "SHV_AlexCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_HumanState_Wade.h"
#include "SHV_AlexState_Lookat.h"
#include "SHV_AlexState_Investigation.h"
#include "SHV_HumanState_Stalk.h"
#include "SHV_HumanState_Precision.h"

struct TScrWatch;
struct TRTTI;























SCRIPT_CHARACTER_CLASS_INFO(char_script_Alex) // FUNCTION: SHH 0x108c2e70 // FUNCTION: SHH 0x108c2ef0
	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";
	m_classInfo->m_attackTable.Add("a_Alex");
	m_classInfo->m_charType2 = "Alex";
	m_classInfo->m_categories.Add("HumanMale");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "face_head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");
	RegisterBoneGroup(22, "inv_arm");
	FacialAnimation_Setup("Alex_MeshAnim_EyeBalls", "Alex_MeshAnim_EyeBrows", "Alex_MeshAnim_Eyes", "Alex_MeshAnim_Mouth", "Alex_MeshAnim_Head");
	FacialAnimation_SetupHeadTracking("bind_spine4", "bind_head", "bind_leftShoulder", "bind_rightShoulder");
}





















void char_script_Alex::AddStates() // STUB: SHH 0x108c30e0
{

	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

}



void char_script_Alex::PreCache() // STUB: SHH 0x108c33e0
{

	// statement
	// statement
	// statement
	// statement

}
void char_script_Alex::PreCacheLevelSpecific() // STUB: SHH 0x108c3430
{


	// statement

	// statement


}



void char_script_Alex::InitScript() // STUB: SHH 0x108c3470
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

}
void char_script_Alex::InitLevelSpecific() // STUB: SHH 0x108c4070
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



void char_script_Alex::InitInLevel() // STUB: SHH 0x108c4270
{



	// statement

	// statement
	// statement




}



void char_script_Alex::StartFX() // FUNCTION: SHH 0x108c42b0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex); }




void char_script_Alex::StopFX() // FUNCTION: SHH 0x108c42d0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Alex); }




void char_script_Alex::TickScript(float elapsed) // STUB: SHH 0x108c42f0
{


	// statement

	// statement

	// statement
	// statement
	// statement


}




bool char_script_Alex::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x108c4380
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }












void char_script_Alex::ExecuteCommonMoves(float elapsed) // STUB: SHH 0x108c43d0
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




bool char_script_Alex::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x108c4550
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }




}
void char_script_Alex::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // STUB: SHH 0x108c4580
{



	// statement

}




void char_script_Alex::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108c45e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); if (!bHandled)
	parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Alex::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x108c4630
{ SCRIPT_CHARACTER_CONTEXT(char_script_Alex); if (!bHandled)
	parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }





bool char_script_Alex::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x108c4680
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

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement




	// statement

	// statement

	// statement





	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement




	// statement


	// statement
	// statement

	// statement




	// statement

	// statement
	// statement

	// statement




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








bool char_script_Alex::ScriptReactToNavigationResults() // FUNCTION: SHH 0x108c6820
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	return false;


}





bool char_script_Alex::SetNavigationTestsFromScriptRequests() // STUB: SHH 0x108c6840
{


	// statement



	// statement










	// statement
	// statement











	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}




void char_script_Alex::TickStateManager(float elapsed) // STUB: SHH 0x108c68e0
{


	// statement
















	// statement

	// statement
	// statement

	// statement
}




void char_script_Alex::UpdateVariables(float elapsed) // STUB: SHH 0x108c6960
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

}




void char_script_Alex::ExecuteFirstScriptTick(float elapsed) // STUB: SHH 0x108c6fd0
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





void char_script_Alex::OnMapUnload() // STUB: SHH 0x108c7270
{
	// statement



	// statement

	// statement


	// statement





	// statement


	// statement
	// statement
}






void char_script_Alex::SetupHealth() // STUB: SHH 0x108c7310
{


	// statement

	// statement


	// statement

	// statement
	// statement

}





void char_script_Alex::RecoverFromDeath() // STUB: SHH 0x108c7390
{





	// statement
	// statement


	// statement


	// statement


	// statement



	// statement
	// statement
}




void char_script_Alex::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x108c7470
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





void char_script_Alex::Unlockable_OverrideStatus(bool& bUnlockableFlag, int& iDebugFlag) // FUNCTION: SHH 0x108c7770
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Alex);
	if (iDebugFlag != -1)
		bUnlockableFlag = (iDebugFlag == 1);

}





void char_script_Alex::Mesh_UpdateHiddenStatus() // STUB: SHH 0x108c77a0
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

void char_script_Alex::AnimCam_StopFinisherCam() // STUB: SHH 0x108c7910
{


	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
}




void char_script_Alex::Camera_UpdateMode() // STUB: SHH 0x108c7980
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


	// statement

	// statement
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




void char_script_Alex::Camera_UpdateRotationLock() // STUB: SHH 0x108c8ce0
{


	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
}







void char_script_Alex::Item_UpdateTarget() // STUB: SHH 0x108c8d50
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

}





void char_script_Alex::Melee_OfferAttacks() // STUB: SHH 0x108c94c0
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





void char_script_Alex::Melee_OfferFinishers() // STUB: SHH 0x108c9810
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

	// statement
	// statement








	// statement




	// statement

	// statement



	// statement
	// statement
	// statement




}




void char_script_Alex::Melee_OfferDefenses() // STUB: SHH 0x108ca090
{





	// statement






	// statement






	// statement






	// statement




	// statement
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x108cbfe0 ??_ETScriptState@scripting@@UAEPAXI@Z
// STUB: SHH 0x108cc0a0 ??1TNavCamMessage@@QAE@XZ
// FUNCTION: SHH 0x108cc300 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Alex>::GetTypeInfo() const;
// FUNCTION: SHH 0x108cc330 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Alex>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x108cc3b0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Alex>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x108cc3e0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Alex>::GetTypeName();

// FUNCTION: SHH 0x108cc120 ?Init@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Alex>::Init();
// FUNCTION: SHH 0x108cc140 ?Enter@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Alex>::Enter();
// FUNCTION: SHH 0x108cc190 ?Exit@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Alex>::Exit();
// FUNCTION: SHH 0x108cc1c0 ?SetAnim@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_wade_nav<char_script_Alex>::SetAnim();
// FUNCTION: SHH 0x108cc200 ?ScoreControl@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAE_NXZ
template bool TScriptState_wade_nav<char_script_Alex>::ScoreControl();
// frame wall: retail keeps c at [ebp-4] and sTargetSequence at [ebp-8]; ours swaps the two slots
// FUNCTION: SHH 0x108cc240 ?ExecuteNavigation@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Alex>::ExecuteNavigation(float);
// FUNCTION: SHH 0x108cc2c0 ?ExecuteMoves@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Alex>::ExecuteMoves(float);
// FUNCTION: SHH 0x108cc2e0 ?DuringCommitted@?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_wade_nav<char_script_Alex>::DuringCommitted(float);
// FUNCTION: SHH 0x108cf1c0 ??_G?$TScriptState_wade_nav@Uchar_script_Alex@@@@UAEPAXI@Z
template TScriptState_wade_nav<char_script_Alex>::TScriptState_wade_nav(char_script_Alex*);
// FUNCTION: SHH 0x108cc400 ?Init@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_lookat<char_script_Alex>::Init();
// FUNCTION: SHH 0x108cc420 ?Enter@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_lookat<char_script_Alex>::Enter();
// FUNCTION: SHH 0x108cc490 ?Exit@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_lookat<char_script_Alex>::Exit();
// FUNCTION: SHH 0x108cc4f0 ?SetAnim@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_lookat<char_script_Alex>::SetAnim();
// FUNCTION: SHH 0x108cc680 ?ExecuteNavigation@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_lookat<char_script_Alex>::ExecuteNavigation(float);
// FUNCTION: SHH 0x108cc6a0 ?ExecuteMoves@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_lookat<char_script_Alex>::ExecuteMoves(float);
// FUNCTION: SHH 0x108cc6c0 ?DuringCommitted@?$TScriptState_lookat@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_lookat<char_script_Alex>::DuringCommitted(float);
// FUNCTION: SHH 0x108cf200 ??_G?$TScriptState_lookat@Uchar_script_Alex@@@@UAEPAXI@Z
template TScriptState_lookat<char_script_Alex>::TScriptState_lookat(char_script_Alex*);
// FUNCTION: SHH 0x108cc6e0 ?Init@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_stalk<char_script_Alex>::Init();
// FUNCTION: SHH 0x108cd410 ?DuringCommitted@?$TScriptState_stalk@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Alex>::DuringCommitted(float);
// FUNCTION: SHH 0x108cf240 ??_G?$TScriptState_stalk@Uchar_script_Alex@@@@UAEPAXI@Z
template TScriptState_stalk<char_script_Alex>::TScriptState_stalk(char_script_Alex*);
// FUNCTION: SHH 0x108cd450 ?Init@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_precision<char_script_Alex>::Init();
// FUNCTION: SHH 0x108cded0 ?ExecuteMoves@?$TScriptState_precision@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_precision<char_script_Alex>::ExecuteMoves(float);
// FUNCTION: SHH 0x108cf280 ??_G?$TScriptState_precision@Uchar_script_Alex@@@@UAEPAXI@Z
template TScriptState_precision<char_script_Alex>::TScriptState_precision(char_script_Alex*);
// FUNCTION: SHH 0x108cdfa0 ?Init@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXXZ
template void TScriptState_investigation<char_script_Alex>::Init();
// FUNCTION: SHH 0x108ce250 ?ScoreControl@?$TScriptState_investigation@Uchar_script_Alex@@@@UAE_NXZ
template bool TScriptState_investigation<char_script_Alex>::ScoreControl();
// FUNCTION: SHH 0x108ce270 ?ExecuteNavigation@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_investigation<char_script_Alex>::ExecuteNavigation(float);
// FUNCTION: SHH 0x108ce290 ?ExecuteMoves@?$TScriptState_investigation@Uchar_script_Alex@@@@UAEXM@Z
template void TScriptState_investigation<char_script_Alex>::ExecuteMoves(float);
// FUNCTION: SHH 0x108cf2c0 ??_G?$TScriptState_investigation@Uchar_script_Alex@@@@UAEPAXI@Z
template TScriptState_investigation<char_script_Alex>::TScriptState_investigation(char_script_Alex*);
// FUNCTION: SHH 0x108cf300 ??_E?$TScriptStateImpl@Uchar_script_Alex@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Alex>::TScriptStateImpl(char_script_Alex*, const char*, unsigned int, int);
// FUNCTION: SHH 0x108d2540 ??_Echar_script_BaseCharacter@@UAEPAXI@Z
// FUNCTION: SHH 0x108d25c0 ??1char_script_BaseCharacter@@UAE@XZ
// FUNCTION: SHH 0x108d3ec0 ??_Echar_script_Human@@UAEPAXI@Z
// FUNCTION: SHH 0x108d3f60 ??1char_script_Human@@UAE@XZ
// FUNCTION: SHH 0x108d4920 ??_Echar_script_Alex@@UAEPAXI@Z
// FUNCTION: SHH 0x108d4960 ??1char_script_Alex@@UAE@XZ

// STUB: SHH 0x108cfa70 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Alex@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Alex>::Construct();
// FUNCTION: SHH 0x108cf340 ?Add@?$TArray@UTScrWatch@@@@QAEHABUTScrWatch@@@Z
// FUNCTION: SHH 0x108cf4c0 ??$rtti_cast@Uchar_script_Sepulcher@@@@YAPAUchar_script_Sepulcher@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x108cf530 ?Expand@?$TArray@UTScrWatch@@@@AAEXH@Z
// FUNCTION: SHH 0x108cf5d0 ?MoveToNewBuffer@?$TArray@UTScrWatch@@@@AAEXXZ
// FUNCTION: SHH 0x108cf6c0 ?SetAllocLength@?$TArray@UTScrWatch@@@@QAEXH@Z
// FUNCTION: SHH 0x108cf910 ?Allocate@?$TArray@UTScrWatch@@@@CAPAUTScrWatch@@H@Z
// FUNCTION: SHH 0x108cf960 ?Erase@?$TArray@UTScrWatch@@@@QAEXPAUTScrWatch@@0@Z

template int TArray<TScrWatch>::Add(TScrWatch const&);
template char_script_Sepulcher* rtti_cast<char_script_Sepulcher>(TRTTI*);
template void TArray<TScrWatch>::Expand(int);
template void TArray<TScrWatch>::MoveToNewBuffer();
template void TArray<TScrWatch>::SetAllocLength(int);
template TScrWatch* TArray<TScrWatch>::Allocate(int);
template void TArray<TScrWatch>::Erase(TScrWatch*, TScrWatch*);
