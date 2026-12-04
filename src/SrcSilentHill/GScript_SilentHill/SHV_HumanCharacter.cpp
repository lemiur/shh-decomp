#include "SHV_BloodBossCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

struct TRTTI;

// FUNCTION: SHH 0x10afaae0 ?GetTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Human>::GetTypeInfo() const;
// FUNCTION: SHH 0x10afab10 ?IsTypeOf@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE_NUTTypeInfoPrim@@@Z
template bool scripting::TScriptStateImpl<char_script_Human>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x10afab90 ?GetParentTypeInfo@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim scripting::TScriptStateImpl<char_script_Human>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x10afabc0 ?GetTypeName@?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPBDXZ
template const char* scripting::TScriptStateImpl<char_script_Human>::GetTypeName();
// FUNCTION: SHH 0x10afd100 ??_G?$TScriptStateImpl@Uchar_script_Human@@@scripting@@UAEPAXI@Z
template scripting::TScriptStateImpl<char_script_Human>::TScriptStateImpl(char_script_Human*, const char*, unsigned int, int);

// FUNCTION: SHH 0x10afd140 ??$rtti_cast@Uchar_script_BloodBoss@@@@YAPAUchar_script_BloodBoss@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10afd1b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Human@@@scripting@@UAEPAUTScriptCharacter@2@XZ

template char_script_BloodBoss* rtti_cast<char_script_BloodBoss>(TRTTI*);
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Human>::Construct();
