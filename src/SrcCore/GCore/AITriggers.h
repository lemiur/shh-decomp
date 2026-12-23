#ifndef AITRIGGERS_H
#define AITRIGGERS_H
#include "VariableOperationNames.h"
#include "TProperty.h"
#include "AIEnumValues.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "AIConfidence.h"
#include "VariableOperations.h"

struct TScriptDef;
struct TAI;
struct IObject;
struct IAIHint;

struct TAITriggerBase : public TControllerInterface<unsigned int,TAITriggerBase> /* +0x4 */ {
	// vfptr /* +0x000 */, 4-slot vtable
	TAITriggerBase() { m_eType = AITRIGGER_INVALID; m_nTrait = 0; m_bTriggerOnce = false; m_bTriggered = false; } // aitriggers.h:38 // FUNCTION: SHH 0x106237d0
	virtual ~TAITriggerBase(); // vtbl slot 0, aitriggers.cpp:33
	virtual void UpdateProperties(); // vtbl slot 1, aitriggers.cpp:53
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 2, aitriggers.cpp:41
	virtual bool Execute(TAI* pAI); // vtbl slot 3, aitriggers.cpp:61
	EAITriggerType m_eType; /* +0x00C */
	bool m_bTriggerOnce; /* +0x010 */
	bool m_bTriggered; /* +0x011 */
}; // sizeof 0x14

// The subclasses from the PDB. TAITrigger_UpdateVariable is not declared yet: it needs
// TUpdateVariable (variableoperations.h, which is not in src).
struct TAITrigger_Standard : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_Standard> /* +0x14 */ {
	TAITrigger_Standard() { m_eType = AITRIGGER_Standard; } // aitriggers.h:54 // FUNCTION: SHH 0x10623840
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:73
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:79
	TArray<IInstancePtr<IObject> > m_dTriggerObjects; /* +0x014 */
	TArray<IInstancePtr<IObject> > m_dUnTriggerObjects; /* +0x034 */
}; // sizeof 0x54

struct TAITrigger_Ghosting : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_Ghosting> /* +0x14 */ {
	TAITrigger_Ghosting() { m_eType = AITRIGGER_Ghosting; } // aitriggers.h:70 // FUNCTION: SHH 0x10623a40
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:99
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:105
	TArray<IInstancePtr<IObject> > m_dGhostObjects; /* +0x014 */
	TArray<IInstancePtr<IObject> > m_dUnGhostObjects; /* +0x034 */
}; // sizeof 0x54

struct TAITrigger_UpdateVariable : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_UpdateVariable> /* +0x14 */ {
	TAITrigger_UpdateVariable() { m_eType = AITRIGGER_UpdateVariable; }
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:124
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:129
	virtual void UpdateProperties(); // override, aitriggers.cpp:139
	TUpdateVariable m_varUpdate; /* +0x014 */
}; // sizeof 0x28

struct TAITrigger_Command : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_Command> /* +0x14 */ {
	TAITrigger_Command();
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:145
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:155
	virtual void UpdateProperties(); // override, aitriggers.cpp:150
}; // sizeof 0x14

struct TAITrigger_Confidence : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_Confidence> /* +0x14 */ {
	TAITrigger_Confidence() { m_eType = AITRIGGER_Confidence; } // aitriggers.h:117 // FUNCTION: SHH 0x10623c40
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:164
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:169
	TEventConfidenceEffect m_effect; /* +0x014 */
}; // sizeof 0x30

struct TAITrigger_HintList : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_HintList> /* +0x14 */ {
	TAITrigger_HintList() : m_eListMode(FurthestFromEnemy), m_bClearKnowledgeOfEnemy(false) { m_eType = AITRIGGER_HintList; } // aitriggers.h:133 // FUNCTION: SHH 0x10623de0
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:179
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:188
	enum EListMode {
		FurthestFromEnemy = 0,
		FurthestFromNPC = 1,
		ClosestToEnemy = 2,
		ClosestToNPC = 3,
		Random = 4,
	}; // sizeof 0x4
	TArray<IInstancePtr<IAIHint> > m_dHintList; /* +0x014 */
	unsigned int m_eListMode; /* +0x034 */
	bool m_bClearKnowledgeOfEnemy; /* +0x038 */
}; // sizeof 0x3C

struct TAITrigger_Script : public TAITriggerBase /* +0x0 */, public TControllerItemInterface<TAITrigger_Script> /* +0x14 */ {
	TAITrigger_Script() {} // aitriggers.h:158 // FUNCTION: SHH 0x106251f0
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aitriggers.cpp:283
	virtual bool Execute(TAI* pAI); // override, aitriggers.cpp:288
	TString m_functionName; /* +0x014 */
}; // sizeof 0x18

#endif
