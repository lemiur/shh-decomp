#include "SHV_AsphyxiaCharacter.h"
#include "SHV_AsphyxiaState_Idle.h"
#include "SHV_AsphyxiaState_Nav.h"
#include "SHV_NightmareState_Death.h"
#include "StdDynArray.hpp"
// Registers the Asphyxia's attack, reaction and body tables and bone groups. Its sound table is never read.
static scripting::TScriptCharacterDefImpl<char_script_Asphyxia> tmp_cs_Asphyxia_("Asphyxia"); bool char_script_Asphyxia::m_unDeadStripped; SCRIPT_CHARACTER_CLASS_INFO(char_script_Asphyxia) // FUNCTION: SHH 0x10a7a100 // FUNCTION: SHH 0x10a7a180
	m_classInfo->m_attackTable.Add("a_Asphyxia");
	m_classInfo->m_reactionTable.Add("r_Asphyxia");
	m_classInfo->m_bodyTable = "b_Asphyxia";
	m_classInfo->m_soundTable = "s_AxeHead";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Asphyxia";
	m_classInfo->m_categories.Add("Asphyxia");
	RegisterBoneGroup(1, "upperbody");
	RegisterBoneGroup(2, "lowerbody");
	RegisterBoneGroup(19, "botharms");
	RegisterBoneGroup(7, "fullbody");
}
// Gives the Asphyxia its three states: idle, navigation and the common nightmare death.
void char_script_Asphyxia::AddStates() // FUNCTION: SHH 0x10a7a270
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	TScriptState_asphyxia_idle<char_script_Asphyxia>* new_state_asphyxia_idle = new TScriptState_asphyxia_idle<char_script_Asphyxia>(this); AddState(new_state_asphyxia_idle);
	TScriptState_asphyxia_navigation<char_script_Asphyxia>* new_state_asphyxia_navigation = new TScriptState_asphyxia_navigation<char_script_Asphyxia>(this); AddState(new_state_asphyxia_navigation);
	TScriptState_nightmare_death<char_script_Asphyxia>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Asphyxia>(this); AddState(new_state_nightmare_death);
}
// Defines the collision capsules of the legs, forearms, spine, neck and tail.
void char_script_Asphyxia::InitCollision() // FUNCTION: SHH 0x10a7a440
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	m_capsule_DleftUpLeg = DefineCollisionCapsule("DleftUpLeg", 0x100000);
	m_capsule_DleftLeg = DefineCollisionCapsule("DleftLeg", 0x200000);
	m_capsule_DrightUpLeg = DefineCollisionCapsule("DrightUpLeg", 0x10000);
	m_capsule_DrightLeg = DefineCollisionCapsule("DrightLeg", 0x20000);
	m_capsule_DleftForearm_B = DefineCollisionCapsule("DleftForearm_B", 0x10000000);
	m_capsule_DrightForearm_B = DefineCollisionCapsule("DrightForearm_B", 0x1000000);
	m_capsule_Dspine5 = DefineCollisionCapsule("Dspine5", 0x1000);
	m_capsule_DleftForearm_A = DefineCollisionCapsule("DleftForearm_A", 0x20000000);
	m_capsule_Dneck1 = DefineCollisionCapsule("Dneck1", 0x80);
	m_capsule_DrightForearm_A = DefineCollisionCapsule("DrightForearm_A", 0x2000000);
	m_capsule_DtailSpine3 = DefineCollisionCapsule("DtailSpine3", 0x1000);
	m_capsule_DtailSpine9 = DefineCollisionCapsule("DtailSpine9", 0x8000);
	m_capsule_DtailSpine14 = DefineCollisionCapsule("DtailSpine14", 0x8000);
}
// Loads the cameras of the grab struggle and the Asphyxia's effects in advance. The sound call does nothing.
void char_script_Asphyxia::PreCache() // FUNCTION: SHH 0x10a7a5c0
{
	parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	c.AnimCam_PreCache("CAM_Asph_Strug");
	c.AnimCam_PreCache("CAM_Asph_Strug_P2");
	c.AnimCam_PreCache("CAM_Asph_Strug_Lose");
	c.AnimCam_PreCache("CAM_Asph_Strug_Win");
	c.FX_PreCache(TIDStringLiteral("IDS_FX_ASPHYXIA_COUGH"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_ASPHYXIA_FACEHUG"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_ASPHYXIA_TAIL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_ASPHYXIA_BODYFALL"));
	c.FX_PreCache(TIDStringLiteral("IDS_FX_ASPHYXIA_SCREAM"));
	c.SoundPreCache("asphyxia");
}
// Sets 300 health, critical at 50, and replaces the usual bound with a body sphere and a tail cylinder.
void char_script_Asphyxia::InitScript() // FUNCTION: SHH 0x10a7a770
{
	parent::InitScript(); SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	c.SoundCache("asphyxia", -1);
	c.Health_InitialSetup(300.0f, 300.0f);
	c.Health_SetCritical(50.0f);
	c.sIdle = sq_idx_Asph_Idle;
	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, tTicksSpentInSeq, "tTicksSpentInSeq", m_watchList); c.iWatchSeparator = c.iCurrentWatch; c.bLastWatchWasSeparator = false;
	c.CAM_Asph_Strug = c.AnimCam_Load("CAM_Asph_Strug");
	c.CAM_Asph_StrugP2 = c.AnimCam_Load("CAM_Asph_Strug_P2");
	c.CAM_Asph_Strug_Lose = c.AnimCam_Load("CAM_Asph_Strug_Lose");
	c.CAM_Asph_Strug_Win = c.AnimCam_Load("CAM_Asph_Strug_Win");
	TailCapsuleHandle = c.CreateBoundToBoneCharacterProxyBoundCylinder(false, 20.0f, TVector(0.0f, 50.0f, 0.0f), TVector(0.0f, 0.0f, 0.0f), TIDStringLiteral("tailSpine13"), TVector::ZERO);
	m_WBoundHandle = c.CreateBoundToBoneCharacterProxyBoundSphere(true, 45.0f, TIDStringLiteral("origin"), TVector(0.0f, 45.0f, 0.0f));
	c.RemoveCharacterBoundFromWorld();
	c.AddBoundToWorld(m_WBoundHandle);
	c.AddBoundToWorld(TailCapsuleHandle);
}
// Only runs the parent's set-up; the Asphyxia adds nothing to it.
void char_script_Asphyxia::InitInLevel() // FUNCTION: SHH 0x10a7aa80
{
	parent::InitInLevel();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}
// Starts no effects beyond those of the parent.
void char_script_Asphyxia::StartFX() // FUNCTION: SHH 0x10a7aaa0
{
	parent::StartFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}
// Stops no effects beyond those of the parent.
void char_script_Asphyxia::StopFX() // FUNCTION: SHH 0x10a7aac0
{
	parent::StopFX();
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
}
// Holds health at 49 once it is critical, and marks the Asphyxia as stunned while it can be finished off.
void char_script_Asphyxia::TickScript(float elapsed) // FUNCTION: SHH 0x10a7aae0
{
	parent::TickScript(elapsed);
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (c.Health_Critical())
		c.Health_SetAmount(49.0f);
	if (c.bFinishAsphyxia)
		c.CurSequence_SetCategory(_sqcat_stunned, true, -1);
}
// Has no move conditions of its own; returns the parent's result.
bool char_script_Asphyxia::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10a7ab40
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun);
	return pass;
}
// Offers the AI the taunt that leads to the attacks of the current stage of the fight.
void char_script_Asphyxia::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10a7ab90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia); parent::ExecuteCommonMoves(elapsed);
	if (c.bStageMelee && c.iAttackDelay < 1)
	{
		c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Taunt3, 0, 10, false, 24);
	}
	else if (c.bStageScream)
	{
		if (c.Target_DistanceBeyond(175.0f, c.stalkTarget))
			c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Taunt3, 0, 10, false, 24);
		else
			c.AI_Blend(c.gbCommand_WasOn(5, 10, 0, 2), sq_idx_Asph_Taunt, 0, 10, false, 24);
	}
}
// Has no conditions of its own for any AI action; returns the parent's result.
bool char_script_Asphyxia::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10a7ac90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}
// Notes that a slash or scream has hit, and picks a loading screen tip after the Asphyxia killed somebody.
bool char_script_Asphyxia::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10a7acc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (ScriptName == TIDStringLiteral("ComboHit"))
	{
		c.iSuccessfulDodges--;
		if (c.IsCurSequence(sq_idx_Asph_SlashUp))
			c.bUppercutHit = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("ScreamHit"))
	{
		c.bScreamHit = true;
		return true;
	}
	else if (ScriptName == TIDStringLiteral("KilledEnemy"))
	{
		static int deathCounter = 0;
		deathCounter++;
		if (deathCounter % 2)
			c.Hud_SetLoadingScreenTip("AsphyxiaTip_1");
		else
			c.Hud_SetLoadingScreenTip("AsphyxiaTip_2");
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}
// Leaves the choice of wound type to the parent, unless it has been handled already.
void char_script_Asphyxia::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a7af70
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Leaves the wound itself to the parent, unless it has been handled already.
void char_script_Asphyxia::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10a7afc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	if (!bHandled)
		parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// Updates the variables, ticks the states, and then runs the first-tick and conditional scripts.
void char_script_Asphyxia::TickStateManager(float elapsed) // FUNCTION: SHH 0x10a7b010
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}
// Counts down the delay before the next attack and refills the stun points at every tick.
void char_script_Asphyxia::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10a7b090
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	parent::UpdateVariables(elapsed);
	if (c.iAttackDelay > 0)
		c.iAttackDelay--;
	c.Stun_Change(1000.0f);
}
// Only runs the parent's first-tick step.
void char_script_Asphyxia::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10a7b0f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	parent::ExecuteFirstScriptTick(elapsed);
}
// Layers head and finger motion over the walk, starts the scream stage at 245 health, picks the homing bone.
void char_script_Asphyxia::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10a7b120
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Asphyxia);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f)
	{
		const short iCurSeq = c.CurSequence_GetIndex();
		if (iCurSeq == sq_idx_Asph_WalkF || iCurSeq == sq_idx_Asph_WalkF_Forced)
		{
			if (!c.IsLayeredSequencePlaying(1, false, sq_idx_Asph_WalkF_Head))
				c.PlayLayeredSequence(sq_idx_Asph_WalkF_Head, 1, 4, 0, 0, 0.0f, false);
			if (!c.IsLayeredSequencePlaying(19, false, -1))
				c.PlayLayeredSequence(sq_idx_Asph_Hand_Layer, 19, 4, 0, 0, 0.0f, false);
		}
		else if (iCurSeq == sq_idx_Asph_WalkB || iCurSeq == sq_idx_Asph_WalkB_Forced)
		{
			if (!c.IsLayeredSequencePlaying(1, false, sq_idx_Asph_WalkB_Head))
				c.PlayLayeredSequence(sq_idx_Asph_WalkB_Head, 1, 4, 0, 0, 0.0f, false);
			if (!c.IsLayeredSequencePlaying(19, false, -1))
				c.PlayLayeredSequence(sq_idx_Asph_Hand_Layer, 19, 4, 0, 0, 0.0f, false);
		}
		else if (iCurSeq == sq_idx_Asph_Idle)
		{
			if (!c.IsLayeredSequencePlaying(19, false, -1))
				c.PlayLayeredSequence(sq_idx_Asph_Hand_Layer, 19, 4, 0, 0, 0.0f, false);
		}
		else
		{
			if (c.IsLayeredSequencePlaying(1, false, -1))
				c.StopLayeredSequence(1, 10);
			if (c.IsLayeredSequencePlaying(19, false, -1))
				c.StopLayeredSequence(19, 10);
		}

		if (c.Health_GetPoints() <= 245.0)
		{
			c.bStageMelee = false;
			c.bStageScream = true;
		}

		if (c.Target_Behind(180.0f, c.stalkTarget) && !c.IsCurSequence(c.GetSeqPtr(sq_idx_Asph_TailWhip)))
		{
			c.AddHomingBone(TIDStringLiteral("tailspine13"));
			c.AddHomingBone(TIDStringLiteral("tailspine13"));
			c.CurSequence_SetCategory(_sqcat_low, true, -1);
		}
		else
		{
			c.CurSequence_SetCategory(_sqcat_low, false, -1);
			c.AddHomingBone(TIDStringLiteral("hips"));
		}

		int boneId = c.GetNearestHomingBone(c.stalkTarget);
		if (boneId > -1)
			c.SetTargetingBone(boneId, -1);
	}
	else
	{
		if (c.IsLayeredSequencePlaying(1, false, -1))
			c.StopLayeredSequence(1, 10);
	}
}

// Header-owned and compiler-generated in this object:
// FUNCTION: SHH 0x10a7ba50 ?Init@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7ba70 ?Enter@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7baa0 ?Exit@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bac0 ?SetAnim@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bb00 ?ScoreControl@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7bb20 ?ExecuteNavigation@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb40 ?ExecuteMoves@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb60 ?DuringCommitted@?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7bb80 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a7bbb0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10a7bc30 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10a7bc60 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UAEPBDXZ
// FUNCTION: SHH 0x10a7bc80 ?Init@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bca0 ?Enter@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bcc0 ?Exit@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bce0 ?SetAnim@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7bf10 ?ScoreControl@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7c0c0 ?ExecuteNavigation@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c4d0 ?ExecuteMoves@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c4f0 ?DuringCommitted@?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c560 ?Init@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c580 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c5b0 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c5e0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXXZ
// FUNCTION: SHH 0x10a7c610 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAE_NXZ
// FUNCTION: SHH 0x10a7c690 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c6b0 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c6e0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEXM@Z
// FUNCTION: SHH 0x10a7c710 ??_G?$TScriptState_asphyxia_idle@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c750 ??_E?$TScriptState_asphyxia_navigation@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c790 ??_E?$TScriptState_nightmare_death@Uchar_script_Asphyxia@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c7d0 ??_E?$TScriptStateImpl@Uchar_script_Asphyxia@@@scripting@@UAEPAXI@Z
// FUNCTION: SHH 0x10a7c810 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Asphyxia@@@scripting@@UAEPAUTScriptCharacter@2@XZ
// FUNCTION: SHH 0x10a7cb90 ??_Gchar_script_Asphyxia@@UAEPAXI@Z
