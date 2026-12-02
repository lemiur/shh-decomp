#ifndef AICONDITIONS_H
#define AICONDITIONS_H

#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "TProperty.h"
#include "IInstancePtr.hpp"
#include "AIEnumValues.h"

struct TAI;
struct TScriptDef;
struct IObject;
struct TAIConditionControllerBase;

struct TAIConditionBase {
	TAIConditionBase(); // aiconditions.h:147
	const TIDString& GetName(); // aiconditions.h:149
	EAIConditionType GetType(); // aiconditions.h:150
	void* GetEvaluator(); // aiconditions.h:151
protected:
	TIDString m_conditionName; /* +0x000 */
	EAIConditionType m_eType; /* +0x00C */
	void* m_pfnEvaluator; /* +0x010 */
}; // sizeof 0x14

struct TAIConditionControllerBase {
	// vfptr /* +0x000 */, 2-slot vtable
	TAIConditionControllerBase(); // aiconditions.h:88
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, aiconditions.cpp:49
	virtual void UpdateProps(); // vtbl slot 1, aiconditions.h:90
	EAIConditionControllerType m_eControllerType; /* +0x004 */
	int m_conditionHash; /* +0x008 */
	char* m_szConditionDesc; /* +0x00C */
	struct TAIConditionArg {
		TAIConditionArg() : m_eArgumentType(0), m_nValue(0), m_pValue(0) {} // aiconditions.h:100
		EAIConditionArgType GetType();
		const TString& GetAsString(); // aiconditions.h:104
		float GetAsFloat(); // aiconditions.h:105
		bool GetAsBool();
		int GetAsSint();
		IObject* GetAsInstPtr(); // aiconditions.h:108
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
	TAIConditionProps() {} // aiconditions.h:129
	virtual ~TAIConditionProps(); // vtbl slot 0, aiconditions.cpp:30
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 1, aiconditions.cpp:38
	virtual void UpdateProps(); // vtbl slot 2, aiconditions.h:133
	unsigned int GetConditionID() const; // aiconditions.h:135
}; // sizeof 0xC

struct TAIConditionController_Bool : public TAIConditionControllerBase /* +0x0 */ {
	typedef TAIConditionControllerBase Parent;
	TAIConditionController_Bool(); // aiconditions.h:169
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aiconditions.cpp:84
	bool m_bValue; /* +0x030 */
}; // sizeof 0x34

struct TAIConditionController_Float : public TAIConditionControllerBase /* +0x0 */ {
	typedef TAIConditionControllerBase Parent;
	TAIConditionController_Float(); // aiconditions.h:185
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, aiconditions.cpp:100
	unsigned int m_eOp; /* +0x030 */
	float m_fValue; /* +0x034 */
}; // sizeof 0x38

#endif
