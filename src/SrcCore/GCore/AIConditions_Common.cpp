#include "AIConditions_Common.h"
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "StdAssert.h"























bool TAICondition_Util_VarTest::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628b90
{ ASSERT(pAI);

	return static_cast<TAIConditionController_Var*>(pCondition)->m_variable.DoTest(pAI->m_pCharacter);

}






float TAICondition_Util_RandPercent::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628be0
{ ASSERT(pAI);

	return TGO::RandInRange(0.0f, 100.0f);

}






bool TAICondition_Inv_ItemInInventory::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // STUB: SHH 0x10628c30
{

	return false; /* placeholder: TAI is not declared */



	// statement

	// statement



	// statement

}






bool TAICondition_Obj_CheckProximityToObject::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // STUB: SHH 0x10628d40
{


	return false; /* placeholder: TAI is not declared */

	// statement


	// statement
	// statement

	// statement
	// statement

	// statement





}






float TAICondition_Obj_GetProximityToObject::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // STUB: SHH 0x10628e90
{

	return 0.0f; /* placeholder: TAI is not declared */

	// statement


	// statement
	// statement

	// statement




}
