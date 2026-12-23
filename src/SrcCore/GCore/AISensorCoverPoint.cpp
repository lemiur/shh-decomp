#include "XMLHeader.h"
#include "AISensorCoverPoint.h"
#include "AIWorldState.h"
#include "AI.h"
#include "IAIHint.h"
#include "AIAttributes.h"

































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

bool TAISensorCoverPoint::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x1068edb0
{
	if (!pHint->IsCombatHint())
		return false;

	float fMaxDistSq = pAI->GetAttributes()->Get_SightRadius() * pAI->GetAttributes()->Get_SightRadius();
	if ((pHint->GetHintUsePosition(pAI) - pAI->GetPosition()).LengthSquared() > fMaxDistSq)
		return false;

	if (!TAISensorHintBase::HintValidatorCallback(pAI, pSensor, pHint))
		return false;

	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1068eef0 ??_GTAISensorCoverPoint@@UAEPAXI@Z
