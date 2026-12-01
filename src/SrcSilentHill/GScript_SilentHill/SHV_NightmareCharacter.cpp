#include "SHV_AlexCharacter.h"
#include "StdRTTI.h"
#include "SHV_NightmareCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"

struct TRTTI;

// FUNCTION: SHH 0x10bc77d0 ??$rtti_cast@Uchar_script_Alex@@@@YAPAUchar_script_Alex@@PAUTRTTI@@@Z

template char_script_Alex* rtti_cast<char_script_Alex>(TRTTI*);
// FUNCTION: SHH 0x10bc7840 ?Construct@?$TScriptCharacterDefImpl@Uchar_script_Nightmare@@@scripting@@UAEPAUTScriptCharacter@2@XZ
template scripting::TScriptCharacter* scripting::TScriptCharacterDefImpl<char_script_Nightmare>::Construct();
