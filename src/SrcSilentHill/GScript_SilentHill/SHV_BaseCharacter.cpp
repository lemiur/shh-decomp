#include "SHV_SwarmCharacter.h"
#include "StdRTTI.h"
#include "SHV_HumanCharacter.h"
#include "SHV_BaseCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

struct TRTTI;

// FUNCTION: SHH 0x10ada6d0 ??$rtti_cast@Uchar_script_Swarm@@@@YAPAUchar_script_Swarm@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada740 ??$rtti_cast@Uchar_script_Human@@@@YAPAUchar_script_Human@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ada7b0 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_BaseCharacter@@@scripting@@UAEPAUTScriptCharacter@2@XZ

template char_script_Swarm* rtti_cast<char_script_Swarm>(TRTTI*);
template char_script_Human* rtti_cast<char_script_Human>(TRTTI*);
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_BaseCharacter>::Construct();
