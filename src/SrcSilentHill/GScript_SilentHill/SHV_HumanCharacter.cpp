#include "SHV_BloodBossCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

struct TRTTI;

// FUNCTION: SHH 0x10afd140 ??$rtti_cast@Uchar_script_BloodBoss@@@@YAPAUchar_script_BloodBoss@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10afd1b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Human@@@scripting@@UAEPAUTScriptCharacter@2@XZ

template char_script_BloodBoss* rtti_cast<char_script_BloodBoss>(TRTTI*);
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Human>::Construct();
