#include "SHV_JoshuaCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_JoshuaState_Idle.h"
#include "SHV_JoshuaState_Nav.h"

// FUNCTION: SHH 0x10920390 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Joshua>::GetTypeInfo() const;
// FUNCTION: SHH 0x109203c0 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Joshua>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10920440 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Joshua>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10920470 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Joshua>::GetTypeName();
// FUNCTION: SHH 0x10920b00 ??_G?$TScriptStateImpl@Uchar_script_Joshua@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Joshua>::TScriptStateImpl(char_script_Joshua*, const char*, unsigned int, int);

// FUNCTION: SHH 0x10920b40 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Joshua@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Joshua>::Construct();

// FUNCTION: SHH 0x1091fc70 ?Init@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_idle<char_script_Joshua>::Init();
// FUNCTION: SHH 0x1091fc90 ?Enter@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_idle<char_script_Joshua>::Enter();
// FUNCTION: SHH 0x1091fcd0 ?Exit@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_idle<char_script_Joshua>::Exit();
// FUNCTION: SHH 0x1091fcf0 ?SetAnim@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_idle<char_script_Joshua>::SetAnim();
// FUNCTION: SHH 0x1091fd30 ?ScoreControl@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAE_NXZ
template bool TScriptState_joshua_idle<char_script_Joshua>::ScoreControl();
// FUNCTION: SHH 0x10920350 ?ExecuteMoves@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXM@Z
template void TScriptState_joshua_idle<char_script_Joshua>::ExecuteMoves(float);
// FUNCTION: SHH 0x10920370 ?DuringCommitted@?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEXM@Z
template void TScriptState_joshua_idle<char_script_Joshua>::DuringCommitted(float);
// FUNCTION: SHH 0x10920a80 ??_G?$TScriptState_joshua_idle@Uchar_script_Joshua@@@@UAEPAXI@Z
template TScriptState_joshua_idle<char_script_Joshua>::TScriptState_joshua_idle(char_script_Joshua*);
// FUNCTION: SHH 0x10920490 ?Init@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_nav<char_script_Joshua>::Init();
// FUNCTION: SHH 0x109204b0 ?Enter@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_nav<char_script_Joshua>::Enter();
// FUNCTION: SHH 0x109204e0 ?Exit@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_nav<char_script_Joshua>::Exit();
// frame wall: retail reserves a 0x18-byte frame (this at [ebp-0x18]); ours is 0x14
// STUB: SHH 0x10920520 ?SetAnim@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXXZ
template void TScriptState_joshua_nav<char_script_Joshua>::SetAnim();
// FUNCTION: SHH 0x10920950 ?ExecuteNavigation@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXM@Z
template void TScriptState_joshua_nav<char_script_Joshua>::ExecuteNavigation(float);
// FUNCTION: SHH 0x10920a60 ?DuringCommitted@?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEXM@Z
template void TScriptState_joshua_nav<char_script_Joshua>::DuringCommitted(float);
// FUNCTION: SHH 0x10920ac0 ??_G?$TScriptState_joshua_nav@Uchar_script_Joshua@@@@UAEPAXI@Z
template TScriptState_joshua_nav<char_script_Joshua>::TScriptState_joshua_nav(char_script_Joshua*);

SCRIPT_CHARACTER_CLASS_INFO(char_script_Joshua) // FUNCTION: SHH 0x1091f250 // FUNCTION: SHH 0x1091f2d0

	m_classInfo->m_reactionTable.Add("r_Human");
	m_classInfo->m_reactionTable.Add("r_projectile");
	m_classInfo->m_bodyTable = "b_Human";
	m_classInfo->m_soundTable = "s_Human";
	m_classInfo->m_charType2 = "Joshua";
	m_classInfo->m_categories.Add("HumanMale");
	m_classInfo->m_categories.Add("HumanChild");
}

void char_script_Joshua::PreCache() // FUNCTION: SHH 0x1091f5a0
{ parent::PreCache(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::InitInLevel() // FUNCTION: SHH 0x1091f630
{ parent::InitInLevel(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::StartFX() // FUNCTION: SHH 0x1091f650
{ parent::StartFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::StopFX() // FUNCTION: SHH 0x1091f670
{ parent::StopFX(); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

void char_script_Joshua::TickScript(float elapsed) // FUNCTION: SHH 0x1091f690
{ parent::TickScript(elapsed); SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); }

bool char_script_Joshua::IsMoveConditionMet(unsigned int moveCondition, float damage, unsigned int hitLocation, int stun) // FUNCTION: SHH 0x1091f6c0
{ SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); bool pass = true;
	pass &= parent::IsMoveConditionMet(moveCondition, damage, hitLocation, stun); return pass; }

void char_script_Joshua::ExecuteCommonMoves(float elapsed) // FUNCTION: SHH 0x1091f710
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua); parent::ExecuteCommonMoves(elapsed);
}

bool char_script_Joshua::CheckActionPreconditions(EAIActionType action, TAIBrain& Brain) // FUNCTION: SHH 0x1091f740
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	switch (action) { default: return parent::CheckActionPreconditions(action, Brain); }
}

// STUB: SHH 0x10920e90 ??_Gchar_script_Joshua@@UAEPAXI@Z

void char_script_Joshua::ExecuteFirstScriptTick(float elapsed) // FUNCTION: SHH 0x1091fa00
{
	SCRIPT_CHARACTER_CONTEXT(char_script_Joshua);
	parent::ExecuteFirstScriptTick(elapsed);
}
