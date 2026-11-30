#include "../../GScriptCore/Scripting.h"
#include "StdDynArray.hpp"
#include "../../GScriptCore/ScriptCharacter.h"

// FUNCTION: SHH 0x105b2620 ?Add@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEHABUTBoneGroup@TScriptCharacterInfo@scripting@@@Z
// FUNCTION: SHH 0x105b2d10 ?Expand@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x105b2db0 ?MoveToNewBuffer@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x105b2e90 ?At@?$TArray@UTSequenceMapping@scripting@@@@QAEAAUTSequenceMapping@scripting@@H@Z
// FUNCTION: SHH 0x105b3800 ?SetAllocLength@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x105b3a30 ?Allocate@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@CAPAUTBoneGroup@TScriptCharacterInfo@scripting@@H@Z
// FUNCTION: SHH 0x105b41a0 ?Erase@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEXPAUTBoneGroup@TScriptCharacterInfo@scripting@@0@Z

template int TArray<scripting::TScriptCharacterInfo::TBoneGroup>::Add(scripting::TScriptCharacterInfo::TBoneGroup const&);
template void TArray<scripting::TScriptCharacterInfo::TBoneGroup>::Expand(int);
template void TArray<scripting::TScriptCharacterInfo::TBoneGroup>::MoveToNewBuffer();
template scripting::TSequenceMapping& TArray<scripting::TSequenceMapping>::At(int);
template void TArray<scripting::TScriptCharacterInfo::TBoneGroup>::SetAllocLength(int);
template scripting::TScriptCharacterInfo::TBoneGroup* TArray<scripting::TScriptCharacterInfo::TBoneGroup>::Allocate(int);
template void TArray<scripting::TScriptCharacterInfo::TBoneGroup>::Erase(scripting::TScriptCharacterInfo::TBoneGroup*, scripting::TScriptCharacterInfo::TBoneGroup*);
