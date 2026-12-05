#ifndef AICONDITIONS_H
#define AICONDITIONS_H

#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "TProperty.h"
#include "IInstancePtr.hpp"
#include "AIEnumValues.h"
#include "VariableOperations.h"

struct TAI;
struct TScriptDef;
struct IObject;
struct TAIConditionControllerBase;

struct TAIConditionBase {
	TAIConditionBase() : m_eType(AICONDITION_INVALID), m_pfnEvaluator(0) {} // aiconditions.h:147
	const TIDString& GetName() { return m_conditionName; } // aiconditions.h:149
	EAIConditionType GetType() { return m_eType; } // aiconditions.h:150
	void* GetEvaluator() { return m_pfnEvaluator; } // aiconditions.h:151
protected:
	TIDString m_conditionName; /* +0x000 */
	EAIConditionType m_eType; /* +0x00C */
	void* m_pfnEvaluator; /* +0x010 */
}; // sizeof 0x14

struct TAIConditionControllerBase {
	// vfptr /* +0x000 */, 2-slot vtable
	TAIConditionControllerBase() : m_eControllerType(AICONDITIONCONTROLLER_INVALID), m_szConditionDesc(0) {} // aiconditions.h:88
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, aiconditions.cpp:49
	virtual void UpdateProps() {} // vtbl slot 1, aiconditions.h:90 // FUNCTION: SHH 0x10622f20
	EAIConditionControllerType m_eControllerType; /* +0x004 */
	int m_conditionHash; /* +0x008 */
	char* m_szConditionDesc; /* +0x00C */
	struct TAIConditionArg {
		TAIConditionArg() : m_eArgumentType(0), m_nValue(0), m_pValue(0) {} // aiconditions.h:100
		EAIConditionArgType GetType() { return (EAIConditionArgType)m_eArgumentType; }
		const TString& GetAsString() { return m_sValue; } // aiconditions.h:104
		float GetAsFloat() { return m_fValue; } // aiconditions.h:105
		bool GetAsBool() { return m_bValue; }
		int GetAsSint() { return m_nValue; }
		IObject* GetAsInstPtr() { return m_pValue.GetPtr(); } // aiconditions.h:108
		int m_eArgumentType; /* +0x000 */
		union {
			float m_fValue; /* +0x004 */
			bool m_bValue; /* +0x004 */
			int m_nValue; /* +0x004 */
		};
		TString m_sValue; /* +0x008 */
		IInstancePtr<IObject> m_pValue; /* +0x00C */
		void Prop_Serialize(TScriptDef* pScriptDef); // aiconditions.cpp:55
	}; // sizeof 0x10
	TArray<TAIConditionControllerBase::TAIConditionArg> m_dArguments; /* +0x010 */
}; // sizeof 0x30









































































struct TAIConditionProps : public TControllerInterface<unsigned int,TAIConditionControllerBase> /* +0x4 */ {
	// vfptr /* +0x000 */, 3-slot vtable
	TAIConditionProps() { m_nTrait = 0; } // aiconditions.h:129
	virtual ~TAIConditionProps(); // vtbl slot 0, aiconditions.cpp:30
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 1, aiconditions.cpp:38
	virtual void UpdateProps(); // vtbl slot 2, aiconditions.h:133
	unsigned int GetConditionID() const { ASSERT(GetData()); return GetData()->m_conditionHash; } // aiconditions.h:135 // FUNCTION: SHH 0x106240e0
}; // sizeof 0xC

struct TAIConditionController_Bool : public TAIConditionControllerBase /* +0x0 */ {
	typedef TAIConditionControllerBase Parent;
	TAIConditionController_Bool() : m_bValue(true) { m_eControllerType = AICONDITIONCONTROLLER_Bool; } // aiconditions.h:169 // FUNCTION: SHH 0x106231e0
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aiconditions.cpp:84
	bool m_bValue; /* +0x030 */
}; // sizeof 0x34

struct TAIConditionController_Float : public TAIConditionControllerBase /* +0x0 */ {
	typedef TAIConditionControllerBase Parent;
	TAIConditionController_Float() : m_eOp(0), m_fValue(0.0f) { m_eControllerType = AICONDITIONCONTROLLER_Float; } // aiconditions.h:185 // FUNCTION: SHH 0x10623070
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aiconditions.cpp:100
	unsigned int m_eOp; /* +0x030 */
	float m_fValue; /* +0x034 */
}; // sizeof 0x38

struct TAIConditionController_Var : public TAIConditionControllerBase /* +0x0 */ {
	typedef TAIConditionControllerBase Parent;
	TAIConditionController_Var() { m_eControllerType = AICONDITIONCONTROLLER_Var; } // aiconditions.h:201 // FUNCTION: SHH 0x10622e70
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aiconditions.cpp:117
	virtual void UpdateProps(); // override, aiconditions.cpp:124
	TTestVariable m_variable; /* +0x030 */
}; // sizeof 0x44

#endif
