#include "../SrcCore/GScriptCore/Scripting.h"

void ScriptUnDeadStrip(bool bUnDeadStrip);

namespace scripting
{
// The script module's export table: the engine asks the module for its character definitions through it.
struct TScriptExportInterface_SilentHill
{
	virtual TScriptCharacterDef* GetScriptDefList();
	virtual void UnDeadStrip(bool bUnDeadStrip);
};
} // namespace scripting
// Returns the first entry of the linked list with all character definitions of the script module.
scripting::TScriptCharacterDef* scripting::TScriptExportInterface_SilentHill::GetScriptDefList() // FUNCTION: SHH 0x108c2df0
{
	return TScriptCharacterDef::m_scriptDefList;
}
// Passes the call on to ScriptUnDeadStrip, which refers to every script class so that none is stripped.
void scripting::TScriptExportInterface_SilentHill::UnDeadStrip(bool bUnDeadStrip) // FUNCTION: SHH 0x108c2e00
{
	ScriptUnDeadStrip(bUnDeadStrip);
}
// Entry point of the script module: returns its one export interface, which must not be deleted.
extern "C" scripting::TScriptExportInterface_SilentHill* BindScript() // FUNCTION: SHH 0x108c2e20
{
	static scripting::TScriptExportInterface_SilentHill sExportInterface;
	return &sExportInterface;
}
