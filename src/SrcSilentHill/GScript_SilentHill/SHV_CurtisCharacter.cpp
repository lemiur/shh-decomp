#include "SHV_CurtisCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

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

// STUB: SHH 0x108fec40 ??_Gchar_script_Curtis@@UAEPAXI@Z
