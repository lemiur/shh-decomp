#include "XMLHeader.h"
#include "AISensorCoverRegion.h"
#include "AIWorldState.h"
#include "AISensorCoverPoint.h"
#include "AI.h"































// Turns the field-of-view option off, which has no effect on cover regions.
TAISensorCoverRegion::TAISensorCoverRegion() : m_bUseFOV(false) // FUNCTION: SHH 0x1068ef30
{

}








// Does nothing: there is no cover region data to save.
void TAISensorCoverRegion::Save() // FUNCTION: SHH 0x1068ef60
{

}
// Does nothing: there is no cover region data to load.
void TAISensorCoverRegion::Load() // FUNCTION: SHH 0x1068ef70
{

}

// Allows the search only if the AI can use cover and has a target; regions are checked like cover points.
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
