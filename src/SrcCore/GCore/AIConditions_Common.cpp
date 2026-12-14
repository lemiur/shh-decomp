#include "AIConditions_Common.h"
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "StdAssert.h"
#include "GObjects/ICharacter.h"
#include "GObjects/CharacterInventory.h"
#include "AITools.h"

TAICondition_Util_VarTest* TAICondition_Util_VarTest::s_pInstance = 0;
TAICondition_Util_RandPercent* TAICondition_Util_RandPercent::s_pInstance = 0;
TAICondition_Inv_ItemInInventory* TAICondition_Inv_ItemInInventory::s_pInstance = 0;
TAICondition_Obj_CheckProximityToObject* TAICondition_Obj_CheckProximityToObject::s_pInstance = 0;
TAICondition_Obj_GetProximityToObject* TAICondition_Obj_GetProximityToObject::s_pInstance = 0;














bool TAICondition_Util_VarTest::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628b90
{ ASSERT(pAI);

	return static_cast<TAIConditionController_Var*>(pCondition)->m_variable.DoTest(pAI->m_pCharacter);

}






float TAICondition_Util_RandPercent::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628be0
{ ASSERT(pAI);

	return TGO::RandInRange(0.0f, 100.0f);

}






bool TAICondition_Inv_ItemInInventory::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628c30
{ ASSERT(pAI);

	if (pCondition->m_dArguments.Length() > 0 && 0 >= 0)
	{
		if (pAI->m_pCharacter->Inventory()->FindByName(pCondition->m_dArguments[0].m_eArgumentType == AICONDITIONARGTYPE_String ? pCondition->m_dArguments[0].GetAsString().GetBufPtr() : ""))
		{
			return true;
		}
	}

	return false;
}









bool TAICondition_Obj_CheckProximityToObject::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628d40
{ ASSERT(pAI);

	if (!(pCondition->m_dArguments.Length() > 0 && 0 >= 0) || !(pCondition->m_dArguments.Length() > 1 && 1 >= 0))
	{
		return false;
	}

	IObject* pObject = pCondition->m_dArguments[0].m_eArgumentType == AICONDITIONARGTYPE_InstPtr ? pCondition->m_dArguments[0].GetAsInstPtr() : 0;
	if (pObject)
	{
		float fDist = pCondition->m_dArguments[1].m_eArgumentType == AICONDITIONARGTYPE_Float ? pCondition->m_dArguments[1].GetAsFloat() : 0.0f;
		if (TAITools::DistanceWithinThreshold(pAI, pObject->Mtx_GetPosition(), pAI->GetPosition(), fDist))
		{
			return true;
		}
	}

	return false;
}








float TAICondition_Obj_GetProximityToObject::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10628e90
{ ASSERT(pAI);

	if (!(pCondition->m_dArguments.Length() > 0 && 0 >= 0))
	{
		return 0.0f;
	}

	IObject* pObject = pCondition->m_dArguments[0].m_eArgumentType == AICONDITIONARGTYPE_InstPtr ? pCondition->m_dArguments[0].GetAsInstPtr() : 0;
	if (pObject)
	{
		return (pAI->GetPosition() - pObject->Mtx_GetPosition()).Length();
	}

	return 0.0f;
}
