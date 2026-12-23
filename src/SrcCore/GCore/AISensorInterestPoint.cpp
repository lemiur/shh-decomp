#include "XMLHeader.h"
#include "AISensorInterestPoint.h"
#include "AIWorldState.h"




























TAISensorInterestPoint::TAISensorInterestPoint() : m_bUseFOV(false) // FUNCTION: SHH 0x106913f0
{

}









void TAISensorInterestPoint::Save() // FUNCTION: SHH 0x10691420
{

}

void TAISensorInterestPoint::Load() // FUNCTION: SHH 0x10691430
{

}

bool TAISensorInterestPoint::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10691440
{
	if (!Parent::SetupValidator(validator))
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;




}

bool TAISensorInterestPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x10691470
{
	if (!Parent::HintValidatorCallback(pAI, pSensor, pHint))
		return false;
	return true;





}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106914c0 ??_ETAISensorInterestPoint@@UAEPAXI@Z
