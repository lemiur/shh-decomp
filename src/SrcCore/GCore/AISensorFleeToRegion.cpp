#include "XMLHeader.h"
#include "AISensorFleeToRegion.h"
#include "AIWorldState.h"
#include "AI.h"
#include "IAIHint.h"
#include "HintBoundTypeNames.h"






























// Turns the field-of-view option off; the search for flee regions never looks at it.
TAISensorFleeToRegion::TAISensorFleeToRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068f950
{

}








// Does nothing: there is no flee region data to save.
void TAISensorFleeToRegion::Save() // FUNCTION: SHH 0x1068f980
{

}
// Does nothing: there is no flee region data to load.
void TAISensorFleeToRegion::Load() // FUNCTION: SHH 0x1068f990
{

}
// Sets up the search for regions to flee to, with this class's own check.
bool TAISensorFleeToRegion::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068f9a0
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}
// Accepts every region while the AI has no target; with a target the region must make tactical sense.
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
