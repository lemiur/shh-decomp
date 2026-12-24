#ifndef VARIABLEOPERATIONS_H
#define VARIABLEOPERATIONS_H

#include "IEntity.h"
#include "IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdString.h"
#include "TProperty.h"

struct ICharacter;

enum EVariableUpdateAction
{
	UPDATEACTION_INVALID = -1,
	UPDATEACTION_Set = 0,
	UPDATEACTION_Increment = 1,
	UPDATEACTION_Decrement = 2,
	UPDATEACTION_Multiply = 3,
	UPDATEACTION_Divide = 4,
	UPDATEACTION_COUNT = 5
};

enum EVariableTestOp
{
	TESTOP_INVALID = -1,
	TESTOP_GreaterThan = 0,
	TESTOP_LessThan = 1,
	TESTOP_EqualTo = 2,
	TESTOP_NotEqualTo = 3
};
// How to change one variable: the action, the value and the character it belongs to.
struct TUpdateVariableController : public TControllerItemInterface<TUpdateVariableController>
{
	unsigned int m_eUpdateAction;
	TIDString m_varNameTemp;
	union
	{
		bool m_bValue;
		float m_fValue;
		int m_nValue;
	};
	TUpdateVariableController() : m_eUpdateAction(UPDATEACTION_Set), m_bValue(false), m_pSubject(0) {} // FUNCTION: SHH 0x10256470 // Verify subject initialization and unwind states.
	TString m_sValue;
	IInstancePtr<ICharacter> m_pSubject;

	TUpdateVariableController(const TIDString& varName);
	void Prop_Serialize(TScriptDef* pScriptDef);
};
// A variable picked in the editor, and the change to make to it.
struct TUpdateVariable : public TControllerInterface<unsigned int, TUpdateVariableController>
{
	TUpdateVariable();
	~TUpdateVariable();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void DoUpdate(ICharacter* pOverrideSubject);
	void UpdateProps();
protected:
	TIDString m_varName;
};
// A list of variable changes.
struct TUpdateVariableArray : public TArray<TUpdateVariable>
{
	void Prop_Serialize(TScriptDef* pScriptDef);
	void UpdateProps();
};


















// An old object that changes a variable when it is triggered. Asserts on use; IVariableQuery replaces it.
struct IVariableUpdate : public IEntity
{
	INSTANCE_DECLARE(IVariableUpdate, IEntity, true) // FUNCTION: SHH 0x10257210 // FUNCTION: SHH 0x10257240 // FUNCTION: SHH 0x102572d0 // FUNCTION: SHH 0x10257300 // FUNCTION: SHH 0x10257320 // Verify PC RTTI and editor flag.
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void SerializeProperties(TArchive& aArchive);
protected:
	TUpdateVariable m_varUpdate;
};
// How to test one variable: the comparison, the value and the character it belongs to.
struct TTestVariableController : public TControllerItemInterface<TTestVariableController>
{
	TIDString m_varNameTemp;
protected:
	unsigned int m_eOp;
	union
	{
		bool m_bTestValue;
		float m_fTestValue;
		int m_nTestValue;
	};
	TString m_sTestValue;
	IInstancePtr<ICharacter> m_pSubject;
public:
	TTestVariableController(const TIDString& varName);
	void Prop_Serialize(TScriptDef* pScriptDef);
	friend struct TTestVariable;



	// Starts as a test for equality, without a variable or a subject.
	TTestVariableController() : m_eOp(TESTOP_EqualTo), m_bTestValue(false), m_pSubject(0) {} // FUNCTION: SHH 0x102565a0 // Verify subject initialization and unwind states.
};
// A variable picked in the editor, and the condition to test it for.
struct TTestVariable : public TControllerInterface<unsigned int, TTestVariableController>
{
	TTestVariable();
	~TTestVariable();
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool DoTest(ICharacter* pOverrideSubject);
	void UpdateProps();
protected:
	TIDString m_varName;
};
// A list of variable conditions.
struct TTestVariableArray : public TArray<TTestVariable>
{
	void Prop_Serialize(TScriptDef* pScriptDef);
	void UpdateProps();
};




















// An old object that tests a variable when it is triggered. Asserts on use; IVariableQuery replaces it.
struct IVariableTest : public IEntity
{
	INSTANCE_DECLARE(IVariableTest, IEntity, true) // FUNCTION: SHH 0x10256ca0 // FUNCTION: SHH 0x10256cd0 // FUNCTION: SHH 0x10256d60 // FUNCTION: SHH 0x10256d90 // FUNCTION: SHH 0x10256db0 // Verify PC RTTI and editor flag.
	virtual void Prop_Serialize();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Trigger();
protected:
	TTestVariable m_varTest;
};

#endif
