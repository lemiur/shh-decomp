#include "VariableOperations.h"
#include "ICharacter.h"
#include "InstanceManager.h"
#include "VariableSystem.h"
#include <limits.h>
#include "StdAssert.h"


#include "VariableOperationNames.h"
#include "XMLHeader.h"













INSTANCE_IMPLEMENT(IVariableTest, IEntity) // FUNCTION: SHH 0x10253e30 // FUNCTION: SHH 0x10253e40 // FUNCTION: SHH 0x10253e50 // FUNCTION: SHH 0x10253e60 // FUNCTION: SHH 0x10253e70
INSTANCE_IMPLEMENT(IVariableUpdate, IEntity) // FUNCTION: SHH 0x10253eb0 // FUNCTION: SHH 0x10253ec0 // FUNCTION: SHH 0x10253ed0 // FUNCTION: SHH 0x10253ee0 // FUNCTION: SHH 0x10253ef0














// Starts with no variable chosen.
TUpdateVariable::TUpdateVariable() // FUNCTION: SHH 0x10253f30
{
	m_nTrait = 0;
}
// Deletes the settings of the chosen variable.
TUpdateVariable::~TUpdateVariable() // FUNCTION: SHH 0x10253fa0
{
	delete m_pData;
	m_pData = 0;
	m_nTrait = 0;
}










// Exposes the variable to change and how to change it.
void IVariableUpdate::Prop_Serialize() // FUNCTION: SHH 0x10254060
{
	Parent::Prop_Serialize();
	m_varUpdate.Prop_Serialize(GetClassScriptDef());
}
// Makes the change. A character variable is changed for the character set in the properties.
void IVariableUpdate::Trigger() // FUNCTION: SHH 0x10254090
{
	m_varUpdate.DoUpdate(0);
}

// Saves or loads the properties, then stores the name of the chosen variable.
void IVariableUpdate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x102540b0
{
	Parent::SerializeProperties(aArchive);
	m_varUpdate.UpdateProps();
}



// Settings for changing the given variable. By default the variable is set to a value, without a subject.
TUpdateVariableController::TUpdateVariableController(const TIDString& varName) // FUNCTION: SHH 0x102540e0
	: m_eUpdateAction(UPDATEACTION_Set), m_bValue(false), m_pSubject(0)
{ m_varNameTemp = varName;
}
// Exposes the action, a value of the variable's type and, for a character variable, whose copy to change.
void TUpdateVariableController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254170
{ TVariableDefinition varDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(m_varNameTemp, varDef))
	{
		return;
	}

	pScriptDef->Prop_AddDrp("Action", m_eUpdateAction, 0, s_variableUpdateActionNames, UPDATEACTION_COUNT);

	switch (varDef.m_eType)
	{
	case VARTYPE_Bool:
		pScriptDef->Prop_AddBool("Value", m_bValue, 0); break;
	case VARTYPE_Float:
		pScriptDef->Prop_AddFlt("Value", m_fValue, 0, -1e38f, 1e38f); break;
	case VARTYPE_Int:
		pScriptDef->Prop_AddInt("Value", m_nValue, 0, INT_MIN, INT_MAX); break;
	case VARTYPE_String:
		pScriptDef->Prop_AddStr("Value", m_sValue, 0); break;
	}

	if (!varDef.m_bGlobal)
	{
		pScriptDef->Prop_AddInstPtr("Subject", m_pSubject, 0);
	}
}

// Exposes the choice of one variable, or none, together with the settings for changing it.
void TUpdateVariable::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254330
{	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	pScriptDef->Prop_AddIDStr("___varUpdateHidden", m_varName, 2);

	pScriptDef->Prop_Controller_Begin_("Variable", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TUpdateVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}

// Stores the name of the chosen variable, going by its place in the list. Does nothing if none is chosen.
void TUpdateVariable::UpdateProps() // FUNCTION: SHH 0x10254470
{
	unsigned int nTrait = GetTrait();
	if (nTrait > 0)
	{
		const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();
		const TVariableDefinition& pDef = dVariables[nTrait - 1];
		m_varName = pDef.m_name;
	}
}
// Exposes a list of up to 256 variable changes.
void TUpdateVariableArray::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102544c0
{	pScriptDef->Prop_ControllerList_Begin_("Variable Effects", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(*this), 256, 0, __FILE__, __LINE__);

	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TUpdateVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}

// Does nothing, so the variable names of the entries are not refreshed here.
void TUpdateVariableArray::UpdateProps() // FUNCTION: SHH 0x102545e0
{
}













// Sets, adds to, subtracts from, multiplies or divides the chosen variable, and stores the result. For a
// character variable, pOverrideSubject replaces the character set in the properties, also for later calls.
// Strings and bools can only be set. Always asserts first, because IVariableQuery is meant to be used instead.
void TUpdateVariable::DoUpdate(ICharacter* pOverrideSubject) // FUNCTION: SHH 0x102545f0
{


	ASSERTMSG(FALSE, "IVariableUpdate does not work in FINAL! Switch to IVariableQuery.");

	TUpdateVariableController* pController = GetData();
	if (pController)
	{
		if (pOverrideSubject)
			pController->m_pSubject = pOverrideSubject;
		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(m_varName, varDef))
		{
			if (!varDef.m_bGlobal)
			{
				if (!pController->m_pSubject)
				{












					ASSERTMSG(0, "Invalid ICharacter (subject) associated with UpdateVariable.");
					return;
				}
				if (!TVariableSystem::GetInstance()->GetCharacterVariable(pController->m_pSubject->GetID(), m_varName, varDef))
				{


					ASSERTMSG(0, TErrorString("Unable to retrieve character variable %s.", m_varName.ToCharPtr()));
					return;
				}
			}
			switch (pController->m_eUpdateAction)
			{
			case UPDATEACTION_Set:
				switch (varDef.m_eType)
				{
				case VARTYPE_Bool: varDef.m_bValue = pController->m_bValue; break;
				case VARTYPE_Float: varDef.m_fValue = pController->m_fValue; break;
				case VARTYPE_Int: varDef.m_nValue = pController->m_nValue; break;
				case VARTYPE_String: varDef.m_sValue = pController->m_sValue; break;
				}
				break;
			case UPDATEACTION_Increment:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue += pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue += pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Decrement:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue -= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue -= pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Multiply:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue *= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue *= pController->m_fValue; break;
				}
				break;
			case UPDATEACTION_Divide:
				switch (varDef.m_eType)
				{
				case VARTYPE_Int: varDef.m_nValue /= pController->m_nValue; break;
				case VARTYPE_Float: varDef.m_fValue /= pController->m_fValue; break;
				}
				break;
			}
			if (!varDef.m_bGlobal && pController->m_pSubject)
				TVariableSystem::GetInstance()->UpdateCharacterVariable(pController->m_pSubject->GetID(), varDef);
			else
				TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		}
	}
}





























// Starts with no variable chosen, so there is nothing to test.
TTestVariable::TTestVariable() // FUNCTION: SHH 0x10254af0
{
	m_nTrait = 0;
}
// Does not delete the settings of the chosen variable, unlike TUpdateVariable.
TTestVariable::~TTestVariable() // FUNCTION: SHH 0x10254b60
{
}










// Runs the test but ignores the result, so triggering this object changes nothing.
void IVariableTest::Trigger() // FUNCTION: SHH 0x10254bb0
{
	m_varTest.DoTest(0);
}
// Exposes the variable to test and the condition.
void IVariableTest::Prop_Serialize() // FUNCTION: SHH 0x10254bd0
{
	Parent::Prop_Serialize();
	m_varTest.Prop_Serialize(GetClassScriptDef());
}
// Saves or loads the properties, then stores the name of the variable to test.
void IVariableTest::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10254c00
{
	Parent::SerializeProperties(aArchive);
	m_varTest.UpdateProps();
}
// Exposes the choice of one variable, or none, together with the condition it is tested for.
void TTestVariable::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254c30
{	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	pScriptDef->Prop_AddIDStr("___varTestHidden", m_varName, 2);

	pScriptDef->Prop_Controller_Begin_("Variable", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TTestVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}

// Stores the name of the tested variable, going by its place in the list. Does nothing if none is chosen.
void TTestVariable::UpdateProps() // FUNCTION: SHH 0x10254d80
{
	unsigned int nTrait = GetTrait();
	if (nTrait > 0)
	{
		const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();
		const TVariableDefinition& pDef = dVariables[nTrait - 1];
		m_varName = pDef.m_name;
	}
}
// Exposes a list of up to 256 variable conditions.
void TTestVariableArray::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254dd0
{	pScriptDef->Prop_ControllerList_Begin_("Variable Conditions", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(*this), 256, 0, __FILE__, __LINE__);

	const TArray<TVariableDefinition>& dVariables = TVariableSystem::GetInstance()->GetDefinitionList();

	for (unsigned int iVar = 0; iVar < static_cast<unsigned int>(dVariables.Length()); ++iVar)
	{
		const TVariableDefinition& varDef = dVariables[iVar];
		TTestVariableController controller(varDef.m_name);





		pScriptDef->Prop_Controller_Add_(varDef.m_name.ToCharPtr(), controller, __FILE__, __LINE__);
	}

	pScriptDef->Prop_Controller_End();


}

// Does nothing, so the names of the tested variables are not refreshed here.
void TTestVariableArray::UpdateProps() // FUNCTION: SHH 0x10254ef0
{
}










// Settings for testing the given variable. By default the test is for equality, without a subject.
TTestVariableController::TTestVariableController(const TIDString& varName) // FUNCTION: SHH 0x10254f00
	: m_eOp(TESTOP_EqualTo), m_bTestValue(false), m_pSubject(0)
{ m_varNameTemp = varName;
}
// Exposes the comparison, a value of the variable's type and, for a character variable, whose copy to test.
void TTestVariableController::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10254f90
{ TVariableDefinition varDef;
	if (!TVariableSystem::GetInstance()->GetVariableDefinition(m_varNameTemp, varDef))
	{
		return;
	}

	pScriptDef->Prop_AddDrp("Op", m_eOp, 0, s_variableTestOpNames, sizeof(s_variableTestOpNames) / sizeof(s_variableTestOpNames[0]) - 1);

	switch (varDef.m_eType)
	{
	case VARTYPE_Bool:
		pScriptDef->Prop_AddBool("Value", m_bTestValue, 0); break;
	case VARTYPE_Float:
		pScriptDef->Prop_AddFlt("Value", m_fTestValue, 0, -1e38f, 1e38f); break;
	case VARTYPE_Int:
		pScriptDef->Prop_AddInt("Value", m_nTestValue, 0, INT_MIN, INT_MAX); break;
	case VARTYPE_String:
		pScriptDef->Prop_AddStr("Value", m_sTestValue, 0); break;
	}

	if (!varDef.m_bGlobal)
	{
		pScriptDef->Prop_AddInstPtr("Subject", m_pSubject, 0);
	}
}









// Compares the chosen variable with the set value. "Greater Than" and "Less Than" are also true for equal
// values. Bools and strings can only be tested for being equal or not, and strings ignore case. Returns false
// if the variable cannot be read. Always asserts first, because IVariableQuery is meant to be used instead.
bool TTestVariable::DoTest(ICharacter* pOverrideSubject) // FUNCTION: SHH 0x10255150
{


	ASSERTMSG(FALSE, "IVariableUpdate does not work in FINAL! Switch to IVariableQuery.");



	TTestVariableController* pController = GetData();
	ASSERTMSG(pController, "No controller associated.");

	if (pController)
	{
		if (pOverrideSubject)
			pController->m_pSubject = pOverrideSubject;

		TVariableDefinition varDef;
		if (TVariableSystem::GetInstance()->GetVariableDefinition(m_varName, varDef))
		{
			if (!varDef.m_bGlobal)
			{
				if (!pController->m_pSubject)
				{


					ASSERTMSG(0, "Invalid ICharacter (subject) associated with TestVariable.");
					return false;
				}
				if (!TVariableSystem::GetInstance()->GetCharacterVariable(pController->m_pSubject->GetID(), m_varName, varDef))
				{

					ASSERTMSG(0, TErrorString("Unable to retrieve character variable %s.", m_varName.ToCharPtr()));
					return false;
				}
			}





			switch (pController->m_eOp)
			{


			case TESTOP_GreaterThan:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue >= pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue >= pController->m_fTestValue;
				}
				break;

			case TESTOP_LessThan:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue <= pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue <= pController->m_fTestValue;
				}
				break;

			case TESTOP_EqualTo:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue == pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue == pController->m_fTestValue;
				case VARTYPE_Bool:
					return varDef.m_bValue == pController->m_bTestValue;
				case VARTYPE_String:
					return StrICmp(*varDef.m_sValue, *pController->m_sTestValue) == 0;
				}
				break;

			case TESTOP_NotEqualTo:
				switch (varDef.m_eType)
				{


				case VARTYPE_Int:
					return varDef.m_nValue != pController->m_nTestValue;
				case VARTYPE_Float:
					return varDef.m_fValue != pController->m_fTestValue;
				case VARTYPE_Bool:
					return varDef.m_bValue != pController->m_bTestValue;
				case VARTYPE_String:
					return StrICmp(*varDef.m_sValue, *pController->m_sTestValue) != 0;
				}
				break;
			}
		}
	}

	return false;
}

// FUNCTION: SHH 0x10256080 ??1TUpdateVariableController@@QAE@XZ // Emission depends on the controller destructor instantiation.
// FUNCTION: SHH 0x102560f0 ??1TTestVariableController@@QAE@XZ // Emission depends on the controller destructor instantiation.
// FUNCTION: SHH 0x10256170 ??1?$IInstancePtr@UICharacter@@@@QAE@XZ

// FUNCTION: SHH 0x10256180 ??$Prop_AddInstPtr@UICharacter@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacter@@@@G@Z
// FUNCTION: SHH 0x10256630 ?At@?$TArray@UTVariableDefinition@@@@QBEABUTVariableDefinition@@H@Z

// FUNCTION: SHH 0x10256720 ??$Prop_Controller_Add__@UTUpdateVariableController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTUpdateVariableController@@P6APAXXZP6AXPAX@Z0H@Z // Verify controller registration and sharing.
// FUNCTION: SHH 0x10256820 ??$Prop_Controller_Add__@UTTestVariableController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTTestVariableController@@P6APAXXZP6AXPAX@Z0H@Z // Verify controller registration and sharing.
// FUNCTION: SHH 0x10256dc0 ??_E?$TScriptDefTemplate@UIVariableTest@@@@UAEPAXI@Z // Verify template deleting-destructor emission.
// FUNCTION: SHH 0x10257330 ??_E?$TScriptDefTemplate@UIVariableUpdate@@@@UAEPAXI@Z // Verify template deleting-destructor emission.
// FUNCTION: SHH 0x10256e10 ??_EIVariableTest@@UAEPAXI@Z
// FUNCTION: SHH 0x10257380 ??_EIVariableUpdate@@UAEPAXI@Z

// FUNCTION: SHH 0x10256150 ??1?$TControllerInterface@IUTUpdateVariableController@@@@QAE@XZ

// FUNCTION: SHH 0x10256160 ??1?$TControllerInterface@IUTTestVariableController@@@@QAE@XZ

// FUNCTION: SHH 0x10256240 ?PropConstructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAPAXXZ

// FUNCTION: SHH 0x10256260 ?Destructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAXPAX@Z

// FUNCTION: SHH 0x10256310 ?PropConstructor@?$TControllerItemInterface@UTTestVariableController@@@@SAPAXXZ

// FUNCTION: SHH 0x10256330 ?Destructor@?$TControllerItemInterface@UTTestVariableController@@@@SAXPAX@Z

// FUNCTION: SHH 0x102563e0 ?Constructor@?$TControllerItemInterface@UTUpdateVariableController@@@@SAPAUTUpdateVariableController@@XZ

// FUNCTION: SHH 0x10256510 ?Constructor@?$TControllerItemInterface@UTTestVariableController@@@@SAPAUTTestVariableController@@XZ

// FUNCTION: SHH 0x10256920 ?CreateInstance@?$TScriptDefTemplate@UIVariableTest@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10256aa0 ?GetTypeInfo@?$TScriptDefTemplate@UIVariableTest@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10256ad0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVariableTest@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10256e90 ?CreateInstance@?$TScriptDefTemplate@UIVariableUpdate@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10257010 ?GetTypeInfo@?$TScriptDefTemplate@UIVariableUpdate@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10257040 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVariableUpdate@@@@MAEPAUIInstance@@XZ

