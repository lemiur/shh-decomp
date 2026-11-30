#ifndef AIEVENTS_H
#define AIEVENTS_H

#include "StdDynArray.h"

struct TScriptDef;
struct TAI;
struct TAITriggerBase;
struct TAIConditionProps;
struct TAIEventHandler {
	// vfptr /* +0x000 */, 1-slot vtable
	TAIEventHandler(); // aievents.cpp:383
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, aievents.cpp:388
	void UpdateProperties(); // aievents.cpp:395
	void ExecuteIfValid(TAI* pAI); // aievents.cpp:413
	TArray<TAITriggerBase> m_dTriggers; /* +0x004 */
	bool m_bExecuteOnce; /* +0x024 */
	bool m_bExecuted; /* +0x025 */
protected:
	TArray<TAIConditionProps> m_dConditionProps; /* +0x028 */
}; // sizeof 0x48

#endif
