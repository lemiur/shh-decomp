#include "ScriptSystem.h"
#include "../GScriptCore/Scripting.h"
#include "GObjects/ICharacter.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "StdAssert.h"
#include "GObjects/TMeshInfo.h"
scripting::TScriptCharacter* scripting::CreateScript(ICharacter* owner) // FUNCTION: SHH 0x1024f1b0
{
	TSequenceTable::Init();
	TScriptCharacter* script = TScriptCharacterDef::Construct(owner->pBaseInformation->m_ScriptName);
	ASSERTMSG(script, TErrorString("Unable to create script '%s' for character '%s'", owner->pBaseInformation->m_ScriptName, owner->GetScriptName()));

	if (!script)
		return 0;
	script->Setup(owner);
	return script;
}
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
