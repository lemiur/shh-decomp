#include "XMLHeader.h"
#include "AISensorFleeToRegion.h"
#include "AIWorldState.h"
#include "AI.h"
#include "IAIHint.h"
#include "HintBoundTypeNames.h"































TAISensorFleeToRegion::TAISensorFleeToRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068f950
{

}









void TAISensorFleeToRegion::Save() // FUNCTION: SHH 0x1068f980
{

}

void TAISensorFleeToRegion::Load() // FUNCTION: SHH 0x1068f990
{

}

bool TAISensorFleeToRegion::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068f9a0
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}

bool TAISensorFleeToRegion::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x1068f9d0
{
	if (pAI->GetBrain()->Get_TargetObject())
	{
		if (!pHint->IsTacticallyValid(pAI, 0, 0, (EAITacticsStrictnessLevel)1))
			return false;
	}
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068fa50 ??_ETAISensorFleeToRegion@@UAEPAXI@Z
