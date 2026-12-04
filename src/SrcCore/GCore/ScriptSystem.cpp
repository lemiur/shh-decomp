#include "ScriptSystem.h"
#include "../GScriptCore/Scripting.h"




// scripting::TScriptCharacter* scripting::CreateScript(ICharacter* owner) // STUB: SHH 0x1024f1b0 // Needs the character class-name accessor and access to TScriptCharacter::Setup.
// {







// }

void scripting::InitScript() // FUNCTION: SHH 0x1024f290
{
	TSequenceTable::Init();
}

unsigned int scripting::GetSequences(scripting::TSequence** allSequences) // FUNCTION: SHH 0x1024f2a0
{
	TSequenceTable::Init();
	// NOTE: Retail assigns the by-value parameter, so callers receive only the count.
	allSequences = TSequenceTable::GetSequences();
	return TSequenceTable::GetNumSequences();
}

void scripting::GetCharacterTypes(TArray<scripting::TScriptCharacter *>& dCharacterTypes) // FUNCTION: SHH 0x1024f2c0
{
	TScriptCharacterDef::ConstructAll(dCharacterTypes);
}

void scripting::GetCharacterTypeNames(TArray<char const *>& dCharacterNames) // FUNCTION: SHH 0x1024f2e0
{
	TScriptCharacterDef::GetAllNames(dCharacterNames);
}
