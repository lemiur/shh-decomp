#include "AISensorCoverPoint.h"
#include "AIWorldState.h"
#include "GObjects/AI.h"



































TAISensorCoverPoint::TAISensorCoverPoint() : m_bUseFOV(false) // FUNCTION: SHH 0x1068ecf0
{

}









void TAISensorCoverPoint::Save() // FUNCTION: SHH 0x1068ed20
{

}

void TAISensorCoverPoint::Load() // FUNCTION: SHH 0x1068ed30
{

}

bool TAISensorCoverPoint::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068ed40
{
	if (!Parent::SetupValidator(validator))
		return false;
	if (!m_pAI->CanUseCover())
		return false;
	if (!m_pAI->GetBrain()->Get_TargetObject())
		return false;
	validator.validatorCallback = HintValidatorCallback;
	return true;














}

bool TAISensorCoverPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // STUB: SHH 0x1068edb0
{


	// Recover the retail control flow and call sites.

	return false;



















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068eef0 ??_GTAISensorCoverPoint@@UAEPAXI@Z
