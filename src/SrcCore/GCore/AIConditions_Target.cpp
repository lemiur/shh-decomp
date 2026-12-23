#include "AIConditions_Target.h"
#include "AI.h"
#include "AIBrain.h"
#include "StdAssert.h"
#include "VariableOperationNames.h"
TAICondition_Tgt_IsCharacter* TAICondition_Tgt_IsCharacter::s_pInstance = 0;
TAICondition_Tgt_Distance* TAICondition_Tgt_Distance::s_pInstance = 0;
TAICondition_Tgt_IsVisible* TAICondition_Tgt_IsVisible::s_pInstance = 0;














// Returns true if the AI has a target and that target is a character.
bool TAICondition_Tgt_IsCharacter::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10629070
{ ASSERT(pAI);


	if (pAI->GetBrain()->Get_TargetObject())

		if (pAI->GetBrain()->Get_TargetType() == TARGET_Character)

			return true;
	return false;
}





// Returns the distance to the current enemy as the brain last measured it.
float TAICondition_Tgt_Distance::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x106290f0
{ ASSERT(pAI);

	return pAI->GetBrain()->Get_DistanceToEnemy();

}





// Returns true if the AI can see its target from its eyes.
bool TAICondition_Tgt_IsVisible::Evaluate(TAI* pAI, TAIConditionControllerBase* pCondition) // FUNCTION: SHH 0x10629150
{ ASSERT(pAI);

	return pAI->GetBrain()->Get_TargetVisibleFromEye();

}
