// flags: /DGCORE_IMPORT
#include "SHV_CurtisCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_HumanState_Stalk.h"
#include "AutoGenCharSeq.h"
#include "../../SrcCore/GCore/GObjects/GO.h"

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
// FUNCTION: SHH 0x108fda80 ?Enter@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXXZ
template void TScriptState_stalk<char_script_Curtis>::Enter();
// FUNCTION: SHH 0x108fdb90 ?Exit@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXXZ
template void TScriptState_stalk<char_script_Curtis>::Exit();
// STUB: SHH 0x108fdc30 ?SetAnim@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXXZ
template void TScriptState_stalk<char_script_Curtis>::SetAnim();
// FUNCTION: SHH 0x108fe190 ?ExecuteNavigation@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Curtis>::ExecuteNavigation(float);

static scripting::TScriptCharacterDefImpl<char_script_Curtis> tmp_cs_Curtis_("Curtis");
bool char_script_Curtis::m_unDeadStripped;

SCRIPT_CHARACTER_CLASS_INFO(char_script_Curtis) // FUNCTION: SHH 0x108fc4c0 // FUNCTION: SHH 0x108fc540
	m_classInfo->m_attackTable.Add("a_Human");
	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_dodgeTable.Add("d_Human");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";
	m_classInfo->m_charType2 = "Curtis";
	m_classInfo->m_categories.Add("HumanMale");
	RegisterBoneGroup(1, "upperBody");
	RegisterBoneGroup(2, "lowerBody");
	RegisterBoneGroup(14, "head");
	RegisterBoneGroup(3, "lArm");
	RegisterBoneGroup(4, "rArm");
	RegisterBoneGroup(5, "lHand");
	RegisterBoneGroup(6, "rHand");
	RegisterBoneGroup(7, "fullBody");
	RegisterBoneGroup(10, "face_eyeballs");
	RegisterBoneGroup(11, "face_brows");
	RegisterBoneGroup(12, "face_eyelids");
	RegisterBoneGroup(13, "face_mouth");
	FacialAnimation_Setup("curtisackers_meshanim_eyeballs", "curtisackers_meshanim_eyebrows", "curtisackers_meshanim_eyes", "curtisackers_meshanim_mouth", "Alex_MeshAnim_Head");
}

void char_script_Curtis::AddStates() // FUNCTION: SHH 0x108fc6e0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); parent::AddStates();
	TScriptState_stalk<char_script_Curtis>* new_state_stalk = new TScriptState_stalk<char_script_Curtis>(this); AddState(new_state_stalk);
}

void char_script_Curtis::PreCache() // FUNCTION: SHH 0x108fc790
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Curtis); }

void char_script_Curtis::InitScript() // FUNCTION: SHH 0x108fc7b0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	c.Health_InitialSetup(150.0f, 150.0f);
	c.Health_SetCritical(18.0f);
	c.iCurrentWatch = 5;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.bSawMotorIsOn, "c.bSawMotorIsOn", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.bSawIdleSoundOn, "c.bSawIdleSoundOn", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.bSawHeavySoundOn, "c.bSawHeavySoundOn", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	TScrWatch::Internal_AddWatch(c.iCurrentWatch, this, c.tTauntCooldown, "c.tTauntCooldown", m_watchList);
	c.iWatchSeparator = c.iCurrentWatch;
	c.bLastWatchWasSeparator = false;
	c.baseGrowingBoundSet = c.GrowingBound_Create(c.CharacterBound_GetRadius() * 3.0, 0.0f, 6, 0.0f);
}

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

void char_script_Curtis::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x108fca90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	parent::ExecuteCommonMoves(elapsed);
	if (c.Item_IsWeaponInHand(6, -1) && c.tTauntCooldown <= 0)
	{
		if (c.iPrevTauntType != 1)
			c.AI_Blend(c.bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, -90.0f, 90.0f), sq_idx_Curt_SawTaunt1, 0, 10, false, 24);
		if (c.iPrevTauntType != 2)
			c.AI_Blend(c.bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 90.0f, 90.0f), sq_idx_Curt_SawTaunt2, 0, 10, false, 24);
		if (c.iPrevTauntType != 3)
			c.AI_Blend(c.bLightAttack && STICK_IS_ACTIVE(c, true) && c.Control_DetermineStickInput(true, 180.0f, 90.0f), sq_idx_Curt_SawTaunt3, 0, 10, false, 24);
	}
}

bool char_script_Curtis::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x108fcd90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

void char_script_Curtis::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x108fcdc0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	switch (action)
	{
	case ACTIONTYPE_INVALID:
		switch (event) { default: break; }
		break;
	case ACTIONTYPE_EvadeBackpedal:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick:
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_GotoEnemyVisiblePosition:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick:
			c.stalkTarget = Brain.Get_TargetObject();
			if (c.Item_IsRangedInHand())
				c.Ranged_UpdateAIInput(Brain);
			else
				c.Idle_UpdateAIInput(Brain, 1.0f);
			break;
		}
		break;
	case ACTIONTYPE_RushPosition:
		switch (event)
		{
		break; // The generated event switch places a break before its first case.
		case SE_ActionTick:
			c.stalkTarget = 0;
			c.AI_PressMovementWorld(Brain.Get_MovementDir(), UrgencyToMagnitude(Brain.Get_MoveUrgency()), false);
			break;
		}
		break;
	default:
		parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted);
		break;
	}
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

void char_script_Curtis::UpdateVariables(float elapsed) // FUNCTION: SHH 0x108fd0f0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	parent::UpdateVariables(elapsed);
	if (c.Health_Critical() && !c.bPermanentStun)
	{
		c.Stun_SetRegenRate(0.0f);
		c.Stun_Change(-150.0f);
		c.bPermanentStun = true;
	}
	if (c.tTauntCooldown > 0)
		c.tTauntCooldown--;
}

void char_script_Curtis::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x108fd190
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	int iMeleeWeaponID = -1;
	int iRangedWeaponID = -1;
	int iStartingSlot = 1;
	TIDString sVariantName = c.GetCharacterVariationName(-1);
	if (sVariantName == TIDStringLiteral("Default"))
	{
		int iPlayerID = TGO::GetPlayer()->GetID();
		if (c.Item_IsWeaponInHand(6, iPlayerID))
			c.SetCharacterVariation(sVariantName = TIDStringLiteral("SawCurtis"), -1);
		else if (c.Item_IsWeaponInHand(1, iPlayerID))
			c.SetCharacterVariation(sVariantName = TIDStringLiteral("NoWeapCurtis"), -1);
		else
		{
			int iRand = c.giRandom(0, 1);
			if (iRand == 0)
				c.SetCharacterVariation(sVariantName = TIDStringLiteral("SawCurtis"), -1);
			else
				c.SetCharacterVariation(sVariantName = TIDStringLiteral("NoWeapCurtis"), -1);
		}
	}
	if (sVariantName == TIDStringLiteral("SawCurtis"))
		iMeleeWeaponID = c.IV.Saw_ID;
	c.IV.SetLoadout(iMeleeWeaponID, iRangedWeaponID, -1, iStartingSlot, true);
	parent::ExecuteFirstScriptTick(elapsed);
}

void char_script_Curtis::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x108fd5d0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Curtis);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }
}

// FUNCTION: SHH 0x108fec40 ??_Gchar_script_Curtis@@UAEPAXI@Z
// STUB: SHH 0x108fddc0 ?ScoreControl@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAE_NXZ // 98.8% (773/773): bAllowEnterState and bCanStalk slots shifted vs X360 PDB
template bool TScriptState_stalk<char_script_Curtis>::ScoreControl();
// FUNCTION: SHH 0x108fe2b0 ?ExecuteMoves@?$TScriptState_stalk@Uchar_script_Curtis@@@@UAEXM@Z
template void TScriptState_stalk<char_script_Curtis>::ExecuteMoves(float);
