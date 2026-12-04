#include "SHV_SwarmCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "SHV_BaseCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_BaseState_Interaction.h"
// flags: /DGCORE_IMPORT
// FUNCTION: SHH 0x10ada300 ?Init@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ
template void TScriptState_interaction<char_script_BaseCharacter>::Init();
// FUNCTION: SHH 0x10ada320 ?Enter@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ
template void TScriptState_interaction<char_script_BaseCharacter>::Enter();
// FUNCTION: SHH 0x10ada390 ?Exit@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ
template void TScriptState_interaction<char_script_BaseCharacter>::Exit();
// FUNCTION: SHH 0x10ada3f0 ?SetAnim@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXXZ
template void TScriptState_interaction<char_script_BaseCharacter>::SetAnim();
// FUNCTION: SHH 0x10ada410 ?ScoreControl@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAE_NXZ
template bool TScriptState_interaction<char_script_BaseCharacter>::ScoreControl();
// FUNCTION: SHH 0x10ada430 ?ExecuteNavigation@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z
template void TScriptState_interaction<char_script_BaseCharacter>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10ada4b0 ?ExecuteMoves@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z
template void TScriptState_interaction<char_script_BaseCharacter>::ExecuteMoves(float);
// FUNCTION: SHH 0x10ada4d0 ?DuringCommitted@?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEXM@Z
template void TScriptState_interaction<char_script_BaseCharacter>::DuringCommitted(float);
#include "../../SrcCore/GCore/GObjects/IObject.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
struct TRTTI;

// FUNCTION: SHH 0x10ada6d0 ??$rtti_cast@Uchar_script_Swarm@@@@YAPAUchar_script_Swarm@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada740 ??$rtti_cast@Uchar_script_Human@@@@YAPAUchar_script_Human@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada7b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPAUTScriptCharacter@2@XZ

template char_script_Swarm* rtti_cast<char_script_Swarm>(TRTTI*);
template char_script_Human* rtti_cast<char_script_Human>(TRTTI*);
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_BaseCharacter>::Construct();






























































void char_script_BaseCharacter::SetupClassInfo() // FUNCTION: SHH 0x10abfcc0
{ static scripting::TScriptCharacterInfo classInfo; m_classInfo = &classInfo; }
void char_script_BaseCharacter::InitClassInfo() // FUNCTION: SHH 0x10abfd40
{ m_classInfo->m_initialized = true; SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); m_classInfo->m_animPackages.Add("Obsolete"); m_classInfo->m_animPackages.Add("Grapple"); m_classInfo->m_animPackages.Add("Reaction"); m_classInfo->m_soundDir1 = "Common"; m_classInfo->m_soundDir2 = "Common"; }






void char_script_BaseCharacter::AddStates() // STUB: SHH 0x10abfdd0
{

	// statement

}
void char_script_BaseCharacter::PreCache() // STUB: SHH 0x10abfe80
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

	// statement
	// statement
	// statement
	// statement

}
void char_script_BaseCharacter::InitScript() // STUB: SHH 0x10ac07d0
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
	// statement

	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement



	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement


	// statement
	// statement








	// statement


	// statement


	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement


	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement


	// statement
	// statement
	// statement


	// statement
	// statement
	// statement
	// statement


	// statement
	// statement
	// statement


	// statement
	// statement
	// statement


	// statement
	// statement
	// statement










	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement


	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement













	// statement
	// statement

	// statement
	// statement
	// statement
	// statement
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
void char_script_BaseCharacter::InitInLevel() // STUB: SHH 0x10ac2700
{

	// statement
	// statement
	// statement
	// statement

	// statement
	// statement

}

void char_script_BaseCharacter::StartFX() // FUNCTION: SHH 0x10ac28c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}
void char_script_BaseCharacter::StopFX() // FUNCTION: SHH 0x10ac28e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}

void char_script_BaseCharacter::TickScript(float elapsed) // FUNCTION: SHH 0x10ac2900
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	TickStateManager(elapsed);
}

bool char_script_BaseCharacter::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // STUB: SHH 0x10ac2940
{

	// statement
	// statement

	// statement
	// statement

	return false; // STUB placeholder: the body is not reconstructed yet
}
void char_script_BaseCharacter::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10ac29e0
{ SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter); // NOTE: original declares c and never uses it
}

bool char_script_BaseCharacter::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10ac2a00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }

}
void char_script_BaseCharacter::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10ac2a30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	}
}
bool char_script_BaseCharacter::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // STUB: SHH 0x10ac2a90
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
	// statement

	// statement
	// statement
	// statement

	// statement
	// statement
	// statement

	// statement
	// statement





	// statement
	// statement





	// statement




	// statement







	// statement

	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement

	// statement

	// statement
	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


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






void char_script_BaseCharacter::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x10ac5740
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
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement
	// statement
	// statement



	// statement

	// statement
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
void char_script_BaseCharacter::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // STUB: SHH 0x10ac95b0
{

	// statement


	// statement
	// statement




}











bool char_script_BaseCharacter::IsSqCat(unsigned int category, int slot) // FUNCTION: SHH 0x10ac9700
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.CurSequence_IsCategory(category, slot);
}





bool char_script_BaseCharacter::IsSqCat(const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x10ac9730
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.CurSequence_IsCategories(categories, slot);
}






bool char_script_BaseCharacter::Target_IsSqCat(unsigned int category, int slot) // FUNCTION: SHH 0x10ac9760
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_CurSequence_IsCategory(category, slot, 0);
}





bool char_script_BaseCharacter::Target_IsSqCat(const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x10ac9790
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_CurSequence_IsCategories(categories, slot, 0);
}






void char_script_BaseCharacter::SetSqCat(unsigned int category, bool bAdd) // FUNCTION: SHH 0x10ac97c0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.CurSequence_SetCategory(category, bAdd, -1);
}





void char_script_BaseCharacter::SetSqCat(const TBitField<96>& categories, bool bAdd) // FUNCTION: SHH 0x10ac97f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.CurSequence_SetCategories(categories, bAdd, -1);
}






void char_script_BaseCharacter::Target_SetSqCat(unsigned int category, bool bAdd) // FUNCTION: SHH 0x10ac9820
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Target_CurSequence_SetCategory(category, bAdd, 0, -1);
}





void char_script_BaseCharacter::Target_SetSqCat(const TBitField<96>& categories, bool bAdd) // FUNCTION: SHH 0x10ac9850
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Target_CurSequence_SetCategories(categories, bAdd, 0, -1);
}






short char_script_BaseCharacter::GetBaseSeqIndex() // FUNCTION: SHH 0x10ac9880 // local names invented: the X360 PDB records no locals
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	scripting::TSequence* pSequence = c.CurSequence_Get(0);

	short sIndex = c.GetDefaultSeqIndex(pSequence);
	if (sIndex == -1)
		sIndex = c.GetSeqIndex(pSequence);
	return sIndex;




}





short char_script_BaseCharacter::GetBaseSeqIndex(scripting::TSequence* pSequence) // FUNCTION: SHH 0x10ac98d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	short iSeqIndex = c.GetDefaultSeqIndex(pSequence);
	if (iSeqIndex == -1)
		iSeqIndex = c.GetSeqIndex(pSequence);
	return iSeqIndex;






}




short char_script_BaseCharacter::CurSequence_GetIndex() // FUNCTION: SHH 0x10ac9920
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.GetSeqIndex(c.CurSequence_Get(0));
}





bool char_script_BaseCharacter::AI_ScriptBuddyTrans(float direction, float angle, const char* iSeqName, int iStartFrame, int iTransFrames, float bias, float distance, float rTweenAnimSpeed) // FUNCTION: SHH 0x10ac9950
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);


	return c.AI_BuddyTrans(direction, angle, iSeqName, iTransFrames, iStartFrame, distance, bias, rTweenAnimSpeed);

}




bool char_script_BaseCharacter::AI_BuddyTween(float direction, float angle, const char* iSeqName, int iStartFrame, int iTweenFrames, float bias, float distance) // FUNCTION: SHH 0x10ac99a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptBuddyTrans(direction, angle, iSeqName, iStartFrame, iTweenFrames, bias, distance, 0.0f);


}




bool char_script_BaseCharacter::AI_BuddyBlend(float direction, float angle, const char* iSeqName, int iStartFrame, int iBlendFrames, float bias, float distance) // FUNCTION: SHH 0x10ac99f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptBuddyTrans(direction, angle, iSeqName, iStartFrame, iBlendFrames, bias, distance, 1.0f);


}






bool char_script_BaseCharacter::AI_ScriptTrans(bool bInputCondition, short iSeqIndex, int iStartFrame, int iTransFrames, int iTarget, float rTweenAnimSpeed, bool bTestStraightPath) // STUB: SHH 0x10ac9a40
{



	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}





bool char_script_BaseCharacter::AI_Tween(bool bInputCondition, short iSeqIndex, int iStartFrame, int iTweenFrames, bool bTestStraightPath, int iTarget) // FUNCTION: SHH 0x10ac9ae0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptTrans(bInputCondition, iSeqIndex, iStartFrame, iTweenFrames, iTarget, 0.0f, bTestStraightPath);
}





bool char_script_BaseCharacter::AI_Blend(bool bInputCondition, short iSeqIndex, int iStartFrame, int iBlendFrames, bool bTestStraightPath, int iTarget) // FUNCTION: SHH 0x10ac9b20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.AI_ScriptTrans(bInputCondition, iSeqIndex, iStartFrame, iBlendFrames, iTarget, 1.0f, bTestStraightPath);
}






void char_script_BaseCharacter::Tween(short iSeqIndex, int iStartFrame, int iTweenFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9b60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Trans(iSeqIndex, iTweenFrames, iStartFrame, 0.0f, bTransToSelf);

}





void char_script_BaseCharacter::Blend(short iSeqIndex, int iStartFrame, int iBlendFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9ba0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Trans(iSeqIndex, iBlendFrames, iStartFrame, 1.0f, bTransToSelf);
	c.rBump_HarmonicDampener = 1.0f;



}





void char_script_BaseCharacter::TweenLayer(short iSeqIndex, int iSlot, int iStartFrame, int iTweenInFrames, int iTweenOutFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9bf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.PlayLayeredSequence(iSeqIndex, iSlot, iTweenInFrames, iTweenOutFrames, iStartFrame, 0.0f, bTransToSelf);

}





void char_script_BaseCharacter::BlendLayer(short iSeqIndex, int iSlot, int iStartFrame, int iTweenInFrames, int iTweenOutFrames, bool bTransToSelf) // FUNCTION: SHH 0x10ac9c30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.PlayLayeredSequence(iSeqIndex, iSlot, iTweenInFrames, iTweenOutFrames, iStartFrame, 1.0f, bTransToSelf);

}






bool char_script_BaseCharacter::TransTarget(const char* sSequenceName, int iStartFrame, int iTweenFrames, float rTweenAnimSpeed, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9c70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, rTweenAnimSpeed, bAllowTransToSelf, 0);


}




bool char_script_BaseCharacter::TweenTarget(const char* sSequenceName, int iStartFrame, int iTweenFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9cb0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 0.0f, bAllowTransToSelf, 0);


}




bool char_script_BaseCharacter::BlendTarget(const char* sSequenceName, int iStartFrame, int iBlendFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9cf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iBlendFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 1.0f, bAllowTransToSelf, 0);


}





bool char_script_BaseCharacter::TweenTargetLayer(const char* sSequenceName, int iSlot, int iStartFrame, int iTweenFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9d30
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iTweenFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 0.0f, bAllowTransToSelf, iSlot);


}




bool char_script_BaseCharacter::BlendTargetLayer(const char* sSequenceName, int iSlot, int iStartFrame, int iBlendFrames, int iOptionalTarget, bool bTargetMustTargetUs, bool bAllowTransToSelf) // FUNCTION: SHH 0x10ac9d70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.Target_Trans(sSequenceName, iBlendFrames, iStartFrame, bTargetMustTargetUs, iOptionalTarget, 1.0f, bAllowTransToSelf, iSlot);


}





void char_script_BaseCharacter::DetermineState(bool setAnim) // STUB: SHH 0x10ac9db0
{

	// statement

	// statement
	// statement






	// statement
	// statement

	// statement

	// statement

}





void char_script_BaseCharacter::SwitchState(int score, bool setAnim) // STUB: SHH 0x10ac9ef0
{
	// statement
	// statement
	// statement
	// statement
}





void char_script_BaseCharacter::SetState(int nextState, bool setAnim) // STUB: SHH 0x10ac9f30
{

	// statement
	// statement




	// statement
	// statement
	// statement
	// statement
	// statement
}





void char_script_BaseCharacter::BlendFromCommittedState(int iPreferredStartFrame, int iPreferredTweenTicks) // FUNCTION: SHH 0x10aca080
{ ReturnFromCommittedState(iPreferredStartFrame, iPreferredTweenTicks, 1.0f);

}




void char_script_BaseCharacter::ReturnFromCommittedState(int iPreferredStartFrame, int iPreferredTweenTicks, float rPreferredBlendWeight) // FUNCTION: SHH 0x10aca0b0
{
	ForceTransParameters(iPreferredTweenTicks, iPreferredStartFrame, rPreferredBlendWeight);
	DetermineState(true);

}




bool char_script_BaseCharacter::AllowStateSwitch() // STUB: SHH 0x10aca0e0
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


	return false; // STUB placeholder: the body is not reconstructed yet
}





void char_script_BaseCharacter::TickStateManager(float elapsed) // STUB: SHH 0x10aca190
{
	// statement

	// statement
	// statement
	// statement
	// statement

	// statement


	// statement
}





void char_script_BaseCharacter::UpdateVariables(float elapsed) // STUB: SHH 0x10aca2b0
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




}




void char_script_BaseCharacter::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10aca8e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bFirstScriptTick = false;



}




void char_script_BaseCharacter::ExecuteConditionalScripts(float elapsed) // STUB: SHH 0x10aca900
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





bool char_script_BaseCharacter::IMS_CheckDisengage() // FUNCTION: SHH 0x10acab90
{ if (IMS_IsUsingIMS(0))
		return true;
	return false;


























}




void char_script_BaseCharacter::IMS_NotifyTrans(short sIndex) // STUB: SHH 0x10acabc0
{


	// statement


	// statement
	// statement
	// statement
}




void char_script_BaseCharacter::IMS_PlayerUse(int idIMS, const char* sAttachment) // FUNCTION: SHH 0x10acac40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	scripting::TScriptCharacter* pPlayer = c.GetScriptCharacter(TGO::GetPlayer()->GetID());
	if (pPlayer)
		pPlayer->IMS_Use(idIMS, sAttachment);
}






































float char_script_BaseCharacter::SetTurnSpeed(float rTurnSpeed) // STUB: SHH 0x10acac90
{


	// statement
	// statement
	return 0; // STUB placeholder: the body is not reconstructed yet
}




float char_script_BaseCharacter::GetTurnSpeed() // FUNCTION: SHH 0x10acacf0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.turnSpeed;
}




float char_script_BaseCharacter::SetTurnScale(float rTurnScale) // FUNCTION: SHH 0x10acad10
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (rTurnScale < 0.0)
	{
		rTurnScale = 0.0f;
	}
	c.turnScale = rTurnScale;
	return rTurnScale;
}




float char_script_BaseCharacter::GetTurnScale() // FUNCTION: SHH 0x10acad60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.turnScale;
}





bool char_script_BaseCharacter::Nav_ObstructionDetectionAllowed() // STUB: SHH 0x10acad80
{


	// statement


	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}





























void char_script_BaseCharacter::Nav_DetectObstructions() // STUB: SHH 0x10acaec0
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
}


























void char_script_BaseCharacter::React_DetectObstructions() // STUB: SHH 0x10acbc90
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




void char_script_BaseCharacter::React_OverrideBumpParameters(float rWallDistOverride, float iDirectionOverride) // FUNCTION: SHH 0x10acc9e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.rBump_WallDistOverride = rWallDistOverride;
	c.rBump_TestDirection_Override = iDirectionOverride;

}




void char_script_BaseCharacter::React_ClearBumpParameters() // FUNCTION: SHH 0x10acca20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.iBump_PowerLevel = 0;
	c.rBump_WallDistOverride = -1.0f;
	c.rBump_TestDirection = 1.0e38f;
	c.rBump_TestDirection_Override = 1.0e38f;
	c.rBump_TestHeight = 0.0f;




}





void char_script_BaseCharacter::FootLeveling_Enable(bool bEnable) // FUNCTION: SHH 0x10acca90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.EnableFootLeveling(bEnable);
}






// Not reconstructed yet: AnimCam_StandardPlay (TINTERPTYPE and the AnimCam members are not declared)













// Not reconstructed yet: AnimCam_RandomPlay (TINTERPTYPE and the AnimCam members are not declared)
















// Not reconstructed yet: AnimCam_PreferLastPath (TINTERPTYPE and the AnimCam members are not declared)



















void char_script_BaseCharacter::Nav_UpdateFootsteps() // STUB: SHH 0x10accf90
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








void char_script_BaseCharacter::Nav_UpdateStickControl() // STUB: SHH 0x10acd0b0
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
}





void char_script_BaseCharacter::Nav_ClearDecel() // FUNCTION: SHH 0x10acd880
{ SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.rLastNavZ = 0.0f; c.rLastNavX = 0.0f;
	c.rCurNavZ = 0.0f; c.rCurNavX = 0.0f;

}




void char_script_BaseCharacter::Nav_Reset() // FUNCTION: SHH 0x10acd8e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.Nav_ClearDecel();
	if (c.IsSqCat(_sqcat_fullycommitted, -1))
	{
		if (!c.IsSqCat(_sqcat_dodge, -1))
			c.Anim_SetSpeed(1.0f, 0);
		c.ResetIntendedFacingDir();
	}



}





float char_script_BaseCharacter::Nav_UpdateDecel(float& rLastNav) // STUB: SHH 0x10acd940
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
	return 0; // STUB placeholder: the body is not reconstructed yet
}




float char_script_BaseCharacter::Nav_UpdateAccel(float rCurNav, float rLastNav) // STUB: SHH 0x10acdab0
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
	return 0; // STUB placeholder: the body is not reconstructed yet
}








void char_script_BaseCharacter::Nav_UpdateRotation() // STUB: SHH 0x10acdc70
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

}




void char_script_BaseCharacter::Nav_UpdateBlendRatio() // STUB: SHH 0x10acf860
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
}




void char_script_BaseCharacter::Nav_UpdateOmniBlend() // STUB: SHH 0x10acfd60
{


	// statement
	// statement

	// statement
}





bool char_script_BaseCharacter::Nav_PushCharacters(float rNudgeDist, float rRadius) // STUB: SHH 0x10acfdf0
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
	return false; // STUB placeholder: the body is not reconstructed yet
}





void char_script_BaseCharacter::Melee_ChargeUpAttack(const char* sLabelName, int iStartTick, int iEndTick, int iChargedTick, float rMinAnimSpeed, float rMaxAnimSpeed, float rAnimAccel) // STUB: SHH 0x10ad0010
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

}




void char_script_BaseCharacter::Melee_HoldBlockPose(int iStartTick, int iEndTick, float rMinAnimSpeed, float rMaxAnimSpeed, float rAnimAccel) // STUB: SHH 0x10ad0460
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





void char_script_BaseCharacter::Melee_OfferPerfectDefense(const char* sDefenseTag, int iAttackArmedFrame, int iForceWindowEndFrame, int iBackFramesFromArmedFrame) // STUB: SHH 0x10ad0840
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





void char_script_BaseCharacter::Melee_WallHitDebug_Set(const TVector& vFrom, const TVector& vTo) // STUB: SHH 0x10ad0b40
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






void char_script_BaseCharacter::Melee_WallHitDebug_Update() // STUB: SHH 0x10ad0d60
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




bool char_script_BaseCharacter::Idle_SelectTurnSequence(short& sequence) // STUB: SHH 0x10ad1500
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
	return false; // STUB placeholder: the body is not reconstructed yet
}




bool char_script_BaseCharacter::Idle_SelectIdleSequence(short& sequence) // STUB: SHH 0x10ad2240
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




void char_script_BaseCharacter::Idle_UpdateState() // STUB: SHH 0x10ad24b0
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




void char_script_BaseCharacter::Idle_UpdateAIInput(TAIBrain& Brain, float rCloseSpeed) // STUB: SHH 0x10ad27d0
{


	// statement
	// statement
	// statement
}





void char_script_BaseCharacter::Stalk_UpdateState() // STUB: SHH 0x10ad2880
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
}




bool char_script_BaseCharacter::Stalk_UpdateAndValidateTarget() // STUB: SHH 0x10ad2bb0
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
	return false; // STUB placeholder: the body is not reconstructed yet
}





bool char_script_BaseCharacter::Stalk_UpdateAIInput(TAIBrain& Brain) // STUB: SHH 0x10ad2f90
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






bool char_script_BaseCharacter::InShallowLiquid() // FUNCTION: SHH 0x10ad31a0
{

	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.bInWater_WalkBound || c.bInBlood_WalkBound;
}





int char_script_BaseCharacter::GetSwarmCombatStatus(int SwarmID) // STUB: SHH 0x10ad31f0
{


	// statement
	// statement

	// statement
	// statement
	// statement


	// statement
	return 0; // STUB placeholder: the body is not reconstructed yet
}




bool char_script_BaseCharacter::IsCharacterType(int bCharType, int iTarget) // STUB: SHH 0x10ad3250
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





	return false; // STUB placeholder: the body is not reconstructed yet
}





float char_script_BaseCharacter::Health_RestorePercent_UpToMax(float rRestorePercent) // STUB: SHH 0x10ad38b0 // frame: retail keeps the context copy at [ebp-0x10] and the max at [ebp-0xc]; this unit swaps the two slots
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	float unk3 = c.Health_GetMax();
	float unk2 = c.Health_GetPoints();
	rRestorePercent *= 0.01;

	float unk1 = unk3 * rRestorePercent;
	if (unk2 + unk1 > unk3)
		unk1 = unk3 - unk2;
	c.Health_RestorePoints(unk1);
	return unk1;


}





bool char_script_BaseCharacter::Damage_AreaEffect(float rAmount, float rRadius) // STUB: SHH 0x10ad3950
{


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












void char_script_BaseCharacter::Death_Enter() // STUB: SHH 0x10ad3a40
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
}




void char_script_BaseCharacter::Death_Exit() // FUNCTION: SHH 0x10ad3b50
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bIsDeathStateAllowed = true;
	c.bDeathCollisionDisabled = false;
	c.Coll_EnableAllDefensive(true);
	c.Phys_RestoreCollisions();
	c.Phys_ScaleMyGravity(1.0f);



}




void char_script_BaseCharacter::Death_SetAnim() // STUB: SHH 0x10ad3ba0
{


	// statement




	// statement

	// statement
	// statement
	// statement





	// statement

}




void char_script_BaseCharacter::Death_UpdateState() // STUB: SHH 0x10ad3c60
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




void char_script_BaseCharacter::Death_KillCharacter(bool bPlayDeathAnim) // FUNCTION: SHH 0x10ad3e20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	c.bDoNotSetDeathAnimation = !bPlayDeathAnim;
	c.SwitchState(13, bPlayDeathAnim);
}






void char_script_BaseCharacter::UpdateReactionTimer() // STUB: SHH 0x10ad3e60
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




bool char_script_BaseCharacter::InReactionForAmountOfTime(float rTime) // STUB: SHH 0x10ad3fa0 // frame: retail loads the timer through the this copy at [ebp-8]; this unit spills this at [ebp-4]
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.tReactionBuffer.time >= rTime;





}



float char_script_BaseCharacter::UrgencyToMagnitude(EAIMoveUrgency eUrgency) // FUNCTION: SHH 0x10ad3fe0
{
	switch (eUrgency)
	{
	case MOVEURGENCY_Stopped: return 0.0f;
	case MOVEURGENCY_None: return 0.4f;
	case MOVEURGENCY_FastWalk: return 0.7f;
	case MOVEURGENCY_Jog: return 0.85f;
	case MOVEURGENCY_Run: return 1.0f;
	default: return 0.5f;
	}
}




bool char_script_BaseCharacter::Control_DetermineStickInput(bool bStick, float rTestAngle, float rAngleWidth) // STUB: SHH 0x10ad4040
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




void char_script_BaseCharacter::DisplayButtonPressPrompt(bool bTrigger, int iButtonID) // STUB: SHH 0x10ad4290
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









bool char_script_BaseCharacter::IsCharacterHuman(int* pOptionalID) // STUB: SHH 0x10ad43d0
{

	// statement
	// statement

	// statement

	// statement
	// statement


	// statement
	return false; // STUB placeholder: the body is not reconstructed yet
}




bool char_script_BaseCharacter::IsCharacterPipeOrder() // FUNCTION: SHH 0x10ad4420
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;

	return c.Order_WeaponIsPipe() || c.Item_IsWeaponInHand(4, -1);
}




bool char_script_BaseCharacter::IsCharacterRifleOrder() // FUNCTION: SHH 0x10ad4480
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;

	return c.Order_WeaponIsRifle() || c.Item_IsWeaponInHand(10, -1);
}




bool char_script_BaseCharacter::IsCharacterBareHandsOrder() // FUNCTION: SHH 0x10ad44e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;
	return c.Order_WeaponIsNone();



}




bool char_script_BaseCharacter::IsCharacterSawCurtis() // STUB: SHH 0x10ad4510 // frame: retail keeps the this copy at [ebp-8]; this unit swaps the two slots
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	return c.GetCharacterClass(0) == 5 && c.Item_IsWeaponInHand(6, -1);





}




bool char_script_BaseCharacter::IsCharacterSawOrder() // FUNCTION: SHH 0x10ad4550
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 11)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("SawOrder"))
		return false;
	return true;

}



bool char_script_BaseCharacter::IsCharacterPistolWheeler() // FUNCTION: SHH 0x10ad4680
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 3)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("PistolWheeler"))
		return false;
	return true;

}



bool char_script_BaseCharacter::IsCharacterShotgunWheeler() // FUNCTION: SHH 0x10ad47b0
{


	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);
	if (c.GetCharacterClass(0) != 3)
		return false;
	TIDString sVariantName = c.GetCharacterVariationName(-1);

	if (sVariantName != TIDStringLiteral("ShotgunWheeler"))
		return false;
	return true;

}


bool char_script_BaseCharacter::GroundEffect(TString, bool, int) // STUB: SHH 0x10ad48e0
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
	return false; // STUB placeholder: the body is not reconstructed yet
}


const char* char_script_BaseCharacter::RandomBloodDecalStringID() // FUNCTION: SHH 0x10ad4d90 // local name invented: the X360 PDB records no locals
{
	SCRIPT_CHARACTER_CONTEXT(char_script_BaseCharacter);

	int iRandom = c.giRandom(0, 6);

	switch (iRandom)
	{
	case 0: return "BloodDecal";
	case 1: return "BloodDecal02";
	case 2: return "BloodDecal03";
	case 3: return "BloodDecal04";
	case 4: return "BloodDecal05";
	case 5: return "BloodDecal06";
	case 6: return "BloodDecal07";
	}
	return "BloodDecal";
	
	
	
	
	
	
	
}


// FUNCTION: SHH 0x10ada550 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_BaseCharacter>::GetTypeInfo() const;
// FUNCTION: SHH 0x10ada580 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_BaseCharacter>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10ada600 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_BaseCharacter>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10ada630 ?GetTypeName@?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_BaseCharacter>::GetTypeName();

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ada650 ??_E?$TScriptState_interaction@Uchar_script_BaseCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ada690 ??_E?$TScriptStateImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_BaseCharacter>::TScriptStateImpl(char_script_BaseCharacter*, const char*, unsigned int, int);
template TScriptState_interaction<char_script_BaseCharacter>::TScriptState_interaction(char_script_BaseCharacter*);
