
// STUB: SHH 0x10cbf580 (no PDB evidence: ?SetModuleShortcut@TRegistryEdit@@SAXPBD000@Z) // Needs the Windows shortcut and registry configuration body.


#include "StdRegistry.h"
#include "StdString.h"
#include <windows.h>

void TRegistryEdit::GetModuleName(TString& name) // FUNCTION: SHH 0x10cbf9c0
{
	char path[1024];
	GetModuleFileNameA(0, path, sizeof(path));
	name.Set("%s", path);
}

void TRegistryEdit::GetSystemName(TString& name) // FUNCTION: SHH 0x10cbfa00
{
	char path[1024];
	GetSystemDirectoryA(path, sizeof(path));
	name.Set("%s", path);
}
