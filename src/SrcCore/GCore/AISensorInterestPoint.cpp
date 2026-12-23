#include "XMLHeader.h"
#include "AISensorInterestPoint.h"
#include "AIWorldState.h"



























// Turns the field-of-view option off; the search for interest points never looks at it.
TAISensorInterestPoint::TAISensorInterestPoint() : m_bUseFOV(false) // FUNCTION: SHH 0x106913f0
{

}








// Does nothing: there is no interest point data to save.
void TAISensorInterestPoint::Save() // FUNCTION: SHH 0x10691420
{

}
// Does nothing: there is no interest point data to load.
void TAISensorInterestPoint::Load() // FUNCTION: SHH 0x10691430
{

}
// Sets up the search for interest points; no extra conditions apply to the AI.
bool TAISensorInterestPoint::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10691440
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}
// Accepts the same hints as the base class: those the AI may use on its own.
bool TAISensorInterestPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x10691470
{
	if (!Parent::HintValidatorCallback(pAI, pSensor, pHint))
		return false;
	return true;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106914c0 ??_ETAISensorInterestPoint@@UAEPAXI@Z
