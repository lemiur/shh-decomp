#include "SHV_MeatsackCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
#include "SHV_NightmareState_Idle.h"
#include "SHV_NightmareState_Death.h"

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

// FUNCTION: SHH 0x10abed90 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Meatsack@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Meatsack>::Construct();
