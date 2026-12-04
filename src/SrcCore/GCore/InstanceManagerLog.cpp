#include "InstanceManagerLog.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
































bool TInstanceManagerLog::ScriptDefCallback(TScriptDef* pDef, int depth, void* pAppData) // FUNCTION: SHH 0x10320cf0
{
	TArray<TTrackScriptDef>* pDefinitions = static_cast<TArray<TTrackScriptDef>*>(pAppData);

	TTrackScriptDef def;
	def.pDef = pDef;
	def.depth = depth;
	def.usage = pDef->m_spawnCount != 0;
	pDefinitions->Add(def);

	return true;
}

// void TInstanceManagerLog::Execute() // STUB: SHH 0x10320d30 // Needs log traversal, sorting and output formatting.
// {





































































































// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x10321a90 ??_E?$TArray@UTTrackScriptDef@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10321670 ??0?$TArray@UTTrackScriptDef@@@@QAE@XZ
template TArray<TTrackScriptDef>::TArray();
// FUNCTION: SHH 0x103216f0 ??1?$TArray@UTTrackScriptDef@@@@UAE@XZ
template TArray<TTrackScriptDef>::~TArray();
// FUNCTION: SHH 0x10321800 ?OnHeapSwitch@?$TArray@UTTrackScriptDef@@@@UAEXXZ
template void TArray<TTrackScriptDef>::OnHeapSwitch();
// FUNCTION: SHH 0x10321840 ?OnHeapReset@?$TArray@UTTrackScriptDef@@@@UAEXXZ
template void TArray<TTrackScriptDef>::OnHeapReset();
// FUNCTION: SHH 0x10321920 ?Add@?$TArray@UTTrackScriptDef@@@@QAEHABUTTrackScriptDef@@@Z
template int TArray<TTrackScriptDef>::Add(TTrackScriptDef const&);
// FUNCTION: SHH 0x10321ad0 ?At@?$TArray@UTTrackScriptDef@@@@QAEAAUTTrackScriptDef@@H@Z
template TTrackScriptDef& TArray<TTrackScriptDef>::At(int);
// FUNCTION: SHH 0x10321bc0 ?Expand@?$TArray@UTTrackScriptDef@@@@AAEXH@Z
template void TArray<TTrackScriptDef>::Expand(int);
// FUNCTION: SHH 0x10321c60 ?MoveToNewBuffer@?$TArray@UTTrackScriptDef@@@@AAEXXZ
template void TArray<TTrackScriptDef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10321d40 ?SetAllocLength@?$TArray@UTTrackScriptDef@@@@QAEXH@Z
template void TArray<TTrackScriptDef>::SetAllocLength(int);
// FUNCTION: SHH 0x10321f80 ?Allocate@?$TArray@UTTrackScriptDef@@@@CAPAUTTrackScriptDef@@H@Z
template TTrackScriptDef* TArray<TTrackScriptDef>::Allocate(int);
// FUNCTION: SHH 0x10321fd0 ?Erase@?$TArray@UTTrackScriptDef@@@@QAEXPAUTTrackScriptDef@@0@Z
template void TArray<TTrackScriptDef>::Erase(TTrackScriptDef*, TTrackScriptDef*);
