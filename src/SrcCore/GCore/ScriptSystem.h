#ifndef SCRIPTSYSTEM_H
#define SCRIPTSYSTEM_H

#include "StdDynArray.h"

struct ICharacter;

namespace scripting
{
struct TScriptCharacter;
struct TSequence;

TScriptCharacter* CreateScript(ICharacter* owner);
void InitScript();
unsigned int GetSequences(TSequence** allSequences);
void GetCharacterTypes(TArray<TScriptCharacter*>& dCharacterTypes);
void GetCharacterTypeNames(TArray<const char*>& dCharacterNames);
}

#endif
