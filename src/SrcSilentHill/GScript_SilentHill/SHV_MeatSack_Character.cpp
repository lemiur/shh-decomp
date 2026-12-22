#include "SHV_MeatsackCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_NightmareState_Idle.h"
#include "SHV_NightmareState_Death.h"
#include "AutoGenCharSeq.h"

// FUNCTION: SHH 0x10abe8d0 ?Init@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_idle<char_script_Meatsack>::Init();
// FUNCTION: SHH 0x10abe8f0 ?Enter@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_idle<char_script_Meatsack>::Enter();
// FUNCTION: SHH 0x10abe930 ?Exit@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_idle<char_script_Meatsack>::Exit();
// FUNCTION: SHH 0x10abe950 ?SetAnim@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_idle<char_script_Meatsack>::SetAnim();
// FUNCTION: SHH 0x10abe990 ?ScoreControl@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAE_NXZ
template bool TScriptState_nightmare_idle<char_script_Meatsack>::ScoreControl();
// FUNCTION: SHH 0x10abe9b0 ?ExecuteNavigation@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_idle<char_script_Meatsack>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10abe9e0 ?ExecuteMoves@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_idle<char_script_Meatsack>::ExecuteMoves(float);
// FUNCTION: SHH 0x10abea00 ?DuringCommitted@?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_idle<char_script_Meatsack>::DuringCommitted(float);
// FUNCTION: SHH 0x10abeb20 ?Init@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Meatsack>::Init();
// FUNCTION: SHH 0x10abeb40 ?Enter@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Meatsack>::Enter();
// FUNCTION: SHH 0x10abeb70 ?Exit@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Meatsack>::Exit();
// FUNCTION: SHH 0x10abeba0 ?SetAnim@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXXZ
template void TScriptState_nightmare_death<char_script_Meatsack>::SetAnim();
// FUNCTION: SHH 0x10abebd0 ?ScoreControl@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAE_NXZ
template bool TScriptState_nightmare_death<char_script_Meatsack>::ScoreControl();
// FUNCTION: SHH 0x10abec50 ?ExecuteNavigation@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Meatsack>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10abec70 ?ExecuteMoves@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Meatsack>::ExecuteMoves(float);
// FUNCTION: SHH 0x10abeca0 ?DuringCommitted@?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEXM@Z
template void TScriptState_nightmare_death<char_script_Meatsack>::DuringCommitted(float);
// FUNCTION: SHH 0x10abecd0 ??_G?$TScriptState_nightmare_idle@Uchar_script_Meatsack@@@@UAEPAXI@Z
template TScriptState_nightmare_idle<char_script_Meatsack>::TScriptState_nightmare_idle(char_script_Meatsack*);
// FUNCTION: SHH 0x10abea20 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Meatsack@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Meatsack>::GetTypeInfo() const;
// FUNCTION: SHH 0x10abea50 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Meatsack@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Meatsack>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10abead0 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Meatsack@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Meatsack>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10abeb00 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Meatsack@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Meatsack>::GetTypeName();
// FUNCTION: SHH 0x10abed50 ??_G?$TScriptStateImpl@Uchar_script_Meatsack@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Meatsack>::TScriptStateImpl(char_script_Meatsack*, const char*, unsigned int, int);
template TScriptState_nightmare_death<char_script_Meatsack>::TScriptState_nightmare_death(char_script_Meatsack*); // FUNCTION: SHH 0x10abed10 ??_E?$TScriptState_nightmare_death@Uchar_script_Meatsack@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10abed90 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Meatsack@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Meatsack>::Construct();
static scripting::TScriptCharacterDefImpl<char_script_Meatsack> tmp_cs_Meatsack_("Meatsack"); bool char_script_Meatsack::m_unDeadStripped;
SCRIPT_CHARACTER_CLASS_INFO(char_script_Meatsack) // FUNCTION: SHH 0x10abd540 // FUNCTION: SHH 0x10abd5c0

	m_classInfo->m_bodyTable = "b_Meatsack";
	m_classInfo->m_charType1 = "Nightmare";
	m_classInfo->m_charType2 = "Meatsack";
	m_classInfo->m_categories.Add("Meatsack");
}

void char_script_Meatsack::AddStates() // FUNCTION: SHH 0x10abd630
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	TScriptState_nightmare_idle<char_script_Meatsack>* new_state_nightmare_idle = new TScriptState_nightmare_idle<char_script_Meatsack>(this); AddState(new_state_nightmare_idle);
	TScriptState_nightmare_death<char_script_Meatsack>* new_state_nightmare_death = new TScriptState_nightmare_death<char_script_Meatsack>(this); AddState(new_state_nightmare_death);
}

void char_script_Meatsack::InitCollision() // FUNCTION: SHH 0x10abd770
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	m_capsule_Dmeetbag_root = DefineCollisionCapsule("Dmeetbag_root", 0x80);
}

void char_script_Meatsack::InitScript() // FUNCTION: SHH 0x10abd7d0
{
	parent::InitScript();
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	c.SoundCache("meatsack", -1);
	c.Health_InitialSetup(55.0f, 55.0f);
	c.sIdle = sq_idx_MeatSack_Idle;
	c.sDeath = sq_idx_MeatSack_Death;
	c.RemoveCharacterBoundFromWorld();
	characterBound = c.CreateBoundToOffsetCharacterProxyBoundCylinder(true, 14.0f, TVector(32.0f, 0.0f, 0.0f), TVector(32.0f, 60.0f, 0.0f), TVector::ZERO);
	c.AddBoundToWorld(characterBound);
	c.RemoveCombatBoundFromWorld();
	combatBound = c.CreateBoundToOffsetCharacterProxyBoundCylinder(false, 14.0f, TVector(32.0f, 0.0f, 0.0f), TVector(32.0f, 60.0f, 0.0f), TVector::ZERO);
	c.AddBoundToWorld(combatBound);
}

void char_script_Meatsack::InitInLevel() // FUNCTION: SHH 0x10abd980
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); }

void char_script_Meatsack::StartFX() // FUNCTION: SHH 0x10abd9a0
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); }

void char_script_Meatsack::StopFX() // FUNCTION: SHH 0x10abd9c0
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); }

void char_script_Meatsack::TickScript(float elapsed) // FUNCTION: SHH 0x10abd9e0
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); }

bool char_script_Meatsack::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x10abda10
{ SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }

void char_script_Meatsack::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x10abda60
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); parent::ExecuteCommonMoves(elapsed);
}

bool char_script_Meatsack::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x10abda90
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

void char_script_Meatsack::HandleAction(EAIActionType action, EAIScriptEvent event, float timeInAction, float elapsedFrame, TAIBrain& Brain, bool interrupted) // FUNCTION: SHH 0x10abdac0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	switch (action)
	{
	case ACTIONTYPE_INVALID: switch (event) { default: break; } break;
	default: parent::HandleAction(action, event, timeInAction, elapsedFrame, Brain, interrupted); break;
	}
}

bool char_script_Meatsack::Script_ExecuteScript(const TIDString& ScriptName, void* __pOptionalData) // FUNCTION: SHH 0x10abdb20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	if (ScriptName == TIDStringLiteral("SackAlert!"))
	{
		if (c.Health_GetPoints() > 0.0f)
			c.Blend(sq_idx_MeatSack_Raise, 0, 10, false);
		return true;
	}
	else
		return parent::Script_ExecuteScript(ScriptName, __pOptionalData);
}

void char_script_Meatsack::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10abdc20
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	if (damageType == TIDStringLiteral("Undetermined"))
	{
		if (!bHandled && attackerCharacterClass == -1)
			damageType = TIDStringLiteral("MeatSackBullet");
		if (!bHandled && weaponName == TIDStringLiteral("axe"))
			damageType = TIDStringLiteral("MeatSackChop");
		if (!bHandled && weaponName == TIDStringLiteral("knife"))
			damageType = TIDStringLiteral("MeatSackSlice");
		if (!bHandled && weaponName == TIDStringLiteral("pipe"))
			damageType = TIDStringLiteral("MeatSackBruise");
		if (!bHandled && weaponName == TIDStringLiteral("saw"))
			damageType = TIDStringLiteral("MeatSackSaw");
	}
	if (!bHandled)
		parent::DetermineWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}

void char_script_Meatsack::PreCache() // FUNCTION: SHH 0x10abd7a0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); c.SoundPreCache("meatsack"); }

void char_script_Meatsack::UpdateVariables(float elapsed) // FUNCTION: SHH 0x10abe420
{ SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); parent::UpdateVariables(elapsed); }

void char_script_Meatsack::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x10abe350
{ SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack); if (!bHandled) parent::HandleWoundDamageType(bHandled, attackerCharacterClass, weaponName, hitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel); }

void char_script_Meatsack::TickStateManager(float elapsed) // FUNCTION: SHH 0x10abe3a0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	c.UpdateVariables(elapsed);
	parent::TickStateManager(elapsed);
	if (c.bFirstScriptTick)
		c.ExecuteFirstScriptTick(elapsed);
	c.ExecuteConditionalScripts(elapsed);
}

void char_script_Meatsack::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x10abe450
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	c.Blend(c.sIdle, c.giRandom(0, c.GetAnimationLastFrame(c.sIdle)), 10, false);
	parent::ExecuteFirstScriptTick(elapsed);
}

void char_script_Meatsack::ExecuteConditionalScripts(float elapsed) // FUNCTION: SHH 0x10abe4b0
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Meatsack);
	parent::ExecuteConditionalScripts(elapsed);
	if (c.Health_GetPoints() > 0.0f) { /* No character-specific script in this branch. */ }
}

inline void char_script_Meatsack::InitLocals() // FUNCTION: SHH 0x10abeff0
{
	parent::InitLocals();
	characterBound = 0;
	combatBound = 0;
	sIdle = sq_idx_MeatSack_Idle;
}

// FUNCTION: SHH 0x10abf040 ??_Gchar_script_Meatsack@@UAEPAXI@Z
