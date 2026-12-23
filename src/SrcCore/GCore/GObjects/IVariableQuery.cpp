#include "Slayer\standard\TPropertySystem.h"
#include "IVariableQuery.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "VariableOperationNames.h"
INSTANCE_IMPLEMENT(IVariableQuery, IEntity) // FUNCTION: SHH 0x1084ceb0 // FUNCTION: SHH 0x1084cec0 // FUNCTION: SHH 0x1084ced0 // FUNCTION: SHH 0x1084cee0 // FUNCTION: SHH 0x1084cef0
// include: c:\slayer\PC

TArray<TString> IVariableQuery::s_dVariable1Array;
#include <limits.h>
#include "../VariableSystem.h"
#include "TInstRenderData.h"

// Query mode values follow the retail registration table.
enum
{
	QUERY_SET_CONSTANT,
	QUERY_SET_VARIABLE,
	QUERY_TEST_CONSTANT,
	QUERY_TEST_VARIABLE,
	QUERY_MATH_CONSTANT,
	QUERY_MATH_VARIABLE,
	QUERY_RANDOM
};

// GLOBAL: SHH 0x118e93f8
const char* g_QueryTypeString[] =
{
	"Set to constant", "Set to variable",
	"Test against constant", "Test against variable",
	"Math with constant", "Math with variable", "Set to random"
};
// GLOBAL: SHH 0x118e9414
const char* g_OperationString[] =
{
	"Less than or equal to", "Greater than or equal to",
	"Less than", "Greater than", "Equal to", "Not equal to", NULL
};
// GLOBAL: SHH 0x118e9430
const char* g_MathWithConstantString[] =
{
	"Increment", "Decrement", "Add", "Subtract", "Multiply", NULL
};
const unsigned short VARIABLE_TYPE_READ_ONLY = 0x10;
// The query editor refreshes its controls when the variable or mode changes.
const unsigned short VARIABLE_QUERY_EDITOR_TYPE = 0x102;
const char* g_RandString[] = { "Rand", 0 }; // GLOBAL: SHH 0x118e9448

































































// Stores the query's bool constant in the variable. The next two functions do the same for int and float
// variables.
void BoolSetBoolConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_bValue = pVariableQuery->GetBoolConstant(); } // FUNCTION: SHH 0x1084cf30
void IntSetIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_nValue = pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084cf50
void FloatSetFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_fValue = pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084cf70


















// Copies the value of the second bool variable to the first. The next functions do the same for int and float
// variables in all combinations; a float loses its fraction when it is copied to an int.
void BoolSetBool(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_bValue = pVariable2->m_bValue; } // FUNCTION: SHH 0x1084cfa0
void IntSetInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue = pVariable2->m_nValue; } // FUNCTION: SHH 0x1084cfc0
void IntSetFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue = static_cast<int>(pVariable2->m_fValue); } // FUNCTION: SHH 0x1084cfe0
void FloatSetInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue = static_cast<float>(pVariable2->m_nValue); } // FUNCTION: SHH 0x1084d000
void FloatSetFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue = pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d020
































// Returns true if the bool variable equals the query's constant.
bool BoolEqualBoolConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_bValue == pVariableQuery->GetBoolConstant(); } // FUNCTION: SHH 0x1084d040
bool BoolNotEqualBoolConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_bValue != pVariableQuery->GetBoolConstant(); } // FUNCTION: SHH 0x1084d070

// Returns true if the int variable is at most the query's int constant. The next functions make the other five
// comparisons.
bool IntLesserThanOrEqualIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue <= pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d0a0
bool IntGreaterThanOrEqualIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue >= pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d0d0
bool IntLessThanIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue < pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d100
bool IntGreaterThanIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue > pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d130
bool IntEqualIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue == pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d160
bool IntNotEqualIntConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_nValue != pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d190

// Returns true if the float variable is at most the query's float constant. The next functions make the other
// five comparisons.
bool FloatLesserThanOrEqualFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue <= pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d1c0
bool FloatGreaterThanOrEqualFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue >= pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d200
bool FloatLessThanFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue < pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d240
bool FloatGreaterThanFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue > pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d280
bool FloatEqualFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue == pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d2c0
bool FloatNotEqualFloatConstant(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { return pVariable1->m_fValue != pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d310









































// Returns true if both bool variables have the same value.
bool BoolEqualBool(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_bValue == pVariable2->m_bValue; } // FUNCTION: SHH 0x1084d360
bool BoolNotEqualBool(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_bValue != pVariable2->m_bValue; } // FUNCTION: SHH 0x1084d380

// Returns true if the first int variable is at most the second. The next functions make the other five
// comparisons.
bool IntLesserThanOrEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue <= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d3a0
bool IntGreaterThanOrEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue >= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d3c0
bool IntLessThanInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue < pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d3e0
bool IntGreaterThanInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue > pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d400
bool IntEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue == pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d420
bool IntNotEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue != pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d440

// Returns true if the int variable is at most the float variable. The other five comparisons follow.
bool IntLesserThanOrEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue <= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d460
bool IntGreaterThanOrEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue >= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d4a0
bool IntLessThanFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue < pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d4e0
bool IntGreaterThanFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue > pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d520
bool IntEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue == pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d560
bool IntNotEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_nValue != pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d5a0

// Returns true if the first float variable is at most the second. The other five comparisons follow.
bool FloatLesserThanOrEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue <= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d5e0
bool FloatGreaterThanOrEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue >= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d620
bool FloatLessThanFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue < pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d660
bool FloatGreaterThanFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue > pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d6a0
bool FloatEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue == pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d6e0
bool FloatNotEqualFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue != pVariable2->m_fValue; } // FUNCTION: SHH 0x1084d720

// Returns true if the float variable is at most the int variable. The other five comparisons follow.
bool FloatLesserThanOrEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue <= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d760
bool FloatGreaterThanOrEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue >= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d7a0
bool FloatLessThanInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue < pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d7e0
bool FloatGreaterThanInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue > pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d820
bool FloatEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue == pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d860
bool FloatNotEqualInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { return pVariable1->m_fValue != pVariable2->m_nValue; } // FUNCTION: SHH 0x1084d8a0







































































































// Adds 1 to the int variable. The query's constant is not used.
void IncrementInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery*) { ++pVariable1->m_nValue; } // FUNCTION: SHH 0x1084d8e0
void DecrementInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery*) { --pVariable1->m_nValue; } // FUNCTION: SHH 0x1084d900
// Adds 1 to the float variable. The query's constant is not used.
void IncrementFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery*) { ++pVariable1->m_fValue; } // FUNCTION: SHH 0x1084d920
void DecrementFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery*) { --pVariable1->m_fValue; } // FUNCTION: SHH 0x1084d950
// Adds the query's int constant to the variable.
void AddInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_nValue += pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d980
void AddFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_fValue += pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084d9a0
// Subtracts the query's int constant from the variable.
void SubtractInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_nValue -= pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084d9e0
void SubtractFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_fValue -= pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084da00
// Multiplies the variable by the query's int constant.
void MultiplyInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_nValue *= pVariableQuery->GetIntConstant(); } // FUNCTION: SHH 0x1084da40
void MultiplyFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_fValue *= pVariableQuery->GetFloatConstant(); } // FUNCTION: SHH 0x1084da70
































// Adds the second int variable to the first. The next functions subtract and multiply, and take a float as the
// second variable; the result is then cut off to an int.
void AddIntWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue += pVariable2->m_nValue; } // FUNCTION: SHH 0x1084dab0
void AddIntWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue += pVariable2->m_fValue; } // FUNCTION: SHH 0x1084dad0
void SubtractIntWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue -= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084daf0
void SubtractIntWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue -= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084db10
void MultiplyIntWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue *= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084db30
void MultiplyIntWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_nValue *= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084db50
// Adds the int variable to the float variable. The next functions make the other changes to a float variable.
void AddFloatWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue += pVariable2->m_nValue; } // FUNCTION: SHH 0x1084db70
void AddFloatWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue += pVariable2->m_fValue; } // FUNCTION: SHH 0x1084dba0
void SubtractFloatWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue -= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084dbd0
void SubtractFloatWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue -= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084dc00
void MultiplyFloatWithInt(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue *= pVariable2->m_nValue; } // FUNCTION: SHH 0x1084dc30
void MultiplyFloatWithFloat(TVariableDefinition* pVariable1, TVariableDefinition* pVariable2) { pVariable1->m_fValue *= pVariable2->m_fValue; } // FUNCTION: SHH 0x1084dc60

























































































// Sets the bool variable to true or false at random, with equal chance.
void RandBool(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery*) { pVariable1->m_bValue = TGO::RandInt(2) == 1; } // FUNCTION: SHH 0x1084dc90
void RandInt(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_nValue = static_cast<int>(TGO::RandInRange(pVariableQuery->GetFloatConstant(), pVariableQuery->GetFloatConstant2())); } // FUNCTION: SHH 0x1084dcb0
void RandFloat(TVariableDefinition* pVariable1, IVariableQuery::TVariableQuery* pVariableQuery) { pVariable1->m_fValue = TGO::RandInRange(pVariableQuery->GetFloatConstant(), pVariableQuery->GetFloatConstant2()); } // FUNCTION: SHH 0x1084dd00

void (*g_SetToConstantFunc[3])(TVariableDefinition*, IVariableQuery::TVariableQuery*) = { BoolSetBoolConstant, IntSetIntConstant, FloatSetFloatConstant }; // GLOBAL: SHH 0x118e9450
void (*g_SetToVariableFunc[3][3])(TVariableDefinition*, TVariableDefinition*) = { { BoolSetBool, 0, 0 }, { 0, IntSetInt, IntSetFloat }, { 0, FloatSetInt, FloatSetFloat } }; // GLOBAL: SHH 0x118e945c
bool (*g_TestAgainstConstantFunc[3][6])(TVariableDefinition*, IVariableQuery::TVariableQuery*) = { { 0, 0, 0, 0, BoolEqualBoolConstant, BoolNotEqualBoolConstant }, { IntLesserThanOrEqualIntConstant, IntGreaterThanOrEqualIntConstant, IntLessThanIntConstant, IntGreaterThanIntConstant, IntEqualIntConstant, IntNotEqualIntConstant }, { FloatLesserThanOrEqualFloatConstant, FloatGreaterThanOrEqualFloatConstant, FloatLessThanFloatConstant, FloatGreaterThanFloatConstant, FloatEqualFloatConstant, FloatNotEqualFloatConstant } }; // GLOBAL: SHH 0x118e9480
bool (*g_TestAgainstVariable[3][3][6])(TVariableDefinition*, TVariableDefinition*) = // GLOBAL: SHH 0x118e94c8
{
	{ { 0, 0, 0, 0, BoolEqualBool, BoolNotEqualBool }, { 0 }, { 0 } },
	{ { 0 }, { IntLesserThanOrEqualInt, IntGreaterThanOrEqualInt, IntLessThanInt, IntGreaterThanInt, IntEqualInt, IntNotEqualInt }, { IntLesserThanOrEqualFloat, IntGreaterThanOrEqualFloat, IntLessThanFloat, IntGreaterThanFloat, IntEqualFloat, IntNotEqualFloat } },
	{ { 0 }, { FloatLesserThanOrEqualInt, FloatGreaterThanOrEqualInt, FloatLessThanInt, FloatGreaterThanInt, FloatEqualInt, FloatNotEqualInt }, { FloatLesserThanOrEqualFloat, FloatGreaterThanOrEqualFloat, FloatLessThanFloat, FloatGreaterThanFloat, FloatEqualFloat, FloatNotEqualFloat } }
};
void (*g_MathWithConstantFunc[3][5])(TVariableDefinition*, IVariableQuery::TVariableQuery*) = { { 0 }, { IncrementInt, DecrementInt, AddInt, SubtractInt, MultiplyInt }, { IncrementFloat, DecrementFloat, AddFloat, SubtractFloat, MultiplyFloat } }; // GLOBAL: SHH 0x118e95a0
void (*g_RandFuncs[3])(TVariableDefinition*, IVariableQuery::TVariableQuery*) = { RandBool, RandInt, RandFloat }; // GLOBAL: SHH 0x118e95dc
void (*g_MathWithVariableFunc[3][3][5])(TVariableDefinition*, TVariableDefinition*) = // GLOBAL: SHH 0x118e95e8
{
	{ { 0 }, { 0 }, { 0 } },
	{ { 0 }, { 0, 0, AddIntWithInt, SubtractIntWithInt, MultiplyIntWithInt }, { 0, 0, AddIntWithFloat, SubtractIntWithFloat, MultiplyIntWithFloat } },
	{ { 0 }, { 0, 0, AddFloatWithInt, SubtractFloatWithInt, MultiplyIntWithInt }, { 0, 0, AddFloatWithFloat, SubtractFloatWithFloat, MultiplyFloatWithFloat } } }; // R36: retail's float-with-int multiply slot holds MultiplyIntWithInt
IVariableQuery::IVariableQuery() // FUNCTION: SHH 0x1084dd40
{
	if (TGO::RunningEditor() && s_dVariable1Array.IsEmpty())
		s_dVariable1Array.Add("None");
}




// Nothing to release beyond the members.
IVariableQuery::~IVariableQuery() // FUNCTION: SHH 0x1084ddf0
{
}




// Returns the name of the sprite that marks this object in the editor.
const char* IVariableQuery::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x1084de50
{
	return "variablequery";
}



// Refreshes the list of variables that the editor offers for "Variable 1", which all queries share, and then
// the choices and lines of each query.
void IVariableQuery::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1084de60
{
	const TArray<TVariableDefinition>& dDefList = TVariableSystem::GetInstance()->GetDefinitionList();
	if (!dDefList.IsEmpty())
	{
		s_dVariable1Array.Reset();
		s_dVariable1Array.SetLength(dDefList.Length(), TString());
		for (int i = 0, len = dDefList.Length(); i < len; i++)
		{
			const TVariableDefinition& def = dDefList.At(i);
			s_dVariable1Array[i].Set("%s, %s", *def.m_name.ToString(), TVariableDefinition::VarTypeEnumToName(def.m_eType));
		}
	}
	if (s_dVariable1Array.IsEmpty())
		s_dVariable1Array.Add("none");
	for (int i = 0, len = m_dQueries.Length(); i < len; i++)
		m_dQueries.At(i).SlayEd_QueryDrawInfo(this, dList);
	Parent::SlayEd_QueryDrawInfo(dList);
}


















// Exposes the list of up to 256 queries.
void IVariableQuery::Prop_Serialize() // FUNCTION: SHH 0x1084e060
{
	Parent::Prop_Serialize();
	GetScriptDef()->Prop_AddGrpList_("Queries", m_dQueries, 256, 0, __FILE__, __LINE__);
}









// Prepares all queries, so that Trigger() can run them.
bool IVariableQuery::Init() // FUNCTION: SHH 0x1084e0d0
{
	if (!Parent::Init())
		return false;

	for (int i = 0, nQueries = m_dQueries.Length(); i < nQueries; ++i)
		m_dQueries.At(i).Init(this);

	return true;
}




// Runs all queries in the order of the list.
void IVariableQuery::Trigger() // FUNCTION: SHH 0x1084e140
{
	for (int i = 0, nQueries = m_dQueries.Length(); i < nQueries; ++i)
		m_dQueries.At(i).Trigger();
}


















// Starts as "Set to constant" with the constants true, 0 and 0.0, and without a variable.
IVariableQuery::TVariableQuery::TVariableQuery() // FUNCTION: SHH 0x1084e190
	: m_VariableQueryType(0), m_OperationType(0), m_VariableType(0), m_BoolConstant(true), m_IntConstant(0), m_FloatConstant(0.0f)
{
	m_dVariable2Array.Add("None");
	m_dOperationArray.Add("None");
}



// Nothing to release beyond the members.
IVariableQuery::TVariableQuery::~TVariableQuery() // FUNCTION: SHH 0x1084e2f0
{
}

// Refreshes what the editor offers for this query: the operations that suit the type of variable 1 and the
// variables that it can be combined with. For a test, also shows green lines to the objects triggered on true
// and blue lines to those triggered on false.
void IVariableQuery::TVariableQuery::SlayEd_QueryDrawInfo(IVariableQuery* pVariableQuery, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1084e3b0
{
	char szName[256];
	const TArray<TVariableDefinition>& dDefList = TVariableSystem::GetInstance()->GetDefinitionList();
	m_VariableType = 0;
	if (!m_Variable1.IsEmpty())
	{
		int StringLength = StrChr(*m_Variable1, ',') - *m_Variable1;
		StrNCpy(szName, *m_Variable1, StringLength);
		szName[StringLength] = '\0';
		m_Variable1ID = TIDString(szName);
		for (int i = 0, len = dDefList.Length(); i < len; i++)
		{
			const TVariableDefinition& def = dDefList.At(i);
			if (def.m_name == m_Variable1ID)
				m_VariableType = def.m_eType;
		}
	}

	{
		m_dOperationArray.Reset();
		switch (m_VariableQueryType)
		{
		case QUERY_SET_CONSTANT:
		case QUERY_SET_VARIABLE:
			break;
		case QUERY_TEST_CONSTANT:
		case QUERY_TEST_VARIABLE:
			for (int i = 0, len = m_dTriggerListOnTrue.Length(); i < len; i++)
				dList.Add(new TInstRenderDataLink(pVariableQuery, m_dTriggerListOnTrue[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
			for (int i = 0, len = m_dTriggerListOnFalse.Length(); i < len; i++)
				dList.Add(new TInstRenderDataLink(pVariableQuery, m_dTriggerListOnFalse[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
			switch (m_VariableType)
			{
			case VARTYPE_INVALID:
				m_dOperationArray.Add("None");
				break;
			case VARTYPE_Bool:
				m_dOperationArray.Add(g_OperationString[4]);
				m_dOperationArray.Add(g_OperationString[5]);
				break;
			case VARTYPE_Int:
				m_dOperationArray.Add(g_OperationString[0]);
				m_dOperationArray.Add(g_OperationString[1]);
				m_dOperationArray.Add(g_OperationString[2]);
				m_dOperationArray.Add(g_OperationString[3]);
				m_dOperationArray.Add(g_OperationString[4]);
				m_dOperationArray.Add(g_OperationString[5]);
				break;
			case VARTYPE_Float:
				m_dOperationArray.Add(g_OperationString[0]);
				m_dOperationArray.Add(g_OperationString[1]);
				m_dOperationArray.Add(g_OperationString[2]);
				m_dOperationArray.Add(g_OperationString[3]);
				m_dOperationArray.Add(g_OperationString[4]);
				m_dOperationArray.Add(g_OperationString[5]);
				break;
			}
			break;
		case QUERY_MATH_CONSTANT:
			if (m_VariableType != VARTYPE_Bool)
			{
				m_dOperationArray.Add(g_MathWithConstantString[0]);
				m_dOperationArray.Add(g_MathWithConstantString[1]);
				m_dOperationArray.Add(g_MathWithConstantString[2]);
				m_dOperationArray.Add(g_MathWithConstantString[3]);
				m_dOperationArray.Add(g_MathWithConstantString[4]);
			}
			break;
		case QUERY_MATH_VARIABLE:
			if (m_VariableType != VARTYPE_Bool)
			{
				m_dOperationArray.Add(g_MathWithConstantString[2]);
				m_dOperationArray.Add(g_MathWithConstantString[3]);
				m_dOperationArray.Add(g_MathWithConstantString[4]);
			}
			break;
		}

		if (m_dOperationArray.IsEmpty())
			m_dOperationArray.Add("none");

		bool bFound = false;
		for (int i = 0, len = m_dOperationArray.Length(); i < len; i++)
		{
			if (m_dOperationArray[i] == m_OperationTypeString)
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
			m_OperationTypeString = m_dOperationArray.At(0);
	}

	m_dVariable2Array.Reset();
	if (m_VariableType != VARTYPE_INVALID)
	{
		for (int i = 0, len = dDefList.Length(); i < len; i++)
		{
			const TVariableDefinition& def = dDefList.At(i);
			if (m_VariableType == VARTYPE_Bool && def.m_eType == VARTYPE_Bool)
				m_dVariable2Array.Add(TString("%s, %s", *def.m_name.ToString(), TVariableDefinition::VarTypeEnumToName(def.m_eType)));
			else if ((m_VariableType == VARTYPE_Int || m_VariableType == VARTYPE_Float) && (def.m_eType == VARTYPE_Int || def.m_eType == VARTYPE_Float))
				m_dVariable2Array.Add(TString("%s, %s", *def.m_name.ToString(), TVariableDefinition::VarTypeEnumToName(def.m_eType)));
		}
	}
	if (m_dVariable2Array.IsEmpty())
		m_dVariable2Array.Add("none");
}

















































// Exposes variable 1, the query type and the settings for each query type.
void IVariableQuery::TVariableQuery::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084f4b0
{
	TProperty* pProp = 0;

	if (TGO::RunningEditor())
	{
		pProp = pScriptDef->Prop_AddDynDrpStr("Variable 1", m_Variable1, 0, s_dVariable1Array);
		pProp->nSlayEdPropType = VARIABLE_QUERY_EDITOR_TYPE;
		pProp->SetHelpText("The first variable in the test. If \"none\" is listed then gameinfo/variables.xml is empty or doesn't exist.");
	}
	else
		pProp = pScriptDef->Prop_AddStr("Variable 1", m_Variable1, 0);



	pProp = pScriptDef->Prop_AddFltrGrpBegin_("Query Type", m_VariableQueryType, 0, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->nSlayEdPropType = VARIABLE_QUERY_EDITOR_TYPE;
		Prop_Serialize_SetToConstant(pScriptDef);
		Prop_Serialize_SetToVariable(pScriptDef);
		Prop_Serialize_TestAgainstConstant(pScriptDef);
		Prop_Serialize_TestAgainstVariable(pScriptDef);
		Prop_Serialize_MathWithConstant(pScriptDef);
		Prop_Serialize_MathWithVariable(pScriptDef);
		Prop_Serialize_Random(pScriptDef);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}





// Exposes the constant that variable 1 is set to: a bool, int or float, depending on the variable's type.
void IVariableQuery::TVariableQuery::Prop_Serialize_SetToConstant(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084f5d0
{

	TProperty* pProp = 0;
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_SET_CONSTANT]);


	pProp = pScriptDef->Prop_AddFltrGrpBegin_("Constant Set Type", m_VariableType, VARIABLE_TYPE_READ_ONLY, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->SetHelpText("This is set automatically depending on the type of Variable 1.");
		pScriptDef->Prop_AddFltrGrp_Label("Bool");
		pScriptDef->Prop_AddBool("Bool Constant", m_BoolConstant, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Int");
		pScriptDef->Prop_AddInt("Int Constant", m_IntConstant, 0, INT_MIN, INT_MAX);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Constant", m_FloatConstant, 0, -1e38f, 1e38f);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}




// Exposes the variable whose value is copied to variable 1. The editor offers a list of the variables that fit.
void IVariableQuery::TVariableQuery::Prop_Serialize_SetToVariable(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084f700
{
	TProperty* pProp = 0;

	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_SET_VARIABLE]);


	if (TGO::RunningEditor())

		pProp = pScriptDef->Prop_AddDataDrpStr("Variable to set to", m_Variable2, 0, m_dVariable2Array);
	else
		pProp = pScriptDef->Prop_AddStr("Variable to set to", m_Variable2, 0);

	pProp->SetHelpText("The second variable in the test. If \"none\" is listed then gameinfo/variables.xml is empty or doesn't exist or there are no variables compatible with the current tests selected.");



}




// Exposes the comparison, the constant to compare variable 1 with, and the objects to trigger when the result
// is true or false.
void IVariableQuery::TVariableQuery::Prop_Serialize_TestAgainstConstant(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084f790
{

	TProperty* pProp = 0;
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_TEST_CONSTANT]);


	pScriptDef->Prop_AddDataDrpStr("Constant Op", m_OperationTypeString, 0, m_dOperationArray);


	pProp = pScriptDef->Prop_AddFltrGrpBegin_("Constant Test Type", m_VariableType, VARIABLE_TYPE_READ_ONLY, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->SetHelpText("This is set automatically depending on the type of Variable 1.");
		pScriptDef->Prop_AddFltrGrp_Label("Bool");
		pScriptDef->Prop_AddBool("Bool Constant", m_BoolConstant, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Int");
		pScriptDef->Prop_AddInt("Int Constant", m_IntConstant, 0, INT_MIN, INT_MAX);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Constant", m_FloatConstant, 0, -1e38f, 1e38f);

		pScriptDef->Prop_AddFltrGrp_End();
	}
	pProp = pScriptDef->Prop_AddInstPtrList("Trigger when true", m_dTriggerListOnTrue, 256, 0);
	pProp->SetHelpText("This list gets triggered if the boolean test is TRUE.");

	pProp = pScriptDef->Prop_AddInstPtrList("Trigger when false", m_dTriggerListOnFalse, 256, 0);
	pProp->SetHelpText("This list gets triggered if the boolean test is FALSE.");
}




// Exposes the comparison, the variable to compare variable 1 with, and the objects to trigger when the result
// is true or false.
void IVariableQuery::TVariableQuery::Prop_Serialize_TestAgainstVariable(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084f960
{
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_TEST_VARIABLE]);


	pScriptDef->Prop_AddDataDrpStr("Variable Op", m_OperationTypeString, 0, m_dOperationArray);

	TProperty* pProp = 0;

	if (TGO::RunningEditor())

		pProp = pScriptDef->Prop_AddDataDrpStr("Variable to test", m_Variable2, 0, m_dVariable2Array);
	else
		pProp = pScriptDef->Prop_AddStr("Variable to test", m_Variable2, 0);

	pProp->SetHelpText("The second variable in the test. If \"none\" is listed then gameinfo/variables.xml is empty or doesn't exist or there are no variables compatible with the current tests selected.");



	pProp = pScriptDef->Prop_AddInstPtrList("On test true", m_dTriggerListOnTrue, 256, 0);
	pProp->SetHelpText("This list gets triggered if the boolean test is TRUE.");

	pProp = pScriptDef->Prop_AddInstPtrList("On test false", m_dTriggerListOnFalse, 256, 0);
	pProp->SetHelpText("This list gets triggered if the boolean test is FALSE.");

}




// Exposes the math operation and the constant to use with variable 1. A bool constant can be set, but no math
// is done with bools.
void IVariableQuery::TVariableQuery::Prop_Serialize_MathWithConstant(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084fa90
{
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_MATH_CONSTANT]);


	pScriptDef->Prop_AddDataDrpStr("Math Constant Op", m_OperationTypeString, 0, m_dOperationArray);


	TProperty* pProp = pScriptDef->Prop_AddFltrGrpBegin_("Constant Math Type", m_VariableType, VARIABLE_TYPE_READ_ONLY, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->SetHelpText("This is set automatically depending on the type of Variable 1.");
		pScriptDef->Prop_AddFltrGrp_Label("Bool");
		pScriptDef->Prop_AddBool("Bool Constant", m_BoolConstant, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Int");
		pScriptDef->Prop_AddInt("Int Constant", m_IntConstant, 0, INT_MIN, INT_MAX);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Constant", m_FloatConstant, 0, -1e38f, 1e38f);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}



// Exposes the math operation (add, subtract or multiply) and the variable to use with variable 1.
void IVariableQuery::TVariableQuery::Prop_Serialize_MathWithVariable(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084fbe0
{
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_MATH_VARIABLE]);


	pScriptDef->Prop_AddDataDrpStr("Math Variable Op", m_OperationTypeString, 0, m_dOperationArray);

	// The original stores the property returned by either branch without reading it.
	TProperty* pProp = 0;
	if (TGO::RunningEditor())

		pProp = pScriptDef->Prop_AddDataDrpStr("Variable to use", m_Variable2, 0, m_dVariable2Array);
	else
		pProp = pScriptDef->Prop_AddStr("Variable to use", m_Variable2, 0);



}



// Exposes the limits for a random int or float. Both are stored as floats. A random bool has no settings.
void IVariableQuery::TVariableQuery::Prop_Serialize_Random(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1084fc90
{
	pScriptDef->Prop_AddFltrGrp_Label(g_QueryTypeString[QUERY_RANDOM]);





	TProperty* pProp = pScriptDef->Prop_AddFltrGrpBegin_("Random Type", m_VariableType, VARIABLE_TYPE_READ_ONLY, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->SetHelpText("This is set automatically depending on the type of Variable 1.");
		pScriptDef->Prop_AddFltrGrp_Label("Bool");
		pScriptDef->Prop_AddFltrGrp_Label("Int");
		pScriptDef->Prop_AddFlt("Int Min", m_FloatConstant, 0, -1e38f, 1e38f);
		pScriptDef->Prop_AddFlt("Int Max", m_FloatConstant2, 0, -1e38f, 1e38f);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Min", m_FloatConstant, 0, -1e38f, 1e38f);
		pScriptDef->Prop_AddFlt("Float Max", m_FloatConstant2, 0, -1e38f, 1e38f);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}


// Takes the names of the variables from the strings, which have the form "name, type", and turns the name of
// the operation into its number. m_OperationType stays -1 if the query has no such operation.
void IVariableQuery::TVariableQuery::Init(IVariableQuery* pOwner) // FUNCTION: SHH 0x1084fe10
{
	m_pOwner = pOwner;
	m_OperationType = -1;
	const int BufferLength = 256;
	char Buffer[BufferLength];
	if (!m_Variable1.IsEmpty())
	{
		int StringLength = StrChr(*m_Variable1, ',') - *m_Variable1;
		StrNCpy(Buffer, *m_Variable1, StringLength);

		ASSERT(StringLength < BufferLength);
		Buffer[StringLength] = '\0';
		m_Variable1ID = TIDString(Buffer);
	}
	if (!m_Variable2.IsEmpty())
	{
		int StringLength = StrChr(*m_Variable2, ',') - *m_Variable2;
		StrNCpy(Buffer, *m_Variable2, StringLength);

		ASSERT(StringLength < BufferLength);
		Buffer[StringLength] = '\0';
		m_Variable2ID = TIDString(Buffer);
	}
	switch (m_VariableQueryType)
	{
	case QUERY_SET_CONSTANT:
	case QUERY_SET_VARIABLE:
		break;
	case QUERY_TEST_CONSTANT:
	case QUERY_TEST_VARIABLE:
		for (int i = 0; g_OperationString[i] != NULL; i++)
		{
			if (TString(g_OperationString[i]) == m_OperationTypeString)
			{
				m_OperationType = i;
				break;
			}
		}
		break;
	case QUERY_MATH_CONSTANT:
	case QUERY_MATH_VARIABLE:
		for (int i = 0; g_MathWithConstantString[i] != NULL; i++)
		{
			if (TString(g_MathWithConstantString[i]) == m_OperationTypeString)
			{
				m_OperationType = i;
				break;
			}
		}
		break;
	}
}















// Runs the query: sets variable 1, does math with it, or tests it and triggers the objects listed for the
// result. Does nothing if the operation is unknown or doesn't suit the types, but a known test that doesn't
// suit them, or lacks a variable, counts as false. Multiplying a float by an int variable gives a wrong result,
// because the table names the int function for it.
void IVariableQuery::TVariableQuery::Trigger() // FUNCTION: SHH 0x10850320
{
	TVariableDefinition* pVariable1 = NULL;
	TVariableDefinition* pVariable2 = NULL;
	TVariableDefinition Variable1Def;
	TVariableDefinition Variable2Def;
	if (!m_Variable1ID.IsEmpty() && TVariableSystem::GetInstance()->GetVariableDefinition(m_Variable1ID, Variable1Def))
		pVariable1 = &Variable1Def;
	if (!m_Variable2ID.IsEmpty() && TVariableSystem::GetInstance()->GetVariableDefinition(m_Variable2ID, Variable2Def))
		pVariable2 = &Variable2Def;

	switch (m_VariableQueryType)
	{
	case QUERY_SET_CONSTANT:
		if (pVariable1 && g_SetToConstantFunc[pVariable1->m_eType])
		{
			g_SetToConstantFunc[pVariable1->m_eType](pVariable1, this);
			TVariableSystem::GetInstance()->UpdateGlobalVariable(*pVariable1);
		}
		break;
	case QUERY_SET_VARIABLE:
		if (pVariable1 && pVariable2 && g_SetToVariableFunc[pVariable1->m_eType][pVariable2->m_eType])
		{
			g_SetToVariableFunc[pVariable1->m_eType][pVariable2->m_eType](pVariable1, pVariable2);
			TVariableSystem::GetInstance()->UpdateGlobalVariable(*pVariable1);
		}
		break;
	case QUERY_TEST_CONSTANT:
		if (m_OperationType == -1)
			return;
		{
			bool bResult = false;
			if (pVariable1 && g_TestAgainstConstantFunc[pVariable1->m_eType][m_OperationType])
				bResult = g_TestAgainstConstantFunc[pVariable1->m_eType][m_OperationType](pVariable1, this);
			if (bResult)
			{
				for (int i = 0, len = m_dTriggerListOnTrue.Length(); i < len; i++)
					m_pOwner->SendTrigger(m_dTriggerListOnTrue[i], false);
			}
			else
			{
				for (int i = 0, len = m_dTriggerListOnFalse.Length(); i < len; i++)
					m_pOwner->SendTrigger(m_dTriggerListOnFalse[i], false);
			}
		}
		break;
	case QUERY_TEST_VARIABLE:
		if (m_OperationType == -1)
			return;
		{
			bool bResult = false;
			if (pVariable1 && pVariable2 && g_TestAgainstVariable[pVariable1->m_eType][pVariable2->m_eType][m_OperationType])
				bResult = g_TestAgainstVariable[pVariable1->m_eType][pVariable2->m_eType][m_OperationType](pVariable1, pVariable2);
			if (bResult)
			{
				for (int i = 0, len = m_dTriggerListOnTrue.Length(); i < len; i++)
					m_pOwner->SendTrigger(m_dTriggerListOnTrue[i], false);
			}
			else
			{
				for (int i = 0, len = m_dTriggerListOnFalse.Length(); i < len; i++)
					m_pOwner->SendTrigger(m_dTriggerListOnFalse[i], false);
			}
		}
		break;
	case QUERY_MATH_CONSTANT:
		if (m_OperationType == -1)
			return;
		if (pVariable1 && g_MathWithConstantFunc[pVariable1->m_eType][m_OperationType])
		{
			g_MathWithConstantFunc[pVariable1->m_eType][m_OperationType](pVariable1, this);
			TVariableSystem::GetInstance()->UpdateGlobalVariable(*pVariable1);
		}
		break;
	case QUERY_MATH_VARIABLE:
		if (m_OperationType == -1)
			return;
		if (pVariable1 && pVariable2 && g_MathWithVariableFunc[pVariable1->m_eType][pVariable2->m_eType][m_OperationType])
		{
			g_MathWithVariableFunc[pVariable1->m_eType][pVariable2->m_eType][m_OperationType](pVariable1, pVariable2);
			TVariableSystem::GetInstance()->UpdateGlobalVariable(*pVariable1);
		}
		break;
	case QUERY_RANDOM:
		if (pVariable1 && pVariable1->m_eType < 3)
		{
			g_RandFuncs[pVariable1->m_eType](pVariable1, this);
			TVariableSystem::GetInstance()->UpdateGlobalVariable(*pVariable1);
		}
		break;
	}
}

// FUNCTION: SHH 0x10851b40 ??_EIVariableQuery@@UAEPAXI@Z

// FUNCTION: SHH 0x10851b80 ??0?$TArray@UTVariableQuery@IVariableQuery@@@@QAE@XZ


// FUNCTION: SHH 0x10851c00 ??1?$TArray@UTVariableQuery@IVariableQuery@@@@UAE@XZ


// FUNCTION: SHH 0x10851d00 ?OnHeapSwitch@?$TArray@UTVariableQuery@IVariableQuery@@@@UAEXXZ


// FUNCTION: SHH 0x10851d40 ?OnHeapReset@?$TArray@UTVariableQuery@IVariableQuery@@@@UAEXXZ


// FUNCTION: SHH 0x10851e10 ??_G?$TArray@UTVariableQuery@IVariableQuery@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10851e50 ?At@?$TArray@UTVariableQuery@IVariableQuery@@@@QAEAAUTVariableQuery@IVariableQuery@@H@Z


// FUNCTION: SHH 0x10851f50 ??$Destroy@PAUTVariableQuery@IVariableQuery@@@opt@@YAXPAUTVariableQuery@IVariableQuery@@0@Z


// FUNCTION: SHH 0x10851fb0 ??$Prop_AddGrpList__@UTVariableQuery@IVariableQuery@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTVariableQuery@IVariableQuery@@@@FG0H@Z

// FUNCTION: SHH 0x108522d0 ??1?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UAE@XZ


// FUNCTION: SHH 0x108522f0 ?GetTypeInfo@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBE?AUTTypeInfoPrim@@XZ


// FUNCTION: SHH 0x10852320 ?IsTypeOf@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBE_NUTTypeInfoPrim@@@Z


// FUNCTION: SHH 0x108523a0 ?GetParentTypeInfo@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBE?AUTTypeInfoPrim@@XZ


// FUNCTION: SHH 0x108523d0 ?GetTypeName@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UAEPBDXZ


// FUNCTION: SHH 0x108523f0 ?NewProperty@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBEPAUTProperty@@XZ


// FUNCTION: SHH 0x108524d0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBEPAXQAXF@Z


// FUNCTION: SHH 0x10852500 ?GetValue@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UBEPAUTVariableQuery@IVariableQuery@@QAXF@Z


// FUNCTION: SHH 0x108525a0 ?SetValue@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UAEXPAXABQAUTVariableQuery@IVariableQuery@@F@Z


// FUNCTION: SHH 0x108526d0 ?SerializeList@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@MAEXAAUTArchive@@PAX1@Z


// FUNCTION: SHH 0x10852830 ?SerializeItem@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@MAEXAAUTArchive@@PAX1F@Z


// FUNCTION: SHH 0x10852890 ?ConstrainItem@?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@MAEXPAXF@Z


// FUNCTION: SHH 0x108528d0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ


// FUNCTION: SHH 0x10852980 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z


// FUNCTION: SHH 0x10852a70 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z


// FUNCTION: SHH 0x10852ab0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z


// FUNCTION: SHH 0x10852af0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z


// FUNCTION: SHH 0x10852b50 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z


// FUNCTION: SHH 0x10852bd0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z


// FUNCTION: SHH 0x10852c80 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTVariableQuery@IVariableQuery@@@@QAX@Z


// FUNCTION: SHH 0x10852ce0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTVariableQuery@IVariableQuery@@QAXF@Z


// FUNCTION: SHH 0x10852da0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z


// FUNCTION: SHH 0x10852e20 ??_E?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10852e60 ??4TVariableQuery@IVariableQuery@@QAEAAU01@ABU01@@Z

// FUNCTION: SHH 0x10852fd0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@UTVariableQuery@IVariableQuery@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z

// FUNCTION: SHH 0x10853010 ?SetLength@?$TArray@UTVariableQuery@IVariableQuery@@@@QAEXHABUTVariableQuery@IVariableQuery@@@Z


// FUNCTION: SHH 0x10853160 ?Add@?$TArray@UTVariableQuery@IVariableQuery@@@@QAEHABUTVariableQuery@IVariableQuery@@@Z


// FUNCTION: SHH 0x108533d0 ?Remove@?$TArray@UTVariableQuery@IVariableQuery@@@@QAE_NH@Z


// FUNCTION: SHH 0x10853440 ??$rtti_cast@U?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@@@YAPAU?$TProperty_GroupList@UTVariableQuery@IVariableQuery@@@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x108534b0 ??0TVariableQuery@IVariableQuery@@QAE@ABU01@@Z

// FUNCTION: SHH 0x10853690 ?Erase@?$TArray@UTVariableQuery@IVariableQuery@@@@QAEXPAUTVariableQuery@IVariableQuery@@0@Z


// FUNCTION: SHH 0x10853790 ?Expand@?$TArray@UTVariableQuery@IVariableQuery@@@@AAEXH@Z


// FUNCTION: SHH 0x10853830 ?MoveToNewBuffer@?$TArray@UTVariableQuery@IVariableQuery@@@@AAEXXZ


// FUNCTION: SHH 0x108538b0 ?SetAllocLength@?$TArray@UTVariableQuery@IVariableQuery@@@@QAEXH@Z


// FUNCTION: SHH 0x10853a30 ?Allocate@?$TArray@UTVariableQuery@IVariableQuery@@@@CAPAUTVariableQuery@IVariableQuery@@H@Z


// FUNCTION: SHH 0x10853a80 ??$UninitializedCopy@PAUTVariableQuery@IVariableQuery@@PAU12@@opt@@YAXPAUTVariableQuery@IVariableQuery@@00@Z

// FUNCTION: SHH 0x10853b50 ??$MoveOpt@PAUTVariableQuery@IVariableQuery@@PAU12@@detail@opt@@YAXPAUTVariableQuery@IVariableQuery@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10853c20 ?CreateInstance@?$TScriptDefTemplate@UIVariableQuery@@@@UAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10853da0 ?GetTypeInfo@?$TScriptDefTemplate@UIVariableQuery@@@@UAE?AUTTypeInfoPrim@@XZ


// FUNCTION: SHH 0x10853dd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIVariableQuery@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10853f70 ??_G?$TScriptDefTemplate@UIVariableQuery@@@@UAEPAXI@Z

