#include "XMLHeader.h"
#include "AISensorCoverRegion.h"
#include "AIWorldState.h"
#include "AISensorCoverPoint.h"
#include "AI.h"
































TAISensorCoverRegion::TAISensorCoverRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068ef30
{

}









void TAISensorCoverRegion::Save() // FUNCTION: SHH 0x1068ef60
{

}

void TAISensorCoverRegion::Load() // FUNCTION: SHH 0x1068ef70
{

}


bool TAISensorCoverRegion::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x1068ef80
{
	if (!Parent::SetupValidator(validator))
		return false;
	if (!m_pAI->CanUseCover())
		return false;
	if (!m_pAI->GetBrain()->Get_TargetObject())
		return false;
	validator.validatorCallback = TAISensorCoverPoint::HintValidatorCallback;
	return true;
















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068f020 ??_GTAISensorCoverRegion@@UAEPAXI@Z
