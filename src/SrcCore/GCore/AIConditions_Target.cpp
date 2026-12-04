#include "AIConditions_Target.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "StdAssert.h"



















bool TAICondition_Tgt_IsCharacter::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10629070
{ ASSERT(pAI);


	if (pAI->GetBrain()->Get_TargetObject())

		if (pAI->GetBrain()->Get_TargetType() == TARGET_Character)

			return true;
	return false;
}






float TAICondition_Tgt_Distance::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x106290f0
{ ASSERT(pAI);

	return pAI->GetBrain()->Get_DistanceToEnemy();

}






bool TAICondition_Tgt_IsVisible::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10629150
{ ASSERT(pAI);

	return pAI->GetBrain()->Get_TargetVisibleFromEye();

}
