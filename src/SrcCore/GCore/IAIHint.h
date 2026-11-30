#ifndef IAIHINT_H
#define IAIHINT_H

struct TScriptDef;
struct TAIHintDependencyInfo {
	// vfptr /* +0x000 */, 2-slot vtable
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, iaihint.h:54
	virtual void UpdateProperties(); // vtbl slot 1, iaihint.h:55
}; // sizeof 0x4

#endif
